/*******************************************************************************
 * Size: 16 px
 * Bpp: 1
 * Opts:
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lv_font_fmt_txt.h"
#endif

#ifndef ROBOTO_BOLD_16
#define ROBOTO_BOLD_16 1
#endif

#if ROBOTO_BOLD_16

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xdb, 0x6d, 0xb6, 0x3, 0x60,

    /* U+0022 "\"" */
    0xff, 0xff,

    /* U+0023 "#" */
    0x1a, 0x9, 0x4, 0x8f, 0xf7, 0xf8, 0xb0, 0xd1,
    0xfe, 0xff, 0x12, 0x9, 0x5, 0x80,

    /* U+0024 "$" */
    0x8, 0x8, 0x3e, 0x63, 0x63, 0x60, 0x78, 0x3e,
    0xf, 0x3, 0x63, 0x63, 0x7e, 0x8, 0x8,

    /* U+0025 "%" */
    0x70, 0x1f, 0x3, 0x66, 0x6d, 0x8f, 0xa0, 0xec,
    0x3, 0xf0, 0x7f, 0x1e, 0x66, 0xcc, 0x1f, 0x81,
    0xe0,

    /* U+0026 "&" */
    0x3c, 0x1f, 0x86, 0x61, 0x98, 0x7c, 0xe, 0x7,
    0x9b, 0xb6, 0xcf, 0xb9, 0xcf, 0xf8, 0xf6,

    /* U+0027 "'" */
    0xff,

    /* U+0028 "(" */
    0x13, 0x66, 0xcc, 0xcc, 0xcc, 0xcc, 0x66, 0x33,
    0x0,

    /* U+0029 ")" */
    0x8c, 0x66, 0x23, 0x33, 0x33, 0x33, 0x66, 0xcc,
    0x0,

    /* U+002A "*" */
    0x18, 0x18, 0xda, 0x7e, 0x3c, 0x2c, 0x66,

    /* U+002B "+" */
    0x18, 0x18, 0x18, 0xff, 0xff, 0x18, 0x18, 0x18,

    /* U+002C "," */
    0x6d, 0xbc,

    /* U+002D "-" */
    0xff,

    /* U+002E "." */
    0xf0,

    /* U+002F "/" */
    0xc, 0x21, 0x86, 0x10, 0xc3, 0x8, 0x61, 0x84,
    0x30, 0xc0,

    /* U+0030 "0" */
    0x3c, 0x7e, 0xe7, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xc3, 0xe7, 0x7e, 0x3c,

    /* U+0031 "1" */
    0xb, 0xff, 0x31, 0x8c, 0x63, 0x18, 0xc6, 0x30,

    /* U+0032 "2" */
    0x3c, 0x7e, 0xc6, 0xc6, 0x6, 0xc, 0x1c, 0x38,
    0x30, 0x60, 0xff, 0xff,

    /* U+0033 "3" */
    0x3c, 0x7e, 0x63, 0x3, 0x3, 0x1e, 0x1e, 0x3,
    0x3, 0x63, 0x7e, 0x3c,

    /* U+0034 "4" */
    0x6, 0x7, 0x7, 0x83, 0xc3, 0x61, 0x31, 0x99,
    0xff, 0xff, 0x83, 0x1, 0x80, 0xc0,

    /* U+0035 "5" */
    0xff, 0xff, 0x6, 0xf, 0xdf, 0xd3, 0x83, 0x7,
    0x8f, 0xf3, 0xc0,

    /* U+0036 "6" */
    0x1c, 0x3c, 0x70, 0x60, 0xdc, 0xfe, 0xc7, 0xc3,
    0xc3, 0xe7, 0x7e, 0x3c,

    /* U+0037 "7" */
    0xff, 0xff, 0x7, 0x6, 0x6, 0xc, 0xc, 0x18,
    0x18, 0x38, 0x30, 0x70,

    /* U+0038 "8" */
    0x7d, 0xff, 0x1e, 0x3c, 0x6f, 0x9f, 0x63, 0xc7,
    0x8f, 0xfb, 0xe0,

    /* U+0039 "9" */
    0x3c, 0x7e, 0xe7, 0xc3, 0xc3, 0xe3, 0x7f, 0x3b,
    0x6, 0xe, 0x3c, 0x38,

    /* U+003A ":" */
    0xf0, 0x3, 0xc0,

    /* U+003B ";" */
    0xf0, 0xf, 0xf8,

    /* U+003C "<" */
    0x6, 0x3d, 0xf7, 0xf, 0xf, 0x87, 0x81,

    /* U+003D "=" */
    0xff, 0xfc, 0x7, 0xff, 0xe0,

    /* U+003E ">" */
    0x81, 0xe1, 0xf0, 0xf1, 0xff, 0xb8, 0x40,

    /* U+003F "?" */
    0x7d, 0xff, 0x98, 0x30, 0x61, 0x86, 0xc, 0x38,
    0x0, 0x60, 0xc0,

    /* U+0040 "@" */
    0xf, 0x80, 0xff, 0xe, 0x1c, 0xce, 0x66, 0xf9,
    0xe6, 0x4f, 0x66, 0x7b, 0x33, 0xd9, 0x9e, 0xcd,
    0xf7, 0xbc, 0xdd, 0xc7, 0x0, 0x1f, 0xc0, 0x7c,
    0x0,

    /* U+0041 "A" */
    0xe, 0x1, 0xc0, 0x78, 0xf, 0x81, 0xb0, 0x76,
    0xc, 0xe1, 0x8c, 0x7f, 0x8f, 0xf9, 0x83, 0x70,
    0x70,

    /* U+0042 "B" */
    0xfc, 0xff, 0xc3, 0xc3, 0xc3, 0xfe, 0xfe, 0xc3,
    0xc3, 0xc3, 0xff, 0xfc,

    /* U+0043 "C" */
    0x3e, 0x3f, 0x98, 0xf8, 0x7c, 0x6, 0x3, 0x1,
    0x80, 0xc3, 0xb1, 0xdf, 0xc7, 0xc0,

    /* U+0044 "D" */
    0xfc, 0x7f, 0x31, 0xd8, 0x7c, 0x1e, 0xf, 0x7,
    0x83, 0xc3, 0xe3, 0xbf, 0x9f, 0x80,

    /* U+0045 "E" */
    0xff, 0xff, 0xc0, 0xc0, 0xc0, 0xfe, 0xfe, 0xc0,
    0xc0, 0xc0, 0xff, 0xff,

    /* U+0046 "F" */
    0xff, 0xff, 0xc0, 0xc0, 0xc0, 0xfe, 0xfe, 0xc0,
    0xc0, 0xc0, 0xc0, 0xc0,

    /* U+0047 "G" */
    0x3e, 0x3f, 0x98, 0xf8, 0x3c, 0x6, 0x3, 0x1f,
    0x8f, 0xc1, 0xb0, 0xdf, 0xe3, 0xc0,

    /* U+0048 "H" */
    0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1f, 0xff, 0xff,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x30,

    /* U+0049 "I" */
    0xff, 0xff, 0xff,

    /* U+004A "J" */
    0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3, 0x3,
    0x63, 0x63, 0x7e, 0x3c,

    /* U+004B "K" */
    0xc3, 0x63, 0xb3, 0x9b, 0x8d, 0x87, 0xc3, 0xf1,
    0xf8, 0xce, 0x63, 0x31, 0xd8, 0x70,

    /* U+004C "L" */
    0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0,
    0xc0, 0xc0, 0xff, 0xff,

    /* U+004D "M" */
    0xe0, 0x7e, 0x7, 0xf0, 0xff, 0xf, 0xd9, 0xfd,
    0x9b, 0xd9, 0xbc, 0xf3, 0xcf, 0x3c, 0xf3, 0xc6,
    0x3c, 0x63,

    /* U+004E "N" */
    0xc1, 0xf0, 0xfc, 0x7e, 0x3f, 0x9e, 0xcf, 0x77,
    0x9f, 0xc7, 0xe3, 0xf0, 0xf8, 0x30,

    /* U+004F "O" */
    0x1e, 0x1f, 0xe6, 0x1b, 0x3, 0xc0, 0xf0, 0x3c,
    0xf, 0x3, 0xc0, 0xd8, 0x67, 0xf8, 0x78,

    /* U+0050 "P" */
    0xfe, 0x7f, 0xb0, 0xf8, 0x3c, 0x1e, 0x1f, 0xfd,
    0xfc, 0xc0, 0x60, 0x30, 0x18, 0x0,

    /* U+0051 "Q" */
    0x1e, 0x1f, 0xe6, 0x1b, 0x3, 0xc0, 0xf0, 0x3c,
    0xf, 0x3, 0xc0, 0xd8, 0x67, 0xf8, 0x7e, 0x1,
    0xc0, 0x20,

    /* U+0052 "R" */
    0xfc, 0xfe, 0xc7, 0xc3, 0xc3, 0xc7, 0xfe, 0xfc,
    0xce, 0xc6, 0xc7, 0xc3,

    /* U+0053 "S" */
    0x1e, 0x1f, 0x98, 0x6c, 0x37, 0x1, 0xe0, 0x3c,
    0x7, 0x61, 0xb0, 0xdf, 0xe3, 0xc0,

    /* U+0054 "T" */
    0xff, 0xff, 0xc3, 0x1, 0x80, 0xc0, 0x60, 0x30,
    0x18, 0xc, 0x6, 0x3, 0x1, 0x80,

    /* U+0055 "U" */
    0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xf1, 0xdf, 0xc7, 0xc0,

    /* U+0056 "V" */
    0xe0, 0xd8, 0x76, 0x1d, 0xc6, 0x33, 0x8c, 0xe3,
    0xb0, 0x6c, 0x1f, 0x7, 0x81, 0xe0, 0x38,

    /* U+0057 "W" */
    0xe3, 0x1d, 0x8c, 0x66, 0x79, 0x99, 0xe6, 0x67,
    0x99, 0xde, 0xe3, 0x4b, 0xf, 0x3c, 0x3c, 0xf0,
    0xf3, 0xc3, 0xc7, 0x6, 0x18,

    /* U+0058 "X" */
    0x61, 0xdc, 0xe3, 0x38, 0xfc, 0x1e, 0x7, 0x81,
    0xe0, 0x78, 0x3f, 0xc, 0xe7, 0x3b, 0x87,

    /* U+0059 "Y" */
    0xe1, 0x98, 0x67, 0x38, 0xcc, 0x3f, 0x7, 0x81,
    0xe0, 0x30, 0xc, 0x3, 0x0, 0xc0, 0x30,

    /* U+005A "Z" */
    0xff, 0xff, 0xc1, 0xc0, 0xe0, 0xe0, 0xe0, 0x60,
    0x70, 0x70, 0x30, 0x3f, 0xff, 0xf0,

    /* U+005B "[" */
    0xff, 0x6d, 0xb6, 0xdb, 0x6d, 0xb7, 0xe0,

    /* U+005C "\\" */
    0xe0, 0xc1, 0x83, 0x83, 0x6, 0xe, 0xc, 0x18,
    0x38, 0x30, 0x70, 0x60,

    /* U+005D "]" */
    0xfd, 0xb6, 0xdb, 0x6d, 0xb6, 0xdf, 0xe0,

    /* U+005E "^" */
    0x38, 0x70, 0xa3, 0x66, 0xc8, 0x80,

    /* U+005F "_" */
    0xff, 0xfc,

    /* U+0060 "`" */
    0x63,

    /* U+0061 "a" */
    0x7d, 0xff, 0x19, 0xff, 0xf8, 0xf1, 0xff, 0x76,

    /* U+0062 "b" */
    0xc1, 0x83, 0x7, 0xcf, 0xd8, 0xf1, 0xe3, 0xc7,
    0x8f, 0xf7, 0xe0,

    /* U+0063 "c" */
    0x3c, 0x7e, 0xc6, 0xc0, 0xc0, 0xc0, 0xc6, 0x7e,
    0x3c,

    /* U+0064 "d" */
    0x6, 0xc, 0x19, 0xf7, 0xfc, 0xf1, 0xe3, 0xc7,
    0x8d, 0xfb, 0xf0,

    /* U+0065 "e" */
    0x3c, 0x7e, 0xe6, 0xfe, 0xff, 0xc0, 0xe2, 0x7e,
    0x3c,

    /* U+0066 "f" */
    0x3d, 0xf6, 0x3e, 0xf9, 0x86, 0x18, 0x61, 0x86,
    0x18,

    /* U+0067 "g" */
    0x3f, 0x7f, 0xe3, 0xc3, 0xc3, 0xc3, 0xe3, 0x7f,
    0x3b, 0x47, 0xfe, 0x3c,

    /* U+0068 "h" */
    0xc1, 0x83, 0x6, 0xef, 0xf8, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x30,

    /* U+0069 "i" */
    0xd8, 0x6d, 0xb6, 0xdb, 0x60,

    /* U+006A "j" */
    0x33, 0x3, 0x33, 0x33, 0x33, 0x33, 0x3f, 0xe0,

    /* U+006B "k" */
    0xc0, 0xc0, 0xc0, 0xce, 0xdc, 0xd8, 0xf0, 0xf8,
    0xf8, 0xdc, 0xce, 0xc6,

    /* U+006C "l" */
    0xff, 0xff, 0xff,

    /* U+006D "m" */
    0xdc, 0xef, 0xff, 0xc6, 0x3c, 0x63, 0xc6, 0x3c,
    0x63, 0xc6, 0x3c, 0x63, 0xc6, 0x30,

    /* U+006E "n" */
    0xdd, 0xff, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xc6,

    /* U+006F "o" */
    0x3c, 0x7e, 0xe7, 0xc3, 0xc3, 0xc3, 0xe7, 0x7e,
    0x3c,

    /* U+0070 "p" */
    0xfd, 0xfb, 0x3e, 0x3c, 0x78, 0xf3, 0xfe, 0xf9,
    0x83, 0x6, 0x0,

    /* U+0071 "q" */
    0x3e, 0xff, 0x9e, 0x3c, 0x78, 0xf9, 0xbf, 0x7e,
    0xc, 0x18, 0x30,

    /* U+0072 "r" */
    0xff, 0xf1, 0x8c, 0x63, 0x18, 0xc0,

    /* U+0073 "s" */
    0x3e, 0x7f, 0x63, 0x60, 0x3e, 0x3, 0x63, 0x7f,
    0x3e,

    /* U+0074 "t" */
    0x63, 0x3f, 0xf6, 0x31, 0x8c, 0x63, 0xce,

    /* U+0075 "u" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xf1, 0xff, 0x7e,

    /* U+0076 "v" */
    0xe7, 0x67, 0x66, 0x66, 0x3e, 0x3c, 0x3c, 0x3c,
    0x18,

    /* U+0077 "w" */
    0xe6, 0x66, 0x66, 0x6e, 0x66, 0xf6, 0x6f, 0xc2,
    0xbc, 0x39, 0xc3, 0x9c, 0x31, 0x80,

    /* U+0078 "x" */
    0x67, 0x66, 0x3e, 0x3c, 0x1c, 0x3c, 0x3e, 0x66,
    0xe7,

    /* U+0079 "y" */
    0xe3, 0x67, 0x66, 0x76, 0x3e, 0x3c, 0x3c, 0x1c,
    0x18, 0x18, 0x70, 0x70,

    /* U+007A "z" */
    0xff, 0xfc, 0x30, 0xe3, 0x8e, 0x18, 0x7f, 0xfe,

    /* U+007B "{" */
    0x19, 0xcc, 0x63, 0x18, 0xdc, 0xe1, 0x8c, 0x63,
    0x18, 0xe3,

    /* U+007C "|" */
    0xff, 0xff, 0xff, 0xf0,

    /* U+007D "}" */
    0xc7, 0x18, 0xc6, 0x31, 0x87, 0x3b, 0x18, 0xc6,
    0x33, 0x98,

    /* U+007E "~" */
    0x71, 0xfc, 0xb3, 0xd8, 0xc0,

    /* U+00A0 " " */
    0x0,

    /* U+00A1 "¡" */
    0xd8, 0xd, 0xb6, 0xdb, 0x60,

    /* U+00A2 "¢" */
    0x18, 0x18, 0x7e, 0xe6, 0xc2, 0xc0, 0xc0, 0xc0,
    0xe6, 0x7e, 0x18, 0x18,

    /* U+00A3 "£" */
    0x3e, 0x7f, 0x63, 0x60, 0x60, 0xfc, 0xfc, 0x60,
    0x60, 0x60, 0xff, 0xff,

    /* U+00A4 "¤" */
    0xde, 0xff, 0xf6, 0x1b, 0x3, 0xc0, 0xf0, 0x3c,
    0xd, 0x86, 0xff, 0xd7, 0xa0,

    /* U+00A5 "¥" */
    0xe1, 0xb9, 0x9c, 0xc6, 0xe1, 0xe0, 0xf1, 0xfc,
    0xfe, 0x7f, 0x3f, 0x83, 0x1, 0x80,

    /* U+00A6 "¦" */
    0xff, 0xf0, 0xff, 0xf0,

    /* U+00A7 "§" */
    0x3c, 0xfe, 0xe3, 0xe0, 0xf8, 0x7e, 0xcf, 0xc3,
    0xf3, 0x7e, 0xf, 0x3, 0xc3, 0x7f, 0x3e,

    /* U+00A8 "¨" */
    0xcf, 0x30,

    /* U+00A9 "©" */
    0x1f, 0x6, 0x31, 0x39, 0x68, 0xb9, 0x3, 0x20,
    0x64, 0xc, 0x89, 0xce, 0x68, 0x8, 0xc6, 0xf,
    0x80,

    /* U+00AA "ª" */
    0x76, 0x5f, 0x9d, 0xbc,

    /* U+00AB "«" */
    0x6d, 0x2d, 0xb6, 0x49, 0xb0,

    /* U+00AC "¬" */
    0xff, 0xfc, 0x18, 0x30,

    /* U+00AD "­" */
    0xff,

    /* U+00AE "®" */
    0x1f, 0x6, 0x31, 0x79, 0x69, 0xb9, 0x33, 0x3c,
    0x64, 0x4c, 0x89, 0xd1, 0x68, 0x8, 0xc6, 0xf,
    0x80,

    /* U+00AF "¯" */
    0xff, 0xf0,

    /* U+00B0 "°" */
    0x69, 0x96,

    /* U+00B1 "±" */
    0x18, 0x30, 0x67, 0xff, 0xe3, 0x6, 0xc, 0x1,
    0xff, 0xf8,

    /* U+00B2 "²" */
    0x76, 0xc6, 0x6c, 0x7c,

    /* U+00B3 "³" */
    0xf6, 0x9c, 0x3d, 0xf8,

    /* U+00B4 "´" */
    0x6c,

    /* U+00B5 "µ" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xf1, 0xff, 0xff,
    0x83, 0x6, 0x0,

    /* U+00B6 "¶" */
    0x3e, 0xfd, 0xff, 0xf7, 0xef, 0xcf, 0x83, 0x6,
    0xc, 0x18, 0x30,

    /* U+00B7 "·" */
    0xf0,

    /* U+00B8 "¸" */
    0xcf, 0xe0,

    /* U+00B9 "¹" */
    0x7f, 0x33, 0x33,

    /* U+00BA "º" */
    0x76, 0xe3, 0x1d, 0xb8,

    /* U+00BB "»" */
    0xd9, 0x26, 0xdb, 0x4b, 0x60,

    /* U+00BC "¼" */
    0x70, 0x1e, 0x30, 0xcc, 0x19, 0x3, 0x60, 0x69,
    0x83, 0x70, 0xd6, 0x13, 0xe6, 0x7c, 0x3, 0x0,

    /* U+00BD "½" */
    0x70, 0x1e, 0x20, 0xc8, 0x1b, 0x3, 0x40, 0x7b,
    0x8e, 0xf8, 0xd3, 0x10, 0xc6, 0x30, 0xf, 0x81,
    0xf0,

    /* U+00BE "¾" */
    0x70, 0x1f, 0x0, 0x66, 0x38, 0x81, 0xa1, 0xfc,
    0x1d, 0x30, 0x6e, 0xa, 0xc3, 0x7c, 0x4f, 0x80,
    0x60,

    /* U+00BF "¿" */
    0x30, 0x60, 0x1, 0xc3, 0x6, 0x18, 0x60, 0xc1,
    0x9f, 0xfb, 0xe0,

    /* U+00C0 "À" */
    0x18, 0x1, 0x80, 0x0, 0x7, 0x0, 0xe0, 0x3c,
    0x7, 0xc0, 0xd8, 0x3b, 0x6, 0x70, 0xc6, 0x3f,
    0xc7, 0xfc, 0xc1, 0xb8, 0x38,

    /* U+00C1 "Á" */
    0x7, 0x0, 0xc0, 0x0, 0x7, 0x0, 0xe0, 0x3c,
    0x7, 0xc0, 0xd8, 0x3b, 0x6, 0x70, 0xc6, 0x3f,
    0xc7, 0xfc, 0xc1, 0xb8, 0x38,

    /* U+00C2 "Â" */
    0xe, 0x3, 0x40, 0xc4, 0x7, 0x0, 0xe0, 0x3c,
    0x7, 0xc0, 0xd8, 0x3b, 0x6, 0x70, 0xc6, 0x3f,
    0xc7, 0xfc, 0xc1, 0xb8, 0x38,

    /* U+00C3 "Ã" */
    0x1f, 0x3, 0xe0, 0x0, 0x7, 0x0, 0xe0, 0x3c,
    0x7, 0xc0, 0xd8, 0x3b, 0x6, 0x70, 0xc6, 0x3f,
    0xc7, 0xfc, 0xc1, 0xb8, 0x38,

    /* U+00C4 "Ä" */
    0x13, 0x2, 0x60, 0x0, 0x7, 0x0, 0xe0, 0x3c,
    0x7, 0xc0, 0xd8, 0x3b, 0x6, 0x70, 0xc6, 0x3f,
    0xc7, 0xfc, 0xc1, 0xb8, 0x38,

    /* U+00C5 "Å" */
    0x6, 0x1, 0x40, 0x28, 0x3, 0x0, 0xe0, 0x1c,
    0x3, 0xc0, 0xf8, 0x1b, 0x3, 0x70, 0xe6, 0x18,
    0xc3, 0xfc, 0xff, 0x98, 0x3b, 0x7,

    /* U+00C6 "Æ" */
    0x3, 0xfe, 0x7, 0xfc, 0x1f, 0x0, 0x36, 0x0,
    0xec, 0x1, 0x9f, 0x87, 0x3f, 0xf, 0xe0, 0x3f,
    0xc0, 0x61, 0x81, 0xc3, 0xfb, 0x7, 0xf0,

    /* U+00C7 "Ç" */
    0x1e, 0x3f, 0x98, 0xf8, 0x3c, 0x6, 0x3, 0x1,
    0x83, 0xe3, 0xbf, 0xdf, 0xc7, 0xc0, 0xc0, 0x70,
    0x30,

    /* U+00C8 "È" */
    0x70, 0x38, 0x0, 0xff, 0xff, 0xc0, 0xc0, 0xc0,
    0xfe, 0xfe, 0xc0, 0xc0, 0xc0, 0xff, 0xff,

    /* U+00C9 "É" */
    0xc, 0x18, 0x0, 0xff, 0xff, 0xc0, 0xc0, 0xc0,
    0xfe, 0xfe, 0xc0, 0xc0, 0xc0, 0xff, 0xff,

    /* U+00CA "Ê" */
    0x38, 0x6c, 0x0, 0xff, 0xff, 0xc0, 0xc0, 0xc0,
    0xfe, 0xfe, 0xc0, 0xc0, 0xc0, 0xff, 0xff,

    /* U+00CB "Ë" */
    0x66, 0x66, 0x0, 0xff, 0xff, 0xc0, 0xc0, 0xc0,
    0xfe, 0xfe, 0xc0, 0xc0, 0xc0, 0xff, 0xff,

    /* U+00CC "Ì" */
    0x63, 0x3, 0x33, 0x33, 0x33, 0x33, 0x33, 0x30,

    /* U+00CD "Í" */
    0x6c, 0xc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xc0,

    /* U+00CE "Î" */
    0x31, 0xe0, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0xc, 0x30, 0xc3, 0x0,

    /* U+00CF "Ï" */
    0xcf, 0x30, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0xc, 0x30, 0xc3, 0x0,

    /* U+00D0 "Ð" */
    0x7e, 0x1f, 0xc6, 0x39, 0x87, 0x60, 0xfe, 0x3f,
    0x8d, 0x83, 0x61, 0xd8, 0xe7, 0xf1, 0xf8,

    /* U+00D1 "Ñ" */
    0x3f, 0x1f, 0x0, 0x18, 0x3e, 0x1f, 0x8f, 0xc7,
    0xf3, 0xd9, 0xee, 0xf3, 0xf8, 0xfc, 0x7e, 0x1f,
    0x6,

    /* U+00D2 "Ò" */
    0x38, 0x7, 0x0, 0x0, 0x78, 0x7f, 0x98, 0x6c,
    0xf, 0x3, 0xc0, 0xf0, 0x3c, 0xf, 0x3, 0x61,
    0x9f, 0xe1, 0xe0,

    /* U+00D3 "Ó" */
    0x7, 0x3, 0x80, 0x0, 0x78, 0x7f, 0x98, 0x6c,
    0xf, 0x3, 0xc0, 0xf0, 0x3c, 0xf, 0x3, 0x61,
    0x9f, 0xe1, 0xe0,

    /* U+00D4 "Ô" */
    0x1c, 0xc, 0xc0, 0x0, 0x78, 0x7f, 0x98, 0x6c,
    0xf, 0x3, 0xc0, 0xf0, 0x3c, 0xf, 0x3, 0x61,
    0x9f, 0xe1, 0xe0,

    /* U+00D5 "Õ" */
    0x3f, 0xf, 0xc0, 0x0, 0x78, 0x7f, 0x98, 0x6c,
    0xf, 0x3, 0xc0, 0xf0, 0x3c, 0xf, 0x3, 0x61,
    0x9f, 0xe1, 0xe0,

    /* U+00D6 "Ö" */
    0x36, 0xd, 0x80, 0x0, 0x78, 0x7f, 0x98, 0x6c,
    0xf, 0x3, 0xc0, 0xf0, 0x3c, 0xf, 0x3, 0x61,
    0x9f, 0xe1, 0xe0,

    /* U+00D7 "×" */
    0x1, 0x8f, 0xb3, 0xc3, 0x8f, 0xbb, 0xe2,

    /* U+00D8 "Ø" */
    0x1f, 0x9f, 0xe6, 0x1b, 0xf, 0xc6, 0xf1, 0x3c,
    0xcf, 0x63, 0xf0, 0xdc, 0x67, 0xf9, 0xf8, 0xc0,
    0x0,

    /* U+00D9 "Ù" */
    0x30, 0xc, 0x0, 0x18, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3e, 0x3b, 0xf8,
    0xf8,

    /* U+00DA "Ú" */
    0x6, 0x6, 0x0, 0x18, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3e, 0x3b, 0xf8,
    0xf8,

    /* U+00DB "Û" */
    0x1c, 0x1b, 0x0, 0x18, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3e, 0x3b, 0xf8,
    0xf8,

    /* U+00DC "Ü" */
    0x66, 0x33, 0x0, 0x18, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3e, 0x3b, 0xf8,
    0xf8,

    /* U+00DD "Ý" */
    0x6, 0x3, 0x0, 0x3, 0x86, 0x61, 0x9c, 0xe3,
    0x30, 0xfc, 0x1e, 0x7, 0x80, 0xc0, 0x30, 0xc,
    0x3, 0x0, 0xc0,

    /* U+00DE "Þ" */
    0xc0, 0xc0, 0xfc, 0xfe, 0xc7, 0xc3, 0xc3, 0xc7,
    0xfe, 0xfc, 0xc0, 0xc0,

    /* U+00DF "ß" */
    0x3c, 0xfe, 0xc6, 0xc6, 0xcc, 0xcc, 0xce, 0xc6,
    0xc3, 0xc3, 0xdf, 0xde,

    /* U+00E0 "à" */
    0x70, 0x70, 0x3, 0xef, 0xf8, 0xcf, 0xff, 0xc7,
    0x8f, 0xfb, 0xb0,

    /* U+00E1 "á" */
    0xc, 0x30, 0x3, 0xef, 0xf8, 0xcf, 0xff, 0xc7,
    0x8f, 0xfb, 0xb0,

    /* U+00E2 "â" */
    0x38, 0xd8, 0x3, 0xef, 0xf8, 0xcf, 0xff, 0xc7,
    0x8f, 0xfb, 0xb0,

    /* U+00E3 "ã" */
    0x7e, 0xf8, 0x3, 0xef, 0xf8, 0xcf, 0xff, 0xc7,
    0x8f, 0xfb, 0xb0,

    /* U+00E4 "ä" */
    0xcd, 0x98, 0x3, 0xef, 0xf8, 0xcf, 0xff, 0xc7,
    0x8f, 0xfb, 0xb0,

    /* U+00E5 "å" */
    0x38, 0x50, 0xa1, 0xc0, 0xf, 0xbf, 0xe3, 0x3f,
    0xff, 0x1e, 0x3f, 0xee, 0xc0,

    /* U+00E6 "æ" */
    0x3d, 0xe7, 0xff, 0xb1, 0xcc, 0xff, 0xef, 0xff,
    0xe3, 0x3, 0x1c, 0x5f, 0xfe, 0x79, 0xe0,

    /* U+00E7 "ç" */
    0x3c, 0x7e, 0xe6, 0xc0, 0xc0, 0xc7, 0xee, 0x7e,
    0x3c, 0x18, 0x1c, 0x18,

    /* U+00E8 "è" */
    0x70, 0x30, 0x0, 0x3c, 0x7e, 0xe6, 0xfe, 0xff,
    0xc0, 0xe2, 0x7e, 0x3c,

    /* U+00E9 "é" */
    0xc, 0x18, 0x0, 0x3c, 0x7e, 0xe6, 0xfe, 0xff,
    0xc0, 0xe2, 0x7e, 0x3c,

    /* U+00EA "ê" */
    0x38, 0x6c, 0x0, 0x3c, 0x7e, 0xe6, 0xfe, 0xff,
    0xc0, 0xe2, 0x7e, 0x3c,

    /* U+00EB "ë" */
    0xcc, 0xcc, 0x0, 0x3c, 0x7e, 0xe6, 0xfe, 0xff,
    0xc0, 0xe2, 0x7e, 0x3c,

    /* U+00EC "ì" */
    0x63, 0x3, 0x33, 0x33, 0x33, 0x33,

    /* U+00ED "í" */
    0x6c, 0xc, 0xcc, 0xcc, 0xcc, 0xcc,

    /* U+00EE "î" */
    0x31, 0x20, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0xc,

    /* U+00EF "ï" */
    0xcf, 0x30, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0xc,

    /* U+00F0 "ð" */
    0x60, 0x7e, 0x1c, 0x3e, 0x6, 0x3b, 0x7f, 0xe3,
    0xc3, 0xc3, 0xe7, 0x7e, 0x3c,

    /* U+00F1 "ñ" */
    0x7c, 0xf8, 0x6, 0xef, 0xf8, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x30,

    /* U+00F2 "ò" */
    0x70, 0x18, 0x0, 0x3c, 0x7e, 0xe7, 0xc3, 0xc3,
    0xc3, 0xe7, 0x7e, 0x3c,

    /* U+00F3 "ó" */
    0xc, 0x18, 0x0, 0x3c, 0x7e, 0xe7, 0xc3, 0xc3,
    0xc3, 0xe7, 0x7e, 0x3c,

    /* U+00F4 "ô" */
    0x18, 0x66, 0x0, 0x3c, 0x7e, 0xe7, 0xc3, 0xc3,
    0xc3, 0xe7, 0x7e, 0x3c,

    /* U+00F5 "õ" */
    0x3e, 0x7c, 0x0, 0x3c, 0x7e, 0xe7, 0xc3, 0xc3,
    0xc3, 0xe7, 0x7e, 0x3c,

    /* U+00F6 "ö" */
    0x6c, 0x6c, 0x0, 0x3c, 0x7e, 0xe7, 0xc3, 0xc3,
    0xc3, 0xe7, 0x7e, 0x3c,

    /* U+00F7 "÷" */
    0x38, 0x38, 0x0, 0xff, 0xff, 0x0, 0x0, 0x38,
    0x38,

    /* U+00F8 "ø" */
    0x2, 0x3e, 0x7e, 0xef, 0xcb, 0xdb, 0xd3, 0xf7,
    0x7e, 0x7c, 0x40,

    /* U+00F9 "ù" */
    0x60, 0x60, 0x6, 0x3c, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0xfb, 0xf0,

    /* U+00FA "ú" */
    0xc, 0x30, 0x6, 0x3c, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0xfb, 0xf0,

    /* U+00FB "û" */
    0x38, 0xd8, 0x6, 0x3c, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0xfb, 0xf0,

    /* U+00FC "ü" */
    0x4c, 0xd8, 0x6, 0x3c, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0xfb, 0xf0,

    /* U+00FD "ý" */
    0xe, 0x18, 0x0, 0xe3, 0x67, 0x66, 0x76, 0x3e,
    0x3c, 0x3c, 0x1c, 0x18, 0x18, 0x70, 0x70,

    /* U+00FE "þ" */
    0xc1, 0x83, 0x7, 0xef, 0xd9, 0xf1, 0xe3, 0xc7,
    0x9f, 0xf7, 0xec, 0x18, 0x30, 0x0,

    /* U+00FF "ÿ" */
    0x66, 0x66, 0x0, 0xe3, 0x67, 0x66, 0x76, 0x3e,
    0x3c, 0x3c, 0x1c, 0x18, 0x18, 0x70, 0x70
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 64, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 70, .box_w = 3, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 6, .adv_w = 82, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 8, .adv_w = 153, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 22, .adv_w = 147, .box_w = 8, .box_h = 15, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 37, .adv_w = 189, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 54, .adv_w = 168, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 69, .adv_w = 41, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 70, .adv_w = 90, .box_w = 4, .box_h = 17, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 79, .adv_w = 90, .box_w = 4, .box_h = 17, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 88, .adv_w = 116, .box_w = 8, .box_h = 7, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 95, .adv_w = 140, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 103, .adv_w = 63, .box_w = 3, .box_h = 5, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 105, .adv_w = 99, .box_w = 4, .box_h = 2, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 106, .adv_w = 74, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 107, .adv_w = 96, .box_w = 6, .box_h = 13, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 117, .adv_w = 147, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 129, .adv_w = 147, .box_w = 5, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 137, .adv_w = 147, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 149, .adv_w = 147, .box_w = 8, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 161, .adv_w = 147, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 175, .adv_w = 147, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 186, .adv_w = 147, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 198, .adv_w = 147, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 210, .adv_w = 147, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 221, .adv_w = 147, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 233, .adv_w = 72, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 236, .adv_w = 67, .box_w = 2, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 239, .adv_w = 130, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 246, .adv_w = 147, .box_w = 7, .box_h = 5, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 251, .adv_w = 132, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 258, .adv_w = 127, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 269, .adv_w = 229, .box_w = 13, .box_h = 15, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 294, .adv_w = 172, .box_w = 11, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 311, .adv_w = 163, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 323, .adv_w = 168, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 337, .adv_w = 166, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 351, .adv_w = 144, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 363, .adv_w = 140, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 375, .adv_w = 174, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 389, .adv_w = 181, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 403, .adv_w = 75, .box_w = 2, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 406, .adv_w = 143, .box_w = 8, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 418, .adv_w = 163, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 432, .adv_w = 139, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 444, .adv_w = 224, .box_w = 12, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 462, .adv_w = 181, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 476, .adv_w = 177, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 491, .adv_w = 165, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 505, .adv_w = 177, .box_w = 10, .box_h = 14, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 523, .adv_w = 163, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 535, .adv_w = 157, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 549, .adv_w = 158, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 563, .adv_w = 169, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 577, .adv_w = 167, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 592, .adv_w = 224, .box_w = 14, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 613, .adv_w = 163, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 628, .adv_w = 158, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 643, .adv_w = 155, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 657, .adv_w = 71, .box_w = 3, .box_h = 17, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 664, .adv_w = 108, .box_w = 7, .box_h = 13, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 676, .adv_w = 71, .box_w = 3, .box_h = 17, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 683, .adv_w = 112, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 6},
    {.bitmap_index = 689, .adv_w = 114, .box_w = 7, .box_h = 2, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 691, .adv_w = 85, .box_w = 4, .box_h = 2, .ofs_x = 0, .ofs_y = 10},
    {.bitmap_index = 692, .adv_w = 137, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 700, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 711, .adv_w = 134, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 720, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 731, .adv_w = 138, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 740, .adv_w = 92, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 749, .adv_w = 146, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 761, .adv_w = 143, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 772, .adv_w = 68, .box_w = 3, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 777, .adv_w = 67, .box_w = 4, .box_h = 15, .ofs_x = -1, .ofs_y = -3},
    {.bitmap_index = 785, .adv_w = 137, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 797, .adv_w = 68, .box_w = 2, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 800, .adv_w = 222, .box_w = 12, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 814, .adv_w = 143, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 822, .adv_w = 145, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 831, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 842, .adv_w = 145, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 853, .adv_w = 93, .box_w = 5, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 859, .adv_w = 132, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 868, .adv_w = 87, .box_w = 5, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 875, .adv_w = 143, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 883, .adv_w = 129, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 892, .adv_w = 188, .box_w = 12, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 906, .adv_w = 130, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 915, .adv_w = 129, .box_w = 8, .box_h = 12, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 927, .adv_w = 130, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 935, .adv_w = 85, .box_w = 5, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 945, .adv_w = 65, .box_w = 2, .box_h = 14, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 949, .adv_w = 85, .box_w = 5, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 959, .adv_w = 166, .box_w = 9, .box_h = 4, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 964, .adv_w = 64, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 965, .adv_w = 72, .box_w = 3, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 970, .adv_w = 147, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 982, .adv_w = 152, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 994, .adv_w = 177, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1007, .adv_w = 157, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1021, .adv_w = 65, .box_w = 2, .box_h = 14, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1025, .adv_w = 161, .box_w = 8, .box_h = 15, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1040, .adv_w = 120, .box_w = 6, .box_h = 2, .ofs_x = 1, .ofs_y = 10},
    {.bitmap_index = 1042, .adv_w = 201, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1059, .adv_w = 114, .box_w = 5, .box_h = 6, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1063, .adv_w = 128, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 1068, .adv_w = 141, .box_w = 7, .box_h = 4, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 1072, .adv_w = 99, .box_w = 4, .box_h = 2, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 1073, .adv_w = 201, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1090, .adv_w = 128, .box_w = 6, .box_h = 2, .ofs_x = 1, .ofs_y = 11},
    {.bitmap_index = 1092, .adv_w = 99, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 1094, .adv_w = 138, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1104, .adv_w = 95, .box_w = 5, .box_h = 6, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1108, .adv_w = 95, .box_w = 5, .box_h = 6, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1112, .adv_w = 85, .box_w = 4, .box_h = 2, .ofs_x = 1, .ofs_y = 10},
    {.bitmap_index = 1113, .adv_w = 158, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1124, .adv_w = 125, .box_w = 7, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1135, .adv_w = 77, .box_w = 2, .box_h = 2, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 1136, .adv_w = 69, .box_w = 3, .box_h = 4, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 1138, .adv_w = 94, .box_w = 4, .box_h = 6, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1141, .adv_w = 117, .box_w = 5, .box_h = 6, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1145, .adv_w = 128, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 1150, .adv_w = 184, .box_w = 11, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1166, .adv_w = 195, .box_w = 11, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1183, .adv_w = 207, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1200, .adv_w = 127, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1211, .adv_w = 172, .box_w = 11, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1232, .adv_w = 172, .box_w = 11, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1253, .adv_w = 172, .box_w = 11, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1274, .adv_w = 172, .box_w = 11, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1295, .adv_w = 172, .box_w = 11, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1316, .adv_w = 172, .box_w = 11, .box_h = 16, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1338, .adv_w = 241, .box_w = 15, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1361, .adv_w = 168, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1378, .adv_w = 144, .box_w = 8, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1393, .adv_w = 144, .box_w = 8, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1408, .adv_w = 144, .box_w = 8, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1423, .adv_w = 144, .box_w = 8, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1438, .adv_w = 75, .box_w = 4, .box_h = 15, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1446, .adv_w = 75, .box_w = 4, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1454, .adv_w = 75, .box_w = 6, .box_h = 15, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1466, .adv_w = 75, .box_w = 6, .box_h = 15, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1478, .adv_w = 170, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1493, .adv_w = 181, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1510, .adv_w = 177, .box_w = 10, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1529, .adv_w = 177, .box_w = 10, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1548, .adv_w = 177, .box_w = 10, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1567, .adv_w = 177, .box_w = 10, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1586, .adv_w = 177, .box_w = 10, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1605, .adv_w = 136, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 1612, .adv_w = 176, .box_w = 10, .box_h = 13, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 1629, .adv_w = 169, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1646, .adv_w = 169, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1663, .adv_w = 169, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1680, .adv_w = 169, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1697, .adv_w = 158, .box_w = 10, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1716, .adv_w = 156, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1728, .adv_w = 162, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1740, .adv_w = 137, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1751, .adv_w = 137, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1762, .adv_w = 137, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1773, .adv_w = 137, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1784, .adv_w = 137, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1795, .adv_w = 137, .box_w = 7, .box_h = 14, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1808, .adv_w = 216, .box_w = 13, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1823, .adv_w = 134, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1835, .adv_w = 138, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1847, .adv_w = 138, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1859, .adv_w = 138, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1871, .adv_w = 138, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1883, .adv_w = 70, .box_w = 4, .box_h = 12, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1889, .adv_w = 70, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1895, .adv_w = 70, .box_w = 6, .box_h = 12, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1904, .adv_w = 70, .box_w = 6, .box_h = 12, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1913, .adv_w = 147, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1926, .adv_w = 143, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1937, .adv_w = 145, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1949, .adv_w = 145, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1961, .adv_w = 145, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1973, .adv_w = 145, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1985, .adv_w = 145, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1997, .adv_w = 146, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 2006, .adv_w = 145, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 2017, .adv_w = 143, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 2028, .adv_w = 143, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 2039, .adv_w = 143, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 2050, .adv_w = 143, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 2061, .adv_w = 129, .box_w = 8, .box_h = 15, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 2076, .adv_w = 145, .box_w = 7, .box_h = 15, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 2090, .adv_w = 129, .box_w = 8, .box_h = 15, .ofs_x = 0, .ofs_y = -3}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/



