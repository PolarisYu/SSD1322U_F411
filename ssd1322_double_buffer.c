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
 */
static inline void SetPixelInternal(uint8_t *buffer, uint16_t x, uint16_t y, uint8_t gray_level)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) return;
    
    // 计算缓冲区索引: 每个字节存储2个像素
    uint32_t index = y * (OLED_WIDTH / 2) + (x / 2);
    
    // 限制灰度级别
    gray_level &= 0x0F;
    
    if (x & 0x01) {
        // 奇数像素(低4位)
        buffer[index] = (buffer[index] & 0xF0) | gray_level;
    } else {
        // 偶数像素(高4位)
        buffer[index] = (buffer[index] & 0x0F) | (gray_level << 4);
    }
}

/**
 * @brief  获取像素(内部函数)
 */
static inline uint8_t GetPixelInternal(const uint8_t *buffer, uint16_t x, uint16_t y)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) return 0;
    
    uint32_t index = y * (OLED_WIDTH / 2) + (x / 2);
    
    if (x & 0x01) {
        return buffer[index] & 0x0F;
    } else {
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

//////////////////////////* 图形绘制函数 *//////////////////////////

/**
 * @brief  绘制矩形
 */
void OLED_DrawRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t border_width,
                        uint8_t border_gray_level, uint8_t fill_gray_level)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT || width == 0 || height == 0) return;
    
    // 边界检查
    if (x + width > OLED_WIDTH) width = OLED_WIDTH - x;
    if (y + height > OLED_HEIGHT) height = OLED_HEIGHT - y;
    
    // 绘制边框
    for (uint8_t bw = 0; bw < border_width; bw++) {
        // 上下边框
        for (uint16_t i = x; i < x + width; i++) {
            if (y + bw < OLED_HEIGHT)
                OLED_SetPixel(i, y + bw, 0x0F);
            if (y + height - 1 - bw < OLED_HEIGHT)
                OLED_SetPixel(i, y + height - 1 - bw, 0x0F);
        }
        // 左右边框
        for (uint16_t j = y; j < y + height; j++) {
            if (x + bw < OLED_WIDTH)
                OLED_SetPixel(x + bw, j, 0x0F);
            if (x + width - 1 - bw < OLED_WIDTH)
                OLED_SetPixel(x + width - 1 - bw, j, 0x0F);
        }
    }
    
    // 内部填充
    if (fill_gray_level > 0) {
        for (uint16_t j = y + border_width; j < y + height - border_width; j++) {
            for (uint16_t i = x + border_width; i < x + width - border_width; i++) {
                OLED_SetPixel(i, j, fill_gray_level);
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
    OLED_DrawRectangle(0, 0, OLED_WIDTH, OLED_HEIGHT, 1, GRAY_16, GRAY_0);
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