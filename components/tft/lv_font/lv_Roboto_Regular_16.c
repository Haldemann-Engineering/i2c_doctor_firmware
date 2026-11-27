#include "lv_font_fmt_txt.h"

/*******************************************************************************
 * Size: 16 px
 * Bpp: 1
 * Opts:
 ******************************************************************************/

#ifndef ROBOTO_REGULAR_16
#define ROBOTO_REGULAR_16 1
#endif

#if ROBOTO_REGULAR_16

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static const uint8_t glyph_bitmap[] = {
    /* U+20 " " */
    0x0,

    /* U+21 "!" */
    0xff, 0xff, 0x3,

    /* U+22 "\"" */
    0xff, 0xfa,

    /* U+23 "#" */
    0xb, 0x9, 0x4, 0x8f, 0xf1, 0x20, 0x90, 0x58,
    0x68, 0xff, 0x12, 0x9, 0x4, 0x80,

    /* U+24 "$" */
    0x10, 0x21, 0xf6, 0x7c, 0x78, 0x38, 0x1c, 0xc,
    0xf, 0x1e, 0x37, 0xc2, 0x4, 0x0,

    /* U+25 "%" */
    0x70, 0x22, 0x8, 0x92, 0x28, 0x72, 0x1, 0x0,
    0x98, 0x29, 0x12, 0x4c, 0x92, 0x24, 0x6,

    /* U+26 "&" */
    0x3c, 0x33, 0x19, 0x8c, 0xc6, 0xc1, 0xc0, 0xe1,
    0xd3, 0xcd, 0xe3, 0xb8, 0xc7, 0xb0,

    /* U+27 "'" */
    0xfe,

    /* U+28 "(" */
    0x19, 0x98, 0xc4, 0x63, 0x18, 0xc6, 0x31, 0x86,
    0x30, 0xc2, 0x0,

    /* U+29 ")" */
    0xc3, 0x8, 0x61, 0xc, 0x63, 0x18, 0xc6, 0x33,
    0x19, 0x88, 0x0,

    /* U+2A "*" */
    0x25, 0x3e, 0xc5, 0x28,

    /* U+2B "+" */
    0x18, 0x18, 0x18, 0xff, 0x18, 0x18, 0x18, 0x18,

    /* U+2C "," */
    0x6d, 0x20,

    /* U+2D "-" */
    0xf8,

    /* U+2E "." */
    0xc0,

    /* U+2F "/" */
    0x4, 0x30, 0x82, 0x18, 0x43, 0x8, 0x21, 0x84,
    0x10, 0xc0,

    /* U+30 "0" */
    0x38, 0xdb, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xc7,
    0x8d, 0xb1, 0xc0,

    /* U+31 "1" */
    0xff, 0x33, 0x33, 0x33, 0x33, 0x33,

    /* U+32 "2" */
    0x3c, 0xcf, 0x18, 0x30, 0x61, 0x87, 0xc, 0x30,
    0xe3, 0x87, 0xf0,

    /* U+33 "3" */
    0x3d, 0xcf, 0x18, 0x30, 0x43, 0x1, 0x3, 0x7,
    0x8d, 0xb1, 0xc0,

    /* U+34 "4" */
    0x6, 0xe, 0x1e, 0x16, 0x36, 0x26, 0x66, 0xc6,
    0xff, 0x6, 0x6, 0x6,

    /* U+35 "5" */
    0x7c, 0x81, 0x2, 0x7, 0xc9, 0x81, 0x83, 0x7,
    0x8f, 0x33, 0xc0,

    /* U+36 "6" */
    0x3c, 0xc3, 0x6, 0xf, 0xd9, 0xf1, 0xe3, 0xc7,
    0x8d, 0xb1, 0xc0,

    /* U+37 "7" */
    0xff, 0x3, 0x6, 0xc, 0x8, 0x18, 0x18, 0x30,
    0x30, 0x30, 0x30, 0x30,

    /* U+38 "8" */
    0x7c, 0xc6, 0xc6, 0xc6, 0x6c, 0x38, 0x66, 0xc3,
    0xc3, 0xc3, 0x66, 0x3c,

    /* U+39 "9" */
    0x38, 0xdb, 0x1e, 0x3c, 0x78, 0xdb, 0xbf, 0x6,
    0xc, 0x33, 0xc0,

    /* U+3A ":" */
    0xc0, 0x0, 0xc0,

    /* U+3B ";" */
    0xc0, 0xf, 0xa0,

    /* U+3C "<" */
    0x6, 0x39, 0xc6, 0x7, 0x3, 0xc1, 0x80,

    /* U+3D "=" */
    0xfe, 0x0, 0x0, 0xf, 0xe0,

    /* U+3E ">" */
    0x81, 0xc0, 0xe0, 0x31, 0xde, 0x30, 0x0,

    /* U+3F "?" */
    0x7d, 0x8f, 0x18, 0x30, 0x61, 0x86, 0x18, 0x30,
    0x0, 0x1, 0x80,

    /* U+40 "@" */
    0xf, 0x81, 0x83, 0x8, 0xc, 0x8f, 0x2c, 0xc8,
    0xc4, 0x46, 0x22, 0x31, 0x11, 0x98, 0x8c, 0x44,
    0x62, 0x64, 0x9d, 0xc6, 0x0, 0x18, 0x0, 0x3e,
    0x0,

    /* U+41 "A" */
    0xc, 0x3, 0x0, 0xe0, 0x78, 0x12, 0x4, 0xc3,
    0x30, 0xc4, 0x3f, 0x98, 0x64, 0x9, 0x3,

    /* U+42 "B" */
    0xfc, 0xc7, 0xc3, 0xc3, 0xc6, 0xfc, 0xc6, 0xc3,
    0xc3, 0xc3, 0xc7, 0xfc,

    /* U+43 "C" */
    0x3e, 0x31, 0x90, 0x78, 0x3c, 0x6, 0x3, 0x1,
    0x80, 0xc1, 0xa0, 0xd8, 0xc7, 0xc0,

    /* U+44 "D" */
    0xfc, 0x63, 0xb0, 0xd8, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe1, 0xb1, 0xdf, 0x80,

    /* U+45 "E" */
    0xff, 0x83, 0x6, 0xc, 0x1f, 0xf0, 0x60, 0xc1,
    0x83, 0x7, 0xf0,

    /* U+46 "F" */
    0xff, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xfe, 0xc0,
    0xc0, 0xc0, 0xc0, 0xc0,

    /* U+47 "G" */
    0x3e, 0x31, 0xb0, 0x78, 0x3c, 0x6, 0x3, 0x1f,
    0x83, 0xc1, 0xe0, 0xd8, 0xe3, 0xe0,

    /* U+48 "H" */
    0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0xf, 0xff,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x30,

    /* U+49 "I" */
    0xff, 0xff, 0xff,

    /* U+4A "J" */
    0x6, 0xc, 0x18, 0x30, 0x60, 0xc1, 0x83, 0x7,
    0x8f, 0x33, 0xc0,

    /* U+4B "K" */
    0xc1, 0x61, 0xb1, 0x99, 0x8d, 0x87, 0x83, 0x61,
    0x98, 0xc6, 0x63, 0x30, 0xd8, 0x30,

    /* U+4C "L" */
    0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0,
    0xc0, 0xc0, 0xc0, 0xff,

    /* U+4D "M" */
    0xe0, 0xfc, 0x1f, 0x83, 0xf8, 0x7d, 0x17, 0xa2,
    0xf4, 0x5e, 0x53, 0xca, 0x79, 0x4f, 0x11, 0xe2,
    0x30,

    /* U+4E "N" */
    0xc1, 0xf0, 0xf8, 0x7e, 0x3d, 0x1e, 0xcf, 0x37,
    0x8b, 0xc7, 0xe1, 0xf0, 0xf8, 0x30,

    /* U+4F "O" */
    0x3e, 0x31, 0xb0, 0x58, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0x98, 0xc7, 0xc0,

    /* U+50 "P" */
    0xfc, 0xc6, 0xc3, 0xc3, 0xc3, 0xc6, 0xfc, 0xc0,
    0xc0, 0xc0, 0xc0, 0xc0,

    /* U+51 "Q" */
    0x3c, 0x18, 0xcc, 0x13, 0x6, 0xc1, 0xb0, 0x6c,
    0x1b, 0x6, 0xc1, 0xb0, 0x46, 0x30, 0xf6, 0x0,
    0x80,

    /* U+52 "R" */
    0xfc, 0xc6, 0xc3, 0xc3, 0xc3, 0xc6, 0xfc, 0xc7,
    0xc3, 0xc3, 0xc3, 0xc3,

    /* U+53 "S" */
    0x3c, 0x66, 0xc3, 0xc0, 0xe0, 0x78, 0x1e, 0x7,
    0x3, 0xc3, 0x66, 0x3c,

    /* U+54 "T" */
    0xff, 0x8c, 0x6, 0x3, 0x1, 0x80, 0xc0, 0x60,
    0x30, 0x18, 0xc, 0x6, 0x3, 0x0,

    /* U+55 "U" */
    0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xd8, 0xc7, 0xc0,

    /* U+56 "V" */
    0xc0, 0xd0, 0x26, 0x19, 0x86, 0x21, 0xc, 0xc3,
    0x30, 0x48, 0x1e, 0x3, 0x80, 0xc0, 0x30,

    /* U+57 "W" */
    0xc3, 0x9, 0xc, 0x64, 0x71, 0x99, 0xe6, 0x65,
    0x90, 0x92, 0x42, 0xcb, 0xf, 0x3c, 0x38, 0xf0,
    0xe1, 0x81, 0x86, 0x6, 0x18,

    /* U+58 "X" */
    0xc3, 0x61, 0x99, 0x84, 0x83, 0xc0, 0xc0, 0x60,
    0x78, 0x26, 0x33, 0x30, 0xd8, 0x20,

    /* U+59 "Y" */
    0xc0, 0xd8, 0x66, 0x18, 0xcc, 0x33, 0x7, 0x81,
    0xe0, 0x30, 0xc, 0x3, 0x0, 0xc0, 0x30,

    /* U+5A "Z" */
    0xff, 0x3, 0x6, 0x4, 0xc, 0x18, 0x18, 0x30,
    0x20, 0x60, 0xc0, 0xff,

    /* U+5B "[" */
    0xfb, 0x6d, 0xb6, 0xdb, 0x6d, 0xb7,

    /* U+5C "\\" */
    0xc0, 0x81, 0x81, 0x2, 0x6, 0x4, 0xc, 0x18,
    0x10, 0x30, 0x20, 0x40,

    /* U+5D "]" */
    0xed, 0xb6, 0xdb, 0x6d, 0xb6, 0xdf,

    /* U+5E "^" */
    0x10, 0xc3, 0x9a, 0x4d, 0x10,

    /* U+5F "_" */
    0xfe,

    /* U+60 "`" */
    0xc8,

    /* U+61 "a" */
    0x3c, 0xcd, 0x18, 0x37, 0xf8, 0xf1, 0xe7, 0x76,

    /* U+62 "b" */
    0xc1, 0x83, 0x6, 0xf, 0xd9, 0xb1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x6f, 0xc0,

    /* U+63 "c" */
    0x3c, 0xcf, 0x1e, 0xc, 0x18, 0x31, 0xb3, 0x3c,

    /* U+64 "d" */
    0x6, 0xc, 0x18, 0x37, 0xec, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1b, 0x37, 0xe0,

    /* U+65 "e" */
    0x38, 0xdb, 0x1e, 0x3f, 0xf8, 0x30, 0x30, 0x3c,

    /* U+66 "f" */
    0x3b, 0x18, 0xcf, 0x31, 0x8c, 0x63, 0x18, 0xc6,
    0x0,

    /* U+67 "g" */
    0x7e, 0xcf, 0x1e, 0x3c, 0x78, 0xf1, 0xb3, 0x7e,
    0xd, 0x1b, 0xe0,

    /* U+68 "h" */
    0xc1, 0x83, 0x6, 0xd, 0xdc, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x3c, 0x60,

    /* U+69 "i" */
    0xc0, 0xff, 0xff, 0xc0,

    /* U+6A "j" */
    0x30, 0x0, 0x33, 0x33, 0x33, 0x33, 0x33, 0x3e,

    /* U+6B "k" */
    0xc1, 0x83, 0x6, 0xc, 0x79, 0xb2, 0x6c, 0xf1,
    0xb3, 0x36, 0x2c, 0x60,

    /* U+6C "l" */
    0xff, 0xff, 0xff, 0xc0,

    /* U+6D "m" */
    0xdd, 0xee, 0x73, 0xc6, 0x3c, 0x63, 0xc6, 0x3c,
    0x63, 0xc6, 0x3c, 0x63, 0xc6, 0x30,

    /* U+6E "n" */
    0xdd, 0xcf, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xc6,

    /* U+6F "o" */
    0x3c, 0x66, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0x66,
    0x3c,

    /* U+70 "p" */
    0xfd, 0x9b, 0x1e, 0x3c, 0x78, 0xf1, 0xe6, 0xfd,
    0x83, 0x6, 0x0,

    /* U+71 "q" */
    0x3e, 0xcf, 0x1e, 0x3c, 0x78, 0xf1, 0xb3, 0x7e,
    0xc, 0x18, 0x30,

    /* U+72 "r" */
    0xfe, 0x31, 0x8c, 0x63, 0x18, 0xc0,

    /* U+73 "s" */
    0x7d, 0x8f, 0x1f, 0x7, 0xc1, 0xf1, 0xe3, 0x7c,

    /* U+74 "t" */
    0x66, 0xf6, 0x66, 0x66, 0x66, 0x30,

    /* U+75 "u" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xf1, 0xe7, 0x76,

    /* U+76 "v" */
    0x43, 0x42, 0x66, 0x26, 0x24, 0x34, 0x1c, 0x18,
    0x18,

    /* U+77 "w" */
    0xc6, 0x34, 0x62, 0x66, 0x26, 0xf6, 0x29, 0x62,
    0x94, 0x29, 0x43, 0x8c, 0x10, 0x80,

    /* U+78 "x" */
    0x46, 0x66, 0x3c, 0x18, 0x18, 0x18, 0x34, 0x66,
    0x42,

    /* U+79 "y" */
    0xc3, 0x42, 0x66, 0x66, 0x24, 0x3c, 0x1c, 0x18,
    0x18, 0x10, 0x30, 0x60,

    /* U+7A "z" */
    0xfc, 0x18, 0x60, 0x83, 0x4, 0x18, 0x60, 0xfe,

    /* U+7B "{" */
    0x1c, 0xc3, 0xc, 0x30, 0xc3, 0x30, 0x30, 0xc3,
    0xc, 0x30, 0xc1, 0xc0,

    /* U+7C "|" */
    0xff, 0xff, 0xff, 0xf0,

    /* U+7D "}" */
    0xe1, 0x8c, 0x63, 0x18, 0xc1, 0x31, 0x8c, 0x63,
    0x1b, 0x80,

    /* U+7E "~" */
    0x70, 0xc4, 0x61, 0xc0,

    /* U+A0 " " */
    0x0,

    /* U+A1 "¡" */
    0xc0, 0xff, 0xff,

    /* U+A2 "¢" */
    0x18, 0x30, 0xf3, 0x3c, 0x78, 0x30, 0x60, 0xc6,
    0xcc, 0xf0, 0xc1, 0x80,

    /* U+A3 "£" */
    0x1e, 0x33, 0x63, 0x60, 0x60, 0x60, 0xfc, 0x60,
    0x60, 0x60, 0x60, 0xff,

    /* U+A4 "¤" */
    0xde, 0xdc, 0xe6, 0x1b, 0x3, 0xc0, 0xf0, 0x3c,
    0xd, 0x86, 0x73, 0xb7, 0xb0,

    /* U+A5 "¥" */
    0xc1, 0xb0, 0x88, 0xc6, 0x41, 0x60, 0xf1, 0xfc,
    0x18, 0x7f, 0x6, 0x3, 0x1, 0x80,

    /* U+A6 "¦" */
    0xff, 0xf0, 0xff, 0xf0,

    /* U+A7 "§" */
    0x3c, 0xe7, 0xc3, 0xc0, 0x60, 0x7c, 0xce, 0xc3,
    0xc3, 0x73, 0x3e, 0xe, 0x3, 0xc3, 0xe7, 0x3e,

    /* U+A8 "¨" */
    0xcc,

    /* U+A9 "©" */
    0x1f, 0x6, 0x31, 0x39, 0x68, 0xb9, 0x3, 0x20,
    0x64, 0xc, 0x89, 0xce, 0x68, 0x8, 0xc6, 0xf,
    0x80,

    /* U+AA "ª" */
    0x76, 0xc2, 0xf8, 0xcf, 0xa0,

    /* U+AB "«" */
    0x2d, 0x6d, 0x34, 0x48, 0xb0,

    /* U+AC "¬" */
    0xfe, 0xc, 0x18,

    /* U+AD "­" */
    0xf8,

    /* U+AE "®" */
    0x1f, 0x6, 0x31, 0x79, 0x68, 0xb9, 0x13, 0x3c,
    0x64, 0x4c, 0x89, 0xd1, 0x68, 0x8, 0xc6, 0xf,
    0x80,

    /* U+AF "¯" */
    0xfc,

    /* U+B0 "°" */
    0x69, 0x96,

    /* U+B1 "±" */
    0x18, 0x30, 0x67, 0xf1, 0x83, 0x6, 0xc, 0x1,
    0xfc,

    /* U+B2 "²" */
    0x76, 0x42, 0x33, 0x33, 0xe0,

    /* U+B3 "³" */
    0x76, 0x42, 0x60, 0xe5, 0xc0,

    /* U+B4 "´" */
    0x78,

    /* U+B5 "µ" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xff,
    0x83, 0x6, 0x0,

    /* U+B6 "¶" */
    0x3e, 0xfd, 0xff, 0xf7, 0xef, 0xcf, 0x83, 0x6,
    0xc, 0x18, 0x30,

    /* U+B7 "·" */
    0xc0,

    /* U+B8 "¸" */
    0xb6,

    /* U+B9 "¹" */
    0xd5, 0x50,

    /* U+BA "º" */
    0x76, 0xe3, 0x18, 0xed, 0xc0,

    /* U+BB "»" */
    0x91, 0x26, 0xdb, 0x5a, 0x40,

    /* U+BC "¼" */
    0xe0, 0xc, 0x21, 0x88, 0x33, 0x6, 0x40, 0xd0,
    0x1a, 0x30, 0x8e, 0x12, 0xc4, 0x59, 0x9f, 0x80,
    0x60,

    /* U+BD "½" */
    0xe0, 0xc, 0x21, 0x88, 0x33, 0x6, 0x40, 0xd3,
    0x82, 0x98, 0x83, 0x10, 0xc4, 0x31, 0x8c, 0x1,
    0xf0,

    /* U+BE "¾" */
    0x78, 0x2, 0x60, 0x3, 0x20, 0x71, 0x0, 0xd0,
    0x26, 0x81, 0xe8, 0xc0, 0xce, 0x4, 0xb0, 0x45,
    0x82, 0x7e, 0x0, 0x60,

    /* U+BF "¿" */
    0x30, 0x0, 0x1, 0x83, 0xc, 0x18, 0x60, 0xc1,
    0x8f, 0x1b, 0xe0,

    /* U+C0 "À" */
    0x18, 0x2, 0x0, 0x0, 0x30, 0xc, 0x3, 0x81,
    0xe0, 0x48, 0x13, 0xc, 0xc3, 0x10, 0xfe, 0x61,
    0x90, 0x24, 0xc,

    /* U+C1 "Á" */
    0x6, 0x1, 0x0, 0x0, 0x30, 0xc, 0x3, 0x81,
    0xe0, 0x48, 0x13, 0xc, 0xc3, 0x10, 0xfe, 0x61,
    0x90, 0x24, 0xc,

    /* U+C2 "Â" */
    0x1c, 0x1b, 0x0, 0x1, 0x1, 0xc0, 0xe0, 0x50,
    0x6c, 0x36, 0x11, 0x18, 0xcf, 0xe4, 0x16, 0xe,
    0x2,

    /* U+C3 "Ã" */
    0x1a, 0x9, 0x80, 0x0, 0x30, 0xc, 0x7, 0x1,
    0x60, 0x58, 0x32, 0xc, 0xc2, 0x31, 0xfc, 0x41,
    0xb0, 0x6c, 0x8,

    /* U+C4 "Ä" */
    0x33, 0x0, 0x0, 0xc0, 0x30, 0x1e, 0x7, 0x81,
    0x20, 0xcc, 0x33, 0x8, 0x47, 0xf9, 0x2, 0x40,
    0xb0, 0x30,

    /* U+C5 "Å" */
    0x18, 0x14, 0x6, 0x0, 0x0, 0x80, 0xc0, 0x70,
    0x28, 0x34, 0x13, 0x19, 0x8c, 0x47, 0xf6, 0x1b,
    0x5, 0x3,

    /* U+C6 "Æ" */
    0x1, 0xfe, 0x7, 0x0, 0xa, 0x0, 0x34, 0x0,
    0xc8, 0x1, 0x9f, 0x86, 0x20, 0xc, 0x40, 0x3f,
    0x80, 0x41, 0x1, 0x82, 0x6, 0x7, 0xf0,

    /* U+C7 "Ç" */
    0x3e, 0x31, 0x90, 0x78, 0x3c, 0x6, 0x3, 0x1,
    0x80, 0xc1, 0xa0, 0xd8, 0xc7, 0xc0, 0x80, 0x20,
    0x30,

    /* U+C8 "È" */
    0x30, 0x20, 0x7, 0xfc, 0x18, 0x30, 0x60, 0xff,
    0x83, 0x6, 0xc, 0x18, 0x3f, 0x80,

    /* U+C9 "É" */
    0xc, 0x10, 0x7, 0xfc, 0x18, 0x30, 0x60, 0xff,
    0x83, 0x6, 0xc, 0x18, 0x3f, 0x80,

    /* U+CA "Ê" */
    0x18, 0xd8, 0x7, 0xfc, 0x18, 0x30, 0x60, 0xfd,
    0x83, 0x6, 0xc, 0x18, 0x3f, 0x80,

    /* U+CB "Ë" */
    0x6c, 0x3, 0xfe, 0xc, 0x18, 0x30, 0x7e, 0xc1,
    0x83, 0x6, 0xc, 0x1f, 0xc0,

    /* U+CC "Ì" */
    0x62, 0x3, 0x33, 0x33, 0x33, 0x33, 0x33, 0x30,

    /* U+CD "Í" */
    0x64, 0xc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xc0,

    /* U+CE "Î" */
    0x64, 0xc0, 0xc6, 0x31, 0x8c, 0x63, 0x18, 0xc6,
    0x31, 0x80,

    /* U+CF "Ï" */
    0xcc, 0x3, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0xc, 0x30, 0xc0,

    /* U+D0 "Ð" */
    0x7e, 0x18, 0xe6, 0x19, 0x83, 0x60, 0xfe, 0x36,
    0xd, 0x83, 0x60, 0xd8, 0x66, 0x39, 0xf8,

    /* U+D1 "Ñ" */
    0x1a, 0x13, 0x0, 0x18, 0x3e, 0x1f, 0xf, 0xc7,
    0xb3, 0xc9, 0xe6, 0xf1, 0x78, 0xfc, 0x3e, 0x1f,
    0x6,

    /* U+D2 "Ò" */
    0x30, 0x8, 0x2, 0x0, 0x3, 0xe3, 0x1b, 0x5,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0x9,
    0x8c, 0x7c,

    /* U+D3 "Ó" */
    0x6, 0x2, 0x2, 0x0, 0x3, 0xe3, 0x1b, 0x5,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0x9,
    0x8c, 0x7c,

    /* U+D4 "Ô" */
    0x8, 0xa, 0x8, 0x80, 0x3, 0xe3, 0x1b, 0x5,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0x9,
    0x8c, 0x7c,

    /* U+D5 "Õ" */
    0x3e, 0x0, 0x0, 0x7, 0xc6, 0x36, 0xb, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x13, 0x18,
    0xf8,

    /* U+D6 "Ö" */
    0x36, 0x0, 0x0, 0x7, 0xc6, 0x36, 0xb, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x13, 0x18,
    0xf8,

    /* U+D7 "×" */
    0x87, 0x99, 0xe1, 0x87, 0x99, 0xa1, 0x0,

    /* U+D8 "Ø" */
    0x1, 0x1e, 0x98, 0xd8, 0x6c, 0x5e, 0x2f, 0x27,
    0x93, 0xd1, 0xe8, 0xd8, 0x4c, 0x67, 0xe6, 0x0,

    /* U+D9 "Ù" */
    0x30, 0x8, 0x2, 0x0, 0xc, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0xd,
    0x8c, 0x7c,

    /* U+DA "Ú" */
    0x6, 0x2, 0x2, 0x0, 0xc, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0xd,
    0x8c, 0x7c,

    /* U+DB "Û" */
    0x8, 0xa, 0x8, 0x80, 0xc, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1e, 0xd,
    0x8c, 0x7c,

    /* U+DC "Ü" */
    0x26, 0x0, 0x0, 0x18, 0x3c, 0x1e, 0xf, 0x7,
    0x83, 0xc1, 0xe0, 0xf0, 0x78, 0x3c, 0x1b, 0x18,
    0xf8,

    /* U+DD "Ý" */
    0x2, 0x1, 0x0, 0x3, 0x3, 0x61, 0x98, 0x63,
    0x30, 0xcc, 0x1e, 0x7, 0x80, 0xc0, 0x30, 0xc,
    0x3, 0x0, 0xc0,

    /* U+DE "Þ" */
    0xc0, 0xc0, 0xc0, 0xfc, 0xc7, 0xc3, 0xc3, 0xc7,
    0xfc, 0xc0, 0xc0, 0xc0,

    /* U+DF "ß" */
    0x38, 0x4c, 0xcc, 0xcc, 0xdc, 0xd8, 0xd8, 0xcc,
    0xce, 0xc7, 0xc3, 0xc3, 0xfe,

    /* U+E0 "à" */
    0x20, 0x60, 0x0, 0x3, 0xc8, 0xc1, 0x83, 0x7f,
    0x8f, 0x1e, 0x77, 0x60,

    /* U+E1 "á" */
    0xc, 0x30, 0x0, 0x3, 0xcc, 0xd1, 0x83, 0x7f,
    0x8f, 0x1e, 0x77, 0x60,

    /* U+E2 "â" */
    0x10, 0x51, 0x10, 0x3, 0xcc, 0xf1, 0x83, 0x7f,
    0x8f, 0x1e, 0x77, 0x60,

    /* U+E3 "ã" */
    0x24, 0xb8, 0x0, 0x3, 0xcc, 0xd1, 0x83, 0x7f,
    0x8f, 0x1e, 0x77, 0x60,

    /* U+E4 "ä" */
    0x6c, 0x0, 0x1, 0xe6, 0x68, 0xc1, 0xbf, 0xc7,
    0x8f, 0x3b, 0xb0,

    /* U+E5 "å" */
    0x10, 0x50, 0x40, 0x3, 0xcc, 0xd1, 0x83, 0x7f,
    0x8f, 0x1e, 0x77, 0x60,

    /* U+E6 "æ" */
    0x7d, 0xe6, 0x39, 0xb1, 0x86, 0xc, 0x37, 0xff,
    0xe3, 0x3, 0x18, 0x19, 0xe0, 0x79, 0xf0,

    /* U+E7 "ç" */
    0x3c, 0xcf, 0x1e, 0xc, 0x18, 0x31, 0xb3, 0x3c,
    0x20, 0x20, 0xc0,

    /* U+E8 "è" */
    0x20, 0x60, 0x0, 0x3, 0x8d, 0xb1, 0xe3, 0xff,
    0x83, 0x3, 0x3, 0xc0,

    /* U+E9 "é" */
    0x8, 0x30, 0x0, 0x3, 0x8d, 0xb1, 0xe3, 0xff,
    0x83, 0x3, 0x3, 0xc0,

    /* U+EA "ê" */
    0x10, 0x51, 0x10, 0x3, 0x8d, 0xb1, 0xe3, 0xff,
    0x83, 0x3, 0x13, 0xc0,

    /* U+EB "ë" */
    0x6c, 0x0, 0x1, 0xc6, 0xd8, 0xf1, 0xff, 0xc1,
    0x81, 0x81, 0xe0,

    /* U+EC "ì" */
    0x46, 0x0, 0x33, 0x33, 0x33, 0x33, 0x30,

    /* U+ED "í" */
    0x24, 0x0, 0xcc, 0xcc, 0xcc, 0xcc, 0xc0,

    /* U+EE "î" */
    0x67, 0x82, 0x6, 0x31, 0x8c, 0x63, 0x18, 0xc6,
    0x0,

    /* U+EF "ï" */
    0xcc, 0x0, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc3,
    0xc,

    /* U+F0 "ð" */
    0x1b, 0xe, 0x16, 0x3, 0x3f, 0x67, 0xc3, 0xc3,
    0xc3, 0xc3, 0x66, 0x3c,

    /* U+F1 "ñ" */
    0x64, 0xb8, 0x0, 0xd, 0xdc, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x3c, 0x60,

    /* U+F2 "ò" */
    0x30, 0x10, 0x0, 0x0, 0x3c, 0x66, 0xc3, 0xc3,
    0xc3, 0xc3, 0xc3, 0x66, 0x3c,

    /* U+F3 "ó" */
    0xc, 0x8, 0x0, 0x0, 0x3c, 0x66, 0xc3, 0xc3,
    0xc3, 0xc3, 0xc3, 0x66, 0x3c,

    /* U+F4 "ô" */
    0x18, 0x3c, 0x40, 0x0, 0x3c, 0x66, 0xc3, 0xc3,
    0xc3, 0xc3, 0xc3, 0x66, 0x3c,

    /* U+F5 "õ" */
    0x32, 0x6c, 0x0, 0x0, 0x3c, 0x66, 0xc3, 0xc3,
    0xc3, 0xc3, 0xc3, 0x66, 0x3c,

    /* U+F6 "ö" */
    0x66, 0x0, 0x0, 0x3c, 0x66, 0xc3, 0xc3, 0xc3,
    0xc3, 0xc3, 0x66, 0x3c,

    /* U+F7 "÷" */
    0x18, 0x0, 0x0, 0xff, 0x0, 0x0, 0x0, 0x18,

    /* U+F8 "ø" */
    0x2, 0x3c, 0x66, 0xcb, 0xcb, 0xcb, 0xd3, 0xd3,
    0x66, 0x3c, 0x40,

    /* U+F9 "ù" */
    0x20, 0x60, 0x0, 0xc, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x77, 0x60,

    /* U+FA "ú" */
    0x8, 0x30, 0x0, 0xc, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x77, 0x60,

    /* U+FB "û" */
    0x10, 0x51, 0x10, 0xc, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x77, 0xe0,

    /* U+FC "ü" */
    0x6c, 0x0, 0x6, 0x3c, 0x78, 0xf1, 0xe3, 0xc7,
    0x8f, 0x3b, 0xb0,

    /* U+FD "ý" */
    0xc, 0x8, 0x0, 0x0, 0xc3, 0x42, 0x66, 0x66,
    0x24, 0x3c, 0x1c, 0x18, 0x18, 0x10, 0x30, 0x60,

    /* U+FE "þ" */
    0xc1, 0x83, 0x6, 0xf, 0xd9, 0xb1, 0xe3, 0xc7,
    0x8f, 0x1e, 0x6f, 0xd8, 0x30, 0x60,

    /* U+FF "ÿ" */
    0x66, 0x0, 0x0, 0xc3, 0xc3, 0x66, 0x66, 0x24,
    0x3c, 0x3c, 0x18, 0x18, 0x10, 0x30, 0x60
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 64, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 67, .box_w = 2, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 92, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 6, .adv_w = 160, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 20, .adv_w = 149, .box_w = 7, .box_h = 15, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 34, .adv_w = 187, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 49, .adv_w = 160, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 63, .adv_w = 56, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 64, .adv_w = 85, .box_w = 5, .box_h = 17, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 75, .adv_w = 86, .box_w = 5, .box_h = 17, .ofs_x = 0, .ofs_y = -4},
    {.bitmap_index = 86, .adv_w = 111, .box_w = 5, .box_h = 6, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 90, .adv_w = 145, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 98, .adv_w = 51, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 100, .adv_w = 115, .box_w = 5, .box_h = 1, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 101, .adv_w = 69, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 102, .adv_w = 106, .box_w = 6, .box_h = 13, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 112, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 123, .adv_w = 144, .box_w = 4, .box_h = 12, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 129, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 140, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 151, .adv_w = 144, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 163, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 174, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 185, .adv_w = 144, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 197, .adv_w = 144, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 209, .adv_w = 144, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 220, .adv_w = 65, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 223, .adv_w = 66, .box_w = 2, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 226, .adv_w = 130, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 233, .adv_w = 144, .box_w = 7, .box_h = 5, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 238, .adv_w = 134, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 245, .adv_w = 122, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 256, .adv_w = 229, .box_w = 13, .box_h = 15, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 281, .adv_w = 162, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 296, .adv_w = 163, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 308, .adv_w = 162, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 322, .adv_w = 173, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 336, .adv_w = 141, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 347, .adv_w = 141, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 359, .adv_w = 173, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 373, .adv_w = 180, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 387, .adv_w = 72, .box_w = 2, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 390, .adv_w = 140, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 401, .adv_w = 163, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 415, .adv_w = 141, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 427, .adv_w = 222, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 444, .adv_w = 180, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 458, .adv_w = 175, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 472, .adv_w = 163, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 484, .adv_w = 178, .box_w = 10, .box_h = 13, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 501, .adv_w = 163, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 513, .adv_w = 157, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 525, .adv_w = 153, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 539, .adv_w = 173, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 553, .adv_w = 162, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 568, .adv_w = 220, .box_w = 14, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 589, .adv_w = 162, .box_w = 9, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 603, .adv_w = 162, .box_w = 10, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 618, .adv_w = 153, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 630, .adv_w = 69, .box_w = 3, .box_h = 16, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 636, .adv_w = 106, .box_w = 7, .box_h = 13, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 648, .adv_w = 69, .box_w = 3, .box_h = 16, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 654, .adv_w = 107, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 6},
    {.bitmap_index = 659, .adv_w = 116, .box_w = 7, .box_h = 1, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 660, .adv_w = 80, .box_w = 3, .box_h = 2, .ofs_x = 1, .ofs_y = 10},
    {.bitmap_index = 661, .adv_w = 141, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 669, .adv_w = 146, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 681, .adv_w = 134, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 689, .adv_w = 146, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 701, .adv_w = 134, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 709, .adv_w = 84, .box_w = 5, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 718, .adv_w = 146, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 729, .adv_w = 146, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 741, .adv_w = 65, .box_w = 2, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 745, .adv_w = 66, .box_w = 4, .box_h = 16, .ofs_x = -1, .ofs_y = -3},
    {.bitmap_index = 753, .adv_w = 131, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 765, .adv_w = 65, .box_w = 2, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 769, .adv_w = 224, .box_w = 12, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 783, .adv_w = 146, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 791, .adv_w = 146, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 800, .adv_w = 146, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 811, .adv_w = 146, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 822, .adv_w = 90, .box_w = 5, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 828, .adv_w = 134, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 836, .adv_w = 86, .box_w = 4, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 842, .adv_w = 146, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 850, .adv_w = 129, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 859, .adv_w = 194, .box_w = 12, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 873, .adv_w = 129, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 882, .adv_w = 129, .box_w = 8, .box_h = 12, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 894, .adv_w = 129, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 902, .adv_w = 87, .box_w = 6, .box_h = 15, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 914, .adv_w = 63, .box_w = 2, .box_h = 14, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 918, .adv_w = 87, .box_w = 5, .box_h = 15, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 928, .adv_w = 174, .box_w = 9, .box_h = 3, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 932, .adv_w = 64, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 933, .adv_w = 63, .box_w = 2, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 936, .adv_w = 140, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 948, .adv_w = 149, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 960, .adv_w = 182, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 973, .adv_w = 155, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 987, .adv_w = 62, .box_w = 2, .box_h = 14, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 991, .adv_w = 157, .box_w = 8, .box_h = 16, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 1007, .adv_w = 128, .box_w = 6, .box_h = 1, .ofs_x = 1, .ofs_y = 11},
    {.bitmap_index = 1008, .adv_w = 201, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1025, .adv_w = 115, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1030, .adv_w = 121, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 1035, .adv_w = 142, .box_w = 7, .box_h = 3, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 1038, .adv_w = 115, .box_w = 5, .box_h = 1, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1039, .adv_w = 201, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1056, .adv_w = 119, .box_w = 6, .box_h = 1, .ofs_x = 1, .ofs_y = 11},
    {.bitmap_index = 1057, .adv_w = 95, .box_w = 4, .box_h = 4, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 1059, .adv_w = 137, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1068, .adv_w = 109, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1073, .adv_w = 110, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1078, .adv_w = 82, .box_w = 3, .box_h = 2, .ofs_x = 1, .ofs_y = 10},
    {.bitmap_index = 1079, .adv_w = 146, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1090, .adv_w = 126, .box_w = 7, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1101, .adv_w = 68, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1102, .adv_w = 64, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 1103, .adv_w = 70, .box_w = 2, .box_h = 6, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1105, .adv_w = 117, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 1110, .adv_w = 121, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 1115, .adv_w = 199, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1132, .adv_w = 214, .box_w = 11, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1149, .adv_w = 223, .box_w = 13, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1169, .adv_w = 127, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1180, .adv_w = 162, .box_w = 10, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1199, .adv_w = 162, .box_w = 10, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1218, .adv_w = 162, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1235, .adv_w = 162, .box_w = 10, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1254, .adv_w = 162, .box_w = 10, .box_h = 14, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1272, .adv_w = 162, .box_w = 9, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1290, .adv_w = 250, .box_w = 15, .box_h = 12, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1313, .adv_w = 162, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1330, .adv_w = 141, .box_w = 7, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1344, .adv_w = 141, .box_w = 7, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1358, .adv_w = 141, .box_w = 7, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1372, .adv_w = 141, .box_w = 7, .box_h = 14, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1385, .adv_w = 72, .box_w = 4, .box_h = 15, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1393, .adv_w = 72, .box_w = 4, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1401, .adv_w = 72, .box_w = 5, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1411, .adv_w = 72, .box_w = 6, .box_h = 14, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1422, .adv_w = 173, .box_w = 10, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1437, .adv_w = 180, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1454, .adv_w = 175, .box_w = 9, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1472, .adv_w = 175, .box_w = 9, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1490, .adv_w = 175, .box_w = 9, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1508, .adv_w = 175, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1525, .adv_w = 175, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1542, .adv_w = 137, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 1549, .adv_w = 175, .box_w = 9, .box_h = 14, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 1565, .adv_w = 173, .box_w = 9, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1583, .adv_w = 173, .box_w = 9, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1601, .adv_w = 173, .box_w = 9, .box_h = 16, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1619, .adv_w = 173, .box_w = 9, .box_h = 15, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1636, .adv_w = 162, .box_w = 10, .box_h = 15, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1655, .adv_w = 151, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1667, .adv_w = 153, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1680, .adv_w = 141, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1692, .adv_w = 141, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1704, .adv_w = 141, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1716, .adv_w = 141, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1728, .adv_w = 141, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1739, .adv_w = 141, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1751, .adv_w = 224, .box_w = 13, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1766, .adv_w = 134, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1777, .adv_w = 134, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1789, .adv_w = 134, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1801, .adv_w = 134, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1813, .adv_w = 134, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1824, .adv_w = 64, .box_w = 4, .box_h = 13, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1831, .adv_w = 64, .box_w = 4, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1838, .adv_w = 64, .box_w = 5, .box_h = 13, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1847, .adv_w = 64, .box_w = 6, .box_h = 12, .ofs_x = -1, .ofs_y = 0},
    {.bitmap_index = 1856, .adv_w = 150, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1868, .adv_w = 146, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1880, .adv_w = 146, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1893, .adv_w = 146, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1906, .adv_w = 146, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1919, .adv_w = 146, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1932, .adv_w = 146, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1944, .adv_w = 146, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 1952, .adv_w = 146, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 1963, .adv_w = 146, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1975, .adv_w = 146, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1987, .adv_w = 146, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1999, .adv_w = 146, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 2010, .adv_w = 129, .box_w = 8, .box_h = 16, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 2026, .adv_w = 148, .box_w = 7, .box_h = 16, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 2040, .adv_w = 129, .box_w = 8, .box_h = 15, .ofs_x = 0, .ofs_y = -3}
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
    0, 0, 0, 1, 0, 0, 0, 0,
    1, 2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 3, 4, 5, 6, 7, 8,
    0, 9, 9, 10, 11, 12, 9, 9,
    6, 13, 14, 15, 0, 16, 10, 17,
    18, 19, 20, 21, 22, 0, 0, 0,
    0, 0, 23, 24, 25, 0, 26, 27,
    0, 28, 0, 0, 29, 0, 28, 28,
    30, 24, 0, 31, 0, 0, 0, 32,
    33, 34, 32, 35, 36, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    3, 3, 3, 3, 3, 3, 0, 5,
    7, 7, 7, 7, 9, 9, 9, 9,
    6, 9, 6, 6, 6, 6, 6, 0,
    0, 10, 10, 10, 10, 20, 0, 0,
    23, 23, 23, 23, 23, 23, 0, 25,
    26, 26, 26, 26, 0, 0, 0, 0,
    0, 28, 30, 30, 30, 30, 30, 0,
    0, 0, 0, 0, 0, 32, 24, 32
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 0, 0, 1, 0, 0, 0, 2,
    1, 0, 3, 4, 0, 5, 6, 5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 5, 0, 0, 0, 0,
    7, 0, 8, 0, 9, 0, 0, 0,
    9, 0, 0, 10, 0, 0, 0, 0,
    9, 0, 9, 0, 11, 12, 13, 14,
    15, 16, 17, 18, 0, 0, 19, 0,
    0, 0, 20, 0, 21, 21, 21, 22,
    21, 0, 0, 0, 0, 0, 23, 23,
    24, 23, 21, 25, 26, 27, 28, 29,
    30, 31, 29, 32, 0, 0, 33, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 34, 0, 6, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 35, 0, 0, 0, 0,
    8, 8, 8, 8, 8, 8, 36, 9,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 9, 9, 9, 9, 9, 0,
    9, 13, 13, 13, 13, 17, 0, 0,
    20, 20, 20, 20, 20, 20, 37, 21,
    21, 21, 21, 21, 0, 0, 0, 0,
    0, 23, 24, 24, 24, 24, 24, 0,
    38, 28, 28, 28, 28, 29, 0, 29
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    -13, 0, 0, 0, 0, 0, 0, -13,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -6, -7, 0, -2, -8,
    0, -5, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 3, 2, 0, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -10, 0, 0, 0,
    0, 0, -8, 0, -1, 0, 0, -16,
    -2, -11, -9, 0, -12, 0, 0, 0,
    0, 0, 0, -1, 0, 0, -2, -1,
    -6, -4, 0, 2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -3, 0, -3,
    0, 0, -7, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -3, 0, 0, 0, 0, 0,
    0, 0, 0, -4, 0, 0, 0, 0,
    0, 0, -1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -13, 0, 0, -3, 0, 0,
    0, -3, 0, -3, 0, -3, -5, -3,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, -2, 0, -2, 0, 0, 0, -2,
    -3, -3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -29, 0,
    0, -7, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, -3, 0,
    0, -3, -3, 0, 0, -3, -3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 2,
    0, 0, 0, -4, 0, 0, 0, 2,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -3, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -8, 0, 0, -4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -3, 0, -3, -3, 0, 0, 0, -3,
    -5, -8, 0, 0, 0, 0, 0, 0,
    0, 0, -17, 0, 0, 0, 0, 0,
    0, 2, -8, 0, 0, -34, -7, -22,
    -18, 0, -30, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, -17, -11,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -40, 0, 0, -17,
    0, 0, 0, 0, 0, 0, 0, -4,
    0, -3, 0, -1, -2, 0, 0, -2,
    0, 0, 2, 0, 2, 0, 0, 0,
    0, 0, 0, -12, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -5, 0, -3, -2, 0, -4, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -10,
    0, -2, 0, 0, -6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -27, -29,
    0, -10, -3, 0, -2, 2, 0, 2,
    2, 0, 2, 0, 0, -14, -12, 0,
    -14, -12, -9, -14, 0, -12, -9, -7,
    -10, -7, 0, -41, -27, -22, -14, -12,
    0, 0, 3, 0, -28, -5, 0, -9,
    -2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 2, -6, -5, 0, 0, -6,
    -4, 0, 0, -3, -1, 0, 0, 0,
    2, 0, 0, 0, 0, 0, 0, 0,
    2, 0, -15, -7, 0, -5, 0, 0,
    0, 2, 0, 0, 0, 0, 0, 0,
    2, -4, -4, 0, 0, -4, -3, 0,
    0, -2, 0, 0, 0, 0, 2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -6, 0, 0, -3, 0, 0, 0,
    0, 2, 0, 0, 0, 0, 0, 0,
    -3, 0, 0, -3, 0, 0, 0, -3,
    -4, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -4, 3, -6, -26, -6,
    0, -10, -4, -12, -2, 2, -12, 2,
    2, 2, 2, 0, 2, -9, -8, -3,
    -5, -8, -5, -7, -3, -5, -2, 0,
    -3, -4, 2, -10, -6, -12, -8, -8,
    0, 0, 0, 0, 0, 0, 0, 2,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -3, 0, 0, -3,
    0, 0, 0, -2, -3, -3, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -2,
    0, 0, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -8, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -4, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -1, 0,
    -2, -2, 0, 0, 0, 0, 0, 0,
    -1, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 0, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 2, 0,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 0, 0, 0,
    0, 0, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -2, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -2, 0, -3, -2, 0, 0,
    0, 0, 0, 0, 2, 0, 0, 0,
    -15, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, 2, 0, -2, 0, 0, 2, 0,
    2, 2, 0, 0, 0, 0, 0, 0,
    0, 0, 2, 0, 0, 0, -13, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -2, -2, 2,
    0, -2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -15, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -2, 0, 0, -2, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, 0, 0, -2, 0, 0, 0, 0,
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
    .left_class_cnt      = 36,
    .right_class_cnt     = 38,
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
    .bitmap_format = 0
};


/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
lv_font_t Roboto_Regular_16 = {
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 20,          /*The maximum line height required by the font*/
    .base_line = 4,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
    .dsc = &font_dsc           /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
};



#endif /*#if ROBOTO_REGULAR_16*/
