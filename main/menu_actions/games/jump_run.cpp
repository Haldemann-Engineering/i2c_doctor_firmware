/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "games.h"

#define FRAME_MS            25   // ms per frame
#define GROUND_Y            200  // y of ground line (px from top)
#define PLAYER_X            20   // fixed player x (left edge)
#define PLAYER_R            8    // player circle radius
#define PLAYER_CX           (PLAYER_X + PLAYER_R)
#define JUMP_VY             (-10) // MIDDLE: initial upward velocity (regular jump, ~55px height)
#define HIGH_JUMP_VY        (-15) // UP: initial upward velocity (high jump, ~120px height)
#define GRAVITY_JUMP        1    // px/frame² during rise and at peak (keep 1: hang detection needs playerVY==1)
#define GRAVITY_FALL        3    // px/frame² while falling (> GRAVITY_JUMP for snappier landing)
#define HANG_FRAMES_LONG    8    // hang frames at peak when button is held (full jump)
#define HANG_FRAMES_SHORT   2    // hang frames at peak when button is released early (short jump)
#define OBS_H_JUMP          50   // floor h <= this: blue (both jumps ok); h > this: red (high jump only)
#define OBS_COUNT           5    // max simultaneous obstacles on screen
#define OBS_W               13   // obstacle width in px
/* Floor obstacle heights (px from ground up). h <= OBS_H_JUMP = blue, h > OBS_H_JUMP = red */
#define FLOOR_H_MIN         15   // min floor obstacle height
#define FLOOR_H_RANGE       60   // height random range (max = MIN + RANGE - 1 = 79)
/* Ceiling (yellow): hangs from top, only high jump blocked. h = bottom edge of obstacle (65..129) */
#define CEIL_WARN_MIN       75   // min ceiling bottom y (just below high jump peak top = 64)
#define CEIL_WARN_RANGE     65   // range (max bottom y = 129 = regular jump peak top)
/* Ceiling (red): hangs from top, all jumps blocked, must stay grounded. h = bottom edge (130..183) */
#define CEIL_BAD_MIN        130  // min bottom y (just below regular jump peak top = 129)
#define CEIL_BAD_RANGE      54   // range (max bottom y = 183, standing player top = 184)
/* Tunnel (green): floor part (h) + yellow ceiling (h2), only regular jump fits through */
#define TUNNEL_FLOOR_MIN    14   // min floor height
#define TUNNEL_FLOOR_RANGE  26   // range (max = 39, must be <= OBS_H_JUMP = 55)
#define TUNNEL_CEIL_MIN     CEIL_WARN_MIN   // min ceiling bottom y (same as CEIL_WARN_MIN)
#define TUNNEL_CEIL_RANGE   45   // range (max = 109, stays below regular jump peak top = 129)
#define SPEED_INIT          4    // initial obstacle speed (px/frame)
#define SPEED_MAX           10   // max obstacle speed
#define SPEED_FRAMES        500  // frames between speed increases
/* Lives */
#define LIVES_START         3    // starting lives
#define INVINCIBLE_FRAMES   60   // invincibility after a hit (60 * 25ms = 1.5s), player blinks
#define LIFE_R              5    // life indicator circle radius (px)
#define LIFE_Y              10   // y center of life indicator circles
#define LIFE_SPACING        14   // x distance between life indicator centers
/* Spawn timing (in frames). Lower values = more frequent obstacles */
#define SPAWN_FIRST         70   // frames before first obstacle appears
#define SPAWN_NORMAL_MIN    45   // min frames between normal spawns (at speed 1)
#define SPAWN_NORMAL_RANGE  50   // random range on top of min (max gap = MIN + RANGE - 1)
#define SPAWN_BURST_PROB    2    // 1/N chance of a burst (close follow-up, floor/tunnel only)
#define SPAWN_BURST_MIN     30   // min frames for burst gap (at speed 1)
#define SPAWN_BURST_RANGE   15   // random range on top of burst min
#define SPAWN_SPEED_SCALE   2    // frames subtracted per speed level (normal) and 1 per level (burst)
#define SPAWN_NORMAL_FLOOR  20   // minimum normal cooldown regardless of speed
#define SPAWN_BURST_FLOOR   15   // minimum burst cooldown regardless of speed
/* Screen flash on hit */
#define FLASH_FRAMES        3    // frames of red overlay when a life is lost
/* Jump buffer: press jump while airborne, fires on next landing */
#define JUMP_BUFFER_FRAMES  5    // frames the buffered jump stays valid

