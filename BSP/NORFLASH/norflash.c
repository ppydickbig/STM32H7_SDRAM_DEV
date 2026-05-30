#include "norflash.h"
#include "quadspi.h"

/* QSPI���?*/
extern QSPI_HandleTypeDef qspi_handle;
#define qspi_handle hqspi

/* XIPģʽ��ض���?*/
#define NORFLASH_XIP_BASE_ADDR  0x90000000  // XIPģʽ�ڴ�ӳ������?
#define XIP_TEST_ADDR           0x1000      // ���Ե�ַ
#define XIP_TEST_SIZE           256         // �������ݴ�С

/**
 * @brief   ��NOR Flash��״̬�Ĵ���
 * @note    NOR Flashһ����3��״̬�Ĵ���
 *          ״̬�Ĵ���1��
 *          BIT   7   6   5   4   3   2   1   0
 *               SPR  RV  TB BP2 BP1 BP0 WEL BUSY
 *          SPR��״̬�Ĵ�������λ�����WPʹ��
 *          TB��BP2��BP1��BP0��Flash����д��������
 *          WEL��дʹ������
 *          BUSY��æ���λ��?��æ��0�����У�
 *          Ĭ�ϣ�0x00
 *          ״̬�Ĵ���2��
 *          BIT   7   6   5   4   3   2   1   0
 *               SUS CMP LB3 LB2 LB1 (R)  QE SRP1
 *          ״̬�Ĵ���3��
 *          BIT   7       6    5    4   3   2   1   0
 *             HOLD/RST  DRV1 DRV0 (R) (R) WPS ADP ADS
 * @param   regno: ״̬�Ĵ��������ţ���Χ��1~3
 * @retval  ״̬�Ĵ�����ֵ
 */
