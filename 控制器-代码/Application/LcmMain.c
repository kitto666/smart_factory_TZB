#include "LmcInc.h"
#include "board.h"
#include <string.h>
#include <stdio.h>
#include "Eeprom.h"
#include "Init.h"
#include "SelfChk.h"
#include "Public.h"
#include "Simple.h"
#include "ProtLogic.h"
#include "CtrlLogic.h"
#include "MsgStruct.h"
#include "soe.h"

#include "DispInterface.h"

static uint16 uCoolOrHot;		//装置上电状态检查



//装置初始化
void Lcm_Initial(void)
{
	uint16 uCoolOrHot=CoolOrHot();		//首先判断冷热启动
	
	//硬件初步初始化
	hd_CPU_Init();
	
	//初始化硬件后需要延时一段时间
	hd_DelayMS(100);
	
	//软件初始化
	Initial_All();

	//初始化硬件后需要延时一段时间
	hd_DelayMS(100);
	
	//最后完成硬件初始化（起中断等）
	hd_Cpu_Init_after();

	//最后完成通讯初始化
	comm_Initial();
}


int  main(void)
{
	TRunSOE run_soe;

	//LCM 装置初始化
	Lcm_Initial();
	
#ifdef _DISP_CPU
	//显示操作部分初始化
	Initial_Disp();
#endif
	//装置刚刚上电，等待一段时间再进入主循环
	ClearMs(ONE_MSTIMER);
	while(GetMs(ONE_MSTIMER)<100)	//上电等待100ms
	{
		//主要等待AD采样稳定
		DoEvent();
	}
	
	//重新初始化状态切换标志
	SetDeviceStatusChange(0);

/*** 正常运行态循环 ***/
NORMAL_RUN:
     while(1)
	{
		//设置当前为正常运行态
		SetDeviceRunStatus(STATUS_NORMAL);
		
		//装置自检
		SelfChk_InMainCycle();
		
#ifdef HAVE_PROTECT
		//保护量计算
//		ProtMeasProc_InMainCycle();
#endif
		//计算测量量
//		CalcMeasProc_InMainCycle();
#ifdef IS_MOTOR
		//电机状态判别
//		MotorStatusProc_InMainCycle();
#endif


		//控制逻辑:控制传送带
		ControlProc_InMainCycle();


#ifdef HAVE_PROTECT
		//保护逻辑
//		if((Ram.abnormal.i & DISABLE_BLOCK_MASK)==0)		//有些异常需要闭锁保护逻辑
//		{
//			ProtLogic_InMainCycle();
//		}
#endif
		//开出，EEPROM操作，通讯处理
		DoEvent();

		//状态切换标志检查
		if(GetDeviceStatusChange()==STATUS_DEBUG)
		{
			//切换到调试态
			SetDeviceStatusChange(0);
			//生成SOE
			run_soe.time=Now();
			run_soe.type=RUN_INTO_DEBUG;
			soe_AddRunSOE(&run_soe);
			goto DEBUG_RUN;
		}
	}
	goto END;

/*** 调试态循环 ***/
DEBUG_RUN:
	L_TRACE("Into Debug Status");
	while(1)
	{
		//设置当前为调试态
		SetDeviceRunStatus(STATUS_DEBUG);
#ifdef HAVE_PROTECT		
		//保护量计算
//		ProtMeasProc_InMainCycle();
#endif
		//计算测量量
//		CalcMeasProc_InMainCycle();

		//开出，EEPROM操作，通讯处理
		DoEvent();
		
		//状态切换标志检查
		if(GetDeviceStatusChange()==STATUS_NORMAL)
		{
			//切换到正常态
			SetDeviceStatusChange(0);
			//生成SOE
			run_soe.time=Now();
			run_soe.type=RUN_OUTOF_DEBUG;
			soe_AddRunSOE(&run_soe);

			L_TRACE("OutOf Debug Status");
			goto NORMAL_RUN;
		}
	}
	
	goto END;
	
END:
	return(0);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : LcmMain
//	函数功能 : 主程序入口函数
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void LcmMain(void)
{
	uCoolOrHot=CoolOrHot();		//首先判断冷热启动
	if(uCoolOrHot!=START_HOT)
	{
		__main();	//__main中有初始化C环境变量的过程《ARM Developer Suite》
	}
	else
	{
		//test zhongwei 进入__main()
		__rt_entry();		//不进行ZI,RW变量初始化
		main();
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DoEvent
//	函数功能 : 在主循环，以及子循环中需要调用的
//	处理过程 : 置出口，开入开出，通讯，清软件狗等工作
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void DoEvent(void)
{
	int i;

	//开入
	DigitalInProc_InMainCycle();

	if(GetDeviceRunStatus()==STATUS_DEBUG)
	{
		//在调试态下开出由调试通讯报文进行控制
	}
	else
	{
		//开出
		DigitalOutProc_InMainCycle();
	}

	//灯
	LedOutProc_InMainCycle();


	
	/***测值中状态量处理****/
	Ram.CurrentMeasure.Stu.uLed=Ram.uLed;

	/***测值中信号量处理****/
	//开入信号
	Ram.CurrentMeasure.Stu.udigital_in=(Ram.udigital_in & DI_MASK);
	
	//开入信号扩展 － 预留
	//Ram.CurrentMeasure.Stu.udigital_in_ex=

	//自检
	Ram.CurrentMeasure.Stu.selfchk=Ram.abnormal.i;
	
	//自检扩展 － 预留
	//Ram.CurrentMeasure.Stu.selfchk_ex=
	
	//总信号
	Ram.CurrentMeasure.Stu.uTotalSignal=Ram.TotalSignal.i;

	//开出信号
	Ram.CurrentMeasure.Stu.udigital_out=Ram.udigital_out;

	//EEPROM写操作处理
	WriteEepromProc_InMainCycle();
	//通讯
	comm_Proc_InMainCycle();
	
	//定时保存数据
	SaveToEepromOnTiming();

#ifdef _DISP_CPU
	//显示操作部分处理
	DispProc_InMainCycle();
#endif
	//清狗
	hd_ClearWatchDog();

}


