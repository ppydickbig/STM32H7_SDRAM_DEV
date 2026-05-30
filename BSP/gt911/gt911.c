#include "gt911.h"
#include <stdio.h>
#include "string.h" 
#include "main.h"

extern I2C_HandleTypeDef hi2c4;
TS_StateTypeDef TS_DATA;
//写寄存器
static void GT911_WR_Reg_One_byte(uint16_t reg,uint8_t data)
{
	uint8_t temp[3]={0};
	temp[0]=reg>>8;
	temp[1]=reg&0xff;
	temp[2]=data;
	if(HAL_I2C_Master_Transmit(&hi2c4,GT_CMD_WR,temp,3,0xff)!=HAL_OK)
	{
    //printf("write reg one byte error\r\n");
	}
}

//从GT911读出一次数据
static void GT911_RD_Reg(uint16_t reg,uint8_t *buf,uint8_t len)
{
    uint8_t temp[2]={0};
    temp[1]=reg&0xff;
    temp[0]=reg>>8;
    HAL_I2C_Mem_Read(&hi2c4,GT_CMD_WR,reg,I2C_MEMADD_SIZE_16BIT,buf,4,1000);
}

//初始化
void gt911_init(void)
{
    uint8_t temp[5]={0};
    HAL_GPIO_WritePin(TP_RST_Pin_GPIO_Port,TP_RST_Pin_Pin,GPIO_PIN_RESET);//复位
    HAL_Delay(10);
    HAL_GPIO_WritePin(TP_RST_Pin_GPIO_Port,TP_RST_Pin_Pin,GPIO_PIN_SET);//释放复位
    HAL_Delay(10);
    GT911_WR_Reg_One_byte(GT_CTRL_REG,temp[0]);//软复位GT911
    HAL_Delay(10);
}

//读取数据
void gt911_get_state(TS_StateTypeDef* state)
{
    uint8_t flag=0;
    uint8_t buf[4]={0};
    GT911_RD_Reg(GT_GSTID_REG,&flag,1);
    if(flag&0x80)//数据是否准备好
    {
        if(flag&0xf)//有数据点
        {
            GT911_RD_Reg(GT_TP1_REG,buf,4);
            state->X=(uint16_t)((buf[1]<<8)|buf[0]);
            state->Y=(uint16_t)((buf[3]<<8)|buf[2]);
            state->TouchDetected=1;
        }
        else
            state->TouchDetected=0;

        GT911_WR_Reg_One_byte(GT_GSTID_REG,0);
    }
    else
        state->TouchDetected=0;
}

