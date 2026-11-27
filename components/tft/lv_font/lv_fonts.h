/**
 * @file lv_fonts.h
 *
 */

#ifndef LV_FONT_H
#define LV_FONT_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/*********************
 *      DEFINES
 *********************/
/*Number of fractional digits in the advanced width (`adv_w`) field of `lv_font_glyph_dsc_t`*/
#define LV_FONT_WIDTH_FRACT_DIGIT       4

#define LV_FONT_KERN_POSITIVE        0
#define LV_FONT_KERN_NEGATIVE        1

/**********************
 *      TYPEDEFS
 **********************/

/*------------------
 * General types
 *-----------------*/

typedef int16_t lv_coord_t;

/** Describes the properties of a glyph. */
typedef struct {
    uint16_t adv_w; /**< The glyph needs this space. Draw the next glyph after this width. 8 bit integer, 4 bit fractional */
    uint16_t box_w;  /**< Width of the glyph's bounding box*/
    uint16_t box_h;  /**< Height of the glyph's bounding box*/
    int16_t ofs_x;   /**< x offset of the bounding box*/
    int16_t ofs_y;  /**< y offset of the bounding box*/
    uint8_t bpp;   /**< Bit-per-pixel: 1, 2, 4, 8*/
} lv_font_glyph_dsc_t;


/** The bitmaps might be upscaled by 3 to achieve subpixel rendering. */
enum {
    LV_FONT_SUBPX_NONE,
    LV_FONT_SUBPX_HOR,
    LV_FONT_SUBPX_VER,
    LV_FONT_SUBPX_BOTH,
};

typedef uint8_t lv_font_subpx_t;

/** Describe the properties of a font*/
typedef struct _lv_font_struct {
    /** Get a glyph's  descriptor from a font*/
    bool (*get_glyph_dsc)(const struct _lv_font_struct *, lv_font_glyph_dsc_t *, uint32_t letter, uint32_t letter_next);

    /** Get a glyph's bitmap from a font*/
    const uint8_t * (*get_glyph_bitmap)(const struct _lv_font_struct *, uint32_t);

    /*Pointer to the font in a font pack (must have the same line height)*/
    lv_coord_t line_height;         /**< The real line height where any text fits*/
    lv_coord_t base_line;           /**< Base line measured from the top of the line_height*/
    uint8_t subpx  : 2;             /**< An element of `lv_font_subpx_t`*/

    int8_t underline_position;      /**< Distance between the top of the underline and base line (< 0 means below the base line)*/
    int8_t  underline_thickness;     /**< Thickness of the underline*/

    void * dsc;                     /**< Store implementation specific or run_time data or caching here*/
#if LV_USE_USER_DATA
    lv_font_user_data_t user_data;  /**< Custom user data for font. */
#endif


} lv_font_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Return with the bitmap of a font.
 * @param font_p pointer to a font
 * @param letter an UNICODE character code
 * @return  pointer to the bitmap of the letter
 */
const uint8_t * lv_font_get_glyph_bitmap(const lv_font_t * font_p, uint32_t letter);

/**
 * Get the descriptor of a glyph
 * @param font_p pointer to font
 * @param dsc_out store the result descriptor here
 * @param letter an UNICODE letter code
 * @return true: descriptor is successfully loaded into `dsc_out`.
 *         false: the letter was not found, no data is loaded to `dsc_out`
 */
bool lv_font_get_glyph_dsc(const lv_font_t * font_p, lv_font_glyph_dsc_t * dsc_out, uint32_t letter,
                           uint32_t letter_next);

/**
 * Get the width of a glyph with kerning
 * @param font pointer to a font
 * @param letter an UNICODE letter
 * @param letter_next the next letter after `letter`. Used for kerning
 * @return the width of the glyph
 */
uint16_t lv_font_get_glyph_width(const lv_font_t * font, uint32_t letter, uint32_t letter_next);

/**
 * Get the line height of a font. All characters fit into this height
 * @param font_p pointer to a font
 * @return the height of a font
 */
static inline lv_coord_t lv_font_get_line_height(const lv_font_t * font_p)
{
    return font_p->line_height;
}

/**********************
 *      MACROS
 **********************/

#define LV_FONT_DECLARE(font_name) extern lv_font_t font_name;

LV_FONT_DECLARE(Roboto_Regular_8)
LV_FONT_DECLARE(Roboto_Regular_16)
LV_FONT_DECLARE(Roboto_Regular_24)
LV_FONT_DECLARE(Roboto_Regular_32)
LV_FONT_DECLARE(Roboto_Regular_48)
LV_FONT_DECLARE(Roboto_Regular_64)
LV_FONT_DECLARE(Roboto_Bold_16)
LV_FONT_DECLARE(Roboto_Bold_24)
LV_FONT_DECLARE(Roboto_Bold_32)
LV_FONT_DECLARE(Roboto_Bold_48)
LV_FONT_DECLARE(Roboto_Bold_64)

LV_FONT_DECLARE(Noto_Sans_Medium_8)
LV_FONT_DECLARE(Noto_Sans_Medium_16)
LV_FONT_DECLARE(Noto_Sans_Medium_24)
LV_FONT_DECLARE(Noto_Sans_Medium_32)
LV_FONT_DECLARE(Noto_Sans_Medium_64)
LV_FONT_DECLARE(Noto_Sans_Bold_8)
LV_FONT_DECLARE(Noto_Sans_Bold_16)
LV_FONT_DECLARE(Noto_Sans_Bold_24)
LV_FONT_DECLARE(Noto_Sans_Bold_32)
LV_FONT_DECLARE(Noto_Sans_Bold_64)

/*Declare the custom (user defined) fonts*/
#ifdef LV_FONT_CUSTOM_DECLARE
LV_FONT_CUSTOM_DECLARE
#endif

#ifdef __cplusplus
}
#endif

#endif /*LV_FONT_H*/
