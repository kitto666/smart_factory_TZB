/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : I2C.c
*@Brief    : I2C驱动源文件
*@Version  : V10
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/

/*include file ---------------------------------------------------------*/
//#include "stm32f10x.h"
#include "board.h"


/*Global variable define -----------------------------------------------*/
/* for sEE_LowLevel_DeInit(),sEE_LowLevel_Init() and sEE_LowLevel_DMAConfig() ---*/
DMA_InitTypeDef    sEEDMA_InitStructure; 
NVIC_InitTypeDef   NVIC_InitStructure;

__IO uint16  sEEAddress = 0;   
__IO uint32  sEETimeout = sEE_LONG_TIMEOUT;   
__IO uint16* sEEDataReadPointer;   
__IO uint8*  sEEDataWritePointer;  
__IO uint8   sEEDataNum;

//Function define -----------------------------------------------------
/******************************************************************************
*@函 数 名： sEE_LowLevel_Init()
*@描    述： 初始化I2C设备函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.26
*@其    他：
*@历    史： 
******************************************************************************/
void sEE_LowLevel_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure; 
        
    /* init I2C，I2C_SCL GPIO,I2C_SDA GPIO , DMA1 click --------------------*/
    RCC_APB1PeriphClockCmd(sEE_I2C_CLK, ENABLE);
    RCC_APB2PeriphClockCmd(sEE_I2C_SCL_GPIO_CLK | sEE_I2C_SDA_GPIO_CLK, ENABLE);
    RCC_AHBPeriphClockCmd(sEE_I2C_DMA_CLK, ENABLE);
    
    RCC_APB1PeriphResetCmd(sEE_I2C_CLK, ENABLE);  // Reset sEE_I2C IP     
    RCC_APB1PeriphResetCmd(sEE_I2C_CLK, DISABLE); // Release reset signal of sEE_I2C IP 

    /* I2C1 SDA and SCL configuration */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

    
    /* Configure and enable I2C DMA TX Channel interrupt -------------*/
    NVIC_InitStructure.NVIC_IRQChannel = sEE_I2C_DMA_TX_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = I2C_DMA_TX_Priority;  //抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = I2C_DMA_TX_Subpriority;   // 响应优先级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* Configure and enable I2C DMA RX Channel interrupt ------------*/
    NVIC_InitStructure.NVIC_IRQChannel = sEE_I2C_DMA_RX_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = I2C_DMA_RX_Priority;   // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = I2C_DMA_RX_Subpriority;   // 响应优先级
    NVIC_Init(&NVIC_InitStructure);  
    
    // I2C2 TX DMA Channel configuration 
	//---yws@20221008: 清除DMA channel5(I2C2_Rx), channel4(I2C2_Tx)的标志----
	DMA_ClearFlag(DMA_CHANNEL5_ISR_FLAG_MASK);   // yws@20221008:每个通道有4个标志：CTEIFX,CHTIFX,CTCIFX,CGIFX
	DMA_ClearFlag(DMA_CHANNEL4_ISR_FLAG_MASK);   // yws@20221008:每个通道有4个标志：CTEIFX,CHTIFX,CTCIFX,CGIFX
	DMA_Cmd(sEE_I2C_DMA_CHANNEL_TX,DISABLE);        // yws@20221008: 禁止DMA通道7
    DMA_Cmd(sEE_I2C_DMA_CHANNEL_RX,DISABLE);        // yws@20221008: 禁止DMA通道6	
		    
    DMA_DeInit(sEE_I2C_DMA_CHANNEL_TX);		
		sEEDMA_InitStructure.DMA_PeripheralBaseAddr = (uint32)sEE_I2C_DR_Address;
		sEEDMA_InitStructure.DMA_MemoryBaseAddr = (uint32)0;   /* This parameter will be configured durig communication */
		sEEDMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;    /* This parameter will be configured durig communication */
		sEEDMA_InitStructure.DMA_BufferSize = 0xFFFF;            /* This parameter will be configured durig communication */
		sEEDMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
		sEEDMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
		sEEDMA_InitStructure.DMA_PeripheralDataSize = DMA_MemoryDataSize_Byte;
		sEEDMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
		sEEDMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
		sEEDMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
		sEEDMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
		DMA_Init(sEE_I2C_DMA_CHANNEL_TX, &sEEDMA_InitStructure);
		
		// I2C1 RX DMA Channel configuration 
		DMA_DeInit(sEE_I2C_DMA_CHANNEL_RX);
		DMA_Init(sEE_I2C_DMA_CHANNEL_RX, &sEEDMA_InitStructure);
    
    //使能DMA通道6和7的传输完成中断----
		// DMA可以产生三种中断：(1)TCIE:允许传输完成中断；(2) HTIE:允许半传输中断；(3)TEIE:允许传输错误中断------
    DMA_ITConfig(sEE_I2C_DMA_CHANNEL_TX,DMA_IT_TC, ENABLE); 
    DMA_ITConfig(sEE_I2C_DMA_CHANNEL_RX,DMA_IT_TC, ENABLE);	   
}

