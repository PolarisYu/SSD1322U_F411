#include "ssd1322_double_buffer.h"
#include "main.h"
#include "spi.h"
#include "ssd1322_font.h"
#include <string.h>
#include <stdlib.h>

extern SPI_HandleTypeDef OLED_SPI_CHANNEL;

// 双缓冲区结构
static DoubleBuffer_TypeDef g_doubleBuffer = {0};

// 两个帧缓冲区(静态分配,避免堆碎片)
static uint8_t frameBuffer1[FRAME_BUFFER_SIZE] __attribute__((aligned(4)));
static uint8_t frameBuffer2[FRAME_BUFFER_SIZE] __attribute__((aligned(4)));

// 私有函数原型
static void SPI_WriteByte(uint8_t data);
static inline void SetPixelInternal(uint8_t *buffer, uint16_t x, uint16_t y, uint8_t gray_level);
static inline uint8_t GetPixelInternal(const uint8_t *buffer, uint16_t x, uint16_t y);

//////////////////////////* 基础SPI函数 *//////////////////////////

/**
 * @brief   SPI发送一个字节(阻塞模式)
 */
static void SPI_WriteByte(uint8_t data)
{
    HAL_SPI_Transmit(&OLED_SPI_CHANNEL, &data, 1, OLED_SPI_TIMEOUT);
}

/**
 * @brief  硬件复位
 */
void OLED_HardReset(void)
{
    OLED_RST_LOW();
    HAL_Delay(100);
    OLED_RST_HIGH();
    HAL_Delay(100);
}

/**
 * @brief  写命令
 */
void OLED_WriteCommand(uint8_t cmd)
{
    OLED_CS_LOW();
    OLED_DC_LOW();
    SPI_WriteByte(cmd);
    OLED_DC_HIGH();
    OLED_CS_HIGH();
}

/**
 * @brief  写数据
 */
void OLED_WriteData(uint8_t data)
{
    OLED_CS_LOW();
    OLED_DC_HIGH();
    SPI_WriteByte(data);
    OLED_CS_HIGH();
}

/**
 * @brief  设置列地址范围
 */
void OLED_SetColumnAddress(uint8_t start, uint8_t end)
{
    OLED_WriteCommand(0x15);
    OLED_WriteData(start);
    OLED_WriteData(end);
}

/**
 * @brief  设置行地址范围
 */
void OLED_SetRowAddress(uint8_t start, uint8_t end)
{
    OLED_WriteCommand(0x75);
    OLED_WriteData(start);
    OLED_WriteData(end);
}

/**
 * @brief  设置写入RAM模式
 */
void OLED_SetWriteRAM(void)
{
    OLED_WriteCommand(0x5C);
}

//////////////////////////* OLED硬件初始化 *//////////////////////////

/**
 * @brief  OLED硬件初始化
 */
void OLED_HW_Init(void)
{
    HAL_Delay(500);
    
    OLED_WriteCommand(0xFD);
    OLED_WriteData(0x12);

    OLED_SetColumnAddress(0x1C, 0x5B);
    OLED_SetRowAddress(0x00, 0x3F);

    OLED_WriteCommand(0xAE);
    OLED_WriteCommand(0xB3);
    OLED_WriteData(0x91);
    OLED_WriteCommand(0xCA);
    OLED_WriteData(0x3F);
    OLED_WriteCommand(0xA2);
    OLED_WriteData(0x00);
    OLED_WriteCommand(0xA1);
    OLED_WriteData(0x00);
    OLED_WriteCommand(0xA6);
    OLED_WriteCommand(0xA0);
    OLED_WriteData(0x14);
    OLED_WriteData(0x11);
    OLED_WriteCommand(0xB5);
    OLED_WriteData(0x00);
    OLED_WriteCommand(0xAB);
    OLED_WriteData(0x01);
    OLED_WriteCommand(0xB4);
    OLED_WriteData(0xA0);
    OLED_WriteData(0xFD);
    OLED_WriteCommand(0xC1);
    OLED_WriteData(0xAF);
    OLED_WriteCommand(0xC7);
    OLED_WriteData(0x0F);

    // 灰度设置
    OLED_WriteCommand(0xB8);
    for (uint8_t i = 0; i < 15; i++) {
        OLED_WriteData(0x0C + i * 12);
    }

    OLED_WriteCommand(0x00);
    OLED_WriteCommand(0xB1);
    OLED_WriteData(0xE2);
    OLED_WriteCommand(0xD1);
    OLED_WriteData(0xA2);
    OLED_WriteData(0x20);
    OLED_WriteCommand(0xBB);
    OLED_WriteData(0x1F);
    OLED_WriteCommand(0xB6);
    OLED_WriteData(0x08);
    OLED_WriteCommand(0xBE);
    OLED_WriteData(0x07);
    OLED_WriteCommand(0xA6);
    OLED_WriteCommand(0xA9);
    
    OLED_WriteCommand(0xAF); // Display On
}

