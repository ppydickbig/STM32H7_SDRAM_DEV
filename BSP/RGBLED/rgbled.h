#ifndef __RGBLED_H
#define __RGBLED_H

#include "main.h"

#define WS2812_LED_NUM   1

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RGBLED_ColorTypeDef;

#define RGBLED_COLOR_BLACK        ((RGBLED_ColorTypeDef){  0,   0,   0})
#define RGBLED_COLOR_WHITE        ((RGBLED_ColorTypeDef){255, 255, 255})
#define RGBLED_COLOR_RED          ((RGBLED_ColorTypeDef){255,   0,   0})
#define RGBLED_COLOR_GREEN        ((RGBLED_ColorTypeDef){  0, 255,   0})
#define RGBLED_COLOR_BLUE         ((RGBLED_ColorTypeDef){  0,   0, 255})
#define RGBLED_COLOR_YELLOW       ((RGBLED_ColorTypeDef){255, 255,   0})
#define RGBLED_COLOR_CYAN         ((RGBLED_ColorTypeDef){  0, 255, 255})
#define RGBLED_COLOR_MAGENTA      ((RGBLED_ColorTypeDef){255,   0, 255})
#define RGBLED_COLOR_ORANGE       ((RGBLED_ColorTypeDef){255, 128,   0})
#define RGBLED_COLOR_AMBER        ((RGBLED_ColorTypeDef){255, 191,   0})
#define RGBLED_COLOR_GOLD         ((RGBLED_ColorTypeDef){255, 215,   0})
#define RGBLED_COLOR_LIME         ((RGBLED_ColorTypeDef){128, 255,   0})
#define RGBLED_COLOR_MINT         ((RGBLED_ColorTypeDef){  0, 255, 128})
#define RGBLED_COLOR_TEAL         ((RGBLED_ColorTypeDef){  0, 128, 128})
#define RGBLED_COLOR_SKY          ((RGBLED_ColorTypeDef){  0, 128, 255})
#define RGBLED_COLOR_NAVY         ((RGBLED_ColorTypeDef){  0,   0, 128})
#define RGBLED_COLOR_PURPLE       ((RGBLED_ColorTypeDef){128,   0, 255})
#define RGBLED_COLOR_VIOLET       ((RGBLED_ColorTypeDef){128,   0, 128})
#define RGBLED_COLOR_PINK         ((RGBLED_ColorTypeDef){255,  64, 128})
#define RGBLED_COLOR_ROSE         ((RGBLED_ColorTypeDef){255,   0,  64})
#define RGBLED_COLOR_BROWN        ((RGBLED_ColorTypeDef){120,  60,   0})
#define RGBLED_COLOR_WARM_WHITE   ((RGBLED_ColorTypeDef){255, 180, 100})
#define RGBLED_COLOR_COOL_WHITE   ((RGBLED_ColorTypeDef){180, 220, 255})
#define RGBLED_COLOR_DIM_WHITE    ((RGBLED_ColorTypeDef){ 64,  64,  64})

#define WS2812_COLOR_BLACK        RGBLED_COLOR_BLACK
#define WS2812_COLOR_WHITE        RGBLED_COLOR_WHITE
#define WS2812_COLOR_RED          RGBLED_COLOR_RED
#define WS2812_COLOR_GREEN        RGBLED_COLOR_GREEN
#define WS2812_COLOR_BLUE         RGBLED_COLOR_BLUE
#define WS2812_COLOR_YELLOW       RGBLED_COLOR_YELLOW
#define WS2812_COLOR_CYAN         RGBLED_COLOR_CYAN
#define WS2812_COLOR_MAGENTA      RGBLED_COLOR_MAGENTA
#define WS2812_COLOR_ORANGE       RGBLED_COLOR_ORANGE
#define WS2812_COLOR_AMBER        RGBLED_COLOR_AMBER
#define WS2812_COLOR_GOLD         RGBLED_COLOR_GOLD
#define WS2812_COLOR_LIME         RGBLED_COLOR_LIME
#define WS2812_COLOR_MINT         RGBLED_COLOR_MINT
#define WS2812_COLOR_TEAL         RGBLED_COLOR_TEAL
#define WS2812_COLOR_SKY          RGBLED_COLOR_SKY
#define WS2812_COLOR_NAVY         RGBLED_COLOR_NAVY
#define WS2812_COLOR_PURPLE       RGBLED_COLOR_PURPLE
#define WS2812_COLOR_VIOLET       RGBLED_COLOR_VIOLET
#define WS2812_COLOR_PINK         RGBLED_COLOR_PINK
#define WS2812_COLOR_ROSE         RGBLED_COLOR_ROSE
#define WS2812_COLOR_BROWN        RGBLED_COLOR_BROWN
#define WS2812_COLOR_WARM_WHITE   RGBLED_COLOR_WARM_WHITE
#define WS2812_COLOR_COOL_WHITE   RGBLED_COLOR_COOL_WHITE
#define WS2812_COLOR_DIM_WHITE    RGBLED_COLOR_DIM_WHITE

void RGBLED_Init(void);
void RGBLED_SetRGB(uint8_t r, uint8_t g, uint8_t b);
void RGBLED_SetColor(RGBLED_ColorTypeDef color);
void RGBLED_SetBrightness(uint8_t brightness);
void RGBLED_Show(void);
void RGBLED_ShowColor(RGBLED_ColorTypeDef color);
void RGBLED_Off(void);
uint8_t RGBLED_IsBusy(void);
void RGBLED_ClearBusy(void);

void WS2812_Init(void);
void WS2812_SetPixel(uint8_t r, uint8_t g, uint8_t b);
void WS2812_SetBrightness(uint8_t brightness);
void WS2812_Update(void);
void WS2812_ShowColor(RGBLED_ColorTypeDef color);

#endif
