///////////////////////////////////////////////////////////////
//	文 件 名 : dido.c
//	文件功能 : 开入开出处理(MAIN)
//	作    者 : 
//	创建时间 : 2015年10月04日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 :
//    2015-10-04: YWS, 将控制开关独立了，1个开关定义1个宏，2个开关定义2个宏
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "dido.h"
#include <string.h>
#include "EepWri.h"
#include "soe.h"
#include "board.h"
#include "ProtLogic.h"
#include "init.h"
#include "MsgStruct.h"
#include "CtrlLogic.h"
#include "public.h"

///////////////////////////////////////////////////////////////
//	函 数 名 : GetBreakerPosition
//	函数功能 : 返回断路器当前状态
//	处理过程 : 
//	备    注 : 
//	作    者 : 望仲
//	时    间 : 2006年12月23日
//	返 回 值 : uint16   1:合位  0:分位
//	参数说明 : 
///////////////////////////////////////////////////////////////
#ifdef   CONTROL_OBJECT_ONE
uint16 GetBreakerPosition1(void)
{
	static uint16 pos=DI_OFF;

	pos = GetDigiIn(DICONFIG_WORK_PT1);
/*
	switch(GetDeviceModelValue(ID_DEVICEMODEL_BREAKERPOS)) {
	case DM_BRKPOS_NONE:
		pos=DI_OFF;		//断路器始终在跳位
		break;
	case DM_BRKPOS_BYTRIPPOS:	//根据跳位判别
		{
			//跳位有信号,断路器在分状态
			pos=!GetDigiIn(DICONFIG_TRIPPOS);
		}
		break;
	case DM_BRKPOS_BYCLOSEPOS:	//根据合位判别
		{
			//合位有信号，断路器在合状态
			pos=GetDigiIn(DICONFIG_CLOSEPOS);
		}
		break;
	case DM_BRKPOS_BYBOTHPOS:	//两个一起判别
		{
			if(GetDigiIn(DICONFIG_TRIPPOS) && !GetDigiIn(DICONFIG_CLOSEPOS))
			{
				pos=DI_OFF;
			}
			else if(!GetDigiIn(DICONFIG_TRIPPOS) && GetDigiIn(DICONFIG_CLOSEPOS))
			{
				pos=DI_ON;
			}
			//else 此时依照之前的状态不做改变处理
		}
		break;
	default:
		L_ASSERT(FALSE);
		pos=DI_OFF;
	}
*/
	return pos;
}
#endif

#ifdef   CONTROL_OBJECT_TWO
uint16 GetBreakerPosition2(void)
{
	static uint16 pos=DI_OFF;

	pos = GetDigiIn(DICONFIG_WORK_PT2);
/*
	switch(GetDeviceModelValue(ID_DEVICEMODEL_BREAKERPOS)) {
	case DM_BRKPOS_NONE:
		pos=DI_OFF;		//断路器始终在跳位
		break;
	case DM_BRKPOS_BYTRIPPOS:	//根据跳位判别
		{
			//跳位有信号,断路器在分状态
			pos=!GetDigiIn(DICONFIG_TRIPPOS);
		}
		break;
	case DM_BRKPOS_BYCLOSEPOS:	//根据合位判别
		{
			//合位有信号，断路器在合状态
			pos=GetDigiIn(DICONFIG_CLOSEPOS);
		}
		break;
	case DM_BRKPOS_BYBOTHPOS:	//两个一起判别
		{
			if(GetDigiIn(DICONFIG_TRIPPOS) && !GetDigiIn(DICONFIG_CLOSEPOS))
			{
				pos=DI_OFF;
			}
			else if(!GetDigiIn(DICONFIG_TRIPPOS) && GetDigiIn(DICONFIG_CLOSEPOS))
			{
				pos=DI_ON;
			}
			//else 此时依照之前的状态不做改变处理
		}
		break;
	default:
		L_ASSERT(FALSE);
		pos=DI_OFF;
	}
*/
	return pos;
}
#endif


/************************************************************************/
// 新入一个开入变位SOE
/************************************************************************/
inline void _AddNewDigitalSOE(TDigitalSOE * pSoe)
{
	if(DiChange.soetmp.begin!=((DiChange.soetmp.end+1) & NUM_DISOE_MASK))
	{
		DiChange.soetmp.soe[DiChange.soetmp.end]=*pSoe;
		DiChange.soetmp.end=(DiChange.soetmp.end+1) & NUM_DISOE_MASK;
	}
	else
	{
		//SOE暂存满了,丢弃本次记录
		L_ASSERT(FALSE);
	}
}

