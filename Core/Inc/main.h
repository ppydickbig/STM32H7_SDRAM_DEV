/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DCMI_RST_Pin GPIO_PIN_7
#define DCMI_RST_GPIO_Port GPIOF
#define RGB_LED_Pin GPIO_PIN_7
#define RGB_LED_GPIO_Port GPIOA
#define USER_LED_Pin GPIO_PIN_2
#define USER_LED_GPIO_Port GPIOB
#define DAC_FB_Pin GPIO_PIN_5
#define DAC_FB_GPIO_Port GPIOA
#define LCD_BLK_Pin GPIO_PIN_6
#define LCD_BLK_GPIO_Port GPIOH
#define DCMI_PWDN_Pin GPIO_PIN_5
#define DCMI_PWDN_GPIO_Port GPIOC
#define TP_RST_Pin_Pin GPIO_PIN_7
#define TP_RST_Pin_GPIO_Port GPIOH

/* USER CODE BEGIN Private defines */
#define ERROR(format, ...) printf("[ERROR in %s at line %d %s]: "format, __FILE__, __LINE__,__func__, ##__VA_ARGS__)
#define LOAD(format, ...)  printf("[LOAD -> %s]: "format, __func__,##__VA_ARGS__)
#define INFO(format, ...)  printf("[INFO -> %s]: "format, __func__,##__VA_ARGS__)
#define LTDC_BUFF_ADDR  0XC0000000
#define LCD_PIXFORMAT   LTDC_PIXEL_FORMAT_RGB565
#define PIXELS_W        800
#define PIXELS_H        480

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
