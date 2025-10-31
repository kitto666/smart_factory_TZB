///////////////////////////////////////////////////////////////
//	文 件 名 : StructM.h
//	文件功能 : 马达控制器模块的数据结构定义
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : Include
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _STRUCT_MAIN_SUB_H
#define _STRUCT_MAIN_SUB_H

#include "config.h"
#include "DataStruct.h"
/************************************************************************/
// 定时器详细定义
/************************************************************************/
//将软件定时器分配到各功能模块
enum{
	//...
	EEPROM_TIMER,	//EEPROM写数据延时1
    GPS_TIMER,     //GPS去抖动计时器2
	ADJUST_TIMER,		//主向从定时校时计时器	3
	SWITCHOVERTIME_TIMER,		//开关合跳超时计时器4
	MOTORSTATUS_TIMER,			//电机状态判别用定时器5
	RUN_LED_TIMER,				//运行灯闪烁控制6
	NET_OVERTIME_TIMER_A,			//现场总线通讯超时计时A
	NET_OVERTIME_TIMER_B,			//现场总线通讯超时计时B
	/**保护逻辑用计时器**/
	MLINE_UOVER_I_TIMER,           // 
	MLINE_ULESS_I_TIMER,			//
	MLINE_EARTHING_I_TIMER,			//
	MLINE_PTDX_I_TIMER,	    		//
#ifdef  HAVE_CTRL_BREAK_I
	MLINE_KZHLDX_I_TIMER,			//
#endif
    MLINE_UOVER_II_TIMER,  
	MLINE_ULESS_II_TIMER,			//
	MLINE_EARTHING_II_TIMER,			//
	MLINE_PTDX_II_TIMER,	    		//
#ifdef HAVE_CTRL_BREAK_II
	MLINE_KZHLDX_II_TIMER,			//
#endif
#ifdef HAVE_DI_I_PROT
	DI_PROT_I_TIMER,			//开关量1计时器14
#endif
#ifdef HAVE_DI_II_PROT
	DI_PROT_II_TIMER,			//开关量2定时器15
#endif
#ifdef HAVE_DI_III_PROT
	DI_PROT_III_TIMER,          //开关量3定时器16
#endif
	PT_PAIR_TIMER,
		PT_SPLIT_TIMER,
	
	/*计算用计时器*/
	FOVER_TIMER,				//测频超时计时器
	FREQ_SAVE_TIMER,                 // 频率保存计时器
	/*出口保持时间计数器*/
	DO_REMOTE_TRIP_TIMER,		//遥控跳闸
	DO_REMOTE_CLOSE_TIMER,		//遥控合闸计数
	
	/* 脉冲计算用定时器 */
	EEPROM_WRITE_TIMER,			//定时保存脉冲计算结果到EEPROM定时器
	
	/* 显示操作部分用到的定时器 */
	LCD_LED_TIMER,				//液晶灯控制定时器	

	// 界面刷新函数
	DISP_REFLESH_TIMER,           

    COMMON_TIMER,               //一般定时器

      PRODUCTION_CHECK_TIMER,    //物品检测超时定时器

	/*定义可用定时器数目*/
	SOFTTIMER_NUM
};

//定义通用毫秒计数器的分配
enum{
	ONE_MSTIMER,			//通用毫米计时器
	DELAY_MSTIMER,			//延时计数器	
	ENERGY_MSTIMER,			//用于电能累计的时钟
	CONTROL_MSTIMER,		//控制逻辑用计时器
	PROTTRIP_MSTIMER,		//保护动作跳闸毫秒计时器
	/**保护逻辑用毫秒计时器**/
	HEATOVERLOAD_MSTIMER,	//过热保护热量计算时钟
	//其他
	MOTORSTARTUP_MSTIMER,	//电机启动时间计数
	MOTORRUN_MSTIMER,		//电机运行时间计数
	
	/* 显示操作部分用到的定时器 */

	/**定义毫秒计数器数目 **/
	NUM_MSTIMERS
};

/*================================================================================
==================================================================================
==	Control
==	1. 控制逻辑部分数据结构
==================================================================================
==================================================================================*/
typedef struct{
	uint8 bStartupReady;		//电机是否启动准备就绪 TRUE/FALSE,上电时检查
	uint8 CtrlCommand;			//控制命令
	uint8 type;					//控制方式
	uint8 bOperating;			//有操作正在进行
}TCtrlLogic;

/*================================================================================
==================================================================================
==	Prot
==	1. 保护逻辑部分数据结构
==================================================================================
==================================================================================*/
typedef struct{
	uint32 uProtTrip;						//记录哪种保护动作跳闸了
	uint32 uProtWarning;					//记录哪种保护动作告警了

	uint32 uProtHadEverTrip;				//记录哪种保护曾经发生过跳闸动作
	uint32 uProtHadEverWarning;				//记录哪种保护曾经有过告警

	uint16 bPTBreak;						//PT是否断线 TRUE/FALSE

	uint16 bHJSRlyEnable;					//后加速保护是否投入

	uint16 bHaveVoltageMLineFlag_I;
	uint16 bHaveVoltageMLineFlag_II;

	uint8   PTPair_type;               // PT并列类型，1---No.1情况，2---No.2情况， 0---无

 //	uint16 bHaveVoltageFlag;                //失压保护的开放标志
}TProtLogic;

#endif