inline void _DigiOut(uint16 uDigiInID, uint16 do_value)
{
	int i;
	uint16 temp;

	for (i=0;i<DO_MAXCOUNT;i++) {
		if(Ram.Current_DiDoConfig.DoConfig[i]==uDigiInID)
		{
			temp=1<<i;
			if(do_value)
			{
				//置1
				Ram.udigital_out |= temp;
			}
			else
			{
				//清0
				Ram.udigital_out &= ~temp;
			}
		}
	}

	hd_SetDigitalOut(Ram.udigital_out);
}

/*******************************************************************/
//	开出处理与主模块的接口
/*******************************************************************/
//设置开出状态，置出口
void SetDigiOut(uint16 uDigiInID)
{

	Ram.dout |= (1<<uDigiInID);
	//...出口处理
	_DigiOut(uDigiInID, DO_ON);
	
}

//设置开出状态，清出口
void ClearDigiOut(uint16 uDigiInID)
{
	Ram.dout &= ~(1<<uDigiInID);
	//...出口处理
	_DigiOut(uDigiInID, DO_OFF);
}
 
// 3.1 开入初始化，在软件初始化时执行
void DiChange_Initial(void)
{
	int i;
	uint16 temp1, uDiInID;
	//初始化DI处理结构
	memset(&DiChange, 0, sizeof(TDiChange));

	//开入初始化
	DiChange.udi=DiChange.udi_last=Ram.udigital_in=hd_GetDigitalIn();
	for (i=0;i<DI_MAXCOUNT;i++) {
		temp1 = 1<<i;
		uDiInID=GetDigiInIDByBitPos(i);
		if(uDiInID != DICONFIG_NONE)
		{
			if(DiChange.udi & temp1)
			{
				Ram.din |= (1<<uDiInID);
			}
			else
			{
				Ram.din &= ~(1<<uDiInID);
			}
		}
	}
}

// 3.2 开入开出配置 Ram.DiDoConfig
void DiDoConfig_Initial(void)
{
	uint16 i;

	//根据配置查找当前的实际开入开出配置
	if(GetDeviceModelValue(ID_DEVICEMODEL_DIDOCONFIG)==DM_DIDO_CUSTOM)
	{
		//如果是自定义开入
		Ram.Current_DiDoConfig=Ram.Eeprom.DiDoConfig;
	}
	else
	{
		for (i=0;i<NUM_PreDef_DiDoConfig;i++) {
			if(GetDeviceModelValue(ID_DEVICEMODEL_DIDOCONFIG)==PreDef_DiDoConfig[i].Control)
			{
				Ram.Current_DiDoConfig=PreDef_DiDoConfig[i].Config;
				break;
			}
		}
		
		L_ASSERT(i<NUM_PreDef_DiDoConfig);
	}
	
	//根据配置做出调整
	//由于开入的配置项有很多是默认配置为DICONFIG_NONE，此时需要将这么配置对应的开入1,2,3..去
	for (i=0;i<DI_MAXCOUNT;i++) {
		if((Ram.Current_DiDoConfig.DiConfig[i]==DICONFIG_NONE) && ((1<<i)&DI_MASK))
		{
			//配置到DICONFIG_DIx去
			Ram.Current_DiDoConfig.DiConfig[i]=i;
		}
	}

#ifdef  HAVE_ENERGY_PULSE
	//如果脉冲电度功能投入是，DI13,DI14默认就为脉冲1，脉冲2
	if(GetDeviceModelValue(ID_DEVICEMODEL_MODEL_P)==MODEL_HAVE)
	{
		Ram.Current_DiDoConfig.DiConfig[DI_MAXCOUNT-3]=DICONFIG_PULSE1;
		Ram.Current_DiDoConfig.DiConfig[DI_MAXCOUNT-2]=DICONFIG_PULSE2;
	}
#endif

	//DI9为24V电源监视
	Ram.Current_DiDoConfig.DiConfig[DI_MAXCOUNT-1]=DICONFIG_24V;
}

// 4. 毫秒中断中的任务

