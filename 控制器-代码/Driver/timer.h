/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : timer.h
*@Brief     : 定时器驱动头文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/

#ifndef _TIMER_H
#define _TIMER_H
#include "type.h"

/* Function declare -----------------------------------*/
uint32 tick_get_count(void);                      // 获取当前计数
void tick_set_count(int64 cnt);                  // 设置当前技术
void tick_test(void);

void SysTick_Init(void);                         // 系统时针配置初始化函数
void SystemTimeProc_InMsInt(void);               // 系统时间毫秒定时器处理函数


void hd_DelayMS(uint16 ms);                      // 简单毫秒延时函数
void hd_DelayUS (uint16 ulTime);                 //简单的延时函数

void timer4_ms_Init(void);                       // 定时器3的配置，产生ms中断

#endif 

/* End of definition timer.h -------------------------------------------*/