/******************************************************************************
*@函 数 名： sEE_LowLevel_DMAConfig()
*@描    述： 根据传输数据的方向配置I2C的DMA传输参数
*@输    入： uint32 pBuffer: 数据存储的起始地址
*@           uint32 BufferSize: 数据量
*@           uint32 Direction: 发送or接收
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.26
*@其    他：
*@历    史： 
******************************************************************************/
void sEE_LowLevel_DMAConfig(uint32 pBuffer, uint32 BufferSize, uint32 Direction)
{ 
    /* Initialize the DMA with the new parameters ------------------*/
    if (Direction == sEE_DIRECTION_TX)
    {
        /* Configure the DMA Tx Stream with the buffer address and the buffer size */
        sEEDMA_InitStructure.DMA_MemoryBaseAddr = (uint32)pBuffer;
        sEEDMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;    
        sEEDMA_InitStructure.DMA_BufferSize = (uint32)BufferSize; 
			
        DMA_Cmd(sEE_I2C_DMA_CHANNEL_TX,DISABLE);			
        DMA_Init(sEE_I2C_DMA_CHANNEL_TX, &sEEDMA_InitStructure); 
			  DMA_Cmd(sEE_I2C_DMA_CHANNEL_TX,ENABLE);
    }
    else
    { 
        /* Configure the DMA Rx Stream with the buffer address and the buffer size */
        sEEDMA_InitStructure.DMA_MemoryBaseAddr = (uint32)pBuffer;
        sEEDMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
        sEEDMA_InitStructure.DMA_BufferSize = (uint32)BufferSize;
     
        DMA_Cmd(sEE_I2C_DMA_CHANNEL_RX,DISABLE);      
        DMA_Init(sEE_I2C_DMA_CHANNEL_RX, &sEEDMA_InitStructure);
			  DMA_Cmd(sEE_I2C_DMA_CHANNEL_RX,ENABLE);
    }
}

/******************************************************************************
*@函 数 名： sEE_Init()
*@描    述： I2C设备的初始化参数设置
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.26
*@其    他：
*@历    史： 
******************************************************************************/
void sEE_Init(void)
{ 
  I2C_InitTypeDef  I2C_InitStructure;
  
  sEE_LowLevel_Init();    // I2C的资源配置：GPIO、DMA等

  /* Enable I2C1 reset state */
  RCC_APB1PeriphResetCmd(sEE_I2C_CLK, ENABLE);
  /* Release I2C1 from reset state */
  RCC_APB1PeriphResetCmd(sEE_I2C_CLK, DISABLE);
	
  // sEE_I2C configuration -------------------------------------------------*/
  I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
  I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
  I2C_InitStructure.I2C_OwnAddress1 = I2C_SLAVE_ADDRESS7;
  I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
  I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
  I2C_InitStructure.I2C_ClockSpeed = I2C_SPEED;
  
	//使能I2C1, I2C的DMA功能等---
  I2C_Cmd(sEE_I2C, ENABLE);   //sEE_I2C Peripheral Enable 
  
  I2C_Init(sEE_I2C, &I2C_InitStructure); // Apply sEE_I2C configuration after enabling it 
  
  I2C_DMACmd(sEE_I2C, ENABLE); // Enable the sEE_I2C peripheral DMA requests 
  
  //Select the EEPROM address according to the state of E0, E1, E2 pins -----*/
  sEEAddress = sEE_HW_ADDRESS; 
}

