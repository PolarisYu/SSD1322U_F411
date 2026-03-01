#ifndef _SSD1322_FONT_H
#define _SSD1322_FONT_H

#pragma once
#include <stdint.h>

typedef struct {
    const uint8_t *font_map;   // 字模数据
    uint8_t width;             // 字符宽度（像素）
    uint8_t height;            // 字符高度（像素）
    uint8_t bytes_per_char;    // 每个字符占用的字节数
} OLED_Font;


// 当前8x16 ASCII字库声明
// extern const SSD1322_Font font8x16_struct;
// extern const SSD1322_Font font12x24_struct;
// extern const SSD1322_Font font16x32_struct;
// extern const SSD1322_Font font24x48_3d_struct;
// extern const SSD1322_Font font_bankgothic20x32;


#endif // _EPAPER_FONT_H