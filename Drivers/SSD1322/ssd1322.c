#include "ssd1322.h"
#include <string.h>
#include <stdlib.h>

// 内部硬件操作宏（通过句柄操作）
#define CS_LOW(hdev)   HAL_GPIO_WritePin((hdev)->cs_port, (hdev)->cs_pin, GPIO_PIN_RESET)
#define CS_HIGH(hdev)  HAL_GPIO_WritePin((hdev)->cs_port, (hdev)->cs_pin, GPIO_PIN_SET)
#define DC_LOW(hdev)   HAL_GPIO_WritePin((hdev)->dc_port, (hdev)->dc_pin, GPIO_PIN_RESET)
#define DC_HIGH(hdev)  HAL_GPIO_WritePin((hdev)->dc_port, (hdev)->dc_pin, GPIO_PIN_SET)
#define RST_LOW(hdev)  HAL_GPIO_WritePin((hdev)->rst_port, (hdev)->rst_pin, GPIO_PIN_RESET)
#define RST_HIGH(hdev) HAL_GPIO_WritePin((hdev)->rst_port, (hdev)->rst_pin, GPIO_PIN_SET)

// 基础SPI发送一个字节 (老代码的阻塞逻辑，这是防花屏的关键)
static void SPI_WriteByte(SSD1322_HandleTypeDef *hdev, uint8_t data)
{
    HAL_SPI_Transmit(hdev->hspi, &data, 1, SSD1322_SPI_TIMEOUT);
}

void SSD1322_HardReset(SSD1322_HandleTypeDef *hdev)
{
    RST_LOW(hdev);
    HAL_Delay(100);
    RST_HIGH(hdev);
    HAL_Delay(100);
}

void SSD1322_WriteCommand(SSD1322_HandleTypeDef *hdev, uint8_t cmd)
{
    CS_LOW(hdev);
    DC_LOW(hdev);
    SPI_WriteByte(hdev, cmd);
    DC_HIGH(hdev);
    CS_HIGH(hdev);
}

void SSD1322_WriteData(SSD1322_HandleTypeDef *hdev, uint8_t data)
{
    CS_LOW(hdev);
    DC_HIGH(hdev);
    SPI_WriteByte(hdev, data);
    CS_HIGH(hdev);
}

static void SSD1322_SetColumnAddress(SSD1322_HandleTypeDef *hdev, uint8_t start, uint8_t end)
{
    SSD1322_WriteCommand(hdev, 0x15);
    SSD1322_WriteData(hdev, start);
    SSD1322_WriteData(hdev, end);
}

static void SSD1322_SetRowAddress(SSD1322_HandleTypeDef *hdev, uint8_t start, uint8_t end)
{
    SSD1322_WriteCommand(hdev, 0x75);
    SSD1322_WriteData(hdev, start);
    SSD1322_WriteData(hdev, end);
}

static void SSD1322_SetWriteRAM(SSD1322_HandleTypeDef *hdev)
{
    SSD1322_WriteCommand(hdev, 0x5C);
}

