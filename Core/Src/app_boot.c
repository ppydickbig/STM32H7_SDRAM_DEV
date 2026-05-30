#include "app_boot.h"

#include "main.h"
#include "dac.h"
#include "fmc.h"
#include "tim.h"
#include "ltdc.h"
#include "./Common/dbg_print.h"
#include "./GT911/gt911.h"
#include "./NORFLASH/norflash.h"
#include "./OV5640/OV5640.h"
#include "./RGBLED/rgbled.h"
#include "./SDRAM/sdram.h"
#include <math.h>
#include <stdint.h>

static void App_DacSineWaveInit(void)
{
  #define SINE_SAMPLES 100
  #define SINE_FREQ_HZ 50000UL
  static uint16_t sine_table[SINE_SAMPLES];

  for (int i = 0; i < SINE_SAMPLES; i++) {
    float v = 2047.5f + 2047.5f * sinf(2.0f * 3.1415926535f * i / SINE_SAMPLES);
    if (v < 0) v = 0;
    if (v > 4095) v = 4095;
    sine_table[i] = (uint16_t)v;
  }
  SCB_CleanDCache_by_Addr((uint32_t*)sine_table, sizeof(sine_table));

  TIM6->ARR = (HAL_RCC_GetPCLK1Freq() * 2) / (SINE_SAMPLES * SINE_FREQ_HZ) - 1;
  TIM6->CR2 = TIM_CR2_MMS_1;
  TIM6->EGR = TIM_EGR_UG;

  DAC_ChannelConfTypeDef s = {0};
  s.DAC_Trigger = DAC_TRIGGER_T6_TRGO;
  s.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  HAL_DAC_ConfigChannel(&hdac1, &s, DAC_CHANNEL_2);
  HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_2, (uint32_t*)sine_table, SINE_SAMPLES, DAC_ALIGN_12B_R);
  TIM6->CR1 = TIM_CR1_CEN;
}

void App_ReleaseWarmResetPeripherals(void)
{
  __HAL_RCC_USB_OTG_FS_CLK_DISABLE();
  __HAL_RCC_USB_OTG_FS_FORCE_RESET();
  __HAL_RCC_SDMMC1_CLK_DISABLE();
  __HAL_RCC_SDMMC1_FORCE_RESET();
  HAL_Delay(2);
  __HAL_RCC_USB_OTG_FS_RELEASE_RESET();
  __HAL_RCC_SDMMC1_RELEASE_RESET();
  HAL_Delay(5);
}

void App_BoardBringUp(void)
{
  DBG_PRINT("System Clock Frequency: %lu Hz\r\n", HAL_RCC_GetSysClockFreq());

  SDRAM_Initialization_Sequence(&hsdram1);
  SDRAM_WriteSpeed_Test();
  SDRAM_ReadSpeed_Test();

  TIM_ENABLE_ALL();
  RGBLED_Init();
  LTDC_Init();

  norflash_init();
  norflash_complete_test_sequence();

  App_DacSineWaveInit();

  gt911_init();
  OV5640_Init();
  OV_Display();

}