//////////////////////////* 双缓冲初始化 *//////////////////////////

/**
 * @brief  初始化双缓冲
 */
HAL_StatusTypeDef OLED_DoubleBuffer_Init(void)
{
    // 初始化缓冲区指针
    g_doubleBuffer.frontBuffer = frameBuffer1;
    g_doubleBuffer.backBuffer = frameBuffer2;
    g_doubleBuffer.dmaState = DMA_IDLE;
    g_doubleBuffer.needRefresh = 0;
    
    // 清空两个缓冲区
    memset(frameBuffer1, 0x00, FRAME_BUFFER_SIZE);
    memset(frameBuffer2, 0x00, FRAME_BUFFER_SIZE);
    
    return HAL_OK;
}

/**
 * @brief  反初始化双缓冲
 */
void OLED_DoubleBuffer_DeInit(void)
{
    // 等待DMA完成
    OLED_WaitForDMA();
    
    g_doubleBuffer.frontBuffer = NULL;
    g_doubleBuffer.backBuffer = NULL;
    g_doubleBuffer.dmaState = DMA_IDLE;
}

//////////////////////////* 双缓冲核心函数 *//////////////////////////

/**
 * @brief  交换前后缓冲区
 */
void OLED_SwapBuffers(void)
{
    // 等待之前的DMA传输完成
    OLED_WaitForDMA();
    
    // 交换缓冲区指针
    uint8_t *temp = g_doubleBuffer.frontBuffer;
    g_doubleBuffer.frontBuffer = g_doubleBuffer.backBuffer;
    g_doubleBuffer.backBuffer = temp;
    
    g_doubleBuffer.needRefresh = 1;
}

/**
 * @brief  DMA方式刷新屏幕(发送前缓冲区到OLED)
 */
HAL_StatusTypeDef OLED_RefreshScreen_DMA(void)
{
    // 检查DMA是否忙碌
    if (g_doubleBuffer.dmaState == DMA_BUSY) {
        return HAL_BUSY;
    }
    
    // 设置显示区域
    OLED_SetColumnAddress(0x1C, 0x5B);
    OLED_SetRowAddress(0x00, 0x3F);
    OLED_SetWriteRAM();
    
    // 准备DMA传输
    OLED_CS_LOW();
    OLED_DC_HIGH();
    
    g_doubleBuffer.dmaState = DMA_BUSY;
    
    // 启动DMA传输
    HAL_StatusTypeDef status = HAL_SPI_Transmit_DMA(&OLED_SPI_CHANNEL, 
                                                     g_doubleBuffer.frontBuffer, 
                                                     FRAME_BUFFER_SIZE);
    
    if (status != HAL_OK) {
        g_doubleBuffer.dmaState = DMA_ERROR;
        OLED_CS_HIGH();
        return status;
    }
    
    g_doubleBuffer.needRefresh = 0;
    return HAL_OK;
}

/**
 * @brief  等待DMA传输完成
 */
void OLED_WaitForDMA(void)
{
    while (g_doubleBuffer.dmaState == DMA_BUSY) {
        // 等待DMA完成
        __WFI(); // 进入睡眠等待中断
    }
}

