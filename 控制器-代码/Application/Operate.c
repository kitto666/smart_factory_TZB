///////////////////////////////////////////////////////////////
//	文 件 名 : Operate.c
//	文件功能 : 操作接口文件
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "Operate.h"
#include "MsgStruct.h"
#include "GY10.h"
#include "Init.h"
#include "soe.h"
#include <string.h>
#include "dido.h"
#include "EepWri.h"
#include "CtrlLogic.h"
#include "board.h"
#include "Eeprom.h"
#include "Simple.h"
#include "Selfchk.h"
#include "Public.h"
#include "ProtLogic.h"

#include <string.h>

#ifdef HAVE_REMOTE_CTRL
//通讯控制指令
#ifdef  CONTROL_OBJECT_TWO
uint8 ope_CommControl1(uint8 nCommand)
{
	uint8 nType;

	switch(nCommand) {
	case CTRLCMD_CLOSE1:
		nType=CONTROL_CLOSE_REMOTE1;
		break;
	case CTRLCMD_TRIP1:
		nType=CONTROL_TRIP_REMOTE1;
		break;
	default:
		return FALSE;
	}

	//控制操作，返回指令检查结果
	return (ControlProc_ByComm2(nCommand, nType)==CTRLCMD_CHECK_OK);
}
#endif

#ifdef CONTROL_OBJECT_THREE
uint8 ope_CommControl2(uint8 nCommand)
{
	uint8 nType;

	switch(nCommand) {
	case CTRLCMD_CLOSE2:
		nType=CONTROL_CLOSE_REMOTE2;
		break;
	case CTRLCMD_TRIP2:
		nType=CONTROL_TRIP_REMOTE2;
		break;
	default:
		return FALSE;
	}

	//控制操作，返回指令检查结果
	return (ControlProc_ByComm3(nCommand, nType)==CTRLCMD_CHECK_OK);
}
#endif


uint8 ope_CommControl(uint8 nCommand)
{
#ifdef CONTROL_OBJECT_ONE
	uint8 nType;

	switch(nCommand) {
	case CTRLCMD_CLOSE:
		nType=CONTROL_CLOSE_REMOTE;
		break;
	case CTRLCMD_TRIP:
		nType=CONTROL_TRIP_REMOTE;
		break;
	default:
		return FALSE;
	}
#endif

	//控制操作，返回指令检查结果
	return (ControlProc_ByComm1(nCommand, nType)==CTRLCMD_CHECK_OK);
}


#endif  // #ifdef  HAVE_REMOTE_CTRL

//==========================================================
// 遥控DO出口
//==========================================================
/*
uint8  ope_CommControlDO(uint8 index, uint8 nCommand)
{
      switch(nCommand)
      {
      case CTRLCMD_CLOSE:
	  	SetDigiOut(index);
	  	break;
	case CTRLCMD_TRIP:
		ClearDigiOut(index);
		break;
      }
}*/

