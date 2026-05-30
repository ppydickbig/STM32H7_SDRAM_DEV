
#ifndef __OV5640_H__
#define __OV5640_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
	
#define OV5640_RESET_SET    HAL_GPIO_WritePin(DCMI_RST_GPIO_Port,DCMI_RST_Pin,GPIO_PIN_SET)
#define OV5640_RESET_RESET  HAL_GPIO_WritePin(DCMI_RST_GPIO_Port,DCMI_RST_Pin,GPIO_PIN_RESET)

#define OV5640_POWER_ON     HAL_GPIO_WritePin(DCMI_PWDN_GPIO_Port,DCMI_PWDN_Pin,GPIO_PIN_RESET)
#define OV5640_POWER_OFF    HAL_GPIO_WritePin(DCMI_PWDN_GPIO_Port,DCMI_PWDN_Pin,GPIO_PIN_SET)

#define OV5640_CHIPIDH          0x300A  	//OV5640芯片ID高字节
#define OV5640_CHIPIDL          0x300B  	//OV5640芯片ID低字节
#define OV5640_ID               0x5640  	//OV5640的芯片ID
#define OV5640_ADDR             0x78        //OV5640的IIC地址
#define	OV5640_FORMAT_CONTROL		0x4300	// 设置数据接口输出的格式
#define OV5640_FORMAT_CONTROL_MUX  0x501F	// 设置ISP的格式

#define	OV5640_JPEG_MODE_SELECT		0x4713	// JPEG模式选择，有1~6模式，用户可数据手册里的说明
#define	OV5640_JPEG_VFIFO_CTRL00 	0x4600	// 用于设置JPEG模式2是否固定输出宽度
#define	OV5640_JPEG_VFIFO_HSIZE_H	0x4602	// JPEG输出水平尺寸,高字节
#define	OV5640_JPEG_VFIFO_HSIZE_L	0x4603	// JPEG输出水平尺寸,低字节
#define	OV5640_JPEG_VFIFO_VSIZE_H	0x4604	// JPEG输出垂直尺寸,低字节
#define	OV5640_JPEG_VFIFO_VSIZE_L	0x4605	// JPEG输出垂直尺寸,低字节

#define OV5640_GroupAccess			0X3212	// 寄存器组访问
#define OV5640_TIMING_DVPHO_H		0x3808	// 输出水平尺寸,高字节
#define OV5640_TIMING_DVPHO_L		0x3809	// 输出水平尺寸,低字节
#define OV5640_TIMING_DVPVO_H		0x380A	// 输出垂直尺寸,高字节
#define OV5640_TIMING_DVPVO_L		0x380B   // 输出垂直尺寸,低字节
#define OV5640_TIMING_Flip			0x3820	// Bit[2:1]用于设置是否垂直翻转
#define OV5640_TIMING_Mirror		0x3821	// Bit[2:1]用于设置是否水平镜像

#define OV5640_AF_CMD_MAIN			0x3022	// AF 主命令
#define OV5640_AF_CMD_ACK			0x3023	// AF 命令确认
#define OV5640_AF_FW_STATUS			0x3029	// 对焦状态寄存器
#define Pixformat_RGB565        0
#define Pixformat_JPEG          1
#define Pixformat_GRAY          2


#define     NO_SDRAM_BUFFER 1

#if         NO_SDRAM_BUFFER == 1
#define     Frame_H          300
#define     Frame_W          400
#define     Display_X        220
#define     Display_Y        100
#else

#define     Frame_H              400
#define     Frame_W              550
#define     Frame_Temp           50
#define     Display_X            170
#define     Display_Y            20
#define     DCMI_ADDR_0          0X30000000
#define     Buffer_SDRAM_ADDR    0xc0100000
#endif





uint8_t OV5640_WG(uint16_t reg,uint8_t data);
uint8_t OV5640_RG(uint16_t reg);
void DCMI_Start_Buffer0(void);
void DCMI_Start_Buffer1(void);

void OV5640_Init(void);
void OV_Display(void);
void OV_Undisplay(void);
void OV5640_RGB565_Mode(void);
void OV5640_AF_Trigger_Constant(void);
void OV5640_AF_Release(void);
void OV5640_AF_Trigger_Single(void);
void OV5640_AF_Download_Firmware(void);
void OV5640_OutSize_Set(uint16_t offx,uint16_t offy,uint16_t width,uint16_t height);
void OV5640_Set_Brightness(int8_t Brightness);
void OV5640_Set_Contrast(int8_t Contrast);
void OV5640_Set_Effect(uint8_t effect_Mode);
void OV5640_Set_Vertical_Flip(int8_t ConfigState);
void OV5640_Set_Horizontal_Mirror(int8_t ConfigState);
#ifdef __cplusplus
}
#endif

#endif