uint32 sEE_TIMEOUT_UserCallback(void)
{
  /* Block communication and all processes */
//  while(1)
  {
      sEETimeout = sEE_LONG_TIMEOUT;
  }
//  hd_clear_watchdog();
  return sEE_FAIL;
}

/**
  * @brief  Reads a block of data from the EEPROM.
  * @param  pBuffer : pointer to the buffer that receives the data read from 
  *         the EEPROM.
  * @param  ReadAddr : EEPROM's internal address to start reading from.
  * @param  NumByteToRead : pointer to the variable holding number of bytes to 
  *         be read from the EEPROM.
  * 
  * @note The variable pointed by NumByteToRead is reset to 0 when all the 
  *              data are read from the EEPROM. Application should monitor this 
  *              variable in order know when the transfer is complete.
  * 
  * @note When number of data to be read is higher than 1, this function just 
  *       configures the communication and enable the DMA channel to transfer data.
  *       Meanwhile, the user application may perform other tasks.
  *       When number of data to be read is 1, then the DMA is not used. The byte
  *       is read in polling mode.
  * 
  * @retval sEE_OK (0) if operation is correctly performed, else return value 
  *         different from sEE_OK (0) or the timeout user callback.
  */
uint32 sEE_ReadBuffer(uint8* pBuffer, uint16 ReadAddr, uint16* NumByteToRead)
{  
    
    /* Set the pointer to the Number of data to be read. This pointer will be used 
      by the DMA Transfer Completer interrupt Handler in order to reset the 
      variable to 0. User should check on this variable in order to know if the 
      DMA transfer has been complete or not. */
    sEEDataReadPointer = NumByteToRead;

    /*!< While the bus is busy */
    sEETimeout = sEE_LONG_TIMEOUT;
    while(I2C_GetFlagStatus(sEE_I2C, I2C_FLAG_BUSY))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /*!< Send START condition */
    I2C_GenerateSTART(sEE_I2C, ENABLE);

    /*!< Test on EV5 and clear it (cleared by reading SR1 then writing to DR) */
    sEETimeout = sEE_FLAG_TIMEOUT;
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_MODE_SELECT))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /*!< Send EEPROM address for write，yws@20221018:sEEAddress在I2C初始化函数中已经赋值为从设备地址(0xA0) */
    I2C_Send7bitAddress(sEE_I2C, sEEAddress, I2C_Direction_Transmitter);

    /*!< Test on EV6 and clear it */
    sEETimeout = sEE_FLAG_TIMEOUT;
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    } 

    /*!< Send the EEPROM's internal address to read from: MSB of the address first */
    I2C_SendData(sEE_I2C, (uint8)((ReadAddr & 0xFF00) >> 8));    

    /*!< Test on EV8 and clear it */
    sEETimeout = sEE_FLAG_TIMEOUT;
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTING))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /*!< Send the EEPROM's internal address to read from: LSB of the address */
    I2C_SendData(sEE_I2C, (uint8)(ReadAddr & 0x00FF));    


    /*!< Test on EV8 and clear it */
    sEETimeout = sEE_FLAG_TIMEOUT;
    while(I2C_GetFlagStatus(sEE_I2C, I2C_FLAG_BTF) == RESET)
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /*!< Send STRAT condition a second time */  
    I2C_GenerateSTART(sEE_I2C, ENABLE);

    /*!< Test on EV5 and clear it (cleared by reading SR1 then writing to DR) */
    sEETimeout = sEE_FLAG_TIMEOUT;
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_MODE_SELECT))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    } 

    /*!< Send EEPROM address for read, yws@20221018:sEEAddress在I2C初始化函数中已经赋值为从设备地址(0xA0) */
    I2C_Send7bitAddress(sEE_I2C, sEEAddress, I2C_Direction_Receiver);  

    /* If number of data to be read is 1, then DMA couldn't be used */
    /* One Byte Master Reception procedure (POLLING) ---------------------------*/
    if ((uint16)(*NumByteToRead) < 2)
    {
        /* Wait on ADDR flag to be set (ADDR is still not cleared at this level */
        sEETimeout = sEE_FLAG_TIMEOUT;
        while(I2C_GetFlagStatus(sEE_I2C, I2C_FLAG_ADDR) == RESET)
        {
            if((sEETimeout--) == 0) 
                sEE_TIMEOUT_UserCallback();
        }     

        /*!< Disable Acknowledgment */
        I2C_AcknowledgeConfig(sEE_I2C, DISABLE);   

        /* Clear ADDR register by reading SR1 then SR2 register (SR1 has already been read) */
        (void)sEE_I2C->SR2;

        /*!< Send STOP Condition */
        I2C_GenerateSTOP(sEE_I2C, ENABLE);

        /* Wait for the byte to be received */
        sEETimeout = sEE_FLAG_TIMEOUT;
        while(I2C_GetFlagStatus(sEE_I2C, I2C_FLAG_RXNE) == RESET)
        {
            if((sEETimeout--) == 0) 
                sEE_TIMEOUT_UserCallback();
        }

        /*!< Read the byte received from the EEPROM */
        *pBuffer = I2C_ReceiveData(sEE_I2C);

        /*!< Decrement the read bytes counter */
        (uint16)(*NumByteToRead)--;        

        /* Wait to make sure that STOP control bit has been cleared */
        sEETimeout = sEE_FLAG_TIMEOUT;
        while(sEE_I2C->CR1 & I2C_CR1_STOP)
        {
            if((sEETimeout--) == 0) 
                sEE_TIMEOUT_UserCallback();
        }  

        /*!< Re-Enable Acknowledgment to be ready for another reception */
        I2C_AcknowledgeConfig(sEE_I2C, ENABLE);    
    }
    else/* More than one Byte Master Reception procedure (DMA) -----------------*/
    {
        /*!< Test on EV6 and clear it */
        sEETimeout = sEE_FLAG_TIMEOUT;
        while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED))
        {
            if((sEETimeout--) == 0) 
                sEE_TIMEOUT_UserCallback();
        }  

        /* Configure the DMA Rx Channel with the buffer address and the buffer size */
        sEE_LowLevel_DMAConfig((uint32)pBuffer, (uint16)(*NumByteToRead), sEE_DIRECTION_RX);

        /* Inform the DMA that the next End Of Transfer Signal will be the last one */
        I2C_DMALastTransferCmd(sEE_I2C, ENABLE); 

        /* Enable the DMA Rx Channel */
        DMA_Cmd(sEE_I2C_DMA_CHANNEL_RX, ENABLE);    
    }

    /* If all operations OK, return sEE_OK (0) */
    return sEE_OK;
}

