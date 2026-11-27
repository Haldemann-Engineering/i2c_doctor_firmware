/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "../menu_actions/menu_actions.h" // drawCheckMark, drawHazard
#include "i2c_monitor_task.h"
#include "menu_handler_task.h"

/* Task defines */
#define MENU_HANDLER_STACK_SIZE   (1024*5)
#define MENU_HANDLER_PRIORITY     2
#define MENU_TASK_DELAY           100

#define MAX_LABEL_LEN             20 // in chars
#define MAX_MENUS                 20 // max total number of menus
#define MAX_MENU_ITEMS            100 // max total number of menuItems
#define MAX_MENU_ITEMS_PER_MENU   20
#define MAX_MENU_STACK_DEPTH      5
#define NUMBER_OF_VISIBLE_ITEMS   7
#define MAX_ITEMS_PER_PAGE        (NUMBER_OF_VISIBLE_ITEMS*2)

#define ACTION_ID_BACK                    0
#define ACTION_ID_DIAGNOSE                10
#define ACTION_ID_SCAN                    20
#define ACTION_ID_PULLUPS                 30
#define ACTION_ID_LIVE_MONITOR            40
#define ACTION_ID_LOGGER                  50
#define ACTION_ID_REGISTER_EXPL           60
#define ACTION_ID_DEVICE_DB               70
#define ACTION_ID_FAULT_INJECT            80
#define ACTION_ID_CLOCK_STRETCH           81
#define ACTION_ID_SDA_HOLD                82
#define ACTION_ID_NOISE                   83
#define ACTION_ID_LONG_CABLE              84
#define ACTION_ID_TOOLS                   90
#define ACTION_ID_BUS_RECOVERY            91
#define ACTION_ID_ADDR_CONVERTER          92
#define ACTION_ID_SPEED_SCOUT             93
#define ACTION_ID_CONTINUOUS_SCAN         94
#define ACTION_ID_SETTINGS                100
#define ACTION_ID_DISPLAY_ROTATION        101
#define ACTION_ID_DISPLAY_BRIGHTNESS      102
#define ACTION_ID_TARGET_SPEED            103
#define ACTION_ID_CALIBRATION             104
#define ACTION_ID_FACTORY_RESET           105
#define ACTION_ID_ABOUT                   110
#define ACTION_ID_STRESS_TEST             120
#define ACTION_ID_READ_WRITE              130
#define ACTION_ID_WRITE_BYTE              131
#define ACTION_ID_WRITE_REGISTER          132
#define ACTION_ID_READ_BYTE               133
#define ACTION_ID_READ_REGISTER           134
#define ACTION_ID_REG_DUMP                135
#define ACTION_ID_SENSOR_SIMULATOR        140
#define ACTION_ID_USB_BRIDGE              145
#define ACTION_ID_GAMES                   150
#define ACTION_ID_GAME_TRIVIA             151
#define ACTION_ID_GAME_SNAKE              152
#define ACTION_ID_GAME_PULL_IT_UP         153
#define ACTION_ID_GAME_JUMP_RUN           154
#define ACTION_ID_TURN_OFF                200

/* Structures */
typedef struct {
  void *itemPtrs[MAX_MENU_ITEMS_PER_MENU];
  char title[MAX_LABEL_LEN];
  uint8_t itemCtr;
} menu_t;

typedef struct {
  char label[MAX_LABEL_LEN];
  menu_t *menuPtr;
  menu_t *submenuPtr;
  uint16_t actionId;
  int16_t actionValue;
  bool isBack;
  bool isActive;
  bool isHazard;
} menuItem_t;

/* Function prototypes */
static void menuHandlerTask();
static void setupMenu();
static menu_t *addMenu(const char *title);
static menuItem_t *addMenuItem(bool upcase, const char *label, menu_t *menuPtr, menu_t *submenuPtr, uint16_t actionId, int16_t actionValue, bool isBack, bool isActive);
static void handleButtonEvent(buttonEvent_t *buttonEventPtr);
static void menuUp();
static void menuDown();
static void menuEnter();
static void menuExit();
static void drawMenu();
static void drawCursor(int16_t x, int16_t y);
static void enterMenuAction();
static void exitMenuAction();
static void processAction(menuItem_t *menuItemPtr);
static void activateMenuItem(int16_t actionValue);
static void setParentIsHazard(bool isHazard);