/**
 * @brief  检查DMA是否忙碌
 */
uint8_t OLED_IsDMABusy(void)
{
    return (g_doubleBuffer.dmaState == DMA_BUSY);
}

/**
 * @brief  DMA传输完成回调(在中断中调用)
 */
void OLED_DMA_TxCpltCallback(void)
{
    OLED_CS_HIGH();
    g_doubleBuffer.dmaState = DMA_COMPLETE;
}

/**
 * @brief  DMA传输错误回调(在中断中调用)
 */
void OLED_DMA_TxErrorCallback(void)
{
    OLED_CS_HIGH();
    g_doubleBuffer.dmaState = DMA_ERROR;
}

//////////////////////////* 像素操作函数 *//////////////////////////

/**
 * @brief  设置像素(内部函数,直接操作指定缓冲区)
 * @param  buffer: 目标缓冲区
 * @param  x: X坐标 (0-255)
 * @param  y: Y坐标 (0-63)
 * @param  gray_level: 灰度级别 (0x0-0xF)
 * @note   此函数使用位操作精确修改单个像素,不影响同字节中的另一个像素
 */
static inline void SetPixelInternal(uint8_t *buffer, uint16_t x, uint16_t y, uint8_t gray_level)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) return;
    
    // 计算缓冲区索引: 每个字节存储2个像素
    // 像素排列: 字节 = [高4位:偶数像素(x%2==0)] [低4位:奇数像素(x%2==1)]
    uint32_t index = y * (OLED_WIDTH / 2) + (x / 2);
    
    // 限制灰度级别到4位
    gray_level &= 0x0F;
    
    // 根据像素位置决定操作高4位还是低4位
    if (x & 0x01) {
        // 奇数X坐标: 修改低4位,保留高4位
        buffer[index] = (buffer[index] & 0xF0) | gray_level;
    } else {
        // 偶数X坐标: 修改高4位,保留低4位
        buffer[index] = (buffer[index] & 0x0F) | (gray_level << 4);
    }
}

/**
 * @brief  获取像素(内部函数)
 * @param  buffer: 源缓冲区
 * @param  x: X坐标 (0-255)
 * @param  y: Y坐标 (0-63)
 * @return 像素的灰度级别 (0x0-0xF)
 */
static inline uint8_t GetPixelInternal(const uint8_t *buffer, uint16_t x, uint16_t y)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) return 0;
    
    uint32_t index = y * (OLED_WIDTH / 2) + (x / 2);
    
    // 根据像素位置提取高4位或低4位
    if (x & 0x01) {
        // 奇数X坐标: 返回低4位
        return buffer[index] & 0x0F;
    } else {
        // 偶数X坐标: 返回高4位
        return (buffer[index] >> 4) & 0x0F;
    }
}

/**
 * @brief  设置像素(操作后缓冲区)
 */
void OLED_SetPixel(uint16_t x, uint16_t y, uint8_t gray_level)
{
    SetPixelInternal(g_doubleBuffer.backBuffer, x, y, gray_level);
}

/**
 * @brief  获取像素(从后缓冲区)
 */
uint8_t OLED_GetPixel(uint16_t x, uint16_t y)
{
    return GetPixelInternal(g_doubleBuffer.backBuffer, x, y);
}

/**
 * @brief  清空后缓冲区
 * @param  fill_data: 填充字节值(包含2个像素)
 */
void OLED_ClearBuffer(uint8_t fill_data)
{
    memset(g_doubleBuffer.backBuffer, fill_data, FRAME_BUFFER_SIZE);
}

/**
 * @brief  填充后缓冲区
 */
void OLED_FillBuffer(uint8_t fill_data)
{
    OLED_ClearBuffer(fill_data);
}

/**
 * @brief  快速填充矩形区域(对齐的情况,整字节操作)
 * @param  x: 起始X坐标(必须是偶数以获得最佳性能)
 * @param  y: 起始Y坐标
 * @param  width: 宽度
 * @param  height: 高度
 * @param  gray_byte: 灰度字节值(如GRAY_BYTE_8 = 0x88,包含2个相同的像素)
 * @note   当x和width都是偶数时,此函数性能最佳
 */