/**
  * @brief  Writes more than one byte to the EEPROM with a single WRITE cycle.
  *
  * @note   The number of bytes (combined to write start address) must not 
  *         cross the EEPROM page boundary. This function can only write into
  *         the boundaries of an EEPROM page.
  *         This function doesn't check on boundaries condition (in this driver 
  *         the function sEE_WriteBuffer() which calls sEE_WritePage() is 
  *         responsible of checking on Page boundaries).
  * 
  * @param  pBuffer : pointer to the buffer containing the data to be written to 
  *         the EEPROM.
  * @param  WriteAddr : EEPROM's internal address to write to.
  * @param  NumByteToWrite : pointer to the variable holding number of bytes to 
  *         be written into the EEPROM. 
  * 
  *        @note The variable pointed by NumByteToWrite is reset to 0 when all the 
  *              data are written to the EEPROM. Application should monitor this 
  *              variable in order know when the transfer is complete.
  * 
  * @note This function just configure the communication and enable the DMA 
  *       channel to transfer data. Meanwhile, the user application may perform 
  *       other tasks in parallel.
  * 
  * @retval sEE_OK (0) if operation is correctly performed, else return value 
  *         different from sEE_OK (0) or the timeout user callback.
  */
uint32 sEE_WritePage(uint8* pBuffer, uint16 WriteAddr, uint8* NumByteToWrite)
{ 
    /* Set the pointer to the Number of data to be written. This pointer will be used 
      by the DMA Transfer Completer interrupt Handler in order to reset the 
      variable to 0. User should check on this variable in order to know if the 
      DMA transfer has been complete or not. */
    sEEDataWritePointer = NumByteToWrite;  

    /*!< While the bus is busy */
    sEETimeout = sEE_LONG_TIMEOUT;
    while(I2C_GetFlagStatus(sEE_I2C, I2C_FLAG_BUSY))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /*!< Send START condition */
    I2C_GenerateSTART(sEE_I2C, ENABLE);

    /*!< Test on EV5 and clear it */
    sEETimeout = sEE_FLAG_TIMEOUT;
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_MODE_SELECT))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /*!< Send EEPROM address for write */
    sEETimeout = sEE_FLAG_TIMEOUT;
    I2C_Send7bitAddress(sEE_I2C, sEEAddress, I2C_Direction_Transmitter);

    /*!< Test on EV6 and clear it */
    sEETimeout = sEE_FLAG_TIMEOUT;
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /*!< Send the EEPROM's internal address to write to : MSB of the address first */
    I2C_SendData(sEE_I2C, (uint8)((WriteAddr & 0xFF00) >> 8));

    /*!< Test on EV8 and clear it */
    sEETimeout = sEE_FLAG_TIMEOUT;  
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTING))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }  

    /*!< Send the EEPROM's internal address to write to : LSB of the address */
    I2C_SendData(sEE_I2C, (uint8)(WriteAddr & 0x00FF));


    /*!< Test on EV8 and clear it */
    sEETimeout = sEE_FLAG_TIMEOUT; 
    while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTING))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }  

    /* Configure the DMA Tx Channel with the buffer address and the buffer size */
    sEE_LowLevel_DMAConfig((uint32)pBuffer, (uint8)(*NumByteToWrite), sEE_DIRECTION_TX);

    /* Enable the DMA Tx Channel */
    DMA_Cmd(sEE_I2C_DMA_CHANNEL_TX, ENABLE);

    /* If all operations OK, return sEE_OK (0) */
    return sEE_OK;
}