/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 160, .range_length = 96, .glyph_id_start = 96,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};

/*-----------------
 *    KERNING
 *----------------*/


/*Map glyph_ids to kern left classes*/
static const uint8_t kern_left_class_mapping[] =
{
    0, 1, 0, 2, 0, 0, 0, 0,
    2, 3, 0, 0, 0, 4, 0, 4,
    5, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 6, 7, 8, 9, 10, 11,
    0, 12, 12, 13, 14, 15, 12, 12,
    9, 16, 17, 18, 0, 19, 13, 20,
    21, 22, 23, 24, 25, 0, 0, 0,
    0, 0, 26, 27, 28, 0, 29, 30,
    0, 31, 0, 0, 32, 0, 31, 31,
    33, 27, 0, 34, 0, 35, 0, 36,
    37, 38, 36, 39, 40, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    6, 6, 6, 6, 6, 6, 0, 8,
    10, 10, 10, 10, 12, 12, 12, 12,
    9, 12, 9, 9, 9, 9, 9, 0,
    0, 13, 13, 13, 13, 23, 0, 0,
    26, 26, 26, 26, 26, 26, 0, 28,
    29, 29, 29, 29, 0, 0, 0, 0,
    0, 31, 33, 33, 33, 33, 33, 0,
    0, 0, 0, 0, 0, 36, 27, 36
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 1, 0, 2, 0, 0, 0, 3,
    2, 0, 4, 5, 0, 6, 7, 6,
    8, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    9, 0, 10, 0, 11, 0, 0, 0,
    11, 0, 0, 12, 0, 0, 0, 0,
    11, 0, 11, 0, 13, 14, 15, 16,
    17, 18, 19, 20, 0, 0, 21, 0,
    0, 0, 22, 0, 23, 23, 23, 24,
    23, 0, 0, 0, 0, 0, 25, 25,
    26, 25, 23, 27, 28, 29, 30, 31,
    32, 33, 31, 34, 0, 0, 35, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 36, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 37, 0, 0, 0, 0,
    10, 10, 10, 10, 10, 10, 38, 11,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 11, 11, 11, 11, 11, 0,
    11, 15, 15, 15, 15, 19, 0, 0,
    22, 22, 22, 22, 22, 22, 39, 23,
    23, 23, 23, 23, 0, 0, 0, 0,
    0, 25, 26, 26, 26, 26, 26, 0,
    40, 30, 30, 30, 30, 31, 0, 31
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -7, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, -15, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -6, -7, 0,
    -2, -11, 0, -11, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 3,
    5, 0, 3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -36, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -31,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -15, 0, 0, 0, 0, 0, 0,
    -10, 0, -3, 0, 0, -15, -2, -10,
    -5, 0, -19, 0, 0, 0, 0, 0,
    -6, -1, 0, 0, -2, -1, -6, -4,
    0, 2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -3, 0, -3,
    0, 0, -7, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, 0, 0,
    0, 0, 0, 0, -1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -15, 0, 0,
    0, -3, 0, 0, 0, -11, 0, -3,
    0, -3, -5, -3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 3, 0, 0,
    0, 0, 0, 0, 0, 0, -2, -2,
    0, -2, 0, 0, 0, -2, -3, -3,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -34, 0, 0,
    0, -24, 0, -26, 0, 3, 0, 0,
    0, 0, 0, 0, 0, -4, -3, 0,
    0, -3, -3, 0, 0, -3, -3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 2, 0, 0, 0, -4, 0, 0,
    0, 2, -3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -20, 0,
    0, 0, -4, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, -3, 0, 0, 0, -3, -5, -8,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -36, 0, 0, 0, 0, 0, 0,
    0, 2, -8, 0, 0, -26, -3, -26,
    -12, 0, -35, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -2, -15, -6,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -50, 0, 0,
    0, -22, 0, -23, 0, 0, 0, 0,
    0, -6, 0, -4, 0, -1, -2, 0,
    0, -2, 0, 0, 2, 0, 2, 0,
    0, 0, 0, 0, 0, -37, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, 0, -3,
    -2, 0, -4, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -6, 0, -2,
    0, 0, -6, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -7, 0, 0, 0, 0, -32, -34, 0,
    0, -15, -3, -27, -2, 2, 0, 2,
    2, 0, 2, 0, 0, -21, -11, 0,
    -11, -26, -8, -9, 0, -8, -10, -6,
    -10, -7, 0, -18, -18, -24, -10, -12,
    0, 0, 0, 3, 0, -27, -20, 0,
    0, -9, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, -6, -5, 0,
    0, -6, -4, 0, 0, -3, -1, 0,
    0, 0, 2, 0, 0, 0, 0, 0,
    0, 0, 0, 2, 0, -18, -7, 0,
    0, -5, 0, 0, 0, 2, 0, 0,
    0, 0, 0, 0, 2, -4, -4, 0,
    0, -4, -3, 0, 0, -2, 0, 0,
    0, 0, 2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -19, 0,
    0, 0, -3, 0, 0, 0, 0, 2,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, -3, 0, 0, 0, -3, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -4, 3, -6, -29, -19, 0,
    0, -19, -4, -12, -2, 2, -12, 2,
    2, 2, 2, 0, 2, -8, -8, -3,
    -5, -8, -5, -7, -3, -5, -2, 0,
    -3, -4, 2, -10, -6, -12, -8, -8,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 2, -3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, -3, 0, 0, 0, -2, -3, -3,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -2, 0, 0, -2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -1, 0,
    -2, -2, 0, 0, 0, 0, 0, 0,
    0, -1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 2, 0, 3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 0, -3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 2, 0, 0, 0, 0, 0,
    0, -10, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -11, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    -3, -2, 0, 0, 0, 0, 0, 0,
    0, 2, 0, 0, 0, -22, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, -2, 3,
    0, -4, 0, 0, 6, 0, 2, 2,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 2, 0, 0, 0, -21, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -2, -2, 2,
    0, -2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -15, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    0, -2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -2, 0, 0, -2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
};


/*Collect the kern class' data in one place*/
static const lv_font_fmt_txt_kern_classes_t kern_classes =
{
    .class_pair_values   = kern_class_values,
    .left_class_mapping  = kern_left_class_mapping,
    .right_class_mapping = kern_right_class_mapping,
    .left_class_cnt      = 40,
    .right_class_cnt     = 40,
};

/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

/*Store all the custom data of the font*/
static lv_font_fmt_txt_dsc_t font_dsc = {
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = &kern_classes,
    .kern_scale = 16,
    .cmap_num = 2,
    .bpp = 1,
    .kern_classes = 1,
    .bitmap_format = 0,
};


/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
lv_font_t Roboto_Bold_16 = {
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 20,          /*The maximum line height required by the font*/
    .base_line = 4,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
    .dsc = &font_dsc           /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
};



#endif /*#if ROBOTO_BOLD_16*/
