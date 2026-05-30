#include "ov5640.h"
#include "i2c.h"
#include "stdio.h"
#include "OV5640CFG.h"
#include "dcmi.h"
#include "ltdc.h"
#include "usart.h"
#include "dma.h"

#define SCCB hi2c1
#if NO_SDRAM_BUFFER ==1
uint16_t Buffer0[Frame_W*Frame_H]__attribute__((section("DCMI_Buffer")));
#else
uint16_t Buffer0[Frame_W*Frame_Temp]__attribute__((at(DCMI_ADDR_0)));
uint16_t Buffer_SDRAM[Frame_W*Frame_H] __attribute__((at(Buffer_SDRAM_ADDR)));
#endif


int OV_Display_Flag=0;
uint8_t OV5640_WG(uint16_t reg,uint8_t data){
    if(HAL_I2C_Mem_Write(&SCCB,OV5640_ADDR,reg,I2C_MEMADD_SIZE_16BIT,&data,1,10)!=HAL_OK){
        return 1;
    }
    return 0;
}
uint8_t OV5640_RG(uint16_t reg){
    uint8_t data;
    if(HAL_I2C_Mem_Read(&SCCB,OV5640_ADDR,reg,I2C_MEMADD_SIZE_16BIT,&data,1,10)==HAL_OK){
        return data;
    }
    return 0;
}