/**
  * @brief  Writes buffer of data to the I2C EEPROM.
  * @param  pBuffer : pointer to the buffer  containing the data to be written 
  *         to the EEPROM.
  * @param  WriteAddr : EEPROM's internal address to write to.
  * @param  NumByteToWrite : number of bytes to write to the EEPROM.
  * @retval None
  */
void sEE_WriteBuffer(uint8* pBuffer, uint16 WriteAddr, uint16 NumByteToWrite)
{
    uint8_t NumOfPage = 0, NumOfSingle = 0, count = 0;
    uint16_t Addr = 0;
	
    Addr = WriteAddr % sEE_PAGESIZE;
    count = sEE_PAGESIZE - Addr;
    NumOfPage =  NumByteToWrite / sEE_PAGESIZE;
    NumOfSingle = NumByteToWrite % sEE_PAGESIZE;

    /*!< If WriteAddr is sEE_PAGESIZE aligned  */
    if(Addr == 0) 
    {
        /*!< If NumByteToWrite < sEE_PAGESIZE */
        if(NumOfPage == 0) 
        {
            /* Store the number of data to be written */
            sEEDataNum = NumOfSingle;
            /* Start writing data */
            sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum));
            /* Wait transfer through DMA to be complete */
            sEETimeout = sEE_LONG_TIMEOUT;
            while (sEEDataNum > 0)
            {
                if((sEETimeout--) == 0) 
                    sEE_TIMEOUT_UserCallback();
            }
            sEE_WaitEepromStandbyState();
        }
        /*!< If NumByteToWrite > sEE_PAGESIZE */
        else  
        {
            while(NumOfPage--)
            {
                /* Store the number of data to be written */
                sEEDataNum = sEE_PAGESIZE;        
                sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum)); 
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }      
                sEE_WaitEepromStandbyState();
                WriteAddr +=  sEE_PAGESIZE;
                pBuffer += sEE_PAGESIZE;
            }

            if(NumOfSingle!=0)
            {
                /* Store the number of data to be written */
                sEEDataNum = NumOfSingle;          
                sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum));
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }    
                sEE_WaitEepromStandbyState();
            }
        }  // End of if(NumOfPage == 0) 
    }
    /*!< If WriteAddr is not sEE_PAGESIZE aligned  */
    else 
    {
        /*!< If NumByteToWrite < sEE_PAGESIZE */
        if(NumOfPage== 0) 
        {
            /*!< If the number of data to be written is more than the remaining space 
            in the current page: */
            if (NumByteToWrite > count)
            {
                /* Store the number of data to be written */
                sEEDataNum = count;        
                /*!< Write the data contained in same page */
                sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum));
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }          
                sEE_WaitEepromStandbyState();      

                /* Store the number of data to be written */
                sEEDataNum = (NumByteToWrite - count);          
                /*!< Write the remaining data in the following page */
                sEE_WritePage((uint8*)(pBuffer + count), (WriteAddr + count), (uint8*)(&sEEDataNum));
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }     
                sEE_WaitEepromStandbyState();        
            }  // End of  if (NumByteToWrite > count)   
            else      
            {
                /* Store the number of data to be written */
                sEEDataNum = NumOfSingle;         
                sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum));
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }          
                sEE_WaitEepromStandbyState();        
            }     
        } // End of if(NumOfPage== 0) 
        /*!< If NumByteToWrite > sEE_PAGESIZE */
        else
        {
            NumByteToWrite -= count;
            NumOfPage =  NumByteToWrite / sEE_PAGESIZE;
            NumOfSingle = NumByteToWrite % sEE_PAGESIZE;

            if(count != 0)
            {  
                /* Store the number of data to be written */
                sEEDataNum = count;         
                sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum));
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }     
                sEE_WaitEepromStandbyState();
                WriteAddr += count;
                pBuffer += count;
            } 

            while(NumOfPage--)
            {
                /* Store the number of data to be written */
                sEEDataNum = sEE_PAGESIZE;          
                sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum));
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }        
                sEE_WaitEepromStandbyState();
                WriteAddr +=  sEE_PAGESIZE;
                pBuffer += sEE_PAGESIZE;  
            }
            if(NumOfSingle != 0)
            {
                /* Store the number of data to be written */
                sEEDataNum = NumOfSingle;           
                sEE_WritePage(pBuffer, WriteAddr, (uint8*)(&sEEDataNum)); 
                /* Wait transfer through DMA to be complete */
                sEETimeout = sEE_LONG_TIMEOUT;
                while (sEEDataNum > 0)
                {
                    if((sEETimeout--) == 0) 
                        sEE_TIMEOUT_UserCallback();
                }         
                sEE_WaitEepromStandbyState();
            }
        } // End of if(NumOfPage== 0) 
    }  // End of if(Addr == 0) 
}