/* Global variables */
static const char *TAG = "MENU TASK";
TaskHandle_t menuHandlerTaskHandle = NULL;
menuHandlerTaskConfig_t *menuHandlerTaskConfigPtr = NULL;
menu_t menuList[MAX_MENUS]; // reserve stack memory for alle the menu
menuItem_t menuItemList[MAX_MENU_ITEMS];
uint16_t global_faultsInjectedCtr = 0; // definition of as extern declared in global.h
uint16_t global_faultTaskFaultsInjectedCtr = 0; // definition of as extern declared in global.h
injectedFaultValues_t global_injectedFaultValues = {}; // definition of as extern declared in global.h
volatile bool global_isMenuActionActive = false;  // definition of as extern declared in global.h
nibbles_t global_addrNibbles = {}; // definition of as extern declared in global.h
int16_t cursorPos = 0; // must be signed
menu_t *activeMenuPtr = NULL;
menu_t *menuPtrStack[MAX_MENU_STACK_DEPTH];
uint16_t cursorPosStack[MAX_MENU_STACK_DEPTH];
uint8_t menuStackDepth = 0;

/* Global functions */
void initMenuHandlerTask(menuHandlerTaskConfig_t *configPtr) {
  ESP_LOGI(TAG, "init");
  menuHandlerTaskConfigPtr = configPtr;
  xTaskCreate(
    (TaskFunction_t)(&menuHandlerTask),
    "MENU_HANDLER_TASK",
    MENU_HANDLER_STACK_SIZE,
    NULL,
    MENU_HANDLER_PRIORITY,
    &menuHandlerTaskHandle
  );
  configASSERT(menuHandlerTaskHandle);
}

