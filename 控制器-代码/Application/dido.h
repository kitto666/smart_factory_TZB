///////////////////////////////////////////////////////////////
//	文 件 名 : dido.h
//	文件功能 : 开入开出接口(MAIN)
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmDisp
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _DIDO_H
#define _DIDO_H

/*******************************************************************/
//	开入变化处理的数据存储结构
/*******************************************************************/

// 定义开入变位扫查存储结构

typedef struct 
{
	int16 MaxMs;		//计时器，不断--
	int16 UnMaxMs;		//方向计时器，不断--
	TDateTime time;
}TDiTimer;	//DI软件计时器

#define NUM_DISOE_MASK 0x0F
// 定义开入SOE变化暂存,共8个暂存
typedef struct
{
	volatile uint8 begin;
	volatile uint8 end;
	TDigitalSOE soe[NUM_DISOE_MASK+1];
}TSOETemp;

//变位检查的数据存储区域
typedef struct
{
	uint16	udi;					//开入
	uint16	udi_last;				//开入上一个状态
	uint16 uEnable;					//允许计数器，按位
	TDiTimer DiTimer[DI_MAXCOUNT];
	TSOETemp soetmp;
}TDiChange;

/*******************************************************************/
// 接口函数
/*******************************************************************/
void SetDigiOut(uint16 uDigiInID);
void ClearDigiOut(uint16 uDigiInID);
void DiChange_Initial(void);
void DiDoConfig_Initial(void);
void DiChangeProc_InMsInt(void);


/*******************************************************************/
//	开入处理与主模块的接口
//  读取开入量
/*******************************************************************/
#define GetDigiIn(uDigiInID) ((Ram.din & (1<<(uDigiInID)))>>(uDigiInID))

/*******************************************************************/
//	开出处理与主模块的接口
//  
/*******************************************************************/
//读取开出量
#define GetDigiOut(uDigiOutID) ((Ram.dout & (1<<(uDigiOutID)))>>(uDigiOutID))

/*******************************************************************/
//	根据开入定义，得到各开入位表示的意义
/*******************************************************************/
#define GetDigiInIDByBitPos(bit_pos) (Ram.Current_DiDoConfig.DiConfig[bit_pos])

/*******************************************************************/
//	根据开出定义，得到各开出位表示的意义
/*******************************************************************/
#define GetDigiOutIDByBitPos(bit_pos) (Ram.Current_DiDoConfig.DoConfig[bit_pos])

/*******************************************************************/
//	置出口的函数
/*******************************************************************/
#define do_DigitalOut(ignore) hd_SetDigitalOut(Ram.udigital_out)



/*******************************************************************/
//	置灯状态的函数
/******************************************************************/
#define do_LedOut(ignore) hd_SetLed(Ram.uLed)

//读取当前灯的状态
#define GetLed(uLedID)  ((Ram.uLed & (1<<(uLedID)))>>(uLedID))

//置灯的状态
#define SetLed(uLedID) (Ram.uLed |= 1<<(uLedID))		//点灯

#define ClearLed(uLedID) (Ram.uLed &= ~(1<<(uLedID)))	//灭灯
void TurnLed(uint16 uLedID);	//翻转灯的状态

/************************************************************************/
// 主循环中任务函数接口
/************************************************************************/
void DigitalInProc_InMainCycle(void);
void DigitalOutProc_InMainCycle(void);
void LedOutProc_InMainCycle(void);

//得到断路器当前位置
#ifdef CONTROL_OBJECT_TWO		//两台断路器
uint16 GetBreakerPosition2(void);
#endif

#ifdef CONTROL_OBJECT_THREE
uint16 GetBreakerPosition3(void);      // 第三个断路器
#endif

#ifdef CONTROL_OBJECT_ONE
uint16 GetBreakerPosition1(void);		//一台断路器
#endif

#endif