/**
  * @brief  Wait for EEPROM Standby state.
  * 
  * @note  This function allows to wait and check that EEPROM has finished the 
  *        last operation. It is mostly used after Write operation: after receiving
  *        the buffer to be written, the EEPROM may need additional time to actually
  *        perform the write operation. During this time, it doesn't answer to
  *        I2C packets addressed to it. Once the write operation is complete
  *        the EEPROM responds to its address.
  * 
  * @param  None
  * @retval sEE_OK (0) if operation is correctly performed, else return value 
  *         different from sEE_OK (0) or the timeout user callback.
  */
uint32 sEE_WaitEepromStandbyState(void)      
{
    __IO uint16 tmpSR1 = 0;
    __IO uint32 sEETrials = 0;

    /*!< While the bus is busy */
    sEETimeout = sEE_LONG_TIMEOUT;
    while(I2C_GetFlagStatus(sEE_I2C, I2C_FLAG_BUSY))
    {
        if((sEETimeout--) == 0) 
            sEE_TIMEOUT_UserCallback();
    }

    /* Keep looping till the slave acknowledge his address or maximum number 
     of trials is reached (this number is defined by sEE_MAX_TRIALS_NUMBER define
     in stm322xg_eval_i2c_ee.h file) */
    while (1)
    {
        /*!< Send START condition */
        I2C_GenerateSTART(sEE_I2C, ENABLE);

        /*!< Test on EV5 and clear it */
        sEETimeout = sEE_FLAG_TIMEOUT;
        while(!I2C_CheckEvent(sEE_I2C, I2C_EVENT_MASTER_MODE_SELECT))
        {
            if((sEETimeout--) == 0) 
                sEE_TIMEOUT_UserCallback();
        }    

        /*!< Send EEPROM address for write */
        I2C_Send7bitAddress(sEE_I2C, sEEAddress, I2C_Direction_Transmitter);

        /* Wait for ADDR flag to be set (Slave acknowledged his address) */
        sEETimeout = sEE_LONG_TIMEOUT;
        do
        {     
            /* Get the current value of the SR1 register */
            tmpSR1 = sEE_I2C->SR1;

            /* Update the timeout value and exit if it reach 0 */
            if((sEETimeout--) == 0) 
                sEE_TIMEOUT_UserCallback();
        }
        /* Keep looping till the Address is acknowledged or the AF flag is 
           set (address not acknowledged at time) */
        while((tmpSR1 & (I2C_SR1_ADDR | I2C_SR1_AF)) == 0);
         
        /* Check if the ADDR flag has been set */
        if (tmpSR1 & I2C_SR1_ADDR)
        {
            /* Clear ADDR Flag by reading SR1 then SR2 registers (SR1 have already 
             been read) */
            (void)sEE_I2C->SR2;

            /*!< STOP condition */    
            I2C_GenerateSTOP(sEE_I2C, ENABLE);

            /* Exit the function */
            return sEE_OK;
        }
        else
        {
            /*!< Clear AF flag */
            I2C_ClearFlag(sEE_I2C, I2C_FLAG_AF);                  
        }

        /* Check if the maximum allowed number of trials has bee reached */
        if (sEETrials++ == sEE_MAX_TRIALS_NUMBER)
        {
            /* If the maximum number of trials has been reached, exit the function */
            sEE_TIMEOUT_UserCallback();
            return sEE_FAIL;
        }
    }
}