void DiChangeProc_InMsInt(void)
{
	uint16 uDiChanged;			//开入有变位
	uint16 uDiCheck;			//需要检测的位
	uint16 i;
	uint16 temp1;
	uint16 OI;
	TDigitalSOE DigitalSoe;
	uint16 uDiInID;
	uint16 bit_DiChanged, bit_Enable;

	//读取当前开入状态
	DiChange.udi=hd_GetDigitalIn();
	
	//开入变位检查，本次与上一次状态检查
	uDiChanged=DiChange.udi ^ DiChange.udi_last;
	uDiCheck=uDiChanged | DiChange.uEnable;


	//如果开入有变化，或者需要进行DI去抖
	if(uDiCheck)
	{
		for (i=0;i<DI_MAXCOUNT;i++) {
			temp1 = 1<<i;
			if(temp1 & uDiCheck)
			{
				//当前为0还是1
				OI=temp1 & DiChange.udi;		//0:FALSE 1:TRUE
				
				bit_DiChanged=temp1 & uDiChanged;
				bit_Enable=temp1 & DiChange.uEnable;
				if(bit_DiChanged && !bit_Enable)		//第一次变位
				{	
					DiChange.DiTimer[i].MaxMs=GetDeviceModelValue(ID_DEVICEMODEL_DIGITALTIME);
					DiChange.DiTimer[i].UnMaxMs=GetDeviceModelValue(ID_DEVICEMODEL_DIGITALTIME);
					DiChange.DiTimer[i].time=Now();
					DiChange.uEnable |=temp1;			//开始去抖
				}
				else if(bit_Enable)
				{
					//当前状态与原始状态是否相同
					if(temp1 & (Ram.udigital_in ^  DiChange.udi))	//状态不同
					{
						DiChange.DiTimer[i].MaxMs--;				//变位计数
						DiChange.DiTimer[i].UnMaxMs=GetDeviceModelValue(ID_DEVICEMODEL_DIGITALTIME);	//不变位计数
						
						//时间到，变位成功，去抖动结束
						if(DiChange.DiTimer[i].MaxMs<=0)
						{
							DiChange.uEnable &= ~temp1;		//不需要继续去抖动
							
							//生成SOE							
							if(OI)	// 0-1
							{
								//置位
								Ram.udigital_in |=temp1;
							}
							 else       	 // 1-0
							{
								//置位
								Ram.udigital_in &= ~temp1;
							}
							
							//*** SOE接口，发送本SOE，并置内部DI量
							uDiInID=GetDigiInIDByBitPos(i);
							// 生成开入变位SOE事件-外部开入才生成事件
							if(i<=DI_REALCOUNT )
							{
								DigitalSoe.time=DiChange.DiTimer[i].time;
								if(uDiInID!=DICONFIG_NONE)
									DigitalSoe.type=GetDigitalEventType(uDiInID, OI);
								else
									DigitalSoe.type=0xFF;
								DigitalSoe.di=i;			//具体开入
								DigitalSoe.state=((OI==0)?DI_STATE_OFF:DI_STATE_ON);		//开入状态
								_AddNewDigitalSOE(&DigitalSoe);
							}
						
							//置内部开入值信息
							if(uDiInID!=DICONFIG_NONE)
							{
								if(OI)
								{
									Ram.din |= (1<<uDiInID);
								}
								else
								{
									Ram.din &= ~(1<<uDiInID);
								}
							}
						}
					}
					else											//状态相同
					{
						DiChange.DiTimer[i].MaxMs=GetDeviceModelValue(ID_DEVICEMODEL_DIGITALTIME);		//变位计数
						DiChange.DiTimer[i].UnMaxMs--;				//不变位计数
						
						if(DiChange.DiTimer[i].UnMaxMs<=0)
						{
							//时间到，没有发生任何变位，只是小的抖动
							DiChange.uEnable &= ~temp1;
						}
					}
				}
			}
		}
	}

	//最后置udi_last
	DiChange.udi_last=DiChange.udi;

}

