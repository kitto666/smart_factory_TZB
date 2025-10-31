/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : StructM.h
*@Brief    : 项目数据结构定义头文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/
#ifndef _STRUCT_MAIN_H
#define _STRUCT_MAIN_H

#include "config.h"
#include "DataStruct.h"
//#include "FlashInfo.h"
#include "StructM_sub.h"

#define ADJUST_TIMER_COUNT		3*60*1000		//3分钟对时一次
#define PESEND_TIMER_COUNT		60*1000			//1分钟发送一次电能信息

/************************************************************************/
// 保存ConfigFlash解析出来的一些数据
/************************************************************************/
//typedef struct{
//	uint32 nBaudRate;		//调试口波特率
//	
//	/*存储波特率地址*/
//	const uint8 * pBaudRate;
//	uint16 nBaudRateLen;
//	/*装置选配信息地址*/
//	const uint8 * pDeviceModel;
//	uint16 nDeviceModelLen;
//	/* 存储侧值信息地址 */
//	const uint8 * pMeasure;
//	uint16 nMeasureLen;
//	/* 存储描述信息地址 */
//	const uint8 * pDescString;
//	uint16 nDescStringLen;
//	/* DI配置 */
//	const uint8 * pDiConfig;
//	uint16 nDiConfigLen;
//	/* DO配置 */
//	const uint8 * pDoConfig;
//	uint16 nDoConfigLen;
//}TConfigFlashPaser;

/************************************************************************/
// 定义需要外部通讯需要传送的测值
/************************************************************************/
typedef struct{
	uint8 nCount;
	uint8 Meas[NUM_MEASURES];
}TMeasureSend;

/*******************************************************************/
//	主模块中Ram的存储结构
/*******************************************************************/
typedef struct{
	/****EEPROM映射****/
	TEeprom Eeprom;									//EEPROM在内存中的镜像
	TRtc Rtc;
	/******************/
	
	TTraceSOEQueue TraceSOEQueue;					//调试信息存储队列，等待发送到显示操作模块
	/****根据功能选配，保护的投入退出情况***/
	uint8 SettingInUse[NUM_SETTINGS];				//装置定值投入情况
	uint8 ProtInUse[MAX_PROTTYPES];					//保护投入情况

	/****软件定时器****/
	volatile TSoftTimer SoftTimer[SOFTTIMER_NUM];			//软件定时器
	volatile uint32	MsTimer[NUM_MSTIMERS];					//通用毫秒计数器
	
	/****测量值****/
	TProtMeasure ProtMeasure;						//保护逻辑用计算量
	TMeasure CurrentMeasure;						//测量计算结果
	TTotalEnergy TotalEnergy;
	/***开入开出***/
	TDIDOConfig Current_DiDoConfig;					//DiDo根据设置预处理
	volatile uint16 udigital_in;					//uint16型开入量采集原始数据，按位
	volatile TDigiIn din;							//开入解析结果
//	volatile TDigiIn dinEx;                         //扩展内部开入(内部保护投信，与保护对应)
#ifdef HAVE_CLOSE
	uint8  Close_Flag;                                //重合闸动作标志，用于闭锁重合闸
	uint8  Close_Charge_Flag;                           //重合闸充电完成标志
#endif
	uint16 udigital_out;							//uint16型开出量继电器实际状态数据，按位
	TDigiOut dout;									//开出值
	/**LED 灯**/
	uint16 uLed;
	/*****LCD刷屏标志*****/
	uint8 IsLcdFreshFlag;                              //
	/*** 系统当前时间 ****/
	TDateTime now;

	/*** 软件加载时间 ****/
	TDateTime dtLoadTime;						//软件加载时间（烧录FLASH时间）
	TDateTime dtBuildTime;						//软件编译时间

	/***装置异常情况***/
	TAbnormal abnormal;
	
	/****电机运行态/调试态切换标志*****/
	uint16 DeviceStatusChange;			//STATUS_DEBUG-切换到调试态 STATUS_NORMAL 切换到运行态

	/****电机状态*****/
	TStatus Status;
	TTotalSignal TotalSignal;			//总信号

	/**** 电机运行时间 ****/
	uint16 MotorRunDay;			//电机运行时间(天)
	uint16 MotorRunHour;		//电机运行时间(小时)	小数点后2位

	/***控制逻辑***/
	TCtrlLogic CtrlLogic;
	/***保护逻辑***/
	TProtLogic ProtLogic;
//	uint8   ProtTripFlag;                           // yws@2011-05-28, 遥跳和保护跳区分标志，1: 保护跳，0: 遥跳
//	uint8   ProtCloseFlag;                       // yws@2011-05-28, 遥合和保护合区分标志，1: 保护合，0: 遥合
	
	/***经过处理后的定值****/
	uint32 SettingsInLogic[NUM_SETTINGS];	//保护逻辑中用定值项，做了特殊的处理

	/*** 装置调试用的一些数据 ***/
	TDebugParam DebugParam;

	TagCtrlLogic    ConveyorCtrlLogic;
	
	/* 保存需要传送的测值ID */
	TMeasureSend MeasureSend;

//	int32  rcount;
//	int32  scount;
	
	/*新SOE计数*/
	uint16 nNewSoeCount[SOE_TYPECOUNT];
}TRamMain;		//2588 BYTE

#endif

