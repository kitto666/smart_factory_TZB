/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : I2C.h
*@Brief    : I2C驱动头文件
*@Version  : V10
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/

#ifndef _I2C_H
#define _I2C_H

#include "type.h"

/*maro define ---------------------------------------------------------*/
// I2C的一些状态标志定义
/* I2C SPE mask */
//#define CR1_PE_Set              ((uint16_t)0x0001)
//#define CR1_PE_Reset            ((uint16_t)0xFFFE)

///* I2C START mask */
//#define CR1_START_Set           ((uint16_t)0x0100)
//#define CR1_START_Reset         ((uint16_t)0xFEFF)

//#define CR1_POS_Set           ((uint16_t)0x0800)
//#define CR1_POS_Reset         ((uint16_t)0xF7FF)

///* I2C STOP mask */
//#define CR1_STOP_Set            ((uint16_t)0x0200)
//#define CR1_STOP_Reset          ((uint16_t)0xFDFF)

///* I2C ACK mask */
//#define CR1_ACK_Set             ((uint16_t)0x0400)
//#define CR1_ACK_Reset           ((uint16_t)0xFBFF)

///* I2C ENARP mask */
//#define CR1_ENARP_Set           ((uint16_t)0x0010)
//#define CR1_ENARP_Reset         ((uint16_t)0xFFEF)

///* I2C NOSTRETCH mask */
//#define CR1_NOSTRETCH_Set       ((uint16_t)0x0080)
//#define CR1_NOSTRETCH_Reset     ((uint16_t)0xFF7F)

///* I2C registers Masks */
//#define CR1_CLEAR_Mask          ((uint16_t)0xFBF5)

///* I2C DMAEN mask */
//#define CR2_DMAEN_Set           ((uint16_t)0x0800)
//#define CR2_DMAEN_Reset         ((uint16_t)0xF7FF)

///* I2C LAST mask */
//#define CR2_LAST_Set            ((uint16_t)0x1000)
//#define CR2_LAST_Reset          ((uint16_t)0xEFFF)

///* I2C FREQ mask */
//#define CR2_FREQ_Reset          ((uint16_t)0xFFC0)

///* I2C ADD0 mask */
//#define OAR1_ADD0_Set           ((uint16_t)0x0001)
//#define OAR1_ADD0_Reset         ((uint16_t)0xFFFE)

///* I2C ENDUAL mask */
//#define OAR2_ENDUAL_Set         ((uint16_t)0x0001)
//#define OAR2_ENDUAL_Reset       ((uint16_t)0xFFFE)

///* I2C ADD2 mask */
//#define OAR2_ADD2_Reset         ((uint16_t)0xFF01)

///* I2C F/S mask */
//#define CCR_FS_Set              ((uint16_t)0x8000)

///* I2C CCR mask */
//#define CCR_CCR_Set             ((uint16_t)0x0FFF)

///* I2C FLAG mask */
//#define FLAG_Mask               ((uint32_t)0x00FFFFFF)

///* I2C Interrupt Enable mask */
//#define ITEN_Mask               ((uint32_t)0x07000000)


//#define I2C_IT_BUF                      ((uint16_t)0x0400)
//#define I2C_IT_EVT                      ((uint16_t)0x0200)
//#define I2C_IT_ERR                      ((uint16_t)0x0100)


// I2C资源的相关宏定义:本装置使用的是I2C1 ----------------------------------
#define sEE_I2C                          I2C2
#define sEE_I2C_CLK                      RCC_APB1Periph_I2C2
#define sEE_I2C_SCL_PIN                  GPIO_Pin_10                 /* PB.10*/
#define sEE_I2C_SCL_GPIO_PORT            GPIOB                       /* GPIOB */
#define sEE_I2C_SCL_GPIO_CLK             RCC_APB2Periph_GPIOB
#define sEE_I2C_SCL_SOURCE               GPIO_PinSource10
//#define sEE_I2C_SCL_AF                   GPIO_AF_I2C1
#define sEE_I2C_SDA_PIN                  GPIO_Pin_11                 /* PB.011*/
#define sEE_I2C_SDA_GPIO_PORT            GPIOB                       /* GPIOB */
#define sEE_I2C_SDA_GPIO_CLK             RCC_APB2Periph_GPIOB
#define sEE_I2C_SDA_SOURCE               GPIO_PinSource11
//#define sEE_I2C_SDA_AF                   GPIO_AF_I2C1
#define sEE_M24C64_32                    // CAT24WC512与M24C64_32一致，内部地址是字地址
//#define sEE_M24C02