static uint8_t norflash_read_sr(uint8_t regno)
{
    uint8_t byte;
    uint8_t command;
    QSPI_CommandTypeDef qspi_command_struct = {0};
    
    switch (regno)
    {
        case 1:
        {
            command = NORFLASH_ReadStatusReg1;  /* ��״̬�Ĵ���1ָ�� */
            break;
        }
        case 2:
        {
            command = NORFLASH_ReadStatusReg2;  /* ��״̬�Ĵ���2ָ�� */
            break;
        }
        case 3:
        {
            command = NORFLASH_ReadStatusReg3;  /* ��״̬�Ĵ���3ָ�� */
            break;
        }
        default:
        {
            command = NORFLASH_ReadStatusReg1;  /* Ĭ�϶�״̬�Ĵ���1ָ�� */
            break;
        }
    }
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = command;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.NbData = 1;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    HAL_QSPI_Receive(&qspi_handle, &byte, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    return byte;
}

/**
 * @brief   дNOR Flash��״̬�Ĵ���
 * @note    ״̬�Ĵ���1��
 *          BIT   7   6   5   4   3   2   1   0
 *               SPR  RV  TB BP2 BP1 BP0 WEL BUSY
 *          SPR��״̬�Ĵ�������λ�����WPʹ��
 *          TB��BP2��BP1��BP0��Flash����д��������
 *          WEL��дʹ������
 *          BUSY��æ���λ��?��æ��0�����У�
 *          Ĭ�ϣ�0x00
 *          ״̬�Ĵ���2��
 *          BIT   7   6   5   4   3   2   1   0
 *               SUS CMP LB3 LB2 LB1 (R)  QE SRP1
 *          ״̬�Ĵ���3��
 *          BIT   7       6    5    4   3   2   1   0
 *             HOLD/RST  DRV1 DRV0 (R) (R) WPS ADP ADS
 * @param   regno: ״̬�Ĵ��������ţ���Χ��1~3
 * @param   sr   : ��д��״̬�Ĵ�����ֵ
 * @retval  ��
 */
static void norflash_write_sr(uint8_t regno, uint8_t byte)
{
    uint8_t command;
    QSPI_CommandTypeDef qspi_command_struct = {0};
    
    switch (regno)
    {
        case 1:
        {
            command = NORFLASH_WriteStatusReg1; /* ��״̬�Ĵ���1ָ�� */
            break;
        }
        case 2:
        {
            command = NORFLASH_WriteStatusReg2; /* ��״̬�Ĵ���2ָ�� */
            break;
        }
        case 3:
        {
            command = NORFLASH_WriteStatusReg3; /* ��״̬�Ĵ���3ָ�� */
            break;
        }
        default:
        {
            command = NORFLASH_WriteStatusReg1; /* Ĭ�϶�״̬�Ĵ���1ָ�� */
            break;
        }
    }
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = command;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.NbData = 1;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    HAL_QSPI_Transmit(&qspi_handle, &byte, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
}

/**
 * @brief   дʹ��NOR Flash
 * @param   ��
 * @retval  ��
 */
static void norflash_write_enable(void)
{
    QSPI_CommandTypeDef qspi_command_struct = {0};
    QSPI_AutoPollingTypeDef qspi_autopolling_struct = {0};
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_WriteEnable;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_NONE;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_ReadStatusReg1;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    qspi_autopolling_struct.Match = 0x02;
    qspi_autopolling_struct.Mask = 0x02;
    qspi_autopolling_struct.Interval = 0x10;
    qspi_autopolling_struct.StatusBytesSize = 1;
    qspi_autopolling_struct.MatchMode = QSPI_MATCH_MODE_AND;
    qspi_autopolling_struct.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
    HAL_QSPI_AutoPolling(&qspi_handle, &qspi_command_struct, &qspi_autopolling_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
}

/**
 * @brief   ʹ��Quad SPI����ģʽ
 * @param   ��
 * @retval  ��
 */
static void norflash_qspi_enable(void)
{
    uint8_t stareg2;
    
    stareg2 = norflash_read_sr(2);
    if ((stareg2 & (1 << 1)) == 0)
    {
        stareg2 |= (1 << 1);
        norflash_write_enable();
        norflash_write_sr(2, stareg2);
    }
}

/**
 * @brief   ��ʼ��NOR Flash
 * @param   ��
 * @retval  ��
 */
void norflash_init(void)
{
    norflash_qspi_enable();
}


/**
 * @brief   ��NOR Flash
 * @note    ��ָ����ַ��ʼ��ȡָ�����ȵ�����
 * @param   pbuf   : ��ȡ�����ݱ���ĵ��?
 * @param   pbuf   : ָ����ʼ��ȡ�ĵ�ַ
 * @param   datalen: ָ����ȡ���ݵ��ֽ���
 * @retval  ��
 */
void norflash_read(uint8_t *pbuf, uint32_t addr, uint16_t datalen)
{
    QSPI_CommandTypeDef qspi_command_struct = {0};
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_FastReadQuadIO;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_4_LINES;
    qspi_command_struct.AddressSize = QSPI_ADDRESS_24_BITS;
    qspi_command_struct.Address = addr;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 6;
    qspi_command_struct.DataMode = QSPI_DATA_4_LINES;
    qspi_command_struct.NbData = datalen;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    HAL_QSPI_Receive(&qspi_handle, pbuf, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
}

/**
 * @brief   NOR Flashָ����ַд��ָ�����ȵ�����
 * @note    д�����ݵĳ��Ȳ��ܳ���ָ����ַ����ҳ��ʣ���ֽ���
 * @param   pbuf   : ��д�����ݵ���ʼ��ַ
 * @param   addr   : ָ����ʼд�����ݵĵ�ַ
 * @param   datalen: ָ��д�����ݵ��ֽ�������Χ��0~ָ����ַ����ҳʣ���ֽ���
 * @retval  ��
 */
static void norflash_write_page(uint8_t *pbuf, uint32_t addr, uint16_t datalen)
{
    QSPI_CommandTypeDef qspi_command_struct = {0};
    QSPI_AutoPollingTypeDef qspi_autopolling_struct = {0};
    
    norflash_write_enable();
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_PageProgram;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_1_LINE;
    qspi_command_struct.AddressSize = QSPI_ADDRESS_24_BITS;
    qspi_command_struct.Address = addr;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.NbData = datalen;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    HAL_QSPI_Transmit(&qspi_handle, pbuf, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_ReadStatusReg1;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    qspi_autopolling_struct.Match = 0x00;
    qspi_autopolling_struct.Mask = 0x01;
    qspi_autopolling_struct.Interval = 0x10;
    qspi_autopolling_struct.StatusBytesSize = 1;
    qspi_autopolling_struct.MatchMode = QSPI_MATCH_MODE_AND;
    qspi_autopolling_struct.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
    HAL_QSPI_AutoPolling(&qspi_handle, &qspi_command_struct, &qspi_autopolling_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
}

/**
 * @brief   �޼����NOR Flashָ����ַд��ָ�����ȵ�����
 * @note    ����ȷ����д�ĵ�ַ��Χ�ڵ�����ȫ��Ϊ0xFF,�����ڷ�0xFF��д������ݽ�ʧ��?
 *          �����Զ���ҳ����
 *          ��ָ����ַ��ʼд��ָ�����ȵ����ݣ�����Ҫȷ����ַ��Խ��
 * @param   pbuf   : ��д�����ݵ���ʼ��ַ
 * @param   addr   : ָ����ʼд�����ݵĵ�ַ
 * @param   datalen: ָ��д�����ݵ��ֽ���
 * @retval  ��
 */
static void norflash_write_nocheck(uint8_t *pbuf, uint32_t addr, uint16_t datalen)
{
    uint16_t pageremain;
    
    pageremain = 256 - (addr % 256);                    /* ���㵱ǰҳʣ����ֽ���?*/
    if (datalen <= pageremain)                          /* ������256���ֽ� */
    {
        pageremain = datalen;
    }
    
    /* ��д���ֽڱ�ҳ��ʣ���ַ���ٵ�ʱ��һ����д��?
     * ��д��ֱ�ӱ�ҳ��ʣ���ַ�����ʱ����д������ҳ��ʣ���ַ��Ȼ�����ʣ�೤�Ƚ��в�ͬ����
     */
    while (1)
    {
        norflash_write_page(pbuf, addr, pageremain);    /* ��NOR Flashָ����ַд��ָ�����ȵ����� */
        
        if (datalen == pageremain)                      /* д�����?*/
        {
            break;
        }
        else                                            /* д��δ���� */
        {
            pbuf += pageremain;                         /* ƫ��pbufָ���ַpageremain����д����ֽ���?*/
            addr += pageremain;                         /* ƫ��д���ַpageremain����д����ֽ���?*/
            datalen -= pageremain;                      /* ����ʣ��д����ֽ���?*/
            if (datalen > 256)                          /* ʣ������������256��ֻ����д��һҳ���� */
            {
                pageremain = 256;
            }
            else                                        /* ʣ��������������256����һ����д�� */
            {
                pageremain = datalen;
            }
        }
    }
}

/* �������� */
static uint8_t g_norflash_buf[4096];

/**
 * @brief   дNOR Flash
 * @note    ��ָ����ַ��ʼд��ָ�����ȵ����ݣ��ú�������������
 *          NOR Flashһ���ǣ�256���ֽ�Ϊһ��Page��4096���ֽ�Ϊһ��Sector��16��SectorΪ1��Block
 *          ��������С��λΪSector
 * @param   pbuf   : ��д�����ݵ���ʼ��ַ
 * @param   addr   : ָ����ʼд�����ݵĵ�ַ
 * @param   datalen: ָ��д�����ݵ��ֽ���
 * @retval  ��
 */
void norflash_write(uint8_t *pbuf, uint32_t addr, uint16_t datalen)
{
    uint32_t secpos;
    uint16_t secoff;
    uint16_t secremain;
    uint16_t i;
    uint8_t *norflash_buf;
    
    norflash_buf = g_norflash_buf;                                      /* �������� */
    secpos = addr / 4096;                                               /* �������� */
    secoff = addr % 4096;                                               /* д����ʼ��ַ�ڵ�ǰ������ƫ���� */
    secremain = 4096 - secoff;                                          /* ���㵱����ʣ����ֽ���?*/
    if (datalen <= secremain)                                           /* ������4096���ֽ� */
    {
        secremain = datalen;
    }
    
    while (1)
    {
        norflash_read(norflash_buf, secpos * 4096, 4096);               /* ������ǰ�������������ݣ����ڲ���������ָ���д����������� */
        
        for (i=0; i<secremain; i++)                                     /* У������ */
        {
            if (norflash_buf[secoff + i] != 0xFF)                       /* д���������з�0xFF�����ݣ�����Ҫ���� */
            {
                break;
            }
        }
        
        if (i < secremain)                                              /* ��Ҫ���� */
        {
            norflash_erase_sector(secpos);                              /* ������������ */
            
            for (i=0; i<secremain; i++)                                 /* ����д������ݣ���д����������?*/
            {
                norflash_buf[i + secoff] = pbuf[i];
            }
            
            norflash_write_nocheck(norflash_buf, secpos * 4096, 4096);  /* д���������� */
        }
        else                                                            /* ����Ҫ����������ֱ��д�� */
        {
            norflash_write_nocheck(pbuf, addr, secremain);              /* ֱ��д����ʣ��Ŀռ�?*/
        }
        
        if (datalen == secremain)                                       /* д�����?*/
        {
            break;
        }
        else                                                            /* д��δ���� */
        {
            secpos++;                                                   /* ����������1 */
            secoff = 0;                                                 /* ����ƫ��λ��Ϊ0 */
            pbuf += secremain;                                          /* ƫ��pbufָ���ַsecremain����д����ֽ���?*/
            addr += secremain;                                          /* ƫ��д���ַsecremain����д����ֽ���?*/
            datalen -= secremain;                                       /* ����ʣ��д����ֽ���?*/
            if (datalen > 4096)                                         /* ʣ������������4096��ֻ����д��һ���������� */
            {
                secremain = 4096;
            }
            else                                                        /* ʣ��������������4096����һ����д�� */
            {
                secremain = datalen;
            }
        }
    }
}

/**
 * @brief   ��������NOR FlashоƬ
 * @param   ��
 * @retval  ��
 */
void norflash_erase_chip(void)
{
    QSPI_CommandTypeDef qspi_command_struct = {0};
    QSPI_AutoPollingTypeDef qspi_autopolling_struct = {0};
    
    norflash_write_enable();
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_ChipErase;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_NONE;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_ReadStatusReg1;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    qspi_autopolling_struct.Match = 0x00;
    qspi_autopolling_struct.Mask = 0x01;
    qspi_autopolling_struct.Interval = 0x10;
    qspi_autopolling_struct.StatusBytesSize = 1;
    qspi_autopolling_struct.MatchMode = QSPI_MATCH_MODE_AND;
    qspi_autopolling_struct.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
    HAL_QSPI_AutoPolling(&qspi_handle, &qspi_command_struct, &qspi_autopolling_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
}

/**
 * @brief   ����NOR Flashһ������
 * @param   saddr: ���������ţ����ֽڵ�ַ������Χ������ʵ��W25QXX����ȷ��
 * @retval  ��
 */
void norflash_erase_sector(uint32_t saddr)
{
    QSPI_CommandTypeDef qspi_command_struct = {0};
    QSPI_AutoPollingTypeDef qspi_autopolling_struct = {0};
    
    norflash_write_enable();
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_SectorErase;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_1_LINE;
    qspi_command_struct.AddressSize = QSPI_ADDRESS_24_BITS;
    qspi_command_struct.Address = saddr << 12;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_NONE;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = NORFLASH_ReadStatusReg1;
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    qspi_autopolling_struct.Match = 0x00;
    qspi_autopolling_struct.Mask = 0x01;
    qspi_autopolling_struct.Interval = 0x10;
    qspi_autopolling_struct.StatusBytesSize = 1;
    qspi_autopolling_struct.MatchMode = QSPI_MATCH_MODE_AND;
    qspi_autopolling_struct.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
    HAL_QSPI_AutoPolling(&qspi_handle, &qspi_command_struct, &qspi_autopolling_struct, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
}

#include <stdio.h>
#include <string.h>

/**
 * @brief   ���±�д�Ķ�NOR FlashоƬID����
 * @param   ��
 * @retval  оƬID��32λ������Manufacturer ID, Memory Type, Capacity��
 */
uint32_t norflash_read_id(void)
{
    uint8_t id_data[3] = {0};  // ���ڴ洢��ȡ����3�ֽ�ID
    QSPI_CommandTypeDef qspi_command_struct = {0};

    /* ����QSPI����ṹ��?*/
    qspi_command_struct.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_command_struct.Instruction = 0x9F;  // Read JEDEC IDָ��
    qspi_command_struct.AddressMode = QSPI_ADDRESS_NONE;
    qspi_command_struct.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_command_struct.DummyCycles = 0;
    qspi_command_struct.DataMode = QSPI_DATA_1_LINE;
    qspi_command_struct.NbData = 3;  // ��ȡ3���ֽڣ�Manufacturer ID, Memory Type, Capacity
    qspi_command_struct.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_command_struct.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_command_struct.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    /* �������� */
    if (HAL_QSPI_Command(&qspi_handle, &qspi_command_struct, 100) != HAL_OK)
    {
        printf("Send Read ID command failed!\r\n");
        return 0;
    }

    /* �������� */
    if (HAL_QSPI_Receive(&qspi_handle, id_data, 100) != HAL_OK)
    {
        printf("Receive ID data failed!\r\n");
        return 0;
    }

    /* ��3���ֽ���ϳ�һ��?2λID�����ֽ�Ϊ0��*/
    uint32_t full_id = (id_data[0] << 16) | (id_data[1] << 8) | id_data[2];
    return full_id;
}

/**
 * @brief   �ȴ�Flash׼������
 * @param   timeout: ��ʱʱ��
 * @retval  HAL״̬
 */
static HAL_StatusTypeDef norflash_wait_ready(uint32_t timeout)
{
    QSPI_CommandTypeDef cmd;
    QSPI_AutoPollingTypeDef autopoll;
    
    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction = 0x05;  // Read Status Register 1
    cmd.AddressMode = QSPI_ADDRESS_NONE;
    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.DummyCycles = 0;
    cmd.NbData = 1;
    cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    
    autopoll.Match = 0x00;          // �ȴ�BUSYλΪ0
    autopoll.Mask = 0x01;           // ֻ���BIT0��BUSYλ��
    autopoll.Interval = 0x10;
    autopoll.StatusBytesSize = 1;
    autopoll.MatchMode = QSPI_MATCH_MODE_AND;
    autopoll.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
    
    return HAL_QSPI_AutoPolling(&qspi_handle, &cmd, &autopoll, timeout);
}

/**
 * @brief   дʹ�ܺ���
 * @param   ��
 * @retval  HAL״̬
 */
static HAL_StatusTypeDef norflash_write_enable_enhanced(void)
{
    QSPI_CommandTypeDef cmd = {0};
    
    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction = 0x06;  // Write Enableָ��
    cmd.AddressMode = QSPI_ADDRESS_NONE;
    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DataMode = QSPI_DATA_NONE;
    cmd.DummyCycles = 0;
    cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    
    return HAL_QSPI_Command(&qspi_handle, &cmd, 100);
}

/**
 * @brief   ����QSPI����XIPģʽ
 * @param   ��
 * @retval  HAL״̬
 */
HAL_StatusTypeDef norflash_enter_xip_mode(void)
{
    QSPI_CommandTypeDef cmd = {0};
    QSPI_MemoryMappedTypeDef mem_mapped_cfg = {0};
    
    mem_mapped_cfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;
    mem_mapped_cfg.TimeOutPeriod = 0;
    
    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.Instruction = 0xEB;
    cmd.AddressMode = QSPI_ADDRESS_4_LINES;
    cmd.AddressSize = QSPI_ADDRESS_24_BITS;
    cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    cmd.DummyCycles = 6;
    cmd.DataMode = QSPI_DATA_4_LINES;
    cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    cmd.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
    
    return HAL_QSPI_MemoryMapped(&qspi_handle, &cmd, &mem_mapped_cfg);
}
/**
 * @brief   ��XIPģʽ��ȡ����
 * @param   addr: Ҫ��ȡ��Flash��ַ
 * @param   size: Ҫ��ȡ�����ݴ�С
 * @param   buffer: �洢��ȡ���ݵĻ�����
 * @retval  ��
 */
void norflash_xip_read(uint32_t addr, uint32_t size, uint8_t *buffer)
{
    volatile uint8_t *xip_ptr = (volatile uint8_t *)(NORFLASH_XIP_BASE_ADDR + addr);
    
    for (uint32_t i = 0; i < size; i++)
    {
        buffer[i] = xip_ptr[i];
    }
}

/**
 * @brief   ��֤XIPģʽ��ȡ������
 * @param   qspi_data: QSPIģʽ�¶�ȡ������
 * @param   xip_data: XIPģʽ�¶�ȡ������
 * @param   size: ���ݴ�С
 * @retval  0:����һ��, 1:���ݲ�һ��
 */
uint8_t norflash_verify_xip_data(uint8_t *qspi_data, uint8_t *xip_data, uint32_t size)
{
    for (uint32_t i = 0; i < size; i++)
    {
        if (qspi_data[i] != xip_data[i])
        {
            printf("Data mismatch at offset %lu: QSPI=0x%02X, XIP=0x%02X\r\n", 
                   i, qspi_data[i], xip_data[i]);
            return 1;
        }
    }
    return 0;
}

/**
 * @brief   QSPIģʽ�������ܲ���
 * @param   ��
 * @retval  0:�ɹ�, 1:ʧ��
 */
uint8_t norflash_qspi_comprehensive_test(void)
{
    uint8_t read_buffer[XIP_TEST_SIZE];
    uint32_t test_id;
    
    printf("\r\n=== QSPI Mode Test ===\r\n");
    
    norflash_init();
    
    test_id = norflash_read_id();
    printf("Chip ID: 0x%06lX\r\n", test_id);
    if (test_id != 0xEF4019) {
        printf("ERROR: Expected 0xEF4019, got 0x%06lX\r\n", test_id);
        return 1;
    }
    
    printf("SR1=%02X SR2=%02X SR3=%02X\r\n",
           norflash_read_sr(1), norflash_read_sr(2), norflash_read_sr(3));
    
    norflash_read(read_buffer, XIP_TEST_ADDR, XIP_TEST_SIZE);
    printf("Data @0x%06lX: ", XIP_TEST_ADDR);
    for (int i = 0; i < 16; i++) printf("%02X ", read_buffer[i]);
    printf("...\r\n");
    
    if (norflash_read_sr(2) & 0x02)
        printf("Quad Mode: ENABLED\r\n");
    else
        printf("Quad Mode: DISABLED\r\n");
    
    printf("=== QSPI Mode Test PASSED ===\r\n");
    return 0;
}

/**
 * @brief   XIPģʽ��������
 * @param   ��
 * @retval  0:�ɹ�, 1:ʧ��
 */
uint8_t norflash_xip_comprehensive_test(void)
{
    uint8_t qspi_data[XIP_TEST_SIZE];
    uint8_t xip_data[XIP_TEST_SIZE];
    
    printf("\r\n=== XIP Mode Test ===\r\n");
    
    norflash_read(qspi_data, XIP_TEST_ADDR, XIP_TEST_SIZE);
    printf("QSPI data: ");
    for (int i = 0; i < 16; i++) printf("%02X ", qspi_data[i]);
    printf("...\r\n");
    
    if (norflash_enter_xip_mode() != HAL_OK) {
        printf("ERROR: XIP mode enter failed!\r\n");
        HAL_QSPI_Abort(&qspi_handle);
        return 1;
    }
    
    norflash_xip_read(XIP_TEST_ADDR, XIP_TEST_SIZE, xip_data);
    printf("XIP  data: ");
    for (int i = 0; i < 16; i++) printf("%02X ", xip_data[i]);
    printf("...\r\n");
    
    if (norflash_verify_xip_data(qspi_data, xip_data, XIP_TEST_SIZE) != 0) {
        printf("FAILED: XIP data mismatch!\r\n");
        HAL_QSPI_Abort(&qspi_handle);
        return 1;
    }
    printf("XIP verify: PASSED\r\n");
    
    /* Performance test */
    uint32_t start = HAL_GetTick();
    for (int i = 0; i < 10; i++)
        norflash_xip_read(XIP_TEST_ADDR, XIP_TEST_SIZE, xip_data);
    printf("XIP 256B x10 read: %lums\r\n", HAL_GetTick() - start);
    
    HAL_QSPI_Abort(&qspi_handle);
    printf("=== XIP Mode Test PASSED ===\r\n");
    return 0;
}

/**
 * @brief   ������QSPI+XIP��������
 * @param   ��
 * @retval  0:�ɹ�, 1:ʧ��
 */
uint8_t norflash_complete_test_sequence(void)
{
    printf("\r\n===== NOR Flash Test Start =====\r\n");
    
    if (norflash_qspi_comprehensive_test() != 0) {
        printf("QSPI test FAILED!\r\n");
        return 1;
    }
    
    if (norflash_xip_comprehensive_test() != 0) {
        printf("XIP test FAILED!\r\n");
        return 1;
    }
    
    printf("===== NOR Flash Test PASSED =====\r\n");
    return 0;
}

