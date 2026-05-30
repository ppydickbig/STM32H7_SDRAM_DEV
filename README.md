# STM32H7 SDRAM Development Board

STM32H743XIH6 firmware project with 32-bit SDRAM, SD card FatFS, NOR Flash QSPI, WS2812 RGB LED, OV5640 camera, and LTDC display.

## Hardware

| Component | Detail |
|-----------|--------|
| MCU | STM32H743XIH6 @ 480 MHz (Cortex-M7) |
| SDRAM | IS42S32800J 32-bit SDR SDRAM @ ~135 MHz |
| NOR Flash | QSPI with XIP support |
| SD Card | SDMMC1 4-bit, DMA mode, FatFS |
| RGB LED | WS2812 via TIM3_CH2 PWM DMA |
| Camera | OV5640 via DCMI |
| Display | LTDC 800x480 RGB565 |
| EEPROM | AT24CXX via I2C |
| Touch | GT911 via I2C |
| USB | USB OTG FS (PCD only) |

## Clock Tree

```
HSE 24 MHz -> PLL1: M=6, N=240, R=10 -> SYSCLK 480 MHz
HSE 24 MHz -> PLL2: M=4, N=90, R=2  -> FMC/SDRAM @ 270 MHz -> SDCLK/2 = 135 MHz
HSE 24 MHz -> PLL3: M=6, N=240, R=32 -> LTDC, UART, I2C, ADC clocks
```

## Project Structure

```
Core/           CubeMX generated HAL init + app boot
BSP/
  SDRAM/        SDRAM init & speed test
  NORFLASH/     NOR Flash QSPI/XIP
  OV5640/       Camera driver
  RGBLED/       WS2812 driver (PWM DMA)
  GT911/        Touch controller
  Common/       Debug print (bare-metal & RTOS capable)
FATFS/          FatFS R0.12c + SD disk I/O (DMA)
Middlewares/    FreeRTOS 10.3.1 + FatFs
Drivers/        CMSIS + STM32H7 HAL
```

## Tasks (FreeRTOS)

| Task | Priority | Description |
|------|----------|-------------|
| defaultTask | Normal | Heap monitor, prints every 5s |
| sdTestTask | Normal | SD card raw + FatFS r/w test |
| eepromTask | Normal | AT24CXX r/w test |
| rgbTask | Normal | WS2812 rainbow breath effect |

## Key Features

- **FatFS SDIO DMA**: Multi-block reads/writes with D-Cache maintenance, up to 23 MB/s read
- **SDRAM 135 MHz**: MPU cached AXI SRAM region, ~421 MB/s write / ~207 MB/s read (cached)
- **WS2812 RGB LED**: PWM DMA via TIM3_CH2, auto-calculated timing from APB1 clock
  - 24 preset color macros: `RGBLED_COLOR_RED`, `RGBLED_COLOR_BLUE`, etc.
  - HSV color wheel for smooth rainbow transitions
  - Brightness controlled by RGB scaling
- **Debug Print**: Bare-metal / RTOS dual-mode, no RTOS dependency
  - Spin-lock protected (Cortex-M exclusive access)
  - Timestamp prefix: `[s.ms]`
- **SD Card Hot-plug**: Graceful skip when no card inserted (no `Error_Handler`)

## Build

- Toolchain: Keil MDK-ARM v5 (ARMCC v5.06)
- Device Pack: `Keil.STM32H7xx_DFP.3.1.0`
- Open `MDK-ARM/STMCubeMX.uvprojx`, rebuild all

## Usage

```c
// RGB LED
RGBLED_Init();
RGBLED_SetBrightness(128);
RGBLED_ShowColor(RGBLED_COLOR_RED);
RGBLED_ShowColor(RGBLED_COLOR_WARM_WHITE);

// Debug print (works on bare-metal and RTOS)
DBG_PRINT("Value: %d\r\n", 42);

// SD card with no-card handling
if (BSP_SD_IsDetected() != SD_PRESENT) { /* skip */ }
```

## RGB LED Color Macros

| Macro | R | G | B |
|-------|---|---|---|
| `RGBLED_COLOR_BLACK` | 0 | 0 | 0 |
| `RGBLED_COLOR_WHITE` | 255 | 255 | 255 |
| `RGBLED_COLOR_RED` | 255 | 0 | 0 |
| `RGBLED_COLOR_GREEN` | 0 | 255 | 0 |
| `RGBLED_COLOR_BLUE` | 0 | 0 | 255 |
| `RGBLED_COLOR_YELLOW` | 255 | 255 | 0 |
| `RGBLED_COLOR_CYAN` | 0 | 255 | 255 |
| `RGBLED_COLOR_MAGENTA` | 255 | 0 | 255 |
| `RGBLED_COLOR_ORANGE` | 255 | 128 | 0 |
| `RGBLED_COLOR_AMBER` | 255 | 191 | 0 |
| `RGBLED_COLOR_GOLD` | 255 | 215 | 0 |
| `RGBLED_COLOR_LIME` | 128 | 255 | 0 |
| `RGBLED_COLOR_MINT` | 0 | 255 | 128 |
| `RGBLED_COLOR_TEAL` | 0 | 128 | 128 |
| `RGBLED_COLOR_SKY` | 0 | 128 | 255 |
| `RGBLED_COLOR_NAVY` | 0 | 0 | 128 |
| `RGBLED_COLOR_PURPLE` | 128 | 0 | 255 |
| `RGBLED_COLOR_VIOLET` | 128 | 0 | 128 |
| `RGBLED_COLOR_PINK` | 255 | 64 | 128 |
| `RGBLED_COLOR_ROSE` | 255 | 0 | 64 |
| `RGBLED_COLOR_BROWN` | 120 | 60 | 0 |
| `RGBLED_COLOR_WARM_WHITE` | 255 | 180 | 100 |
| `RGBLED_COLOR_COOL_WHITE` | 180 | 220 | 255 |
| `RGBLED_COLOR_DIM_WHITE` | 64 | 64 | 64 |

## Benchmarks

```
32MB SDRAM write  : 76ms,  421 MB/s
32MB SDRAM read   : 155ms, 207 MB/s
FATFS SD write 2MB: 126ms, 15.87 MB/s
FATFS SD read  2MB:  86ms, 23.26 MB/s
NOR Flash QSPI    : PASSED
NOR Flash XIP     : PASSED (0ms for 256B x10)
```
