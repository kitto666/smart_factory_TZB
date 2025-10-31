/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : board.h
*@Brief     : 板级驱动程序头文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/

#ifndef  _BOARD_H
#define  _BOARD_H

#ifdef __cplusplus
extern "C"
{
#endif

/*Include file --------------------------------------------------------*/
#include  <stdio.h>
#include  <string.h>
#include "stm32f10x.h"


/* Information about project ------------------------------------------*/
/* 引入的外部头文件 -------------------------------------------------------*/
#include "type.h"
#include "DataStruct.h"
#include "Ram.h"

/* Information about Driver -------------------------------------------*/
#include "hdConst.h"
#include "drv_helper.h"
#include "gpio.h"
#include "adc.h"
#include "lcd_key_led.h"
#include "NetA_485.h"
#include "timer.h"
#include "I2C_103.h"
#include "rtc.h"
#include "frequency.h"
#include "watchdog.h"




	
/* HSE_VALUE外部晶振频率重新定义 -------------------------------------------
*  HSE_VALUE在stm32f10x.h文件中定义为25MHZ，在实际系统中需要根据使用的外部晶振重新定义该值，否则会使用默认的25M来设置系统时针频率。
*  需要在stm32f10x.h文件中修改HSE_VALUE的定义，将其定义为实际的晶振值。
* 2015-07-24: wshyao@126.com
*-------------------------------------------------------------------------*/
//===============================================================
// NIVC优先级分组级优先级定义
//---------------------------------------------------------------
#define  NIVC_PriorityGroup                2    // 优先级分组

#define  ADC_Time2_Priority                2    // 抢占优先级
#define  ADC_Time2_Subpriority          2    // 响应优先级

#define  Frequency_Time1_Priority          2    // 抢占优先级
#define  Frequency_Time1_Subpriority    2     // 响应优先级

#define  I2C_DMA_TX_Priority                             1     // 抢占优先级
#define  I2C_DMA_TX_Subpriority                      1    // 响应优先级

#define  I2C_DMA_RX_Priority                             1     // 抢占优先级
#define  I2C_DMA_RX_Subpriority                      1    // 响应优先级

#define  USART1_RX_Priority                                 2   // 抢占优先级
#define  USART1_RX_Subpriority                           3    // 响应优先级

#define   MS_Time4_Priority                                 2    // 抢占优先级
#define   MS_Time4_Subpriority                          1    // 响应优先级



/*Macro define -------------------------------------------------------*/
#define NOP   __asm{ NOP }       //定义空指令

/* 对外函数声明 ------------------------------------------------------*/
void hd_CPU_Init(void); 
void hd_Cpu_Init_after(void);


/* 引用外部全局变量声明 ----------------------------------------------*/  
extern TSimple Simple;   //采样计算数据结构,频率采样点至存放在该结构中
extern TComm Comm;     	//定义用于通讯的数据结构

/* 引用外部函数声明 --------------------------------------------------*/
extern void Reset_Handler(void);    // 冷启动复位函数

extern void SimpleProc_InADInt(int32 Data[]); // 采样数据搬运函数，将每次采样后的数据搬运到数据缓冲区。

extern uint8 GetWeekdayOfDateTime(TDateTime* time);   // 计算周几的函数
extern void SoftTimerProc_InMsInt(void);             // 软件定时器处理函数，ms计时
extern void SystemTimeProc_InMsInt(void);            // 系统毫秒计时器处理函数

extern void DiChangeProc_InMsInt(void);              // 开入变位处理函数，ms中断中处理

extern void comm_Proc_InMsInt(void);                 // 通信毫秒计时函数

extern void DispProc_InMsInt(void);                  // 液晶刷新显示毫秒计时器

extern void Freq_Track(void);                       // 频率跟踪函数，用于根据频率变化调整采样周期

extern void NetAPort_OnRecieve(void * pData, uint16 uLen); // NETA485口的数据接收函数

extern void comm_Proc_InMsInt(void);                  // 通信毫秒处理函数

#ifdef __cplusplus
}
#endif



#endif 
//======End of definition board.h ===================================

