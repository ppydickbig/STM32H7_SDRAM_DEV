#include "rgbled.h"

#include "tim.h"

#define WS2812_BIT_RATE_HZ  800000UL
#define WS2812_RESET_SLOTS  80U
#define WS2812_BITS_PER_LED 24U
#define WS2812_BUFFER_LEN   (WS2812_LED_NUM * WS2812_BITS_PER_LED + WS2812_RESET_SLOTS)

extern DMA_HandleTypeDef hdma_tim3_ch2;

static RGBLED_ColorTypeDef rgbled_color;
static uint8_t rgbled_brightness = 255U;
static volatile uint8_t rgbled_busy;
static uint32_t ws2812_t0h;
static uint32_t ws2812_t1h;
static uint32_t ws2812_period;
static uint32_t ws2812_buf[WS2812_BUFFER_LEN] __attribute__((aligned(32)));

static uint32_t RGBLED_GetTim3ClockHz(void)
{
    uint32_t pclk = HAL_RCC_GetPCLK1Freq();
    uint32_t ppre = (RCC->D2CFGR & RCC_D2CFGR_D2PPRE1);

    return (ppre == RCC_D2CFGR_D2PPRE1_DIV1) ? pclk : (pclk * 2U);
}

static uint8_t RGBLED_Scale(uint8_t value)
{
    return (uint8_t)(((uint32_t)value * rgbled_brightness) / 255U);
}

static void RGBLED_BuildBuffer(void)
{
    uint32_t idx = 0;
    uint8_t r = RGBLED_Scale(rgbled_color.r);
    uint8_t g = RGBLED_Scale(rgbled_color.g);
    uint8_t b = RGBLED_Scale(rgbled_color.b);
    uint32_t grb = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;

    for (uint32_t led = 0; led < WS2812_LED_NUM; led++) {
        for (int32_t bit = 23; bit >= 0; bit--) {
            ws2812_buf[idx++] = (grb & (1UL << bit)) ? ws2812_t1h : ws2812_t0h;
        }
    }

    while (idx < WS2812_BUFFER_LEN) {
        ws2812_buf[idx++] = 0U;
    }
}

void RGBLED_Init(void)
{
    uint32_t tim_clk = RGBLED_GetTim3ClockHz();

    ws2812_period = (tim_clk / WS2812_BIT_RATE_HZ) - 1U;
    ws2812_t0h = ((ws2812_period + 1U) * 35U) / 100U;
    ws2812_t1h = ((ws2812_period + 1U) * 70U) / 100U;

    HAL_TIM_PWM_Stop_DMA(&htim3, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);

    __HAL_TIM_DISABLE(&htim3);
    htim3.Instance->PSC = 0U;
    htim3.Instance->ARR = ws2812_period;
    htim3.Instance->CCR2 = 0U;
    htim3.Instance->EGR = TIM_EGR_UG;
    HAL_GPIO_WritePin(RGB_LED_GPIO_Port, RGB_LED_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);

    __HAL_DMA_DISABLE(&hdma_tim3_ch2);
    hdma_tim3_ch2.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_tim3_ch2.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_tim3_ch2.Init.MemInc = DMA_MINC_ENABLE;
    hdma_tim3_ch2.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
    hdma_tim3_ch2.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
    hdma_tim3_ch2.Init.Mode = DMA_NORMAL;
    hdma_tim3_ch2.Init.Priority = DMA_PRIORITY_HIGH;
    hdma_tim3_ch2.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    HAL_DMA_Init(&hdma_tim3_ch2);
    __HAL_LINKDMA(&htim3, hdma[TIM_DMA_ID_CC2], hdma_tim3_ch2);

    rgbled_busy = 0U;
    RGBLED_Off();
}

void RGBLED_SetRGB(uint8_t r, uint8_t g, uint8_t b)
{
    rgbled_color.r = r;
    rgbled_color.g = g;
    rgbled_color.b = b;
}

void RGBLED_SetColor(RGBLED_ColorTypeDef color)
{
    rgbled_color = color;
}

void RGBLED_SetBrightness(uint8_t brightness)
{
    rgbled_brightness = brightness;
}

void RGBLED_Show(void)
{
    if (rgbled_busy) {
        return;
    }

    RGBLED_BuildBuffer();
    SCB_CleanDCache_by_Addr((uint32_t*)ws2812_buf, sizeof(ws2812_buf));

    rgbled_busy = 1U;
    HAL_TIM_PWM_Stop_DMA(&htim3, TIM_CHANNEL_2);
    htim3.Instance->CCR2 = 0U;
    HAL_TIM_PWM_Start_DMA(&htim3, TIM_CHANNEL_2, ws2812_buf, WS2812_BUFFER_LEN);
}

void RGBLED_ShowColor(RGBLED_ColorTypeDef color)
{
    RGBLED_SetColor(color);
    RGBLED_Show();
}

void RGBLED_Off(void)
{
    RGBLED_SetRGB(0U, 0U, 0U);
    RGBLED_Show();
}

uint8_t RGBLED_IsBusy(void)
{
    return rgbled_busy;
}

void RGBLED_ClearBusy(void)
{
    rgbled_busy = 0U;
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3) {
        HAL_TIM_PWM_Stop_DMA(&htim3, TIM_CHANNEL_2);
        htim3.Instance->CCR2 = 0U;
        rgbled_busy = 0U;
    }
}

void WS2812_Init(void)
{
    RGBLED_Init();
}

void WS2812_SetPixel(uint8_t r, uint8_t g, uint8_t b)
{
    RGBLED_SetRGB(r, g, b);
}

void WS2812_SetBrightness(uint8_t brightness)
{
    RGBLED_SetBrightness(brightness);
}

void WS2812_Update(void)
{
    RGBLED_Show();
}

void WS2812_ShowColor(RGBLED_ColorTypeDef color)
{
    RGBLED_ShowColor(color);
}

