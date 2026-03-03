/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "spi.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ssd1322.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

SSD1322_HandleTypeDef holed;

__attribute__((aligned(4))) uint8_t oled_buffer1[SSD1322_FRAME_BUFFER_SIZE];
__attribute__((aligned(4))) uint8_t oled_buffer2[SSD1322_FRAME_BUFFER_SIZE];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  // 初始化OLED硬件

  // 3. 配置 SSD1322 句柄参数
  holed.hspi = &hspi1;                // 关联 SPI1
  
  // 数据/命令引脚 (根据你的原理图修改端口和引脚号)
  holed.dc_port = OLED_DC_GPIO_Port; 
  holed.dc_pin  = OLED_DC_Pin;
  
  // 复位引脚
  holed.rst_port = OLED_RST_GPIO_Port;
  holed.rst_pin  = OLED_RST_Pin;
  
  // 片选引脚 (如果使用硬件 NSS, cs_port 设为 NULL)
  holed.cs_port = OLED_CS_GPIO_Port;
  holed.cs_pin  = OLED_CS_Pin;

  // 4. 调用初始化函数
  if (SSD1322_Init(&holed, oled_buffer1, oled_buffer2) != HAL_OK) {
    Error_Handler();
  }

  // OLED_HardReset();
  // OLED_HW_Init();
    
  // // 初始化双缓冲
  // OLED_DoubleBuffer_Init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    

    SSD1322_Test_FlushArea(&holed);

  // // 清屏并显示
  // OLED_ClearBuffer(GRAY_BYTE_0);
  // OLED_SwapBuffers();
  // OLED_RefreshScreen_DMA();

  // // 清空后缓冲
  // OLED_ClearBuffer(0x00);

  // // 绘制边框
  // OLED_DrawBorder();
  
  // // 绘制矩形
  // OLED_DrawRectangle(10, 10, 32, 16, 0, 0, GRAY_LEVEL_1);
  // OLED_DrawRectangle(10, 40, 32, 16, 2, GRAY_LEVEL_15, GRAY_LEVEL_7);
  // OLED_DrawRectangle(100, 20, 56, 24, 4, GRAY_LEVEL_12, GRAY_LEVEL_3);

  // // 绘制直线
  // OLED_DrawLine(0, 0, 255, 63, 0x0F);
  // OLED_DrawLine(0, 63, 255, 0, 0x0F);

  // // 交换缓冲并刷新显示
  // OLED_SwapBuffers();
  // OLED_RefreshScreen_DMA();
  // HAL_Delay(2000);

    // 全屏灰度测试
    // OLED_ClearBuffer(GRAY_BYTE_0);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_1);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_2);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_3);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_4);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_5);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_6);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_7);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_8);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_9);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_10);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_11);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_12);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_13);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_14);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);
    // OLED_ClearBuffer(GRAY_BYTE_15);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(500);

    // 全屏过度灰阶测试
    // OLED_DrawRectangle(0, 0, 16, 64, 0, 0, GRAY_LEVEL_0);
    // OLED_DrawRectangle(16, 0, 16, 64, 0, 0, GRAY_LEVEL_1);
    // OLED_DrawRectangle(32, 0, 16, 64, 0, 0, GRAY_LEVEL_2);
    // OLED_DrawRectangle(48, 0, 16, 64, 0, 0, GRAY_LEVEL_3);
    // OLED_DrawRectangle(64, 0, 16, 64, 0, 0, GRAY_LEVEL_4);
    // OLED_DrawRectangle(80, 0, 16, 64, 0, 0, GRAY_LEVEL_5);
    // OLED_DrawRectangle(96, 0, 16, 64, 0, 0, GRAY_LEVEL_6);
    // OLED_DrawRectangle(112, 0, 16, 64, 0, 0, GRAY_LEVEL_7);
    // OLED_DrawRectangle(128, 0, 16, 64, 0, 0, GRAY_LEVEL_8);
    // OLED_DrawRectangle(144, 0, 16, 64, 0, 0, GRAY_LEVEL_9);
    // OLED_DrawRectangle(160, 0, 16, 64, 0, 0, GRAY_LEVEL_10);
    // OLED_DrawRectangle(176, 0, 16, 64, 0, 0, GRAY_LEVEL_11);
    // OLED_DrawRectangle(192, 0, 16, 64, 0, 0, GRAY_LEVEL_12);
    // OLED_DrawRectangle(208, 0, 16, 64, 0, 0, GRAY_LEVEL_13);
    // OLED_DrawRectangle(224, 0, 16, 64, 0, 0, GRAY_LEVEL_14);
    // OLED_DrawRectangle(240, 0, 16, 64, 0, 0, GRAY_LEVEL_15);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(1000);

    // OLED_DrawRectangle(0, 0, 16, 64, 0, 0, GRAY_LEVEL_15);
    // OLED_DrawRectangle(16, 0, 16, 64, 0, 0, GRAY_LEVEL_14);
    // OLED_DrawRectangle(32, 0, 16, 64, 0, 0, GRAY_LEVEL_13);
    // OLED_DrawRectangle(48, 0, 16, 64, 0, 0, GRAY_LEVEL_12);
    // OLED_DrawRectangle(64, 0, 16, 64, 0, 0, GRAY_LEVEL_11);
    // OLED_DrawRectangle(80, 0, 16, 64, 0, 0, GRAY_LEVEL_10);
    // OLED_DrawRectangle(96, 0, 16, 64, 0, 0, GRAY_LEVEL_9);
    // OLED_DrawRectangle(112, 0, 16, 64, 0, 0, GRAY_LEVEL_8);
    // OLED_DrawRectangle(128, 0, 16, 64, 0, 0, GRAY_LEVEL_7);
    // OLED_DrawRectangle(144, 0, 16, 64, 0, 0, GRAY_LEVEL_6);
    // OLED_DrawRectangle(160, 0, 16, 64, 0, 0, GRAY_LEVEL_5);
    // OLED_DrawRectangle(176, 0, 16, 64, 0, 0, GRAY_LEVEL_4);
    // OLED_DrawRectangle(192, 0, 16, 64, 0, 0, GRAY_LEVEL_3);
    // OLED_DrawRectangle(208, 0, 16, 64, 0, 0, GRAY_LEVEL_2);
    // OLED_DrawRectangle(224, 0, 16, 64, 0, 0, GRAY_LEVEL_1);
    // OLED_DrawRectangle(240, 0, 16, 64, 0, 0, GRAY_LEVEL_0);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(1000);

    // OLED_DrawRectangle(0, 0, 256, 4, 0, 0, GRAY_LEVEL_0);
    // OLED_DrawRectangle(0, 4, 256, 4, 0, 0, GRAY_LEVEL_1);
    // OLED_DrawRectangle(0, 8, 256, 4, 0, 0, GRAY_LEVEL_2);
    // OLED_DrawRectangle(0, 12, 256, 4, 0, 0, GRAY_LEVEL_3);
    // OLED_DrawRectangle(0, 16, 256, 4, 0, 0, GRAY_LEVEL_4);
    // OLED_DrawRectangle(0, 20, 256, 4, 0, 0, GRAY_LEVEL_5);
    // OLED_DrawRectangle(0, 24, 256, 4, 0, 0, GRAY_LEVEL_6);
    // OLED_DrawRectangle(0, 28, 256, 4, 0, 0, GRAY_LEVEL_7);
    // OLED_DrawRectangle(0, 32, 256, 4, 0, 0, GRAY_LEVEL_8);
    // OLED_DrawRectangle(0, 36, 256, 4, 0, 0, GRAY_LEVEL_9);
    // OLED_DrawRectangle(0, 40, 256, 4, 0, 0, GRAY_LEVEL_10);
    // OLED_DrawRectangle(0, 44, 256, 4, 0, 0, GRAY_LEVEL_11);
    // OLED_DrawRectangle(0, 48, 256, 4, 0, 0, GRAY_LEVEL_12);
    // OLED_DrawRectangle(0, 52, 256, 4, 0, 0, GRAY_LEVEL_13);
    // OLED_DrawRectangle(0, 56, 256, 4, 0, 0, GRAY_LEVEL_14);
    // OLED_DrawRectangle(0, 60, 256, 4, 0, 0, GRAY_LEVEL_15);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(1000);

    // OLED_DrawRectangle(0, 0, 256, 4, 0, 0, GRAY_LEVEL_15);
    // OLED_DrawRectangle(0, 4, 256, 4, 0, 0, GRAY_LEVEL_14);
    // OLED_DrawRectangle(0, 8, 256, 4, 0, 0, GRAY_LEVEL_13);
    // OLED_DrawRectangle(0, 12, 256, 4, 0, 0, GRAY_LEVEL_12);
    // OLED_DrawRectangle(0, 16, 256, 4, 0, 0, GRAY_LEVEL_11);
    // OLED_DrawRectangle(0, 20, 256, 4, 0, 0, GRAY_LEVEL_10);
    // OLED_DrawRectangle(0, 24, 256, 4, 0, 0, GRAY_LEVEL_9);
    // OLED_DrawRectangle(0, 28, 256, 4, 0, 0, GRAY_LEVEL_8);
    // OLED_DrawRectangle(0, 32, 256, 4, 0, 0, GRAY_LEVEL_7);
    // OLED_DrawRectangle(0, 36, 256, 4, 0, 0, GRAY_LEVEL_6);
    // OLED_DrawRectangle(0, 40, 256, 4, 0, 0, GRAY_LEVEL_5);
    // OLED_DrawRectangle(0, 44, 256, 4, 0, 0, GRAY_LEVEL_4);
    // OLED_DrawRectangle(0, 48, 256, 4, 0, 0, GRAY_LEVEL_3);
    // OLED_DrawRectangle(0, 52, 256, 4, 0, 0, GRAY_LEVEL_2);
    // OLED_DrawRectangle(0, 56, 256, 4, 0, 0, GRAY_LEVEL_1);
    // OLED_DrawRectangle(0, 60, 256, 4, 0, 0, GRAY_LEVEL_0);
    // OLED_SwapBuffers();
    // OLED_RefreshScreen_DMA();
    // HAL_Delay(1000);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 100;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/**
 * @brief  SPI DMA 传输完成回调
 */
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1) {
        // SSD1322_DMA_TxCpltCallback();
        SSD1322_DMA_TxCpltCallback(&holed);
    }
}

/**
 * @brief  SPI DMA 传输错误回调
 */
void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1) {
        // OLED_DMA_TxErrorCallback();
        SSD1322_DMA_TxErrorCallback(&holed);
    }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