#define sEE_I2C_DMA                      DMA1   
#define sEE_I2C_DMA_CHANNEL_TX           DMA1_Channel4    
#define sEE_I2C_DMA_CHANNEL_RX           DMA1_Channel5
#define sEE_I2C_DMA_CLK                  RCC_AHBPeriph_DMA1
#define sEE_I2C_DR_Address               ((uint32)0x40005810)
#define sEE_USE_DMA
   
#define sEE_I2C_DMA_TX_IRQn              DMA1_Channel4_IRQn
#define sEE_I2C_DMA_RX_IRQn              DMA1_Channel5_IRQn
#define sEE_I2C_DMA_TX_IRQHandler        DMA1_Channel4_IRQHandler 
#define sEE_I2C_DMA_RX_IRQHandler        DMA1_Channel5_IRQHandler   
#define sEE_I2C_DMA_PREPRIO              4   //
#define sEE_I2C_DMA_SUBPRIO              4   //   

#define sEE_TX_DMA_ISR_GIF               DMA_ISR_GIF4     // 通道全局中断标志，表示产生了TE,HT或TC事件
#define sEE_TX_DMA_ISR_TCIF              DMA_ISR_TCIF4    // 通道6传输完成标注，由硬件置位，表示产生了传输完成事件(TC)
#define sEE_TX_DMA_ISR_HTIF              DMA_ISR_HTIF4    // 通道6半传输标志，由硬件置位，表示阐述了半传输事件(HT)
#define sEE_TX_DMA_ISR_TEIF              DMA_ISR_TEIF4    // 通道6传输错误标志，表示通道发生了传输错误事件(TE)
#define sEE_RX_DMA_ISR_GIF               DMA_ISR_GIF5     // 通道全局中断标志，表示产生了TE,HT或TC事件
#define sEE_RX_DMA_ISR_TCIF              DMA_ISR_TCIF5    // 通道6传输完成标注，由硬件置位，表示产生了传输完成事件(TC)
#define sEE_RX_DMA_ISR_HTIF              DMA_ISR_HTIF5    // 通道6半传输标志，由硬件置位，表示阐述了半传输事件(HT)
#define sEE_RX_DMA_ISR_TEIF              DMA_ISR_TEIF5    // 通道6传输错误标志，表示通道发生了传输错误事件(TE)

//---yws@20221008:DMA通道中断标志定义----
#define  DMA_CHANNEL5_ISR_FLAG_MASK          0x000F0000   // 通道7的中断标志mask
#define  DMA_CHANNEL4_ISR_FLAG_MASK          0x0000F000   // 通道6的中断标志mask

// I2C数据读写的方向位定义
#define sEE_DIRECTION_TX                 0
#define sEE_DIRECTION_RX                 1 


/* --------------------------------------------------------------
 * Time constant for the delay caclulation allowing to have a millisecond 
 * incrementing counter. This value should be equal to (System Clock / 1000).
 * ie. if system clock = 120MHz then sEE_TIME_CONST should be 120. 
 *---------------------------------------------------------------*/
#define sEE_TIME_CONST                   120 
#define EEPROM_DELAYTIME 15           // 定义每次写EEPROM后等待时间


// I2C芯片信息的相关宏定义 --------------------------------------*/
#define sEE_HW_ADDRESS          0xA0      // E0 = E1 = E2 = 0 
#define I2C_SLAVE_ADDRESS7      0xA0
#define I2C_SPEED               100000    // stm32f10x可以达到400000hz, 100000    // I2C clock speed configuration (in Hz)
#define sEE_PAGESIZE            32        // 定义I2C页大小
#define sEE_FLAG_TIMEOUT        ((uint32)0x10000)  //0x5000
#define sEE_LONG_TIMEOUT        ((uint32)(1000 * sEE_FLAG_TIMEOUT))
#define sEE_MAX_TRIALS_NUMBER     300     //Maximum number of trials for sEE_WaitEepromStandbyState() function 
   
/* Defintions for the state of the DMA transfer--------- */   
#define sEE_STATE_READY           0
#define sEE_STATE_BUSY            1
#define sEE_STATE_ERROR           2
   
#define sEE_OK                    0
#define sEE_FAIL                  1  

/*Function declare ----------------------------------------------------*/
void sEE_DeInit(void);
void sEE_Init(void);
uint32 sEE_ReadBuffer(uint8* pBuffer, uint16 ReadAddr, uint16* NumByteToRead);
uint32 sEE_WritePage(uint8* pBuffer, uint16 WriteAddr, uint8* NumByteToWrite);
void sEE_WriteBuffer(uint8* pBuffer, uint16 WriteAddr, uint16 NumByteToWrite);
uint32 sEE_WaitEepromStandbyState(void);
uint8 hd_I2C_HaveOperator(void);


#ifdef  DEBUG_I2C
void  I2C_test(void);
#endif

#endif
/* End of definition I2C.h --------------------------------------------*/

