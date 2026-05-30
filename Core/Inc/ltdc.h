/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ltdc.h
  * @brief   This file contains all the function prototypes for
  *          the ltdc.c file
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
#ifndef __LTDC_H__
#define __LTDC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern LTDC_HandleTypeDef hltdc;

/* USER CODE BEGIN Private defines */
#define WHITE         	 0xFFFF
#define BLACK         	 0x0000	  
#define BLUE         	 0x001F  
#define BRED             0XF81F
#define GRED 			 0XFFE0
#define GBLUE			 0X07FF
#define RED           	 0xF800
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN 			 0XBC40 
#define BRRED 			 0XFC07 
#define GRAY  			 0X8430 
#define LCD_BLK_SET(x)         TIM12->CCR1 = x;
/* USER CODE END Private defines */

void MX_LTDC_Init(void);

/* USER CODE BEGIN Prototypes */
typedef struct  
{
    uint32_t pwidth;			//LCD���Ŀ��,�̶�����,������ʾ����ı�,���Ϊ0,˵��û���κ�RGB������
    uint32_t pheight;		//LCD���ĸ߶�,�̶�����,������ʾ����ı�
    uint16_t hsw;			//ˮƽͬ�����
    uint16_t vsw;			//��ֱͬ�����
    uint16_t hbp;			//ˮƽ����
    uint16_t vbp;			//��ֱ����
    uint16_t hfp;			//ˮƽǰ��
    uint16_t vfp;			//��ֱǰ�� 
    uint8_t activelayer;		//��ǰ����:0/1	
    uint8_t dir;				//0,����;1,����;
    uint16_t width;			//LCD���
    uint16_t height;			//LCD�߶�
    uint32_t pixsize;		//ÿ��������ռ�ֽ���
}_ltdc_dev; 

//LCD��Ҫ������
typedef struct  
{
    uint16_t width;			//LCD ���
    uint16_t height;			//LCD �߶�
    uint16_t id;				//LCD ID
    uint8_t  dir;			//���������������ƣ�0��������1��������	
    uint16_t	wramcmd;		//��ʼдgramָ��
    uint16_t setxcmd;		//����x����ָ��
    uint16_t setycmd;		//����y����ָ�� 
}_lcd_dev;

extern _ltdc_dev lcdltdc;
extern LTDC_HandleTypeDef LTDC_Handler;
extern DMA2D_HandleTypeDef DMA2D_Handler;
extern uint32_t *ltdc_framebuf[2];
extern uint16_t ltdc_lcd_framebuf_1[PIXELS_W*PIXELS_H];

void LTDC_CAMERA_Fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint32_t *color);
void LTDC_Fill(uint16_t sx,uint16_t sy,uint16_t ex,uint16_t ey,uint32_t color);
void LTDC_Color_Fill(uint16_t sx,uint16_t sy,uint16_t ex,uint16_t ey,uint16_t *color);
void LTDC_Clear(uint32_t color);


void LTDC_Init(void);
/* USER CODE END Private defines */

void MX_LTDC_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __LTDC_H__ */