#define OBS_FLOOR       0
#define OBS_CEIL_WARN   1
#define OBS_CEIL_BAD    2
#define OBS_TUNNEL      3
/* Obstacle colors */
#define COLOR_FLOOR_LOW   color(50, 250, 50)    // floor h <= OBS_H_JUMP: both jumps ok
#define COLOR_FLOOR_HIGH  color(220, 0, 30)      // floor h > OBS_H_JUMP: high jump only
#define COLOR_CEIL_WARN   color(200, 200, 0)    // ceiling: only high jump blocked
#define COLOR_CEIL_BAD    color(255, 52, 28)    // ceiling: all jumps blocked (must stay grounded)
#define COLOR_TUNNEL      color(20, 20, 200)    // tunnel: regular jump only
#define COLOR_LIFE        color(255, 0, 0)

struct Obstacle {
    int16_t x;
    uint8_t h;
    uint8_t h2;
    bool active;
    uint8_t type;
};

static bool obsOverlap(int16_t cy, const Obstacle *o) {
    if (PLAYER_CX + PLAYER_R <= o->x || PLAYER_CX - PLAYER_R >= o->x + OBS_W) { return false; }
    if (o->type == OBS_FLOOR) {
        return cy + PLAYER_R > GROUND_Y - (int16_t)o->h;
    } else if (o->type == OBS_CEIL_WARN || o->type == OBS_CEIL_BAD) {
        return cy - PLAYER_R < (int16_t)o->h;
    } else {
        return (cy + PLAYER_R > GROUND_Y - (int16_t)o->h) || (cy - PLAYER_R < (int16_t)o->h2);
    }
}

static void drawRunFrame(int16_t playerY, const Obstacle obs[], uint16_t score, uint8_t lives, bool playerVisible, uint8_t flashFrames) {
    char scoreBuf[12];
    snprintf(scoreBuf, sizeof(scoreBuf), "%us", score);
    HAL::tft.push(true);
    HAL::tft.clear();
    HAL::tft.stroke(COLOR_TEXT_WEAK);
    HAL::tft.drawLine(0, GROUND_Y, TFT::WIDTH, GROUND_Y);
    HAL::tft.noStroke();
    for (uint8_t i = 0; i < OBS_COUNT; i++) {
        if (!obs[i].active) { continue; }
        if (obs[i].type == OBS_FLOOR) {
            HAL::tft.fill(obs[i].h > OBS_H_JUMP ? COLOR_FLOOR_HIGH : COLOR_FLOOR_LOW);
            HAL::tft.drawRectangle(obs[i].x, GROUND_Y - obs[i].h, OBS_W, obs[i].h);
        } else if (obs[i].type == OBS_CEIL_WARN) {
            HAL::tft.fill(COLOR_CEIL_WARN);
            HAL::tft.drawRectangle(obs[i].x, 0, OBS_W, obs[i].h);
        } else if (obs[i].type == OBS_CEIL_BAD) {
            HAL::tft.fill(COLOR_CEIL_BAD);
            HAL::tft.drawRectangle(obs[i].x, 0, OBS_W, obs[i].h);
        } else {
            HAL::tft.fill(COLOR_TUNNEL);
            HAL::tft.drawRectangle(obs[i].x, GROUND_Y - obs[i].h, OBS_W, obs[i].h);
            HAL::tft.drawRectangle(obs[i].x, 0, OBS_W, obs[i].h2);
        }
    }
    /* Screen flash on hit */
    if (flashFrames > 0) {
        HAL::tft.fill(color(180, 0, 0));
        HAL::tft.noStroke();
        HAL::tft.drawRectangle(0, 0, TFT::WIDTH, TFT::HEIGHT);
    }
    /* Player (blinks during invincibility) */
    if (playerVisible) {
        HAL::tft.fill(COLOR_TEXT);
        HAL::tft.noStroke();
        HAL::tft.drawCircle(PLAYER_CX, playerY, PLAYER_R);
    }
    /* Lives top-left */
    HAL::tft.noStroke();
    for (uint8_t i = 0; i < LIVES_START; i++) {
        HAL::tft.fill(i < lives ? COLOR_LIFE : COLOR_TEXT_WEAK);
        HAL::tft.drawCircle(LIFE_R + 3 + i * LIFE_SPACING, LIFE_Y, LIFE_R);
    }
    /* Score top-right */
    HAL::tft.stroke(COLOR_TEXT_WEAK);
    HAL::tft.textFont(FONT_TEXT_SMALL);
    HAL::tft.drawText(scoreBuf, TFT::WIDTH - HAL::tft.textWidth(scoreBuf) - 4, 4);
    HAL::tft.update();
    HAL::tft.pop();
}