/**
  * @brief  This function handles the DMA Tx Channel interrupt Handler.
  * @param  None
  * @retval None
  */
//void sEE_I2C_DMA_TX_IRQHandler(void)
void sEE_I2C_DMA_Tx_irq(void)
{
    /* Check if the DMA transfer is complete */
    if(DMA_GetFlagStatus(sEE_TX_DMA_ISR_TCIF) != RESET)
    {  
        /* Disable the DMA Tx channel and Clear TC flag */  
        DMA_Cmd(sEE_I2C_DMA_CHANNEL_TX, DISABLE);
        DMA_ClearFlag(sEE_TX_DMA_ISR_TCIF);

        /*!< Wait till all data have been physically transferred on the bus */
        sEETimeout = sEE_LONG_TIMEOUT;
        while(!I2C_GetFlagStatus(sEE_I2C, I2C_FLAG_BTF))
        {
            if((sEETimeout--) == 0) 
                sEE_TIMEOUT_UserCallback();
        }

        /*!< Send STOP condition */
        I2C_GenerateSTOP(sEE_I2C, ENABLE);

        /* Reset the variable holding the number of data to be written */
        *sEEDataWritePointer = 0;  
    }
}

/**
  * @brief  This function handles the DMA Rx Channel interrupt Handler.
  * @param  None
  * @retval None
  */
//void sEE_I2C_DMA_RX_IRQHandler(void)
void sEE_I2C_DMA_Rx_irq(void)
{
    /* Check if the DMA transfer is complete */
    if(DMA_GetFlagStatus(sEE_RX_DMA_ISR_TCIF) != RESET)
    {      
        /*!< Send STOP Condition */
        I2C_GenerateSTOP(sEE_I2C, ENABLE);    

        /* Disable the DMA Rx Stream and Clear TC Flag */  
        DMA_Cmd(sEE_I2C_DMA_CHANNEL_RX, DISABLE);
        DMA_ClearFlag(sEE_RX_DMA_ISR_TCIF);

        /* Reset the variable holding the number of data to be read */
        *sEEDataReadPointer = 0;   
    }
}


/******************************************************************************
*@函 数 名： hd_I2C_HaveOperator()
*@描    述： 检查I2C是否有操作
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.26
*@其    他：
*@历    史： 
******************************************************************************/
uint8 hd_I2C_HaveOperator(void)
{
	return (sEE_WaitEepromStandbyState()==sEE_FAIL);
}

