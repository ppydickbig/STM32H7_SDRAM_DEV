#include "stdint.h"
#include "fmc.h"
#include "sdram.h"
#include <stdio.h>
#include "stm32h7xx_it.h"

volatile uint32_t write_timer=0,read_time=0;
/*
SDRAM Timing min
  SdramTiming.LoadToActiveDelay = 3;
  SdramTiming.ExitSelfRefreshDelay = 10;
  SdramTiming.SelfRefreshTime = 8;
  SdramTiming.RowCycleDelay =7;
  SdramTiming.WriteRecoveryTime = 3;
  SdramTiming.RPDelay = 2;
  SdramTiming.RCDDelay = 2;
*/
void SDRAM_Initialization_Sequence(SDRAM_HandleTypeDef *hsdram)
{
    FMC_SDRAM_CommandTypeDef Command;
    __IO uint32_t tmpmrd =0;

    /*##-1- ʱ��ʹ������ ##################################################*/
    Command.CommandMode = FMC_SDRAM_CMD_CLK_ENABLE;
    Command.CommandTarget = FMC_SDRAM_CMD_TARGET_BANK1;;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = 0;

    /* �������� */
    HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT);

    /*##-2- �����ӳ٣�����100us ##################################################*/
    HAL_Delay(1);

    /*##-3- ����SDRAMԤ������PALL(precharge all) #############################*/
    Command.CommandMode = FMC_SDRAM_CMD_PALL;
    Command.CommandTarget = FMC_SDRAM_CMD_TARGET_BANK1;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = 0;

    /* �������� */
    HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT);

    /*##-4- �Զ�ˢ������ #######################################################*/
    Command.CommandMode = FMC_SDRAM_CMD_AUTOREFRESH_MODE;
    Command.CommandTarget = FMC_SDRAM_CMD_TARGET_BANK1;
    Command.AutoRefreshNumber = 8;
    Command.ModeRegisterDefinition = 0;

    /* �������� */
    HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT);

    /*##-5- ����SDRAMģʽ�Ĵ��� ###############################################
    ͻ������4
    ˳��д��
    CAS 3
    ��������ģʽ
    ��д
    */
    tmpmrd = (uint32_t)SDRAM_MODEREG_BURST_LENGTH_4          |
                     SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL     |
                     SDRAM_MODEREG_CAS_LATENCY_3             |
                     SDRAM_MODEREG_OPERATING_MODE_STANDARD   |
                     SDRAM_MODEREG_WRITEBURST_MODE_SINGLE;

    Command.CommandMode = FMC_SDRAM_CMD_LOAD_MODE;
    Command.CommandTarget = FMC_SDRAM_CMD_TARGET_BANK1;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = tmpmrd;

    /* �������� */
    HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT);

    /*##-6- ������ˢ���� ####################################################*/
    /*
        Refresh count = 64ms / 4096 rows * 135MHz - 20 = 2089
    */
    HAL_SDRAM_ProgramRefreshRate(hsdram, 2089); 
    HAL_Delay(100);
}




// �ⲿ�������ѳ�ʼ��TIM1 (����Ϊ240MHz/24=10MHz, �Զ�����1000)
extern TIM_HandleTypeDef htim4;

void SDRAM_WriteSpeed_Test(void)
{
    uint32_t i, j=0;
    uint32_t *pBuf;
    pBuf = (uint32_t *)EXT_SDRAM_ADDR;
    tim4_count=0;
    for (i = 0; i < 1024*1024/4 ; i++)    /* �Ե����ķ�ʽд���ݵ�SDRAM���пռ� */
    {
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;	

        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;	

        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;	

        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;
        *pBuf++ = j++;	
        
    }
    write_timer=tim4_count;                  /* �ݴ�ʱ�� */
    j = 0;                              /* ��ȡУ�� */
    pBuf = (uint32_t *)EXT_SDRAM_ADDR;
    for (i = 0; i < 1024*1024*8; i++)
    {
        if(*pBuf++ != j++)
        {
            printf("SDRAM verify failed, j=%lu\r\n", j);
            return ;
        }
    }
        
    printf("SDRAM 32MB write: %lums, %luMB/s\r\n", write_timer, (EXT_SDRAM_SIZE / 1024 / 1024 * 1000) / write_timer);
}
void SDRAM_ReadSpeed_Test(void)
{
    uint32_t i;
    uint32_t *pBuf;
    volatile  uint32_t ulTemp; /* ����Ϊ__IO���ͣ���ֹ��MDK�Ż� */
    /* ���ó�ʼ��ֵ�����¿�ʼʱ�� */
    pBuf = (uint32_t *)EXT_SDRAM_ADDR;
    tim4_count=0;
    for (i = 0; i < 1024*1024/4 ; i++)    /* ��ȡSDRAM���пռ����� */
    {
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;

        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
        ulTemp = *pBuf++;
    }
    read_time=tim4_count;                    /* �ݴ�ʱ�� */
    
    printf("SDRAM 32MB read: %lums, %luMB/s\r\n\r\n", read_time, (EXT_SDRAM_SIZE / 1024 / 1024 * 1000) / read_time);
}
