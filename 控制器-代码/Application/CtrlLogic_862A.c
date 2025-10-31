///////////////////////////////////////////////////////////////
//	文 件 名 : CtrlLogic.c
//	文件功能 : 控制逻辑处理模块
//	作    者 : yws
//	创建时间 : 2015年10月04日
//	项目名称 : GY800A
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//   2015-10-04: YWS, 将控制开关独立了，1个开关定义1个宏，2个开关定义2个宏
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "CtrlLogic.h"
#include <string.h>
#include "soe.h"
#include "SelfChk.h"
#include "dido.h"
#include "ProtLogic.h"



///////////////////////////////////////////////////////////////
//	函 数 名 : Initial_CtrlLogic
//	函数功能 : 逻辑处理部分程序初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	时    间 : 2006年9月9日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Initial_CtrlLogic(void)
{
	memset(&Ram.ConveyorCtrlLogic, 0, sizeof(TagCtrlLogic));
	
}

void Clear_Production_Num(void)
{
     Ram.ConveyorCtrlLogic.currentProductionNum = 0;
}
// 传送带控制函数
void Control_Conveyer(void)
{
       uint8 dicheckOut;
       uint8 dicheckIn= GetDigiIn(DICONFIG_CHECK_IN);
	
	 if ((Ram.ConveyorCtrlLogic.beforeCheckInDIStatus == 0) && (dicheckIn == 1))
	 {  
	       Ram.ConveyorCtrlLogic.currentProductionNum += 1;		  
	 }
	 Ram.ConveyorCtrlLogic.beforeCheckInDIStatus = dicheckIn;
	 dicheckOut = GetDigiIn(DICONFIG_CHECK_OUT);
	if ((Ram.ConveyorCtrlLogic.beforeCheckOutDIStatus == 1)&&(dicheckOut == 0))
	{
	      Ram.ConveyorCtrlLogic.currentProductionNum -= 1;	
		if (Ram.ConveyorCtrlLogic.currentProductionNum < 0)
			Ram.ConveyorCtrlLogic.currentProductionNum = 0;
	}
	Ram.ConveyorCtrlLogic.beforeCheckOutDIStatus = dicheckOut;

     if (GetLogicSettingValue(ID_SET_CONVEYOR_CTRL_MODE) == SETVAL_AUTO)
     	{
		// 传送带运行的逻辑:
		//1、 dicheckout=0: 没有产品需要视觉检测
		//2、gCtrlLogic.currentProductionNum > 0: 
		if ((dicheckOut == 0) && (Ram.ConveyorCtrlLogic.currentProductionNum > 0))
		{
		      // 传送带运行
		     SetDigiOut(DOCONFIG_PT_PAIR1);    // 启动传送带
		}
		else
		{
		     ClearDigiOut(DOCONFIG_PT_PAIR1);   // 停止传送带
		}
     	}
	 else
	 {	 	
		 if (dicheckOut)
		 {
		      ClearDigiOut(DOCONFIG_PT_PAIR1);   // 停止传送带
		 }
		 else
		 {
		     if (Ram.ConveyorCtrlLogic.convoyer_before_status == 1)
			{
			 	// 传送带运行
		           SetDigiOut(DOCONFIG_PT_PAIR1);    // 启动传送带
		     	}
		 }
	 }
}


void Control_GrabMachineArm(void)
{
      uint8 diProduction = 0;
	 uint8 diCheckIn = 0;
	 diProduction = GetDigiIn(DICONFIG_CHECK_PRODUCTION);
	 diCheckIn = GetDigiIn(DICONFIG_CHECK_IN);

	 // 自动模式
	 if (GetLogicSettingValue(ID_SET_CONVEYOR_CTRL_MODE) == SETVAL_AUTO)
	 {
	       // 检测有物品
	       if (diProduction && !diCheckIn 
		   	&& Ram.ConveyorCtrlLogic.currentProductionNum < GetLogicSettingValue(ID_SET_CONVEYOR_PRODUCTION_NUM))
	       {
	             SetDigiOut(DOCONFIG_PT_PAIR2);
	       }
		 if (!diProduction)
		 {
		       ClearDigiOut(DOCONFIG_PT_PAIR2);
		 }
		  /*
	            if (GetSoftTimerStatus(PRODUCTION_CHECK_TIMER) == TIMER_FLAG_DISABLE)
	            {
	                  InitSoftTimer(PRODUCTION_CHECK_TIMER, 1000);  // 1S钟重新发送指令
	            }
	       }
		 else
		 {
		        CloseSoftTimer(PRODUCTION_CHECK_TIMER);
		 }
		 if (GetSoftTimerStatus(PRODUCTION_CHECK_TIMER) == TIMER_FLAG_TRIGGER)
		 {
	            SetDigiOut(DOCONFIG_PT_PAIR2);
			hd_DelayMS(50);
	       
		      ClearDigiOut(DOCONFIG_PT_PAIR2);

			CloseSoftTimer(PRODUCTION_CHECK_TIMER);
		 }
		  */
		 
	 }
	  
	 // 手动模式通过通信操控DOCONFIG_PT_PAIR2
}

void Control_ObjectDetection(void)
{
     if (GetDigiIn(DICONFIG_CHECK_OUT))
     	{
     	     SetDigiOut(DOCONFIG_PT_PAIR3);
     	}
     else
     	{
     	     ClearDigiOut(DOCONFIG_PT_PAIR3);
     	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ControlProc_InMainCycle
//	函数功能 : 主循环中控制逻辑处理模块
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	时    间 : 2005年9月9日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ControlProc_InMainCycle(void)
{
	 Control_Conveyer();                          // 控制传送带
	 Control_GrabMachineArm();              // 控制机械臂
 	 //Control_ObjectDetection();               // 控制目标检测
}