//EEPROM重新初始化
void ope_EepromReInitial(void)
{
	InitEeprom();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : _GetSOEIndex
//	函数功能 : 读取指定编号SOE的index序号
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 
//	返 回 值 : int16             返回soe index号
//	参数说明 : uint16 soe_type,  //soe类型
//			   uint16 soe_serial //soe编号，从1开始编号
///////////////////////////////////////////////////////////////
int16 ope_GetSOEIndex(uint16 soe_type, uint16 soe_serial)
{
	uint16 current_index;	//SOE当前指针
	uint16 count;			//SOE总数目
	uint16 maxcount;		//能存储的最大个数
	
	switch(soe_type) {
	case GY_R1:				//读取动作SOE
		{
			count=soe_GetActionSOECount();
			current_index=Ram.Eeprom.SOESave.ActionSOESave.current_index;
			maxcount=NUM_ACTIONSOE;
		}
		break;
	case GY_R4:				//异常SOE
		{
			count=soe_GetAbnormalSOECount();
			current_index=Ram.Eeprom.SOESave.AbnormalSOESave.current_index;
			maxcount=NUM_ABNORMALSOE;
		}
		break;
	case GY_R8:				//开入变位
		{
			count=soe_GetDigitalSOECount();
			current_index=Ram.Eeprom.SOESave.DigitalSOESave.current_index;
			maxcount=NUM_DIGITALSOE;
		}
		break;
	case GY_R13:				//运行SOE
		{
			count=soe_GetRunSOECount();
			current_index=Ram.Eeprom.SOESave.RunSOESave.current_index;
			maxcount=NUM_RUNSOE;
		}
		break;
	case GY_R14:				//控制
		{
			count=soe_GetControlSOECount();
			current_index=Ram.Eeprom.SOESave.ControlSOESave.current_index;
			maxcount=NUM_CONTROLSOE;
		}
		break;
	case GY_R19:               //启动报告
		{
			count=soe_GetMotorSOECount();
			current_index=Ram.Eeprom.SOESave.MotorSOESave.current_index;
			maxcount=NUM_MOTORSOE;
		}
		break;
	case GY_R52:				//调试信息
		{
			count=soe_GetTraceSOECount();
			current_index=Ram.TraceSOEQueue.current_index;
			maxcount=NUM_TRACESOE;
		}
		break;
	default:
		return -1;
	}

	if(soe_serial>count || soe_serial==0)		//编号溢出
	{
		return -1;
	}
	else
	{
/*
               current_index
                    | 
0   1   2   3   4   5   6   7   8   9
                |
			编号为1在这里
			|
		编号为2
                        |
					编号为9
*/
		if(soe_serial>current_index)
		{
			return  current_index+maxcount-soe_serial;
		}
		else
		{
			return  current_index-soe_serial;
		}

	}

	return -1;
}

//生成SOE
void ope_DebugCreateSOE(uint16 uEvent)
{
	TSOE soe;
	TActionSOE ActionSOE;
	TMotorSOE MotorSoe;
	TDigitalSOE DigitalSOE;
	uint8 di_index;
	uint8 di_state;

	soe.time=Now();
	soe.type=uEvent;

	if(soe_CheckSOEEvent(uEvent))
	{
		switch(soe_GetSOEEventType(uEvent)) {
		case SOE_ACTION:		//动作SOE
			{
				SetProtTrip(uEvent);
				PrepareActionSOE(&ActionSOE, uEvent);
				CompleteActionSOE(&ActionSOE, ACT_RESULT_SUCCESS);
			}
			break;
		case SOE_DIGITAL:		//开入变位SOE
			{
				//开入位置
				di_index=GetDigitalIDByEventType(uEvent);
				//开入变位状态
				di_state=GetDigitalStateByEventType(uEvent);
				DigitalSOE.time=Now();
				DigitalSOE.di=di_index;
				DigitalSOE.state=di_state;

				if(GetDigiInIDByBitPos(di_index)!=DICONFIG_NONE)
					DigitalSOE.type=GetDigitalEventType(GetDigiInIDByBitPos(di_index), di_state);
				else
					DigitalSOE.type=0xFF;


				soe_AddDigitalSOE(&DigitalSOE);
			}
			break;
		case SOE_ABNORMAL://异常事件
			SelfChk_Abnormal(uEvent);
			break;
		case SOE_RUN:	//运行事件
			soe_AddRunSOE(&soe);
			break;
		case SOE_CONTROL:				//控制事件
			soe_AddControlSOE(&soe);
			break;
		case SOE_MOTOR:					//电机启动事件
			{
				PrepareMotorStartupSOE(&MotorSoe);
				CompleteMotorStartupSOE(&MotorSoe, uEvent, 1000*1000);				
			}
			break;
		}
	}
}

//调试态控制开出合分
void ope_DebugSetDO(uint8 uID, uint8 bClosed)
{
	uint16 temp;
	//开出范围是否溢出
	if(uID<DO_MAXCOUNT)
	{
		temp = 1<<uID;
		if(bClosed)
		{
			Ram.udigital_out |=temp;
		}
		else
		{
			Ram.udigital_out &=~temp;
		}
		
		//设置开出
		do_DigitalOut();
	}
}

