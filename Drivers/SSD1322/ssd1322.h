#ifndef __SSD1322_H
#define __SSD1322_H

#include "stm32f4xx_hal.h"
#include "ssd1322_font.h"

// 屏幕尺寸定义
#define SSD1322_WIDTH          256
#define SSD1322_HEIGHT         64
#define SSD1322_COLUMN_SHIFT   0x1C
#define SSD1322_MAX_COLUMN     0x3F  // 256/4-1 列
#define SSD1322_MAX_ROW        0x3F  // 64-1 行

// 单个缓冲区大小 (256 * 64 / 2 = 8192 字节, 每个像素4位)
#define SSD1322_FRAME_BUFFER_SIZE    (SSD1322_WIDTH * SSD1322_HEIGHT / 2)

// SPI传输超时时间(ms)
#define SSD1322_SPI_TIMEOUT    100

// 灰度级别定义 (0-15级灰度)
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
#define GRAY_BYTE_0    0x00
#define GRAY_BYTE_1    0x11
#define GRAY_BYTE_2    0x22
#define GRAY_BYTE_3    0x33
#define GRAY_BYTE_4    0x44
#define GRAY_BYTE_5    0x55
#define GRAY_BYTE_6    0x66
#define GRAY_BYTE_7    0x77
#define GRAY_BYTE_8    0x88
#define GRAY_BYTE_9    0x99
#define GRAY_BYTE_10   0xAA
#define GRAY_BYTE_11   0xBB
#define GRAY_BYTE_12   0xCC
#define GRAY_BYTE_13   0xDD
#define GRAY_BYTE_14   0xEE
#define GRAY_BYTE_15   0xFF

// 工具宏
#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

// DMA传输状态枚举
typedef enum {
    SSD1322_DMA_IDLE = 0,
    SSD1322_DMA_BUSY,
    SSD1322_DMA_COMPLETE,
    SSD1322_DMA_ERROR
} SSD1322_DMAState_t;

// SSD1322 设备句柄结构体
typedef struct {
    SPI_HandleTypeDef *hspi;    // SPI 外设句柄

    // 控制引脚 (CS设为NULL时表示使用SPI硬件NSS)
    GPIO_TypeDef *cs_port;      // 片选引脚 Port (可选)
    uint16_t cs_pin;            // 片选引脚 Pin
    GPIO_TypeDef *dc_port;      // 数据/命令引脚 Port
    uint16_t dc_pin;            // 数据/命令引脚 Pin
    GPIO_TypeDef *rst_port;     // 复位引脚 Port
    uint16_t rst_pin;           // 复位引脚 Pin

    // 双缓冲指针 (由用户在外部提供内存)
    uint8_t *frontBuffer;       // 前缓冲(当前显示)
    uint8_t *backBuffer;        // 后缓冲(绘制中)

    // 状态机
    volatile SSD1322_DMAState_t dmaState;  // DMA传输状态
    uint8_t needRefresh;                   // 是否需要刷新标志

} SSD1322_HandleTypeDef;


// 初始化函数
HAL_StatusTypeDef SSD1322_Init(SSD1322_HandleTypeDef *hdev, uint8_t *buffer1, uint8_t *buffer2);
void SSD1322_HardReset(SSD1322_HandleTypeDef *hdev);

// 基础操作函数
void SSD1322_WriteCommand(SSD1322_HandleTypeDef *hdev, uint8_t cmd);
void SSD1322_WriteData(SSD1322_HandleTypeDef *hdev, uint8_t data);

// 双缓冲核心函数
void SSD1322_SwapBuffers(SSD1322_HandleTypeDef *hdev);
HAL_StatusTypeDef SSD1322_RefreshScreen_DMA(SSD1322_HandleTypeDef *hdev);
void SSD1322_WaitForDMA(SSD1322_HandleTypeDef *hdev);
// uint8_t SSD1322_IsDMABusy(SSD1322_HandleTypeDef *hdev);

// 绘制函数(操作后缓冲区)
void SSD1322_ClearBuffer(SSD1322_HandleTypeDef *hdev, uint8_t fill_data);
void SSD1322_SetPixel(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y, uint8_t gray_level);
// uint8_t SSD1322_GetPixel(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y);
// void SSD1322_FillRect(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t gray_level);
// void SSD1322_FillRectFast(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t gray_byte);

// 图形绘制函数
// void SSD1322_DrawRectangle(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t border_width, uint8_t border_gray_level, uint8_t fill_gray_level);
// void SSD1322_DrawLine(SSD1322_HandleTypeDef *hdev, uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t gray_level);

// 字符显示函数
// void SSD1322_DrawChar_8x8(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y, char ch, const OLED_Font *font, uint8_t invert);
// void SSD1322_DrawString_8x8(SSD1322_HandleTypeDef *hdev, uint16_t x, uint16_t y, const char *str, const OLED_Font *font, uint8_t invert);

// DMA回调函数(需要在用户的 HAL_SPI_TxCpltCallback 中调用)
void SSD1322_DMA_TxCpltCallback(SSD1322_HandleTypeDef *hdev);
void SSD1322_DMA_TxErrorCallback(SSD1322_HandleTypeDef *hdev);

// UI 框架接口
void SSD1322_FlushArea(SSD1322_HandleTypeDef *hdev, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, const uint8_t *color_p);

// 测试函数
void SSD1322_Test_FlushArea(SSD1322_HandleTypeDef *hdev);

// 睡眠控制函数
void SSD1322_DisplayOn(SSD1322_HandleTypeDef *hdev);
void SSD1322_DisplayOff(SSD1322_HandleTypeDef *hdev);

#endif /* __SSD1322_H */