// 统一的初始化函数 (将老代码的 HW_Init 和 Buffer_Init 合并)
HAL_StatusTypeDef SSD1322_Init(SSD1322_HandleTypeDef *hdev, uint8_t *buffer1, uint8_t *buffer2)
{
    if(hdev == NULL || hdev->hspi == NULL || buffer1 == NULL || buffer2 == NULL) return HAL_ERROR;

    // 1. 初始化双缓冲结构
    hdev->frontBuffer = buffer1;
    hdev->backBuffer = buffer2;
    hdev->dmaState = SSD1322_DMA_IDLE;
    hdev->needRefresh = 0;
    
    memset(hdev->frontBuffer, 0x00, SSD1322_FRAME_BUFFER_SIZE);
    memset(hdev->backBuffer, 0x00, SSD1322_FRAME_BUFFER_SIZE);

    // 2. 硬件初始化逻辑 (原汁原味)
    SSD1322_HardReset(hdev);
    HAL_Delay(500);
    
    SSD1322_WriteCommand(hdev, 0xFD);
    SSD1322_WriteData(hdev, 0x12);

    SSD1322_SetColumnAddress(hdev, 0x1C, 0x5B);
    SSD1322_SetRowAddress(hdev, 0x00, 0x3F);

    SSD1322_WriteCommand(hdev, 0xAE);
    SSD1322_WriteCommand(hdev, 0xB3);
    SSD1322_WriteData(hdev, 0x91);
    SSD1322_WriteCommand(hdev, 0xCA);
    SSD1322_WriteData(hdev, 0x3F);
    SSD1322_WriteCommand(hdev, 0xA2);
    SSD1322_WriteData(hdev, 0x00);
    SSD1322_WriteCommand(hdev, 0xA1);
    SSD1322_WriteData(hdev, 0x00);
    SSD1322_WriteCommand(hdev, 0xA6);
    SSD1322_WriteCommand(hdev, 0xA0);
    SSD1322_WriteData(hdev, 0x14);
    SSD1322_WriteData(hdev, 0x11);
    SSD1322_WriteCommand(hdev, 0xB5);
    SSD1322_WriteData(hdev, 0x00);
    SSD1322_WriteCommand(hdev, 0xAB);
    SSD1322_WriteData(hdev, 0x01);
    SSD1322_WriteCommand(hdev, 0xB4);
    SSD1322_WriteData(hdev, 0xA0);
    SSD1322_WriteData(hdev, 0xFD);
    SSD1322_WriteCommand(hdev, 0xC1);
    SSD1322_WriteData(hdev, 0xAF);
    SSD1322_WriteCommand(hdev, 0xC7);
    SSD1322_WriteData(hdev, 0x0F);

    SSD1322_WriteCommand(hdev, 0xB8);
    for (uint8_t i = 0; i < 15; i++) {
        SSD1322_WriteData(hdev, 0x0C + i * 12);
    }

    SSD1322_WriteCommand(hdev, 0x00);
    SSD1322_WriteCommand(hdev, 0xB1);
    SSD1322_WriteData(hdev, 0xE2);
    SSD1322_WriteCommand(hdev, 0xD1);
    SSD1322_WriteData(hdev, 0xA2);
    SSD1322_WriteData(hdev, 0x20);
    SSD1322_WriteCommand(hdev, 0xBB);
    SSD1322_WriteData(hdev, 0x1F);
    SSD1322_WriteCommand(hdev, 0xB6);
    SSD1322_WriteData(hdev, 0x08);
    SSD1322_WriteCommand(hdev, 0xBE);
    SSD1322_WriteData(hdev, 0x07);
    SSD1322_WriteCommand(hdev, 0xA6);
    SSD1322_WriteCommand(hdev, 0xA9);

    // 冷启动显存清零
    SSD1322_FlushArea(hdev, 0, 0, SSD1322_WIDTH - 1, SSD1322_HEIGHT - 1, hdev->frontBuffer);
    SSD1322_WaitForDMA(hdev);
    
    SSD1322_DisplayOn(hdev);
    
    return HAL_OK;
}

// ---------------- DMA 核心 ---------------- 
void SSD1322_WaitForDMA(SSD1322_HandleTypeDef *hdev)
{
    while (hdev->dmaState == SSD1322_DMA_BUSY) {
        __WFI(); // 原代码逻辑
    }
}

void SSD1322_SwapBuffers(SSD1322_HandleTypeDef *hdev)
{
    SSD1322_WaitForDMA(hdev);
    uint8_t *temp = hdev->frontBuffer;
    hdev->frontBuffer = hdev->backBuffer;
    hdev->backBuffer = temp;
    hdev->needRefresh = 1;
}

HAL_StatusTypeDef SSD1322_RefreshScreen_DMA(SSD1322_HandleTypeDef *hdev)
{
    if (hdev->dmaState == SSD1322_DMA_BUSY) {
        return HAL_BUSY;
    }
    
    // 设置显示区域
    SSD1322_SetColumnAddress(hdev, 0x1C, 0x5B);
    SSD1322_SetRowAddress(hdev, 0x00, 0x3F);
    SSD1322_SetWriteRAM(hdev);
    
    CS_LOW(hdev);
    DC_HIGH(hdev);
    
    hdev->dmaState = SSD1322_DMA_BUSY;
    
    HAL_StatusTypeDef status = HAL_SPI_Transmit_DMA(hdev->hspi, hdev->frontBuffer, SSD1322_FRAME_BUFFER_SIZE);
    
    if (status != HAL_OK) {
        hdev->dmaState = SSD1322_DMA_ERROR;
        CS_HIGH(hdev);
        return status;
    }
    
    hdev->needRefresh = 0;
    return HAL_OK;
}

void SSD1322_DMA_TxCpltCallback(SSD1322_HandleTypeDef *hdev)
{
    CS_HIGH(hdev);
    hdev->dmaState = SSD1322_DMA_COMPLETE;
}

void SSD1322_DMA_TxErrorCallback(SSD1322_HandleTypeDef *hdev)
{
    CS_HIGH(hdev);
    hdev->dmaState = SSD1322_DMA_ERROR;
}

// ---------------- 像素级操作 (剥离内部函数直接用指针操作) ---------------- 
void SSD1322_SetPixel(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y, uint8_t gray_level)
{
    if (x >= SSD1322_WIDTH || y >= SSD1322_HEIGHT) return;
    
    uint32_t index = y * (SSD1322_WIDTH / 2) + (x / 2);
    gray_level &= 0x0F;
    
    if (x & 0x01) {
        hdev->backBuffer[index] = (hdev->backBuffer[index] & 0xF0) | gray_level;
    } else {
        hdev->backBuffer[index] = (hdev->backBuffer[index] & 0x0F) | (gray_level << 4);
    }
}