void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi)
{
    __HAL_DCMI_ENABLE_IT(hdcmi, DCMI_IT_FRAME);
    if(OV_Display_Flag==1)
    {
    #if NO_SDRAM_BUFFER ==1
    LTDC_Color_Fill(Display_X,Display_Y,Display_X+Frame_W-1,Display_Y+Frame_H-1,Buffer0);
    #endif
    }
    
}
void OV5640_Init(void){
    
    HAL_DCMI_Stop(&hdcmi);
    OV5640_RESET_RESET;
    OV5640_POWER_ON;
    HAL_Delay(100);
    OV5640_RESET_SET;
    HAL_Delay(100);
    OV5640_POWER_ON;
    OV5640_WG(0X3008,0X82);	//软复位
    HAL_Delay(100);
    uint16_t id;
    id=OV5640_RG(OV5640_CHIPIDH)<<8|OV5640_RG(OV5640_CHIPIDL);
    if(id==OV5640_ID)
    printf("Read Sensor ID:0X%X\r\n",id);
    else{
    printf("OV5640 Not Found With %X\r\n",id);
    return;
    }
    HAL_Delay(10);
    for(int i=0;i<sizeof(ov5640_init_reg_tbl)/4;i++)
    {
    if(OV5640_WG(ov5640_init_reg_tbl[i][0],ov5640_init_reg_tbl[i][1])==1)
        ERROR("%d I2C Error\r\n",i);
    }
    OV5640_WG(0x3023,0x01);
    OV5640_WG(0x3820,0x41);
    OV5640_WG(0x3821,0x07);
    OV5640_RGB565_Mode();
    OV5640_OutSize_Set(0,0,Frame_W,Frame_H);
    OV5640_AF_Download_Firmware();
    INFO("OV Init finish\r\n");
    OV5640_AF_Trigger_Constant();
    OV5640_Set_Horizontal_Mirror(0);
    OV5640_Set_Vertical_Flip(0);
    __HAL_DCMI_ENABLE_IT(&hdcmi, DCMI_IT_VSYNC);
    __HAL_DCMI_ENABLE_IT(&hdcmi, DCMI_IT_FRAME);
    __HAL_DMA_ENABLE_IT((&hdcmi)->DMA_Handle,DMA_IT_TC);
    #if NO_SDRAM_BUFFER==1
    HAL_DCMI_Start_DMA(&hdcmi,DCMI_MODE_CONTINUOUS,(uint32_t)Buffer0,Frame_W*Frame_H/2);
    #else
    HAL_DCMI_Start_DMA(&hdcmi,DCMI_MODE_CONTINUOUS,(uint32_t)Buffer0,Frame_W*Frame_Temp/2);
    #endif
}
void OV_Display(void)
{
    OV_Display_Flag=1;
}
void OV_Undisplay(void)
{
    OV_Display_Flag=0;
}
void OV5640_RGB565_Mode(void)
{
    for(int i =0;i<sizeof(ov5640_rgb565_reg_tbl)/4;i++){
    OV5640_WG(ov5640_rgb565_reg_tbl[i][0],ov5640_rgb565_reg_tbl[i][1]);
    }
}
void OV5640_OutSize_Set(uint16_t offx,uint16_t offy,uint16_t width,uint16_t height)
{
    OV5640_WG(0X3212,0X03);
    OV5640_WG(0x3808,width>>8);
    OV5640_WG(0x3809,width&0xff);
    OV5640_WG(0x380a,height>>8);
    OV5640_WG(0x380b,height&0xff);
    OV5640_WG(0x3810,offx>>8);
    OV5640_WG(0x3811,offx&0xff);
    OV5640_WG(0x3812,offy>>8);
    OV5640_WG(0x3813,offy&0xff);
    OV5640_WG(0X3212,0X13);
    OV5640_WG(0X3212,0Xa3);
}
void OV5640_AF_Trigger_Constant(void)//持续对焦
{
    OV5640_WG(0x3022,0x04);
}
void OV5640_AF_Release(void)//取消持续对焦
{
    OV5640_WG(OV5640_AF_CMD_MAIN,0x08);
}
void OV5640_AF_Trigger_Single(void)//但此对焦
{
    OV5640_WG(OV5640_AF_CMD_MAIN,0x03);
}
void OV5640_AF_Download_Firmware(void)
{ 
    uint8_t  AF_Status = 0;		// 对焦状态
    uint16_t i = 0; 				// 计数变量
    uint16_t OV5640_MCU_Addr = 0x8000;	// OV5640 MCU 存储器的起始地址为 0x8000，大小为4KB
    OV5640_WG(0x3000, 0x20);// Bit[5]，复位MCU，写入固件之前，需要执行此操作
    HAL_I2C_Mem_Write(&SCCB,OV5640_ADDR,OV5640_MCU_Addr,I2C_MEMADD_SIZE_16BIT,(uint8_t *)OV5640_AF_Firmware,sizeof(OV5640_AF_Firmware),1000);
    OV5640_WG(0x3000,0x00);  // Bit[5]，写入完毕，写0使能MCU
    for(i=0;i<100;i++)	
    {
        AF_Status = OV5640_RG(OV5640_AF_FW_STATUS);	// 读取状态寄存器
        if( AF_Status == 0x7E)
        {
            printf("AF Framewire Init\r\n");	
        }
        if( AF_Status == 0x70)	// 释放马达，镜头回到初始（对焦为无穷远处）位置，意味着固件写入成功
        {
            printf("AF Framewire Init Success\r\n");
            return;
        }
    }
    // 尝试100次读取之后，还是没有读到0x70状态，说明固件没写入成功	
    printf("AF Framewire Init Fail\r\n");	
}



/***************************************************************************************************************************************
*	函 数 名: OV5640_Set_Brightness
*
*	入口参数:  Brightness - 亮度，可设置为9个等级：4，3，2，1，0，-1，-2，-3，-4   ，数字越大亮度越高                
*
*	说    明: 1. 直接使用OV5640手册给出的代码
*            2. 亮度越高，画面就越明亮，但是会变模糊一些
*				 2. 亮度太低，噪点会增多
*
*****************************************************************************************************************************************/
void OV5640_Set_Brightness(int8_t Brightness)
{
    Brightness = Brightness+4;
    OV5640_WG(OV5640_GroupAccess,0X03);  	// 开始 group 3 的配置

    OV5640_WG( 0x5587, OV5640_Brightness_Config[Brightness][0]);	
    OV5640_WG( 0x5588, OV5640_Brightness_Config[Brightness][1]);

    OV5640_WG(OV5640_GroupAccess,0X13);		// 结束配置
    OV5640_WG(OV5640_GroupAccess,0Xa3);		// 启用设置	
}