#ifdef  DEBUG_I2C
/******************************************************************************
*@函 数 名： I2C_test()
*@描    述： I2C测试函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.26
*@其    他：
*@历    史： 
******************************************************************************/
#define sEE_WRITE_ADDRESS1        0x00
#define sEE_READ_ADDRESS1         0x00
#define BUFFER_SIZE1              150
#define BUFFER_SIZE2              150
#define sEE_WRITE_ADDRESS2       (sEE_WRITE_ADDRESS1 + BUFFER_SIZE1)
#define sEE_READ_ADDRESS2        (sEE_READ_ADDRESS1 + BUFFER_SIZE1)
void  I2C_test(void)
{
    static uint8 Tx1_Buffer[BUFFER_SIZE1] = "SZW-STM32F40xx I2C buffer 1 transfer";
    static uint8 Tx2_Buffer[BUFFER_SIZE2] = "SZW-STM32F40xx I2C buffer 2 transfer";
    uint8 Rx1_Buffer[BUFFER_SIZE1], Rx2_Buffer[BUFFER_SIZE2];
    volatile uint16 NumDataRead = 0;
    volatile int8  TransferStatus1 = FALSE, TransferStatus2 = FALSE;
     static uint16  count=0;

	Tx1_Buffer[count-1] = count;
	Tx2_Buffer[count-1] = count;
	count = (count+1)%BUFFER_SIZE1+1;//(BUFFER_SIZE1-1);
	 
    
    /* First write in the memory followed by a read of the written data --------*/
    /* Write on I2C EEPROM from sEE_WRITE_ADDRESS1 */
    sEE_WriteBuffer(Tx1_Buffer, sEE_WRITE_ADDRESS1, BUFFER_SIZE1); 

    /* Wait for EEPROM standby state */
    sEE_WaitEepromStandbyState();  

    /* Set the Number of data to be read */
    NumDataRead = count;   //BUFFER_SIZE1;

    /* Read from I2C EEPROM from sEE_READ_ADDRESS1 */
    sEE_ReadBuffer(Rx1_Buffer, sEE_READ_ADDRESS1, (uint16*)(&NumDataRead)); 

    /* 因为是DMA完成数据传输，所以这里可以完成其他任务。-------*/

    /* Wait till DMA transfer is complete (Transfer complete interrupt handler 
    resets the variable holding the number of data to be read) */
    while (NumDataRead > 0)
    {}  

    /* Check if the data written to the memory is read correctly */
    TransferStatus1 = array_cmp(Tx1_Buffer, Rx1_Buffer, BUFFER_SIZE1);
    /* TransferStatus1 = TRUE, if the transmitted and received data 
     to/from the EEPROM are the same */
    /* TransferStatus1 = FALSE, if the transmitted and received data 
     to/from the EEPROM are different */

//    if (TransferStatus1 == TRUE)
//    {
//        USART_SEND_STRING("The result of two arrays cmp is : true\n");
//    }
//    else
//    {
//        USART_SEND_STRING("The result of two arrays cmp is : false\n");
//    }  

    /* Second write in the memory followed by a read of the written data -------*/
    /* Write on I2C EEPROM from sEE_WRITE_ADDRESS2 */
    sEE_WriteBuffer(Tx2_Buffer, sEE_WRITE_ADDRESS2, BUFFER_SIZE2); 

    /* Wait for EEPROM standby state */
    sEE_WaitEepromStandbyState();  

    /* Set the Number of data to be read */
    NumDataRead = count; //BUFFER_SIZE2;  

    /* Read from I2C EEPROM from sEE_READ_ADDRESS2 */
    sEE_ReadBuffer(Rx2_Buffer, sEE_READ_ADDRESS2, (uint16_t *)(&NumDataRead));

    /* 因为是DMA完成数据传输，所以这里可以完成其他任务。-------*/
    /* Wait till DMA transfer is complete (Transfer complete interrupt handler 
    resets the variable holding the number of data to be read) */
    while (NumDataRead > 0)
    {}

    /* Check if the data written to the memory is read correctly */
    TransferStatus2 = array_cmp(Tx2_Buffer, Rx2_Buffer, BUFFER_SIZE2);
    /* TransferStatus2 = TRUE, if the transmitted and received data 
     to/from the EEPROM are the same */
    /* TransferStatus2 = FALSE, if the transmitted and received data 
     to/from the EEPROM are different */
//    if (TransferStatus2 == TRUE)
//    {
//        USART_SEND_STRING("The result of two arrays cmp is : true\n");
//    }
//    else
//    {
//        USART_SEND_STRING("The result of two arrays cmp is : false\n");
//    } 
}
#endif


/* End  of I2C.c -------------------------------------------------------------*/