void OLED_FillRectFast(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t gray_byte)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT || width == 0 || height == 0) return;
    
    // 边界检查
    if (x + width > OLED_WIDTH) width = OLED_WIDTH - x;
    if (y + height > OLED_HEIGHT) height = OLED_HEIGHT - y;
    
    // 如果x和width都是偶数,可以使用快速字节填充
    if ((x & 0x01) == 0 && (width & 0x01) == 0) {
        uint16_t byte_width = width / 2;
        uint32_t start_index = y * (OLED_WIDTH / 2) + (x / 2);
        
        for (uint16_t row = 0; row < height; row++) {
            uint32_t row_index = start_index + row * (OLED_WIDTH / 2);
            memset(&g_doubleBuffer.backBuffer[row_index], gray_byte, byte_width);
        }
    } else {
        // 非对齐情况,逐像素填充
        uint8_t gray_level = (gray_byte >> 4) & 0x0F; // 提取灰度级别
        for (uint16_t j = y; j < y + height; j++) {
            for (uint16_t i = x; i < x + width; i++) {
                OLED_SetPixel(i, j, gray_level);
            }
        }
    }
}

/**
 * @brief  填充矩形区域(精确像素级操作)
 * @param  x: 起始X坐标
 * @param  y: 起始Y坐标
 * @param  width: 宽度
 * @param  height: 高度
 * @param  gray_level: 灰度级别(0x0-0xF)
 * @note   此函数可以处理任意位置和尺寸,每次只修改目标像素
 */
void OLED_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t gray_level)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT || width == 0 || height == 0) return;
    
    // 边界检查
    if (x + width > OLED_WIDTH) width = OLED_WIDTH - x;
    if (y + height > OLED_HEIGHT) height = OLED_HEIGHT - y;
    
    // 限制灰度级别
    gray_level &= 0x0F;
    
    // 逐像素填充
    for (uint16_t j = y; j < y + height; j++) {
        for (uint16_t i = x; i < x + width; i++) {
            OLED_SetPixel(i, j, gray_level);
        }
    }
}

//////////////////////////* 图形绘制函数 *//////////////////////////

/**
 * @brief  绘制矩形(支持独立的边框和填充灰度)
 * @param  x: 起始X坐标
 * @param  y: 起始Y坐标
 * @param  width: 宽度
 * @param  height: 高度
 * @param  border_width: 边框宽度(0表示无边框)
 * @param  border_gray_level: 边框灰度级别 (0x0-0xF, 0表示不绘制边框)
 * @param  fill_gray_level: 填充灰度级别 (0x0-0xF, 0表示不填充)
 * @note   此函数精确修改每个像素,不影响矩形外的像素
 * 
 * @example
 *   // 白色边框(2像素宽) + 中等灰度填充
 *   OLED_DrawRectangle(10, 10, 100, 40, 2, GRAY_LEVEL_15, GRAY_LEVEL_8);
 *   
 *   // 只有边框,透明填充
 *   OLED_DrawRectangle(20, 15, 80, 30, 1, GRAY_LEVEL_12, 0);
 *   
 *   // 只有填充,无边框
 *   OLED_DrawRectangle(30, 20, 60, 20, 0, 0, GRAY_LEVEL_6);
 */
