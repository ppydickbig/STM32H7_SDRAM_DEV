/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  */
/* USER CODE END Header */

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* USER CODE BEGIN Includes */
#include "bsp_driver_sd.h"
#include "fatfs.h"
#include "string.h"
#include "bsp_eeprom.h"
#include "dbg_print.h"
#include "app_config.h"
#include "rgbled.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* USER CODE BEGIN PD */
#define SD_TEST_ADDR     APP_SD_TEST_ADDR
#define SD_TEST_BLOCKS   APP_SD_TEST_BLOCKS
#define SD_ENABLE_RAW_WRITE_TEST APP_ENABLE_SD_RAW_WRITE_TEST
/* USER CODE END PD */

/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* USER CODE BEGIN Variables */
static uint8_t sd_test_buf[512 * 256] __attribute__((aligned(32)));
osMutexId_t sdMutex;
/* USER CODE END Variables */

osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t sdTestTaskHandle;
const osThreadAttr_t sdTestTask_attributes = {
  .name = "sdTestTask",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t eepromTaskHandle;
const osThreadAttr_t eepromTask_attributes = {
  .name = "eepromTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t rgbTaskHandle;
const osThreadAttr_t rgbTask_attributes = {
  .name = "rgbTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* USER CODE BEGIN FunctionPrototypes */
void StartDefaultTask(void *argument);
void StartSdTestTask(void *argument);
void StartEepromTask(void *argument);
void StartRgbTask(void *argument);
/* USER CODE END FunctionPrototypes */

/* Hook prototypes */
void vApplicationIdleHook(void);
void vApplicationTickHook(void);
void vApplicationMallocFailedHook(void);
void vApplicationDaemonTaskStartupHook(void);

/* USER CODE BEGIN 2 */
void vApplicationIdleHook( void ) {}
/* USER CODE END 2 */

/* USER CODE BEGIN 3 */
void vApplicationTickHook( void ) {}
/* USER CODE END 3 */

/* USER CODE BEGIN 5 */
void vApplicationMallocFailedHook(void) {}
/* USER CODE END 5 */

/* USER CODE BEGIN DAEMON_TASK_STARTUP_HOOK */
void vApplicationDaemonTaskStartupHook(void) {}
/* USER CODE END DAEMON_TASK_STARTUP_HOOK */

void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  /* USER CODE END Init */
  /* USER CODE BEGIN RTOS_MUTEX */
  sdMutex = osMutexNew(NULL);
  /* USER CODE END RTOS_MUTEX */
  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* USER CODE END RTOS_SEMAPHORES */
  /* USER CODE BEGIN RTOS_TIMERS */
  /* USER CODE END RTOS_TIMERS */
  /* USER CODE BEGIN RTOS_QUEUES */
  /* USER CODE END RTOS_QUEUES */

  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  sdTestTaskHandle   = osThreadNew(StartSdTestTask,   NULL, &sdTestTask_attributes);
  eepromTaskHandle   = osThreadNew(StartEepromTask,    NULL, &eepromTask_attributes);
  rgbTaskHandle      = osThreadNew(StartRgbTask,       NULL, &rgbTask_attributes);
  /* USER CODE END RTOS_THREADS */
  /* USER CODE BEGIN RTOS_EVENTS */
  /* USER CODE END RTOS_EVENTS */
}

void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  for(;;)
  {
    DBG_PRINT("FreeRTOS heap free: %lu\r\n", xPortGetFreeHeapSize());
    osDelay(5000);
  }
  /* USER CODE END StartDefaultTask */
}

void StartSdTestTask(void *argument)
{
  osDelay(500);
  DBG_PRINT("SD task started.\r\n");
  DBG_PRINT("FATFS SDIO DMA build: 32-byte safe buffer, chunk=128 sectors.\r\n");

  if (BSP_SD_IsDetected() != SD_PRESENT) {
    DBG_PRINT("SD card not detected, SD/FATFS test skipped.\r\n");
    osThreadTerminate(NULL);
    for (;;);
  }

  /* --- Single-block raw test --- */
  uint8_t buf[512] __attribute__((aligned(32)));
  uint32_t ts, te;

#if SD_ENABLE_RAW_WRITE_TEST
  memset(buf, 0xDD, sizeof(buf));
  ts = osKernelGetTickCount();
  for (int i = 0; i < SD_TEST_BLOCKS; i++) {
    BSP_SD_WriteBlocks((uint32_t*)buf, SD_TEST_ADDR + i, 1, 10000);
  }
  te = osKernelGetTickCount();
  DBG_PRINT("Raw Write %luKB: %lums, %lu KB/s\r\n", (SD_TEST_BLOCKS / 2U), te-ts, ((SD_TEST_BLOCKS / 2U) * 1000U)/(te-ts+1));

  memset(buf, 0, sizeof(buf));
  ts = osKernelGetTickCount();
  for (int i = 0; i < SD_TEST_BLOCKS; i++) {
    BSP_SD_ReadBlocks((uint32_t*)buf, SD_TEST_ADDR + i, 1, 10000);
  }
  te = osKernelGetTickCount();
  DBG_PRINT("Raw Read  %luKB: %lums, %lu KB/s\r\n", (SD_TEST_BLOCKS / 2U), te-ts, ((SD_TEST_BLOCKS / 2U) * 1000U)/(te-ts+1));

  int ok = 1;
  for (int i = 0; i < sizeof(buf); i++)
    if (buf[i] != 0xDD) { ok = 0; break; }
  DBG_PRINT("Raw Verify: %s\r\n", ok ? "PASSED" : "FAILED");
#else
  int ok = 1;
  DBG_PRINT("Raw write test skipped to avoid overwriting the FAT volume.\r\n");
#endif

  /* --- FATFS --- */
  DBG_PRINT("\r\n=== FATFS Test ===\r\n");
  osMutexAcquire(sdMutex, osWaitForever);
  f_mount(NULL, SDPath, 1);
  FRESULT fr = f_mount(&SDFatFS, SDPath, 1);
  if (fr == FR_NO_FILESYSTEM) {
    DBG_PRINT("No FAT, formatting...\r\n");
    fr = f_mkfs(SDPath, FM_FAT32, 0, sd_test_buf, sizeof(sd_test_buf));
    if (fr == FR_OK) {
      DBG_PRINT("Format OK, remounting...\r\n");
      f_mount(NULL, SDPath, 1);
      fr = f_mount(&SDFatFS, SDPath, 1);
    }
  }
  if (fr != FR_OK) {
    DBG_PRINT("Mount failed: %d\r\n", (int)fr);
  } else {
    FIL fil;
    UINT bw;
    int fatfs_write_ok = 0;
    fr = f_open(&fil, "sdtest.bin", FA_CREATE_ALWAYS | FA_WRITE);
    if (fr == FR_OK) {
      memset(sd_test_buf, 0xBB, sizeof(sd_test_buf));
      ts = osKernelGetTickCount();
      fatfs_write_ok = 1;
      for (int i = 0; i < 16; i++) {
        fr = f_write(&fil, sd_test_buf, sizeof(sd_test_buf), &bw);
        if ((fr != FR_OK) || (bw != sizeof(sd_test_buf))) {
          DBG_PRINT("f_write failed: fr=%d bw=%u\r\n", (int)fr, bw);
          fatfs_write_ok = 0;
          break;
        }
      }
      te = osKernelGetTickCount();
      FRESULT close_fr = f_close(&fil);
      if (close_fr != FR_OK) {
        DBG_PRINT("f_close(w) failed: %d\r\n", (int)close_fr);
        fatfs_write_ok = 0;
      }
      if (fatfs_write_ok) {
        uint32_t total_bytes = 16 * sizeof(sd_test_buf);
        float speed = (float)total_bytes / ((te - ts) / 1000.0f) / (1024.0f * 1024.0f);
        DBG_PRINT("FATFS Write %luMB: %lums, %.2f MB/s\r\n", total_bytes/(1024*1024), te-ts, speed);
      }
    } else { DBG_PRINT("f_open(w) failed: %d\r\n", (int)fr); }

    UINT br;
    if (fatfs_write_ok && ((fr = f_open(&fil, "sdtest.bin", FA_READ)) == FR_OK)) {
      int fatfs_read_ok = 1;
      memset(sd_test_buf, 0, sizeof(sd_test_buf));
      ts = osKernelGetTickCount();
      for (int i = 0; i < 16; i++) {
        fr = f_read(&fil, sd_test_buf, sizeof(sd_test_buf), &br);
        if ((fr != FR_OK) || (br != sizeof(sd_test_buf))) {
          DBG_PRINT("f_read failed: fr=%d br=%u\r\n", (int)fr, br);
          fatfs_read_ok = 0;
          break;
        }
      }
      te = osKernelGetTickCount();
      f_close(&fil);
      if (fatfs_read_ok) {
        uint32_t total_bytes = 16 * sizeof(sd_test_buf);
        float speed = (float)total_bytes / ((te - ts) / 1000.0f) / (1024.0f * 1024.0f);
        DBG_PRINT("FATFS Read  %luMB: %lums, %.2f MB/s\r\n", total_bytes/(1024*1024), te-ts, speed);
      }
      ok = 1;
      for (uint32_t i = 0; i < sizeof(sd_test_buf); i++)
        if (sd_test_buf[i] != 0xBB) { ok = 0; break; }
      DBG_PRINT("FATFS Verify: %s\r\n", (fatfs_read_ok && ok) ? "PASSED" : "FAILED");
    } else if (fatfs_write_ok) { DBG_PRINT("f_open(r) failed: %d\r\n", (int)fr); }

    f_unlink("sdtest.bin");
    f_mount(NULL, SDPath, 1);
  }
  DBG_PRINT("=== FATFS Test Done ===\r\n");
  for (;;){
    osDelay(100);
  }
  osThreadTerminate(NULL);
}
/* USER CODE BEGIN Application */

void StartEepromTask(void *argument)
{
  osDelay(1000);
  DBG_PRINT("EEPROM task started.\r\n");

  AT24CXX_WriteByte(0x0000, 0xAA);
  AT24CXX_WriteByte(0x0001, 0x55);
  AT24CXX_WriteByte(0x0002, 0xCC);

  uint8_t r0 = AT24CXX_ReadByte(0x0000);
  uint8_t r1 = AT24CXX_ReadByte(0x0001);
  uint8_t r2 = AT24CXX_ReadByte(0x0002);

  DBG_PRINT("EEPROM: W=AA,55,CC  R=%02X,%02X,%02X -> %s\r\n",
         r0, r1, r2,
         (r0==0xAA && r1==0x55 && r2==0xCC) ? "PASSED" : "FAILED");
  for (;;){
    osDelay(100);
  }
  osThreadTerminate(NULL);
}

static RGBLED_ColorTypeDef HSV_to_RGB(uint16_t hue360, uint8_t sat, uint8_t val)
{
    RGBLED_ColorTypeDef c;
    uint16_t region, remainder, p, q, t;

    if (sat == 0U) {
        c.r = val;
        c.g = val;
        c.b = val;
        return c;
    }

    region = hue360 / 60U;
    remainder = (hue360 % 60U) * 255U / 60U;

    p = ((uint16_t)val * (255U - sat)) / 255U;
    q = ((uint16_t)val * (255U - ((uint16_t)sat * remainder) / 255U)) / 255U;
    t = ((uint16_t)val * (255U - ((uint16_t)sat * (255U - remainder)) / 255U)) / 255U;

    switch (region) {
    case 0U: c.r = val; c.g = t;   c.b = p; break;
    case 1U: c.r = q;   c.g = val; c.b = p; break;
    case 2U: c.r = p;   c.g = val; c.b = t; break;
    case 3U: c.r = p;   c.g = q;   c.b = val; break;
    case 4U: c.r = t;   c.g = p;   c.b = val; break;
    default: c.r = val; c.g = p;   c.b = q; break;
    }

    return c;
}

static RGBLED_ColorTypeDef RGB_Wheel(uint8_t pos)
{
    return HSV_to_RGB(((uint16_t)pos * 360U) / 256U, 255U, 255U);
}

void StartRgbTask(void *argument)
{
    uint8_t hue = 0U;
    uint8_t brightness = 8U;
    int8_t breath_step = 2;
    uint8_t r, g, b;
    RGBLED_ColorTypeDef color;
    uint32_t stall_tick;
    const uint32_t stall_timeout = 200U;

    DBG_PRINT("RGBLED rainbow breath task started.\r\n");

    for (;;) {
        color = RGB_Wheel(hue);
        r = (uint8_t)(((uint32_t)color.r * brightness) / 255U);
        g = (uint8_t)(((uint32_t)color.g * brightness) / 255U);
        b = (uint8_t)(((uint32_t)color.b * brightness) / 255U);
        RGBLED_SetRGB(r, g, b);
        WS2812_Update();
        hue++;
        brightness = (uint8_t)((int16_t)brightness + breath_step);
        if (brightness >= 180U) {
            brightness = 180U;
            breath_step = -2;
        } else if (brightness <= 8U) {
            brightness = 8U;
            breath_step = 2;
        }
        osDelay(25);
    }
}

/* USER CODE END Application */