void handleGameJumpRun(QueueHandle_t buttonEventQueue) {
    Obstacle obs[OBS_COUNT];
    int16_t playerY;
    int16_t playerVY;
    bool onGround;
    bool alive;
    bool jumpHeld;
    bool jumpBufferHeld;
    int16_t jumpBufferVY;
    uint8_t jumpBufferFrames;
    uint8_t hangFrames;
    uint16_t frameCount;
    uint16_t score;
    uint16_t best;
    uint16_t spawnCooldown;
    uint8_t speed;
    uint8_t lives;
    uint8_t invincibleFrames;
    uint8_t flashFrames;
    char s1[24];
    char s2[24];
    buttonEvent_t ev;
    for (uint8_t i = 0; i < OBS_COUNT; i++) { obs[i].active = false; }
    playerY = GROUND_Y - PLAYER_R;
    playerVY = 0;
    onGround = true;
    alive = true;
    jumpHeld = false;
    jumpBufferHeld = false;
    jumpBufferVY = 0;
    jumpBufferFrames = 0;
    hangFrames = 0;
    frameCount = 0;
    score = 0;
    speed = SPEED_INIT;
    spawnCooldown = SPAWN_FIRST;
    lives = LIVES_START;
    invincibleFrames = 0;
    flashFrames = 0;
    xQueueReset(buttonEventQueue);
    /* Game loop */
    while (alive) {
        uint32_t frameStart = HAL::millis();
        /* Process input */
        while (xQueueReceive(buttonEventQueue, &ev, 0) == pdTRUE) {
            if (ev.type == BUTTON_EVENT_PRESSED && (ev.id == BUTTON_MIDDLE || ev.id == BUTTON_UP)) {
                int16_t vy = (ev.id == BUTTON_MIDDLE) ? JUMP_VY : HIGH_JUMP_VY;
                if (onGround) {
                    playerVY = vy;
                    onGround = false;
                    jumpHeld = true;
                    hangFrames = 0;
                } else {
                    jumpBufferVY = vy;
                    jumpBufferHeld = true;
                    jumpBufferFrames = JUMP_BUFFER_FRAMES;
                }
            } else if (ev.type == BUTTON_EVENT_RELEASED && (ev.id == BUTTON_MIDDLE || ev.id == BUTTON_UP)) {
                jumpHeld = false;
                jumpBufferHeld = false;
                if (hangFrames > HANG_FRAMES_SHORT) { hangFrames = HANG_FRAMES_SHORT; }
            } else if (ev.type == BUTTON_EVENT_PRESSED && ev.id == BUTTON_DOWN) {
                if (!showPausePopup(buttonEventQueue)) { return; }
            }
        }
        /* Physics with hang time at peak */
        if (!onGround) {
            if (hangFrames > 0) {
                hangFrames--;
            } else {
                playerY += playerVY;
                playerVY += (playerVY > 0) ? GRAVITY_FALL : GRAVITY_JUMP;
                if (playerVY == 1) { hangFrames = jumpHeld ? HANG_FRAMES_LONG : HANG_FRAMES_SHORT; }
                if (playerY >= GROUND_Y - PLAYER_R) {
                    playerY = GROUND_Y - PLAYER_R;
                    if (jumpBufferFrames > 0) {
                        playerVY = jumpBufferVY;
                        jumpHeld = jumpBufferHeld;
                        hangFrames = 0;
                        jumpBufferFrames = 0;
                    } else {
                        playerVY = 0;
                        onGround = true;
                    }
                }
            }
        }
        /* Move obstacles */
        for (uint8_t i = 0; i < OBS_COUNT; i++) {
            if (!obs[i].active) { continue; }
            obs[i].x -= speed;
            if (obs[i].x + OBS_W < 0) { obs[i].active = false; }
        }
        /* Spawn obstacle */
        if (spawnCooldown > 0) {
            spawnCooldown--;
        } else {
            for (uint8_t i = 0; i < OBS_COUNT; i++) {
                if (!obs[i].active) {
                    obs[i].x = TFT::WIDTH;
                    /* Spawn weights /20: FLOOR 10 (50%), CEIL_WARN 3 (15%), CEIL_BAD 2 (10%), TUNNEL 5 (25%) */
                    uint8_t roll = (uint8_t)(esp_random() % 20);
                    if (roll < 10) {
                        obs[i].type = OBS_FLOOR;
                        obs[i].h = FLOOR_H_MIN + (uint8_t)(esp_random() % FLOOR_H_RANGE);
                    } else if (roll < 13) {
                        obs[i].type = OBS_CEIL_WARN;
                        obs[i].h = CEIL_WARN_MIN + (uint8_t)(esp_random() % CEIL_WARN_RANGE);
                    } else if (roll < 15) {
                        obs[i].type = OBS_CEIL_BAD;
                        obs[i].h = CEIL_BAD_MIN + (uint8_t)(esp_random() % CEIL_BAD_RANGE);
                    } else {
                        obs[i].type = OBS_TUNNEL;
                        obs[i].h  = TUNNEL_FLOOR_MIN + (uint8_t)(esp_random() % TUNNEL_FLOOR_RANGE);
                        obs[i].h2 = TUNNEL_CEIL_MIN  + (uint8_t)(esp_random() % TUNNEL_CEIL_RANGE);
                    }
                    obs[i].active = true;
                    bool burst = (obs[i].type == OBS_FLOOR || obs[i].type == OBS_TUNNEL) && (esp_random() % SPAWN_BURST_PROB == 0);
                    uint8_t normalMin = (SPAWN_NORMAL_MIN > speed * SPAWN_SPEED_SCALE) ? (SPAWN_NORMAL_MIN - speed * SPAWN_SPEED_SCALE) : SPAWN_NORMAL_FLOOR;
                    uint8_t burstMin  = (SPAWN_BURST_MIN  > speed * SPAWN_SPEED_SCALE) ? (SPAWN_BURST_MIN  - speed * SPAWN_SPEED_SCALE) : SPAWN_BURST_FLOOR;
                    spawnCooldown = burst ? burstMin + (uint8_t)(esp_random() % SPAWN_BURST_RANGE) : normalMin + (uint8_t)(esp_random() % SPAWN_NORMAL_RANGE);
                    break;
                }
            }
        }
        /* Collision check (skipped during invincibility) */
        if (invincibleFrames == 0) {
            for (uint8_t i = 0; i < OBS_COUNT; i++) {
                if (obs[i].active && obsOverlap(playerY, &obs[i])) {
                    lives--;
                    flashFrames = FLASH_FRAMES;
                    if (lives == 0) { alive = false; }
                    else { invincibleFrames = INVINCIBLE_FRAMES; }
                    break;
                }
            }
        }
        if (invincibleFrames > 0) { invincibleFrames--; }
        if (flashFrames > 0) { flashFrames--; }
        if (jumpBufferFrames > 0) { jumpBufferFrames--; }
        /* Score and speed */
        frameCount++;
        score = (uint16_t)((uint32_t)frameCount * FRAME_MS / 1000);
        if (frameCount % SPEED_FRAMES == 0 && speed < SPEED_MAX) { speed++; }
        /* Draw */
        bool playerVisible = (invincibleFrames == 0) || ((invincibleFrames / 4) % 2 == 0);
        drawRunFrame(playerY, obs, score, lives, playerVisible, flashFrames);
        /* Frame pacing */
        uint32_t elapsed = HAL::millis() - frameStart;
        if (elapsed < FRAME_MS) { vTaskDelay(pdMS_TO_TICKS(FRAME_MS - elapsed)); }
    }
    /* Update best score */
    best = gameScore_getJumpRun();
    bool newRecord = score > best;
    if (newRecord) { gameScore_setJumpRun(score); best = score; }
    /* Game Over screen */
    snprintf(s1, sizeof(s1), "%us", score);
    snprintf(s2, sizeof(s2), "%us", best);
    showGameOverScreen(buttonEventQueue, "GAME OVER", COLOR_BAD, s1, s2, newRecord);
}