//主循环中开入量判断处理
void DigitalInProc_InMainCycle(void)
{
	TDigitalSOE * pSoe;
	static uint16 di_reset=DI_OFF;	//开入复位的状态

	//将SOE暂存中的SOE写入到EEPROM中去
	while(DiChange.soetmp.begin!=DiChange.soetmp.end)
	{
		pSoe=&DiChange.soetmp.soe[DiChange.soetmp.begin];
		soe_AddDigitalSOE(pSoe);
	
		//分合闸次数检测
		if(pSoe->type==GetDigitalEventType(DICONFIG_WORK_PT1, 1)) //0-1
		{
		      //断路器跳开
			  eepwri_StatisticPlus(STATIS_TRIPTIMES);
		}
		else if (pSoe->type==GetDigitalEventType(DICONFIG_WORK_PT1, 0)) // 1 -0
		{
		    //断路器合上
			eepwri_StatisticPlus(STATIS_CLOSETIMES);
		}

		//分合闸次数检测
		if(pSoe->type==GetDigitalEventType(DICONFIG_WORK_PT2, 1)) //0-1
		{
		      //断路器跳开
			  eepwri_StatisticPlus(STATIS_TRIPTIMES);
		}
		else if (pSoe->type==GetDigitalEventType(DICONFIG_WORK_PT2, 0)) // 1 -0
		{
		    //断路器合上
			eepwri_StatisticPlus(STATIS_CLOSETIMES);
		}
/*		
		switch(GetDeviceModelValue(ID_DEVICEMODEL_BREAKERPOS)) {
		case DM_BRKPOS_BYTRIPPOS:	//根据跳位判别
			{
				if(pSoe->type==GetDigitalEventType(DICONFIG_TRIPPOS, 1)) //0-1
				{
					//断路器跳开
					eepwri_StatisticPlus(STATIS_TRIPTIMES);
				}
				else if(pSoe->type==GetDigitalEventType(DICONFIG_TRIPPOS, 0)) // 1-0
				{
					//断路器合上
					eepwri_StatisticPlus(STATIS_CLOSETIMES);
				}
			}
			break;
		case DM_BRKPOS_BYCLOSEPOS:	//根据合位判别
			{
				if(pSoe->type==GetDigitalEventType(DICONFIG_CLOSEPOS, 1)) //0-1
				{
					//断路器合上
					eepwri_StatisticPlus(STATIS_CLOSETIMES);
				}
				else if(pSoe->type==GetDigitalEventType(DICONFIG_CLOSEPOS, 0)) // 1-0
				{
					//断路器跳开
					eepwri_StatisticPlus(STATIS_TRIPTIMES);
				}
			}
			break;
		case DM_BRKPOS_BYBOTHPOS:	//两个一起判别
			{
				//分别统计
				if(pSoe->type==GetDigitalEventType(DICONFIG_CLOSEPOS, 1)) //0-1
				{
					//断路器合上
					eepwri_StatisticPlus(STATIS_CLOSETIMES);
				}
				else if(pSoe->type==GetDigitalEventType(DICONFIG_TRIPPOS, 1)) //0-1
				{
					//断路器跳开
					eepwri_StatisticPlus(STATIS_TRIPTIMES);
				}
			}
			break;
		}
*/		
		DiChange.soetmp.begin=(DiChange.soetmp.begin+1) & NUM_DISOE_MASK;
	}

	//开入复归检查
/*	if(GetDigiIn(DICONFIG_RESET)==DI_ON && di_reset==DI_OFF)	//开入复归，并且只复位一次
	{
		SignalReset(RUN_RESET_DI);
	}
	
	di_reset=GetDigiIn(DICONFIG_RESET);
*/
}

//保护跳合闸出口控制
void TripCloseOut(uint16 uDoID, uint16 uTimerID)
{
	if((!GetDigiOut(uDoID)) && (GetSoftTimerStatus(uTimerID)!=TIMER_FLAG_DISABLE))
	{
		//如果出口无信号，并且时钟没有关闭，则关闭该时钟
		CloseSoftTimer(uTimerID);
	}
	else if(GetDigiOut(uDoID))	//有出口
	{
		if(GetSoftTimerStatus(uTimerID)==TIMER_FLAG_DISABLE)
		{
			//开始计数
			InitSoftTimer(uTimerID, (GetLogicSettingValue(ID_SET_SWITCHOVERTIME)-10));
		}
		else if(GetSoftTimerStatus(uTimerID)==TIMER_FLAG_TRIGGER)
		{
			//时间到，撤销出口
			CloseSoftTimer(uTimerID);
			ClearDigiOut(uDoID);
		}
	}	
}

