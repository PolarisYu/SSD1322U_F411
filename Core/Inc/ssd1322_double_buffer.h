#ifndef __SSD1322_DOUBLEBUFFER_H
#define __SSD1322_DOUBLEBUFFER_H

#include "stm32f4xx_hal.h"
#include "gpio.h"
#include "ssd1322_font.h"

// 屏幕尺寸定义
#define OLED_WIDTH          256
#define OLED_HEIGHT         64
#define OLED_COLUMN_SHIFT   0x1C
#define MAX_COLUMN          0x3F  // 256/4-1 列
#define MAX_ROW             0x3F  // 64-1 行

// 缓冲区大小 (256 * 64 / 2 = 8192 字节, 每个像素4位)
#define FRAME_BUFFER_SIZE   (OLED_WIDTH * OLED_HEIGHT / 2)

// SPI传输超时时间(ms)
#define OLED_SPI_TIMEOUT    100

// SPI外设通道
#define OLED_SPI_CHANNEL   hspi1

// 灰度级别定义 (0-15级灰度)
// 注意: 这些宏是单个像素的灰度值(4bit),不是字节值
#define GRAY_LEVEL_0   0x0       // 0级灰度(黑色)
#define GRAY_LEVEL_1   0x1
#define GRAY_LEVEL_2   0x2
#define GRAY_LEVEL_3   0x3
#define GRAY_LEVEL_4   0x4
#define GRAY_LEVEL_5   0x5
#define GRAY_LEVEL_6   0x6
#define GRAY_LEVEL_7   0x7
#define GRAY_LEVEL_8   0x8
#define GRAY_LEVEL_9   0x9
#define GRAY_LEVEL_10  0xA
#define GRAY_LEVEL_11  0xB
#define GRAY_LEVEL_12  0xC
#define GRAY_LEVEL_13  0xD
#define GRAY_LEVEL_14  0xE
#define GRAY_LEVEL_15  0xF       // 15级灰度(白色)

// 灰度字节值(用于快速填充,每个字节包含2个相同的像素)
#define GRAY_BYTE_0   0x00
#define GRAY_BYTE_1   0x11
#define GRAY_BYTE_2   0x22
#define GRAY_BYTE_3   0x33
#define GRAY_BYTE_4   0x44
#define GRAY_BYTE_5   0x55
#define GRAY_BYTE_6   0x66
#define GRAY_BYTE_7   0x77
#define GRAY_BYTE_8   0x88
#define GRAY_BYTE_9   0x99
#define GRAY_BYTE_10  0xAA
#define GRAY_BYTE_11  0xBB
#define GRAY_BYTE_12  0xCC
#define GRAY_BYTE_13  0xDD
#define GRAY_BYTE_14  0xEE
#define GRAY_BYTE_15  0xFF

// 显示模式
#define NORMAL_MODE  0    // 正常显示
#define INVERT_MODE  1    // 反显显示

// GPIO操作宏
#define OLED_CS_LOW()   HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_RESET)
#define OLED_CS_HIGH()  HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_SET)
#define OLED_DC_LOW()   HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, GPIO_PIN_RESET)
#define OLED_DC_HIGH()  HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, GPIO_PIN_SET)
#define OLED_RST_LOW()  HAL_GPIO_WritePin(OLED_RST_GPIO_Port, OLED_RST_Pin, GPIO_PIN_RESET)
#define OLED_RST_HIGH() HAL_GPIO_WritePin(OLED_RST_GPIO_Port, OLED_RST_Pin, GPIO_PIN_SET)

// 工具宏
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

// // 字体结构体定义
// typedef struct {
//     const uint8_t *font_map;    // 字体数据指针
//     uint8_t width;              // 字符宽度
//     uint8_t height;             // 字符高度
//     uint8_t bytes_per_char;     // 每个字符占用的字节数
// } OLED_Font;

// DMA传输状态
typedef enum {
    DMA_IDLE = 0,
    DMA_BUSY,
    DMA_COMPLETE,
    DMA_ERROR
} DMA_TransferState;

// 双缓冲结构体
typedef struct {
    uint8_t *frontBuffer;       // 前缓冲(当前显示)
    uint8_t *backBuffer;        // 后缓冲(绘制中)
    volatile DMA_TransferState dmaState;  // DMA传输状态
    uint8_t needRefresh;        // 是否需要刷新标志
} DoubleBuffer_TypeDef;

// 初始化函数
void OLED_HardReset(void);
void OLED_HW_Init(void);
HAL_StatusTypeDef OLED_DoubleBuffer_Init(void);
void OLED_DoubleBuffer_DeInit(void);

// 基础操作函数
void OLED_WriteCommand(uint8_t cmd);
void OLED_WriteData(uint8_t data);
void OLED_SetColumnAddress(uint8_t start, uint8_t end);
void OLED_SetRowAddress(uint8_t start, uint8_t end);
void OLED_SetWriteRAM(void);

// 双缓冲核心函数
void OLED_SwapBuffers(void);                    // 交换缓冲区
HAL_StatusTypeDef OLED_RefreshScreen_DMA(void); // DMA刷新屏幕
void OLED_WaitForDMA(void);                     // 等待DMA完成
uint8_t OLED_IsDMABusy(void);                   // 检查DMA是否忙碌

// 绘制函数(操作后缓冲区)
void OLED_ClearBuffer(uint8_t fill_data);
void OLED_FillBuffer(uint8_t fill_data);
void OLED_SetPixel(uint16_t x, uint16_t y, uint8_t gray_level);
uint8_t OLED_GetPixel(uint16_t x, uint16_t y);

// 优化的区域填充函数
void OLED_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t gray_level);
void OLED_FillRectFast(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t gray_byte);

// 图形绘制函数
void OLED_DrawRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, 
                        uint8_t border_width, uint8_t border_gray_level, uint8_t fill_gray_level);
void OLED_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t gray_level);
void OLED_DrawBorder(void);

// 字符显示函数
void OLED_DrawChar_8x8(uint16_t x, uint16_t y, char ch, const OLED_Font *font, uint8_t invert);
void OLED_DrawChar_8x16(uint16_t x, uint16_t y, char ch, const OLED_Font *font, uint8_t invert);
void OLED_DrawChar_16x16(uint16_t x, uint16_t y, uint16_t ch_code, const OLED_Font *font, uint8_t invert);

void OLED_DrawString_8x8(uint16_t x, uint16_t y, const char *str, const OLED_Font *font, uint8_t invert);
void OLED_DrawString_8x16(uint16_t x, uint16_t y, const char *str, const OLED_Font *font, uint8_t invert);
void OLED_DrawString_16x16(uint16_t x, uint16_t y, const uint16_t *str, uint8_t len, const OLED_Font *font, uint8_t invert);

// DMA回调函数(在中断中调用)
void OLED_DMA_TxCpltCallback(void);
void OLED_DMA_TxErrorCallback(void);

// 睡眠控制函数
void OLED_DisplayOn(void);
void OLED_DisplayOff(void);
void OLED_DeepSleep(void);

#endif /* __SSD1322_DOUBLEBUFFER_H */