/***************************************************************************************************************************************
*	函 数 名: OV5640_Set_Contrast
*
*	入口参数: Contrast - 对比度，可设置为7个等级：3，2，1，0，-1，-2 ，-3                  
*
*	说    明: 1. 直接使用OV5640手册给出的代码
*            2. 对比度越高，画面越清晰，黑白越加分明
*
*****************************************************************************************************************************************/
void OV5640_Set_Contrast(int8_t Contrast)
{
    Contrast = Contrast+3;
    OV5640_WG(OV5640_GroupAccess,0X03);  	// 开始 group 3 的配置

    OV5640_WG( 0x5586, OV5640_Contrast_Config[Contrast][0]);	
    OV5640_WG( 0x5585, OV5640_Contrast_Config[Contrast][1]);

    OV5640_WG(OV5640_GroupAccess,0X13);		// 结束配置
    OV5640_WG(OV5640_GroupAccess,0Xa3);		// 启用设置	
}
/***************************************************************************************************************************************
*	函 数 名: OV5640_Set_Effect
*
*	入口参数:  effect_Mode - 特效模式，可选择参数 OV5640_Effect_Normal、OV5640_Effect_Negative、
*                          OV5640_Effect_BW、OV5640_Effect_Solarize
*
*	函数功能: 用于设置OV5640的特效，正常、负片、黑白、正负片叠加模式
*
*	说    明: 这里仅列举了4个模式，更多特效模式可以参考手册进行配置
*
*****************************************************************************************************************************************/
void OV5640_Set_Effect(uint8_t effect_Mode)
{
    OV5640_WG(OV5640_GroupAccess,0X03);  	// 开始 group 3 的配置
    OV5640_WG( 0x5580, OV5640_Effect_Config[effect_Mode][0]);	
    OV5640_WG( 0x5583, OV5640_Effect_Config[effect_Mode][1]);
    OV5640_WG( 0x5584, OV5640_Effect_Config[effect_Mode][2]);	
    OV5640_WG( 0x5003, OV5640_Effect_Config[effect_Mode][3]);	
    OV5640_WG(OV5640_GroupAccess,0X13);		// 结束配置
    OV5640_WG(OV5640_GroupAccess,0Xa3);		// 启用设置		

}

void OV5640_Set_Horizontal_Mirror( int8_t ConfigState )
{
   uint8_t OV5640_Reg;  // 寄存器的值

   OV5640_Reg = OV5640_RG(OV5640_TIMING_Mirror);   // 读取寄存器值

// Bit[2:1]用于设置是否水平镜像
   if ( ConfigState == 1 )    // 如果使能镜像
   { 
      OV5640_Reg |= 0X06;  
   } 
   else                    // 取消镜像
   {
      OV5640_Reg &= 0xF9; 	
   }
   OV5640_WG(OV5640_TIMING_Mirror,OV5640_Reg);   // 写入寄存器
}

/***************************************************************************************************************************************
*	函 数 名: OV5640_Set_Vertical_Flip
*
*	入口参数:  ConfigState - 置1时，图像会垂直翻转，置0时恢复正常
*
*	函数功能: 用于设置输出的图像是否进行垂直翻转
*
*****************************************************************************************************************************************/
void OV5640_Set_Vertical_Flip( int8_t ConfigState )
{
    uint8_t OV5640_Reg;  // 寄存器的值

    OV5640_Reg = OV5640_RG(OV5640_TIMING_Flip);          // 读取寄存器值

    // Bit[2:1]用于设置是否垂直翻转
    if ( ConfigState == 1 )   
    { 
        OV5640_Reg |= 0X06;       
    } 
    else   // 取消翻转
    {
      OV5640_Reg &= 0xF9; 	
    }
    OV5640_WG(OV5640_TIMING_Flip,OV5640_Reg);   // 写入寄存器
}