void SSD1322_FlushArea(SSD1322_HandleTypeDef *hdev, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, const uint8_t *color_p)
{
    // 1. 等待上一次的 DMA 传输完成
    SSD1322_WaitForDMA(hdev);

    // 2. 将传入的坐标转换为 SSD1322 内部的列(Column)和行(Row)地址
    // 注意：SSD1322 一列包含 4 个像素(4-bit灰度)，所以起始列要除以 4
    uint8_t start_col = SSD1322_COLUMN_SHIFT + (x1 / 4);
    uint8_t end_col   = SSD1322_COLUMN_SHIFT + (x2 / 4);
    
    // 3. 设置 OLED 接收窗口
    SSD1322_WriteCommand(hdev, 0x15); // Set Column
    SSD1322_WriteData(hdev, start_col);
    SSD1322_WriteData(hdev, end_col);

    SSD1322_WriteCommand(hdev, 0x75); // Set Row
    SSD1322_WriteData(hdev, y1);
    SSD1322_WriteData(hdev, y2);

    SSD1322_WriteCommand(hdev, 0x5C); // Enable Write RAM

    // 4. 启动 DMA 将 UI 框架的 buffer 发送出去
    // 计算本次需要发送的字节数
    uint32_t bytes_to_send = ((x2 - x1 + 1) / 2) * (y2 - y1 + 1); 

    CS_LOW(hdev);
    DC_HIGH(hdev);
    hdev->dmaState = SSD1322_DMA_BUSY;
    
    HAL_SPI_Transmit_DMA(hdev->hspi, (uint8_t *)color_p, bytes_to_send);
}

/**
 * @brief  测试 FlushArea 功能：在屏幕不同区域绘制灰度色块
 * @param  hdev: 已初始化的 OLED 句柄
 */
void SSD1322_Test_FlushArea(SSD1322_HandleTypeDef *hdev)
{
    // 测试区域大小：宽 64 像素，高 32 像素
    // 因为每个像素 4-bit（半字节），所以宽度占用 64 / 2 = 32 字节
    // 局部 Buffer 大小 = 32 byte * 32 line = 1024 字节
    uint16_t box_width = 64;
    uint16_t box_height = 32;
    uint32_t buffer_size = (box_width / 2) * box_height;
    
    // 分配局部显存 (为了安全对齐，这里使用静态数组，实际 UI 框架会自己管理内存)
    static uint8_t test_buffer[1024] __attribute__((aligned(4)));

    // ---------------------------------------------------------
    // 测试 1：在左上角 (0, 0) 绘制一个纯白色块 (灰度级 0xF)
    // ---------------------------------------------------------
    memset(test_buffer, 0xFF, buffer_size); // 0xFF 包含两个 0xF 像素
    SSD1322_FlushArea(hdev, 0, 0, 63, 31, test_buffer);
    
    // 等待一会看效果，顺便确保 DMA 传输完成
    HAL_Delay(1000);

    // ---------------------------------------------------------
    // 测试 2：在屏幕中间位置 (96, 16) 绘制一个中等灰度色块 (灰度级 0x8)
    // ---------------------------------------------------------
    memset(test_buffer, 0x88, buffer_size); // 0x88 包含两个 0x8 像素
    SSD1322_FlushArea(hdev, 96, 16, 96 + 63, 16 + 31, test_buffer);
    
    HAL_Delay(1000);

    // ---------------------------------------------------------
    // 测试 3：在右下角模拟渐变条带 (横向条纹)
    // ---------------------------------------------------------
    for (uint16_t y = 0; y < box_height; y++) {
        // 每 2 行换一个灰度级 (0x00 到 0xFF)
        uint8_t gray_val = (y / 2) & 0x0F; 
        uint8_t fill_byte = (gray_val << 4) | gray_val;
        
        // 计算这一行在 buffer 中的起始位置并填充
        memset(&test_buffer[y * (box_width / 2)], fill_byte, (box_width / 2));
    }
    // 刷入右下角
    SSD1322_FlushArea(hdev, 256 - 64, 64 - 32, 255, 63, test_buffer);
    
    HAL_Delay(1000);
}

void SSD1322_DisplayOn(SSD1322_HandleTypeDef *hdev)
{
    SSD1322_WriteCommand(hdev, 0xAF);
}

void SSD1322_DisplayOff(SSD1322_HandleTypeDef *hdev)
{
    SSD1322_WriteCommand(hdev, 0xAE);
}