void OLED_DrawRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, 
                        uint8_t border_width, uint8_t border_gray_level, uint8_t fill_gray_level)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT || width == 0 || height == 0) return;
    
    // 边界检查
    if (x + width > OLED_WIDTH) width = OLED_WIDTH - x;
    if (y + height > OLED_HEIGHT) height = OLED_HEIGHT - y;
    
    // 限制灰度级别到4位
    border_gray_level &= 0x0F;
    fill_gray_level &= 0x0F;
    
    // 计算内部区域的起始坐标和尺寸
    uint16_t inner_x = x + border_width;
    uint16_t inner_y = y + border_width;
    uint16_t inner_width = (width > 2 * border_width) ? (width - 2 * border_width) : 0;
    uint16_t inner_height = (height > 2 * border_width) ? (height - 2 * border_width) : 0;
    
    // 1. 绘制内部填充(如果需要)
    if (inner_width > 0 && inner_height > 0) {
        // 检查是否可以使用快速填充
        if ((inner_x & 0x01) == 0 && (inner_width & 0x01) == 0) {
            // 对齐的情况,使用快速字节填充
            uint8_t gray_byte = (fill_gray_level << 4) | fill_gray_level;
            OLED_FillRectFast(inner_x, inner_y, inner_width, inner_height, gray_byte);
        } else {
            // 非对齐,使用精确像素填充
            OLED_FillRect(inner_x, inner_y, inner_width, inner_height, fill_gray_level);
        }
    }
    
    // 2. 绘制边框(如果需要)
    if (border_width > 0 && border_gray_level > 0) {
        // 逐层绘制边框,从外到内
        for (uint8_t bw = 0; bw < border_width; bw++) {
            uint16_t curr_x = x + bw;
            uint16_t curr_y = y + bw;
            uint16_t curr_width = width - 2 * bw;
            uint16_t curr_height = height - 2 * bw;
            
            if (curr_width <= 0 || curr_height <= 0) break;
            
            // 上边框
            if (curr_y < OLED_HEIGHT) {
                for (uint16_t i = curr_x; i < curr_x + curr_width && i < OLED_WIDTH; i++) {
                    OLED_SetPixel(i, curr_y, border_gray_level);
                }
            }
            
            // 下边框
            uint16_t bottom_y = curr_y + curr_height - 1;
            if (bottom_y < OLED_HEIGHT && curr_height > 1) {
                for (uint16_t i = curr_x; i < curr_x + curr_width && i < OLED_WIDTH; i++) {
                    OLED_SetPixel(i, bottom_y, border_gray_level);
                }
            }
            
            // 左边框(不包括已绘制的角落)
            if (curr_x < OLED_WIDTH) {
                for (uint16_t j = curr_y + 1; j < curr_y + curr_height - 1 && j < OLED_HEIGHT; j++) {
                    OLED_SetPixel(curr_x, j, border_gray_level);
                }
            }
            
            // 右边框(不包括已绘制的角落)
            uint16_t right_x = curr_x + curr_width - 1;
            if (right_x < OLED_WIDTH && curr_width > 1) {
                for (uint16_t j = curr_y + 1; j < curr_y + curr_height - 1 && j < OLED_HEIGHT; j++) {
                    OLED_SetPixel(right_x, j, border_gray_level);
                }
            }
        }
    }
}

/**
 * @brief  绘制直线(Bresenham算法)
 */
void OLED_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t gray_level)
{
    int16_t dx = abs(x1 - x0);
    int16_t dy = abs(y1 - y0);
    int16_t sx = (x0 < x1) ? 1 : -1;
    int16_t sy = (y0 < y1) ? 1 : -1;
    int16_t err = dx - dy;
    
    while (1) {
        OLED_SetPixel(x0, y0, gray_level);
        
        if (x0 == x1 && y0 == y1) break;
        
        int16_t e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

/**
 * @brief  绘制屏幕边框
 */
void OLED_DrawBorder(void)
{
    OLED_DrawRectangle(0, 0, OLED_WIDTH, OLED_HEIGHT, 1, GRAY_LEVEL_15, GRAY_LEVEL_0);
}

//////////////////////////* 字符显示函数 *//////////////////////////

/**
 * @brief  绘制8x8字符到后缓冲区
 */
void OLED_DrawChar_8x8(uint16_t x, uint16_t y, char ch, const OLED_Font *font, uint8_t invert)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT || ch < 32 || ch > 126) return;
    if (x + 8 > OLED_WIDTH || y + 8 > OLED_HEIGHT) return;
    
    const uint8_t *char_bitmap = font->font_map + (ch - 32) * font->bytes_per_char;
    
    for (uint8_t row = 0; row < 8; row++) {
        uint8_t data = char_bitmap[row];
        if (invert) data = ~data;
        
        for (uint8_t col = 0; col < 8; col++) {
            uint8_t pixel = (data & (0x80 >> col)) ? 0x0F : 0x00;
            OLED_SetPixel(x + col, y + row, pixel);
        }
    }
}

