///////////////////////////////////////////////////////////////
//	文 件 名 : DispInterface.CPP
//	文件功能 : 主模块调用显示操作模块接口
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "MainInc.h"
#include "DispInc.h"
#include  "winlib.h"

#ifdef _DISP_CPU

void TurnLedOn(void)
{
	if(GetSysCfgValue(IS_SYS_SCREENSAVER)>0)
	{
		InitSoftTimer(LCD_LED_TIMER, GetSysCfgValue(IS_SYS_SCREENSAVER)*1000);
	}
	else
	{
		CloseSoftTimer(LCD_LED_TIMER);
	}
	
	if(!theDC.GetLedStatus())
	{
		theDC.TurnOnLed();
	}
}

//显示操作模块部分初始化
extern "C" void Initial_Disp(void)
{
	//按键初始化
	Initial_KeyPress();	
	
	//测值显示初始化
	Initial_MeasDisp();
	
	// 界面初始化
	SetUpWinLib();
	
	//点亮液晶
	TurnLedOn();

//	InitSoftTimer(DISP_REFLESH_TIMER, 10*1000);
}

//显示操作部分主循环中的处理
#include "_otherConfig.h" // include the definition of TOther_RESET
extern "C" void DispProc_InMainCycle(void)
{
	//按键处理
	uint16 key=GetKey();

	Ram.IsLcdFreshFlag = 1;


	//液晶灯处理
	if(key!=KEY_NONE)
	{
		TurnLedOn();

		if(key == KEY_RESET && GetDeviceRunStatus()==STATUS_NORMAL)           // 复归
		{
			((TOther_RESET*)theScreenLib.GetScreenPtr(ID_OTHER_DISP_RESET))->SetType(TOther_RESET::S_RESET);
			LCDSwitchScreen(ID_OTHER_DISP_RESET);
			
		}
	    else if(key == KEY_LONGRESET && GetDeviceRunStatus()==STATUS_NORMAL)  // 重新启动
		{
			((TOther_RESET*)theScreenLib.GetScreenPtr(ID_OTHER_DISP_RESET))->SetType(TOther_RESET::S_RESTART);
			LCDSwitchScreen(ID_OTHER_DISP_RESET);			
		}
		else                           // 其他按键消息
		{
			//有按键消息
			uint32  msg;
			msg = MAKEDWORD(LCD_WM_KEYDOWN,key);
			PostMessage(msg);
		}
	}
	else
	{
		if(GetSoftTimerStatus(LCD_LED_TIMER)==TIMER_FLAG_TRIGGER)
		{
			CloseSoftTimer(LCD_LED_TIMER);
			theDC.TurnOffLed();
		}
	}


	//消息处理
	HandleMessage();	

	Ram.IsLcdFreshFlag = 0;
}

//毫秒中断中的处理
extern "C" void DispProc_InMsInt(void)
{
	//按键处理
	KeyPressProc_InMsInt();   
		
	//窗口定时器处理
	theWinTimer.TimerCountInMsISR();
}

#endif	//_DISP_CPU