/* Static functions */
static void menuHandlerTask() {
  ESP_LOGI(TAG, "setup...");
  buttonEvent_t buttonEvent;
  setupMenu();
  ESP_LOGI(TAG, "loop...");
  for (;;) {
    /* Draw the menu regularly and wait for a button event */
    drawMenu();
    if (xQueueReceive(menuHandlerTaskConfigPtr->buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(MENU_TASK_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      handleButtonEvent(&buttonEvent);
    }
    // ESP_LOGW(TAG, "HighWaterMark = %d", uxTaskGetStackHighWaterMark(menuHandlerTaskHandle));  // 1760 (last measured 09.10.26)
  }
}

static void setupMenu() {
  /* All menus with menu items */
  menu_t *menuPtr_root = addMenu(DEVICE_TYPE_NAME);
  menu_t *menuPtr_faultInject = addMenu("Fault  injection");
  menu_t *menuPtr_clock_stretch = addMenu("Clock  stretch");
  menu_t *menuPtr_sda_hold = addMenu("SDA  hold");
  menu_t *menuPtr_noise = addMenu("Noise  (EMV)");
  menu_t *menuPtr_long_cable = addMenu("Long  cable  (C)");
  menu_t *menuPtr_tools = addMenu("More  tools");
  menu_t *menuPtr_read_write = addMenu("Read  &  Write");
  menu_t *menuPtr_settings = addMenu("Settings");
  menu_t *menuPtr_target_speed = addMenu("Target  speed");
  menu_t *menuPtr_display_rotation = addMenu("Display  rotation");
  menu_t *menuPtr_display_brightness = addMenu("Display  brightness");
  menu_t *menuPtr_games = addMenu("Games");

  /* Root menu items */
  addMenuItem(true, "Diagnose", menuPtr_root, NULL, ACTION_ID_DIAGNOSE, 0, false, false);
  addMenuItem(true, "Scan", menuPtr_root, NULL, ACTION_ID_SCAN, 0, false, false);
  addMenuItem(true, "Pullups", menuPtr_root, NULL, ACTION_ID_PULLUPS, 0, false, false);
  addMenuItem(true, "Live  monitor", menuPtr_root, NULL, ACTION_ID_LIVE_MONITOR, 0, false, false);
  // addMenuItem(true, "Logger", menuPtr_root, NULL, ACTION_ID_LOGGER, 0, false, false);
  // addMenuItem(true, "Register  explorer/dump", menuPtr_root, NULL, ACTION_ID_REGISTER_EXPL, 0, false, false);
  // addMenuItem(true, "Device  Database", menuPtr_root, NULL, ACTION_ID_DEVICE_DB, 0, false, false);
  addMenuItem(true, "Stress  test", menuPtr_root, NULL, ACTION_ID_STRESS_TEST, 0, false, false);
  addMenuItem(true, "Fault  injection", menuPtr_root, menuPtr_faultInject, ACTION_ID_FAULT_INJECT, 0, false, false);
  addMenuItem(true, "USB/I2C  bridge", menuPtr_root, NULL, ACTION_ID_USB_BRIDGE, 0, false, false);
  addMenuItem(true, "More  tools", menuPtr_root, menuPtr_tools, ACTION_ID_TOOLS, 0, false, false);
  addMenuItem(true, "Games", menuPtr_root, menuPtr_games, ACTION_ID_GAMES, 0, false, false);
  addMenuItem(true, "Settings", menuPtr_root, menuPtr_settings, ACTION_ID_SETTINGS, 0, false, false);
  addMenuItem(true, "About", menuPtr_root, NULL, ACTION_ID_ABOUT, 0, false, false);
  addMenuItem(true, "Turn  off", menuPtr_root, NULL, ACTION_ID_TURN_OFF, 0, false, false);
  
  /* Fault injection menu items */
  addMenuItem(true, "Long  cable  (C)", menuPtr_faultInject, menuPtr_long_cable, ACTION_ID_LONG_CABLE, 0, false, false);
  addMenuItem(true, "Noise  (EMV)", menuPtr_faultInject, menuPtr_noise, ACTION_ID_NOISE, 0, false, false);
  addMenuItem(true, "SDA  hold", menuPtr_faultInject, menuPtr_sda_hold, ACTION_ID_SDA_HOLD, 0, false, false);
  addMenuItem(true, "Clock  stretch", menuPtr_faultInject, menuPtr_clock_stretch, ACTION_ID_CLOCK_STRETCH, 0, false, false);
  addMenuItem(true, "Back", menuPtr_faultInject, menuPtr_root, ACTION_ID_BACK, -1, true, false);
  /* Long cable menu items */
  addMenuItem(false, "0pF  (off)", menuPtr_long_cable, NULL, ACTION_ID_LONG_CABLE, 0, false, true);
  addMenuItem(false, "47pF  (+ ~1m)", menuPtr_long_cable, NULL, ACTION_ID_LONG_CABLE, 47, false, false);
  addMenuItem(false, "100pF  (+ ~2m)", menuPtr_long_cable, NULL, ACTION_ID_LONG_CABLE, 100, false, false);
  addMenuItem(false, "147pF  (+ ~3m)", menuPtr_long_cable, NULL, ACTION_ID_LONG_CABLE, 147, false, false);
  addMenuItem(false, "470pF  (+ ~10m)", menuPtr_long_cable, NULL, ACTION_ID_LONG_CABLE, 470, false, false);
  addMenuItem(false, "1nF  (+ ~20m)", menuPtr_long_cable, NULL, ACTION_ID_LONG_CABLE, 1000, false, false);
  addMenuItem(true, "Back", menuPtr_long_cable, menuPtr_faultInject, ACTION_ID_BACK, -1, true, false);
  /* Noise menu items */
  addMenuItem(false, "0Hz  (off)", menuPtr_noise, NULL, ACTION_ID_NOISE, 0, false, true);
  addMenuItem(false, "1Hz  (rare)", menuPtr_noise, NULL, ACTION_ID_NOISE, 1, false, false);
  addMenuItem(false, "5Hz  (mild)", menuPtr_noise, NULL, ACTION_ID_NOISE, 5, false, false);
  addMenuItem(false, "10Hz  (medium)", menuPtr_noise, NULL, ACTION_ID_NOISE, 10, false, false);
  addMenuItem(false, "50Hz  (typical)", menuPtr_noise, NULL, ACTION_ID_NOISE, 50, false, false);
  addMenuItem(false, "100Hz  (heavy)", menuPtr_noise, NULL, ACTION_ID_NOISE, 100, false, false);
  addMenuItem(true, "Back", menuPtr_noise, menuPtr_faultInject, ACTION_ID_BACK, -1, true, false);
  /* Clock stretch menu items */
  addMenuItem(false, "0µs  (off)", menuPtr_clock_stretch, NULL, ACTION_ID_CLOCK_STRETCH, 0, false, true);
  addMenuItem(false, "5µs  (fast)", menuPtr_clock_stretch, NULL, ACTION_ID_CLOCK_STRETCH, 5, false, false);
  addMenuItem(false, "10µs  (normal)", menuPtr_clock_stretch, NULL, ACTION_ID_CLOCK_STRETCH, 10, false, false);
  addMenuItem(false, "50µs  (slow)", menuPtr_clock_stretch, NULL, ACTION_ID_CLOCK_STRETCH, 50, false, false);
  addMenuItem(false, "100µs  (timeout)", menuPtr_clock_stretch, NULL, ACTION_ID_CLOCK_STRETCH, 100, false, false);
  addMenuItem(false, "1ms  (fault)", menuPtr_clock_stretch, NULL, ACTION_ID_CLOCK_STRETCH, 1000, false, false);
  addMenuItem(false, "MANUAL  (on click)", menuPtr_clock_stretch, NULL, ACTION_ID_CLOCK_STRETCH, -1, false, false);
  addMenuItem(true, "Back", menuPtr_clock_stretch, menuPtr_faultInject, ACTION_ID_BACK, -1, true, false);
  /* SDA hold menu items */
  addMenuItem(false, "0µs  (off)", menuPtr_sda_hold, NULL, ACTION_ID_SDA_HOLD, 0, false, true);
  addMenuItem(false, "5µs  (bit glitch)", menuPtr_sda_hold, NULL, ACTION_ID_SDA_HOLD, 5, false, false);
  addMenuItem(false, "10µs  (bit error)", menuPtr_sda_hold, NULL, ACTION_ID_SDA_HOLD, 10, false, false);
  addMenuItem(false, "50µs  (byte error)", menuPtr_sda_hold, NULL, ACTION_ID_SDA_HOLD, 50, false, false);
  addMenuItem(false, "100µs  (bus error)", menuPtr_sda_hold, NULL, ACTION_ID_SDA_HOLD, 100, false, false);
  addMenuItem(false, "1ms  (lock risk)", menuPtr_sda_hold, NULL, ACTION_ID_SDA_HOLD, 1000, false, false);
  addMenuItem(false, "MANUAL  (on click)", menuPtr_sda_hold, NULL, ACTION_ID_SDA_HOLD, -1, false, false);
  addMenuItem(true, "Back", menuPtr_sda_hold, menuPtr_faultInject, ACTION_ID_BACK, -1, true, false);
  
  /* More tools menu items */
  addMenuItem(true, "Bus  recovery", menuPtr_tools, NULL, ACTION_ID_BUS_RECOVERY, 0, false, false);
  addMenuItem(true, "Addr  converter", menuPtr_tools, NULL, ACTION_ID_ADDR_CONVERTER, 0, false, false);
  addMenuItem(true, "Speed  scout", menuPtr_tools, NULL, ACTION_ID_SPEED_SCOUT, 0, false, false);
  addMenuItem(true, "Continuous  scan", menuPtr_tools, NULL, ACTION_ID_CONTINUOUS_SCAN, 0, false, false);
  addMenuItem(true, "Read  &  Write", menuPtr_tools, menuPtr_read_write, ACTION_ID_READ_WRITE, 0, false, false);
  addMenuItem(true, "Register  dump", menuPtr_tools, NULL, ACTION_ID_REG_DUMP, 0, false, false);
  addMenuItem(true, "Sensor  simulator", menuPtr_tools, NULL, ACTION_ID_SENSOR_SIMULATOR, 0, false, false);
  addMenuItem(true, "Back", menuPtr_tools, menuPtr_root, ACTION_ID_BACK, -1, true, false);
  /* Read & Write menu items */
  addMenuItem(true, "Write  byte", menuPtr_read_write, NULL, ACTION_ID_WRITE_BYTE, 0, false, false);
  addMenuItem(true, "Write  register", menuPtr_read_write, NULL, ACTION_ID_WRITE_REGISTER, 0, false, false);
  addMenuItem(true, "Read  bytes", menuPtr_read_write, NULL, ACTION_ID_READ_BYTE, 0, false, false);
  addMenuItem(true, "Read  register", menuPtr_read_write, NULL, ACTION_ID_READ_REGISTER, 0, false, false);
  addMenuItem(true, "Back", menuPtr_read_write, menuPtr_tools, ACTION_ID_BACK, -1, true, false);

  /* Settings menu items */
  addMenuItem(true, "Target  speed", menuPtr_settings, menuPtr_target_speed, ACTION_ID_TARGET_SPEED, 0, false, false);
  addMenuItem(true, "Display  rotation", menuPtr_settings, menuPtr_display_rotation, ACTION_ID_DISPLAY_ROTATION, 0, false, false);
  addMenuItem(true, "Display  brightness", menuPtr_settings, menuPtr_display_brightness, ACTION_ID_DISPLAY_BRIGHTNESS, 0, false, false);
  addMenuItem(true, "Calibration", menuPtr_settings, NULL, ACTION_ID_CALIBRATION, 0, false, false);
  addMenuItem(true, "Factory  reset", menuPtr_settings, NULL, ACTION_ID_FACTORY_RESET, 0, false, false);
  addMenuItem(true, "Back", menuPtr_settings, menuPtr_root, ACTION_ID_BACK, -1, true, false);
  /* Target speed menu items */
  uint16_t targetSpeed = Memory::readTargetSpeed();
  addMenuItem(false, "10kHz", menuPtr_target_speed, NULL, ACTION_ID_TARGET_SPEED, 10, false, (targetSpeed == 10));
  addMenuItem(false, "50kHz", menuPtr_target_speed, NULL, ACTION_ID_TARGET_SPEED, 50, false, (targetSpeed == 50));
  addMenuItem(false, "100kHz  (default)", menuPtr_target_speed, NULL, ACTION_ID_TARGET_SPEED, 100, false, (targetSpeed == 100));
  addMenuItem(false, "200kHz", menuPtr_target_speed, NULL, ACTION_ID_TARGET_SPEED, 200, false, (targetSpeed == 200));
  addMenuItem(false, "400kHz", menuPtr_target_speed, NULL, ACTION_ID_TARGET_SPEED, 400, false, (targetSpeed == 400));
  addMenuItem(false, "1MHz", menuPtr_target_speed, NULL, ACTION_ID_TARGET_SPEED, 1000, false, (targetSpeed == 1000));
  addMenuItem(true, "Back", menuPtr_target_speed, menuPtr_settings, ACTION_ID_BACK, -1, true, false);
  /* Display rotation menu items */
  uint16_t rotation = HAL::getButtonRotation();
  addMenuItem(false, "0°", menuPtr_display_rotation, NULL, ACTION_ID_DISPLAY_ROTATION, 0, false, (rotation == 0));
  addMenuItem(false, "90°", menuPtr_display_rotation, NULL, ACTION_ID_DISPLAY_ROTATION, 90, false, (rotation == 90));
  addMenuItem(false, "180°", menuPtr_display_rotation, NULL, ACTION_ID_DISPLAY_ROTATION, 180, false, (rotation == 180));
  addMenuItem(false, "270°", menuPtr_display_rotation, NULL, ACTION_ID_DISPLAY_ROTATION, 270, false, (rotation == 270));
  addMenuItem(true, "Back", menuPtr_display_rotation, menuPtr_settings, ACTION_ID_BACK, -1, true, false);
  /* Display brightness menu items */
  uint8_t brightness = HAL::getTftBacklight();
  addMenuItem(false, "100%", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 100, false, (brightness == 100));
  addMenuItem(false, "64%  (default)", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 64, false, (brightness == 64));
  addMenuItem(false, "32%", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 32, false, (brightness == 32));
  addMenuItem(false, "16%", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 16, false, (brightness == 16));
  addMenuItem(false, "8%", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 8, false, (brightness == 8));
  addMenuItem(false, "4%", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 4, false, (brightness == 4));
  addMenuItem(false, "2%", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 2, false, (brightness == 2));
  addMenuItem(false, "1%", menuPtr_display_brightness, NULL, ACTION_ID_DISPLAY_BRIGHTNESS, 1, false, (brightness == 1));
  addMenuItem(true, "Back", menuPtr_display_brightness, menuPtr_settings, ACTION_ID_BACK, -1, true, false);

  /* Games menu items */
  addMenuItem(true, "I2C  Trivia", menuPtr_games, NULL, ACTION_ID_GAME_TRIVIA, 0, false, false);
  addMenuItem(true, "Snake", menuPtr_games, NULL, ACTION_ID_GAME_SNAKE, 0, false, false);
  addMenuItem(true, "Pull-it-up!", menuPtr_games, NULL, ACTION_ID_GAME_PULL_IT_UP, 0, false, false);
  addMenuItem(true, "Jump'n'run", menuPtr_games, NULL, ACTION_ID_GAME_JUMP_RUN, 0, false, false);
  addMenuItem(true, "Back", menuPtr_games, menuPtr_root, ACTION_ID_BACK, -1, true, false);

  activeMenuPtr = menuPtr_root;
}

static void copyAndFormatString(char *dstStr, const char *srcStr, bool upcase) {
  for(uint8_t i = 0; i < strlen(srcStr) && i < MAX_LABEL_LEN; i++) {
    char c = srcStr[i];
    if (upcase && c >= 'a' && c <= 'z') { c = c ^ (1<<5); }
    dstStr[i] = c;
  }
  dstStr[MAX_LABEL_LEN-1] = '\0';
}

static menu_t *addMenu(const char *title) {
  static uint16_t menuCtr = 0;
  menu_t *menuPtr = &menuList[menuCtr];
  copyAndFormatString(menuPtr->title, title, true);
  menuPtr->itemCtr = 0;
  menuCtr++;
  assert(menuCtr < MAX_MENUS);
  return menuPtr;
}

static menuItem_t *addMenuItem(bool upcase, const char *label, menu_t *menuPtr, menu_t *submenuPtr, uint16_t actionId, int16_t actionValue, bool isBack, bool isActive) {
  static uint16_t menuItemCtr = 0;
  menuItem_t *menuItemPtr = &menuItemList[menuItemCtr];
  copyAndFormatString(menuItemPtr->label, label, upcase);
  menuItemPtr->menuPtr = menuPtr;
  menuItemPtr->submenuPtr = submenuPtr;
  menuItemPtr->actionId = actionId;
  menuItemPtr->actionValue = actionValue;
  menuItemPtr->isBack = isBack;
  menuItemPtr->isActive = isActive;
  menuItemPtr->isHazard = false;
  menuItemCtr++;
  assert(menuItemCtr < MAX_MENU_ITEMS);
  menuPtr->itemPtrs[menuPtr->itemCtr] = menuItemPtr;
  menuPtr->itemCtr++;
  assert(menuPtr->itemCtr < MAX_MENU_ITEMS_PER_MENU);
  return menuItemPtr;
}

static void handleButtonEvent(buttonEvent_t *buttonEventPtr) {
  switch (buttonEventPtr->type) {
    case BUTTON_EVENT_PRESSED: {
      switch (buttonEventPtr->id) {
        case BUTTON_UP: {
          menuUp();
          break;
        }
        case BUTTON_MIDDLE: { break; }
        case BUTTON_DOWN: {
          menuDown();
          break;
        }
      }
      break;
    }
    case BUTTON_EVENT_RELEASED: {
      switch (buttonEventPtr->id) {
        case BUTTON_UP: { break; }
        case BUTTON_MIDDLE: {
          if (buttonEventPtr->dt < 500) { // BUTTON_LONGPRESS_MS
            menuEnter();
          }
          break;
        }
        case BUTTON_DOWN: { break; }
      }
      break;
    }
    case BUTTON_EVENT_LONG_PRESS: {
      switch (buttonEventPtr->id) {
        case BUTTON_UP: { break; }
        case BUTTON_MIDDLE: {
          menuExit();
          break;
        }
        case BUTTON_DOWN: { break; }
      }
      break;
    }
    case BUTTON_EVENT_REPEAT: {
      switch (buttonEventPtr->id) {
        case BUTTON_UP: {
          menuUp();
          break;
        }
        case BUTTON_MIDDLE: { break; }
        case BUTTON_DOWN: {
          menuDown();
          break;
        }
      }
      break;
    }
  }
}

static void menuUp() {
  cursorPos--;
  if (cursorPos < 0) {
    cursorPos = activeMenuPtr->itemCtr-1;
  }
}

static void menuDown() {
  cursorPos++;
  if (cursorPos >= activeMenuPtr->itemCtr) {
    cursorPos = 0;
  }
}

static void menuEnter() {
  menuItem_t *menuItemPtr = (menuItem_t*)(activeMenuPtr->itemPtrs[cursorPos]);
  if (menuItemPtr->isBack) {
    menuExit();
    return;
  }
  if (menuItemPtr->submenuPtr != NULL) {
    menuPtrStack[menuStackDepth] = activeMenuPtr;
    /* enter submenu */
    activeMenuPtr = menuItemPtr->submenuPtr;
    cursorPosStack[menuStackDepth] = cursorPos;
    menuStackDepth++;
    assert(menuStackDepth < MAX_MENU_STACK_DEPTH);
    cursorPos = 0;
  } else {
    processAction(menuItemPtr);
  }
}

static void menuExit() {
  if (menuStackDepth > 0) {
    menuStackDepth--;
    activeMenuPtr = menuPtrStack[menuStackDepth];
    cursorPos = cursorPosStack[menuStackDepth];
  } else {
    cursorPos = 0; // jump to top
  }
}

static void drawMenu() {
  /* draw title */
  drawActionScreenTitle(activeMenuPtr->title, false);
  HAL::tft.push(true);
  /* draw menu */
  const uint8_t Y_TITLE_OFFSET = 24;
  const uint8_t SCROLL_LIST_OFFSET = 3;
  const uint8_t X_OFFSET_ITEM_NAME = 32;
  HAL::tft.translate(0, Y_TITLE_OFFSET);
  HAL::tft.textFont(FONT_MENU);
  HAL::tft.noFill();
  uint8_t from = 0;
  if (cursorPos > NUMBER_OF_VISIBLE_ITEMS-SCROLL_LIST_OFFSET) {
    from = cursorPos-NUMBER_OF_VISIBLE_ITEMS+SCROLL_LIST_OFFSET;
  }
  uint8_t to = from + NUMBER_OF_VISIBLE_ITEMS;
  if (to >= activeMenuPtr->itemCtr) { to = activeMenuPtr->itemCtr; }
  uint8_t j = 0;
  for (uint8_t i = from; i < to; i++) {
    menuItem_t *menuItemPtr = (menuItem_t*)(activeMenuPtr->itemPtrs[i]);
    HAL::tft.push();
    HAL::tft.translate(0, j*TFT::HEIGHT/NUMBER_OF_VISIBLE_ITEMS);
    /* draw cursor */
    if (i == cursorPos) {
      drawCursor(8, 18);
      HAL::tft.stroke(COLOR_CURSOR);
      HAL::tft.fill(COLOR_CURSOR);
    } else {
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.fill(COLOR_TEXT);
    }
    /* draw menu label */
    HAL::tft.drawText(menuItemPtr->label, X_OFFSET_ITEM_NAME, 15);
    if (menuItemPtr->isActive) { drawCheckMark(TFT::WIDTH/4*3, 15); }
    if (menuItemPtr->isHazard) { drawHazard(TFT::WIDTH-40, 15); }
    /* draw submenu icon */
    if (menuItemPtr->submenuPtr != NULL) {
      uint8_t subIx = X_OFFSET_ITEM_NAME + HAL::tft.textWidth(menuItemPtr->label) + 12;
      uint8_t subIy = 15+7;
      uint8_t subIw = 3;
      uint8_t subIh = 6;
      if (menuItemPtr->isBack) {
        HAL::tft.drawTriangle(subIx, subIy+subIh/2, subIx+subIw, subIy, subIx+subIw, subIy+subIh);
      } else {
        HAL::tft.drawTriangle(subIx, subIy, subIx, subIy+subIh, subIx+subIw, subIy+subIh/2);
      }
    }
    HAL::tft.pop();
    j++;
  }
  /* draw scrollbar */
  const uint8_t MIN_ITEMS_SCROLLBAR = 0;
  if (activeMenuPtr->itemCtr >= MIN_ITEMS_SCROLLBAR) {
    int16_t x = 228;
    int16_t y = 4;
    int16_t w = 4;
    int16_t yMax = TFT::HEIGHT-Y_TITLE_OFFSET-y;
    int16_t h = yMax / activeMenuPtr->itemCtr + 1;
    int16_t yBar = (int16_t)(map_f(cursorPos, 0, activeMenuPtr->itemCtr, 0, yMax));
    HAL::tft.push();
    HAL::tft.noStroke();
    HAL::tft.fill(COLOR_SCROLLBAR_BACK);
    HAL::tft.drawRectangle(x, y, w, yMax);
    HAL::tft.fill(COLOR_SCROLLBAR);
    HAL::tft.drawRectangle(x, y+yBar, w, h);
    HAL::tft.pop();
  }
  HAL::tft.update();
  HAL::tft.pop();
}

static void drawCursor(int16_t x, int16_t y) {
  static bool toggleCursor = true;
  HAL::tft.push();
  HAL::tft.translate(x, y);
  HAL::tft.fill(COLOR_CURSOR);
  if (toggleCursor) {
    HAL::tft.stroke(COLOR_CURSOR); // selection_color
  } else {
    HAL::tft.stroke(0, 0, 0);
  }
  toggleCursor = !toggleCursor;
  HAL::tft.drawTriangle(0, 0, 0, 12, 12, 12/2);
  HAL::tft.pop();
}

static void enterMenuAction() {
  global_isMenuActionActive = true;
  xSemaphoreTake(i2cMonitorSemaphore, portMAX_DELAY); // wait for monitor task to finish
}

static void exitMenuAction() {
  xSemaphoreGive(i2cMonitorSemaphore);
  global_isMenuActionActive = false;
  syncFaultInjectionGPIOs(); // make sure faultInjectionGPIOs are correctly configured in case they changed in a menuAction
}

static void processAction(menuItem_t *menuItemPtr) {
  enterMenuAction();
  switch(menuItemPtr->actionId) {
    case ACTION_ID_DIAGNOSE: {
      handleDiagnose(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_SCAN: {
      handleScan(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_CONTINUOUS_SCAN: {
      handleContinuousScan(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_PULLUPS: {
      handlePullups(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_LIVE_MONITOR: {
      handleLiveMonitor(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    // case ACTION_ID_LOGGER: {
    //   break;
    // }
    // case ACTION_ID_REGISTER_EXPL: {
    //   break;
    // }
    // case ACTION_ID_DEVICE_DB: {
    //   break;
    // }
    case ACTION_ID_STRESS_TEST: {
      handleStressTest(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    // case ACTION_ID_FAULT_INJECT: {
    //   break;
    // }
    case ACTION_ID_LONG_CABLE: {
      activateMenuItem(menuItemPtr->actionValue);
      updateInjectedFaultValue(&global_injectedFaultValues.longCable, menuItemPtr->actionValue, false);
      setParentIsHazard(global_injectedFaultValues.longCable > 0);
      handleLongCable(menuItemPtr->actionValue);
      break;
    }
    case ACTION_ID_NOISE: {
      activateMenuItem(menuItemPtr->actionValue);
      updateInjectedFaultValue(&global_injectedFaultValues.noise, menuItemPtr->actionValue, true);
      setParentIsHazard(global_injectedFaultValues.noise > 0);
      handleNoise(menuItemPtr->actionValue);
      break;
    }
    case ACTION_ID_CLOCK_STRETCH: {
      if (menuItemPtr->actionValue == -1) { // special case: manual clock stretch
        handleManualClockStretch(menuHandlerTaskConfigPtr->buttonEventQueue);
      } else {
        activateMenuItem(menuItemPtr->actionValue);
        updateInjectedFaultValue(&global_injectedFaultValues.clockStretch, menuItemPtr->actionValue, true);
        setParentIsHazard(global_injectedFaultValues.clockStretch > 0);
        handleClockStretch(menuItemPtr->actionValue);
      }
      break;
    }
    case ACTION_ID_SDA_HOLD: {
      if (menuItemPtr->actionValue == -1) { // special case: manual SDA hold
        handleManualSdaHold(menuHandlerTaskConfigPtr->buttonEventQueue);
      } else {
        activateMenuItem(menuItemPtr->actionValue);
        updateInjectedFaultValue(&global_injectedFaultValues.sdaHold, menuItemPtr->actionValue, true);
        setParentIsHazard(global_injectedFaultValues.sdaHold > 0);
        handleSdaHold(menuItemPtr->actionValue);
      }
      break;
    }
    case ACTION_ID_USB_BRIDGE: {
      handleUsbBridge(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    // case ACTION_ID_TOOLS: {
    //   break;
    // }
    case ACTION_ID_BUS_RECOVERY: {
      handleBusRecovery(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_ADDR_CONVERTER: {
      handleAddrConverter(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_SPEED_SCOUT: {
      handleSpeedScout(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    // case ACTION_ID_READ_WRITE: {
    //   break;
    // }
    case ACTION_ID_WRITE_BYTE: {
      handleWriteByte(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_WRITE_REGISTER: {
      handleWriteRegister(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_READ_BYTE: {
      handleReadBytes(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_READ_REGISTER: {
      handleReadRegister(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_REG_DUMP: {
      handleRegDump(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_SENSOR_SIMULATOR: {
      handleSensorSimulator(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    // case ACTION_ID_SETTINGS: {
    //   break;
    // }
    case ACTION_ID_TARGET_SPEED: {
      activateMenuItem(menuItemPtr->actionValue);
      Memory::storeTargetSpeed(menuItemPtr->actionValue);
      break;
    }
    case ACTION_ID_DISPLAY_ROTATION: {
      activateMenuItem(menuItemPtr->actionValue);
      Memory::storeRotation(menuItemPtr->actionValue);
      HAL::setButtonRotation(menuItemPtr->actionValue);
      HAL::tft.init(HAL::getButtonRotation());
      HAL::setTftBacklight(Memory::readBrightness());
      break;
    }
    case ACTION_ID_DISPLAY_BRIGHTNESS: {
      activateMenuItem(menuItemPtr->actionValue);
      Memory::storeBrightness(menuItemPtr->actionValue);
      HAL::setTftBacklight(menuItemPtr->actionValue);
      break;
    }
    case ACTION_ID_CALIBRATION: {
      handleCalibration(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_FACTORY_RESET: {
      handleFactoryReset(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_ABOUT: {
      handleAbout(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_GAMES: {
      break;
    }
    case ACTION_ID_GAME_TRIVIA: {
      handleGameTrivia(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_GAME_SNAKE: {
      handleGameSnake(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_GAME_PULL_IT_UP: {
      handleGamePullItUp(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_GAME_JUMP_RUN: {
      handleGameJumpRun(menuHandlerTaskConfigPtr->buttonEventQueue);
      break;
    }
    case ACTION_ID_TURN_OFF: {
      HAL::turnOff();
      break;
    }
  }
  exitMenuAction();
}

static void activateMenuItem(int16_t actionValue) {
    for (uint8_t i = 0; i < activeMenuPtr->itemCtr; i++) {
      menuItem_t *menuItemPtr = (menuItem_t*)(activeMenuPtr->itemPtrs[i]);
      menuItemPtr->isActive = (menuItemPtr->actionValue == actionValue);
    }
}

static void setParentIsHazard(bool isHazard) {
  if (menuStackDepth == 0) return;
  int8_t i = menuStackDepth-1;
  menuItem_t *parentMenuItemPtr = (menuItem_t*)(menuPtrStack[i]->itemPtrs[cursorPosStack[i]]);
  parentMenuItemPtr->isHazard = isHazard;
  /* also set parents parent if necessary */
  for (i = menuStackDepth-2; i >= 0; i--) {
    parentMenuItemPtr = (menuItem_t*)(menuPtrStack[i]->itemPtrs[cursorPosStack[i]]);
    parentMenuItemPtr->isHazard = (global_faultsInjectedCtr > 0);
  }
}