/**
 * @brief  绘制8x16字符到后缓冲区
 */
void OLED_DrawChar_8x16(uint16_t x, uint16_t y, char ch, const OLED_Font *font, uint8_t invert)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT || ch < 32 || ch > 126) return;
    if (x + 8 > OLED_WIDTH || y + 16 > OLED_HEIGHT) return;
    
    const uint8_t *char_bitmap = font->font_map + (ch - 32) * font->bytes_per_char;
    
    for (uint8_t row = 0; row < 16; row++) {
        uint8_t data = char_bitmap[row];
        if (invert) data = ~data;
        
        for (uint8_t col = 0; col < 8; col++) {
            uint8_t pixel = (data & (0x80 >> col)) ? 0x0F : 0x00;
            OLED_SetPixel(x + col, y + row, pixel);
        }
    }
}

/**
 * @brief  绘制16x16汉字到后缓冲区
 */
void OLED_DrawChar_16x16(uint16_t x, uint16_t y, uint16_t ch_code, const OLED_Font *font, uint8_t invert)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) return;
    if (x + 16 > OLED_WIDTH || y + 16 > OLED_HEIGHT) return;
    
    const uint8_t *char_bitmap = font->font_map + ch_code * font->bytes_per_char;
    
    for (uint8_t row = 0; row < 16; row++) {
        for (uint8_t byte_col = 0; byte_col < 2; byte_col++) {
            uint8_t data = char_bitmap[row * 2 + byte_col];
            if (invert) data = ~data;
            
            for (uint8_t bit = 0; bit < 8; bit++) {
                uint8_t pixel = (data & (0x80 >> bit)) ? 0x0F : 0x00;
                OLED_SetPixel(x + byte_col * 8 + bit, y + row, pixel);
            }
        }
    }
}

/**
 * @brief  绘制8x8字符串
 */
void OLED_DrawString_8x8(uint16_t x, uint16_t y, const char *str, const OLED_Font *font, uint8_t invert)
{
    uint16_t cursor_x = x;
    
    while (*str) {
        if (cursor_x + 8 > OLED_WIDTH) break;
        OLED_DrawChar_8x8(cursor_x, y, *str, font, invert);
        cursor_x += 8;
        str++;
    }
}

/**
 * @brief  绘制8x16字符串
 */
void OLED_DrawString_8x16(uint16_t x, uint16_t y, const char *str, const OLED_Font *font, uint8_t invert)
{
    uint16_t cursor_x = x;
    
    while (*str) {
        if (cursor_x + 8 > OLED_WIDTH) break;
        OLED_DrawChar_8x16(cursor_x, y, *str, font, invert);
        cursor_x += 8;
        str++;
    }
}

/**
 * @brief  绘制16x16汉字串
 */
void OLED_DrawString_16x16(uint16_t x, uint16_t y, const uint16_t *str, uint8_t len, const OLED_Font *font, uint8_t invert)
{
    uint16_t cursor_x = x;
    
    for (uint8_t i = 0; i < len; i++) {
        if (cursor_x + 16 > OLED_WIDTH) break;
        OLED_DrawChar_16x16(cursor_x, y, str[i], font, invert);
        cursor_x += 16;
    }
}

//////////////////////////* 屏幕控制函数 *//////////////////////////

/**
 * @brief  打开显示
 */
void OLED_DisplayOn(void)
{
    OLED_WriteCommand(0xAF);
}

/**
 * @brief  关闭显示
 */
void OLED_DisplayOff(void)
{
    OLED_WriteCommand(0xAE);
}

/**
 * @brief  进入深度睡眠模式
 */
void OLED_DeepSleep(void)
{
    OLED_WaitForDMA();
    OLED_DisplayOff();
    HAL_Delay(100);
}