//主循环中开出判断处理逻辑
void DigitalOutProc_InMainCycle(void)
{
	//异常出口
	if(Ram.abnormal.i && (!GetDigiOut(DOCONFIG_SELFTEST)))
	{
		//置自检异常出口
		SetDigiOut(DOCONFIG_SELFTEST);
	}

	/** 与断路器配置的合跳闸输出脉冲控制，脉冲宽度应该为定值中的合跳超时时间 **/
	//脉冲宽度应该略短于合闸或者跳闸超时判断时间,这里，设置为短10ms
#ifdef HAVE_REMOTE_CTRL
	//遥控跳闸出口
    TripCloseOut(DOCONFIG_REMOTE_TRIP, DO_REMOTE_TRIP_TIMER);
	
	//遥控合闸出口
	TripCloseOut(DOCONFIG_REMOTE_CLOSE, DO_REMOTE_CLOSE_TIMER);
#endif	
	//置开出
	do_DigitalOut();


	/****总信号处理部分****/
	//自检
	if(Ram.abnormal.i)
	{
		Ram.TotalSignal.b.selfchk=1;
	}
	else
	{
		Ram.TotalSignal.b.selfchk=0;
	}
	
	//事故
	if(HadEverProtTrip())
	{
		Ram.TotalSignal.b.fault=1;
	}
	else
	{
		Ram.TotalSignal.b.fault=0;
	}

	//告警总信号
	if(HadEverProtWarning())
	{
		Ram.TotalSignal.b.warning=1;
	}
	else
	{
		Ram.TotalSignal.b.warning=0;
	}

}


/************************************************************************/
// 置灯的状态的接口
/************************************************************************/
void TurnLed(uint16 uLedID)		//翻转灯的状态 
{
	if(GetLed(uLedID))
	{
		ClearLed(uLedID);
	}
	else
	{
		SetLed(uLedID);
	}
}

//主循环中灯处理的函数
#define RUN_TIMER_RUNING	1000	//运行灯-电机运行态
#define RUN_TIMER_STOP		2000	//运行灯－电机停止态
#define ACT_TIMER_WARNING	1000	//动作灯－告警

void LedOutProc_InMainCycle(void)
{
	uint16 RunTimer;

	//运行灯控制 : 停车时慢闪;电机运行和启机时是快闪;调试态下，运行等不闪，常暗.
	if(GetDeviceRunStatus()==STATUS_DEBUG)
	{
		//装置在调试态，灯常暗
		ClearLed(LED_RUN);
	}
	else
	{
		//装置正常运行态，灯闪烁控制
		if(GetMotorStatus()==STATUS_STOP)
		{
			//电机停止态时，灯慢闪
			RunTimer=RUN_TIMER_STOP;
		}
		else
		{
			RunTimer=RUN_TIMER_RUNING;
		}
		
		if(GetSoftTimerStatus(RUN_LED_TIMER)==TIMER_FLAG_TRIGGER)
		{
			TurnLed(LED_RUN);
			InitSoftTimer(RUN_LED_TIMER, RunTimer);
		}
		else if(GetSoftTimerStatus(RUN_LED_TIMER)==TIMER_FLAG_DISABLE)
		{
			InitSoftTimer(RUN_LED_TIMER, RunTimer);
		}
	}
	
    // ==DO1 动作灯处理=====
    if (GetDigiOut(DOCONFIG_PT_PAIR1))
    {
    	SetLed(LED_DO1);
    }
    else
    {
        ClearLed(LED_DO1);
    }

	// ==DO2动作灯处理=====
    if (GetDigiOut(DOCONFIG_PT_PAIR2))
    {
    	SetLed(LED_DO2);
    }
    else
    {
        ClearLed(LED_DO2);
    }

	// ==DO3 动作灯处理=====
    if (GetDigiOut(DOCONFIG_PT_PAIR3))
    {
    	SetLed(LED_DO3);
    }
    else
    {
        ClearLed(LED_DO3);
    }

	// ==DO4 动作灯处理=====
    if (GetDigiOut(DOCONFIG_PT_PAIR4))
    {
    	SetLed(LED_DO4);
    }
    else
    {
        ClearLed(LED_DO4);
    }

	// ==DO4 动作灯处理=====
    if (GetDigiOut(DOCONFIG_PT_PAIR4))
    {
    	SetLed(LED_DO4);
    }
    else
    {
        ClearLed(LED_DO4);
    }
	

	//故障：装置自检到故障时常亮，信号复归后熄灭
	if(Ram.abnormal.i)
	{
		SetLed(LED_ABNORMAL);
	}
	else
	{
		ClearLed(LED_ABNORMAL);
	}
	
	//通讯灯 : 有通讯灯亮，无通讯灯灭
	if(!Comm.MsgBuff.BuffBase.bIsOK )
	{
		//通讯超时
		ClearLed(LED_COMM);
	}
	else
	{
		//有通讯
		SetLed(LED_COMM);
	}
	
	//置灯
	do_LedOut();
}


