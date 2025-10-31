
#include "MainInc.h"
#include "DispInc.h"
#include "opinterface.h"
#include <string.h>
#ifdef _DISP_CPU


/************************************************************************\
* 用到的全局变量
\************************************************************************/
/************************************************************************\
 * 单个定值操作接口(读操作)
\************************************************************************/
uint8 OP_GetSettingValue(uint8 uID, int32 &val)
{
	val = GetSettingValue(uID);
	return TRUE;

}
uint8 OP_GetSysCfg(uint8 uID, int32 &val)
{
	val = GetSysCfgValue(uID);
	return TRUE;
	
}

uint8 OP_GetDeviceModel(uint8 uID, int32 &val)
{
	val = GetDeviceModelValue(uID);
	return TRUE;
	
}

uint8 OP_GetPrecisionProt(uint8 uID, int32 &val)
{
	val = GetProtPrecisionValue(uID);
	return TRUE;
	
}

uint8 OP_GetPrecisionMeas(uint8 uID, int32 &val)
{
	val = GetMeasPrecisionValue(uID);
	return TRUE;
	
}

uint8 OP_GetDiConfig(uint8 uID, int32 &val)
{
	val = Ram.Eeprom.DiDoConfig.DiConfig[uID];
	return TRUE;
	
}

uint8 OP_GetDoConfig(uint8 uID, int32 &val)
{
	val = Ram.Eeprom.DiDoConfig.DoConfig[uID];
	return TRUE;
	
}

uint8 OP_GetStaticis(uint8 uID, int32 &val)
{
	val = GetStatisticValue(uID);
	return TRUE;
	
}


/************************************************************************\
 * 单个定值操作接口(写操作)
\************************************************************************/
uint8 OP_SetSettingValue(uint8 uID, int32 val)
{
	if(CheckSettingValue(uID, val))	//定值检查
	{
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetSetting(uID,val);
#endif
		return TRUE;
	}
	else
		return FALSE;
}


uint8 OP_SetSysCfg(uint8 uID, int32 val)
{
	if(CheckSysCfgValue(uID, val))
	{
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetSysCfg(uID,val);
		//系统设置相关部分重新初始化
		if(uID==ID_SYS_COMM1_PROTOCOL || uID==ID_SYS_COMM1_ADDRESS || uID==ID_SYS_COMM1_BAUDRATE)
		{
			comm_net1_Initial();
		}
//		else if(uID==ID_SYS_COMM2_PROTOCOL || uID==ID_SYS_COMM2_ADDRESS || uID==ID_SYS_COMM2_BAUDRATE)
//		{
//			comm_net2_Initial();
//		}
//		else if(uID==ID_SYS_COMMDBG_PROTOCOL || uID==ID_SYS_COMMDBG_ADDRESS || uID==ID_SYS_COMMDBG_BAUDRATE)
//		{
//			comm_dbg_Initial();
//		}
//		else if( uID==ID_SYS_PT_SCALE_ONE)
//		{
//			MeasCalcParam_Initial();
//		}
//		else if(uID==ID_SYS_CT_SCALE_ONE)
//		{
//			MeasCalcParam_Initial();
//		} 
		else if (uID == ID_SYS_POWERCALMETHOD)
		{
			MeasCalcParam_Initial();
		}
#endif
		return TRUE;
	}
	else
	{
		return FALSE;
	}
	
}

uint8 OP_SetDeviceModel(uint8 uID, int32 val)
{
	if(CheckDeviceModelValue(uID, val))
	{
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetDeviceModel(uID,val);
#endif
		return TRUE;
	}	
	else
	{
		return FALSE;
	}
}

uint8 OP_SetPrecisionProt(uint8 uID, int32 val)
{
	if(CheckPrecisionValue(uID, val))
	{
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetPrecisionProt(uID,val);
		MeasCalcParam_Initial();
#endif
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

uint8 OP_SetPrecisionMeas(uint8 uID, int32 val)
{
	if(CheckPrecisionValue(uID, val))
	{
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetPrecisionMeas(uID,val);
		MeasCalcParam_Initial();
#endif
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

uint8 OP_SetDiConfig(uint8 uID, int32 val)
{
	if(CheckDiConfigValue(val))
	{
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetDiConfig(uID,val);
		//开入开出配置初始化
		DiDoConfig_Initial();
#endif
		return TRUE;
	}
	else
	{
		return FALSE;
	}
	
}

uint8 OP_SetDoConfig(uint8 uID, int32 val)
{
	if(CheckDoConfigValue(val))
	{
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetDoConfig(uID,val);
		//开入开出配置初始化
		DiDoConfig_Initial();
#endif
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

uint8 OP_SetStaticis(uint8 uID, int32 val)
{
	if(uID<NUM_STATISTICS)
	{
#ifdef IS_MOTOR
		if(uID==STATIS_MOTORRUNDAY)
		{
			Ram.MotorRunDay=val;
		}
		else if(uID==STATIS_MOTORRUNHOUR)
		{
			Ram.MotorRunHour=val;
		}
#endif
#ifdef _MAIN_CPU_DISPLAY
		eepwri_SetStatistic(uID, val);
#endif
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}


/************************************************************************\
 * 控制操作接口
\************************************************************************/
uint8 OP_CTR_CorrectTime(TDateTime     *pTime)
{
	if(SetDeviceSystemTime(pTime))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

uint8 OP_CTR_CorrectEnergy(TTotalEnergy  *pEnergy)
{
	Ram.TotalEnergy=*pEnergy;
#ifdef _MAIN_CPU_DISPLAY
	eepwri_ModifyEnergy(pEnergy);
#endif
	return TRUE;
}

/*

uint8 OP_CTR_LocalControl (uint8 nControlNo,  uint8 nControlTyoe)
{
	
}

*/
/* LPC1-530不带本地控制功能 zhongwei
uint8 OP_CTR_RemoteControl(uint8 ,  uint8 nControlType)
{
	uint16 nCheckResult;
	uint8 nType;

	switch(nControlType) {
	case CTRLCMD_CLOSE:
		nType=CONTROL_CLOSE_REMOTE;
		break;
	case CTRLCMD_TRIP:
		nType=CONTROL_TRIP_REMOTE;
		break;
	default:
		return FALSE;
	}
	
	//控制操作，返回指令检查结果
	nCheckResult=ControlProc_ByComm(nControlType, nType);
	
	if(nCheckResult==CTRLCMD_CHECK_OK)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}
*/

//进入/退出调试模式
uint8 OP_CTR_DbgSwitch(uint8 bEnter)
{
	if(bEnter)
    {	
#ifdef _MAIN_CPU_DISPLAY
		//进入调试态
		if(GetDeviceRunStatus()!=STATUS_DEBUG)
		{	
			SetDeviceStatusChange(STATUS_DEBUG);
		}
	}
	else 
	{	
		//退出调试态
		if(GetDeviceRunStatus()!=STATUS_NORMAL)
		{
			SetDeviceStatusChange(STATUS_NORMAL);

			//装置重启
			ResetAndReturn(RUN_RESET_LOCAL);
		}
#endif
	}	
	return TRUE;
}


uint8 OP_CTR_Reset(void)
{
#ifdef _MAIN_CPU_DISPLAY
	SignalReset(RUN_RESET_LOCAL);
#endif
	return TRUE;
}

uint8 OP_CTR_ReStart(void)// 重新启动
{
#ifdef _MAIN_CPU_DISPLAY
	ResetAndReturn(RUN_RESET_LOCAL);
#endif
	return TRUE;
}

uint8 OP_InitEEprom(uint8 )
{
#ifdef _MAIN_CPU_DISPLAY
	ope_EepromReInitial();
#endif
	return TRUE;
}

void * OP_GetEnergyPtr(void)
{
	return &Ram.TotalEnergy;
}

uint8 OP_PrecisionAuto(uint8 nPrecisionType)
{
	//开始自动调整精度系数
#ifdef _MAIN_CPU_DISPLAY
	if(nPrecisionType==ID_PRECISION_PROT)
	{
		AutoAdjustPrecisionProt();
	}
	else if(nPrecisionType==ID_PRECISION_MEAS)
	{
		AutoAdjustPrecisionMeas();
	}
#endif
	return TRUE;
}


/************************************************************************\
 * 报告读取操作接口
\************************************************************************/
/************************************************************************\
*	得到SOE事件实际数目的接口
\************************************************************************/

void OP_SOE_CetCurrentAbnormal(TAbnormal& abl)
{
	abl=Ram.abnormal;
}

int16 OP_soe_GetSOEEventType(uint16 uEvent)
{
	int16 eventType=0;
#ifdef _MAIN_CPU_DISPLAY
	 eventType = soe_GetSOEEventType(uEvent);
#endif
	return eventType;
}

//当前存在的装置异常个数
uint8  OP_SOE_GetCurrentAblSOECount(uint8 &nCount)
{
	uint8 i;
	nCount=0;

	for(i=0; i<16; i++)
	{	
		if(Ram.abnormal.i & (1<<i))
			nCount++;
	}	
	return TRUE;
}

uint8  OP_SOE_GetActionSOECount(uint8 &nCount)
{
#ifdef _MAIN_CPU_DISPLAY
	nCount = soe_GetActionSOECount();
#endif
	return TRUE;
	
}

uint8  OP_SOE_GetAbnormalSOECount(uint8 &nCount)
{
#ifdef _MAIN_CPU_DISPLAY
	nCount = soe_GetAbnormalSOECount();
#endif
	return TRUE;
	
}

uint8  OP_SOE_GetDigitalSOECount(uint8 &nCount)
{
#ifdef _MAIN_CPU_DISPLAY
	nCount = soe_GetDigitalSOECount();
#endif
	return TRUE;
	
}

uint8  OP_SOE_GetRunSOECount(uint8 &nCount)
{
#ifdef _MAIN_CPU_DISPLAY
	nCount = soe_GetRunSOECount();
#endif
	return TRUE;
	
}

uint8  OP_SOE_GetControlSOECount(uint8 &nCount)
{
#ifdef _MAIN_CPU_DISPLAY
	nCount = soe_GetControlSOECount();
#endif
	return TRUE;
	
}

uint8  OP_SOE_GetStartUpSOE(uint8 &nCount)
{
#ifdef _MAIN_CPU_DISPLAY
	nCount = soe_GetMotorSOECount();
#endif
	return TRUE;
	
}

uint8  OP_SOE_GetTraceMainSOECount(uint8 &nCount)
{
#ifdef _MAIN_CPU_DISPLAY
    nCount = soe_GetTraceSOECount();
#endif
	return TRUE;
}

uint16  OP_soe_GetNewSoeCount(uint16 nCount)
{
#ifdef _MAIN_CPU_DISPLAY
	 nCount = soe_GetNewSoeCount(nCount);
#endif
	 return nCount;
}

/************************************************************************\
*	得到指定SOE事件编号的存储单元
\************************************************************************/
uint8 OP_SOE_GetCurrentAblSOEType(uint8 index) // 得到当前指定序号异常类型
{
	uint8 i;
	uint8 nCount=0;
	
	for(i=0; i<16; i++)
		if(Ram.abnormal.i & (1<<i)){
			nCount++;
			if(index == nCount)
				break;
		}

	return (ABNORMAL_FIRST+i);
}


// index序号从1开始
void *OP_SOE_GetActionSOEPtr(uint8 index)
{
	L_ASSERT(index>=1);		
	L_ASSERT(index<=NUM_ACTIONSOE);	
	
	// 得到指定编号soe的序号
#ifdef _MAIN_CPU_DISPLAY
	index = ope_GetSOEIndex(GY_R1,index);
#endif
    if(index == -1)
		return NULL;
	else
	    return &Ram.Eeprom.SOESave.ActionSOESave.soe[index];
				
}

void *OP_SOE_GetAbnormalSOEPtr(uint8 index)
{
	L_ASSERT(index>=1);		
	L_ASSERT(index<=NUM_ABNORMALSOE);	
	
	// 得到指定编号soe的序号
#ifdef _MAIN_CPU_DISPLAY
	index = ope_GetSOEIndex(GY_R4,index);
#endif
    if(index == -1)
		return NULL;
	else		
    	return &Ram.Eeprom.SOESave.AbnormalSOESave.soe[index];
	
}

void *OP_SOE_GetDigitalSOEPtr(uint8 index)
{
	L_ASSERT(index>=1);		
	L_ASSERT(index<=NUM_DIGITALSOE);	
	

	// 得到指定编号soe的序号
#ifdef _MAIN_CPU_DISPLAY
	index = ope_GetSOEIndex(GY_R8,index);
#endif
    if(index == -1)
		return NULL;
	else		
		return &Ram.Eeprom.SOESave.DigitalSOESave.soe[index];
	
}

void *OP_SOE_GetRunSOEPtr(uint8 index)
{
	L_ASSERT(index>=1);		
	L_ASSERT(index<=NUM_RUNSOE);	
	

	// 得到指定编号soe的序号
#ifdef _MAIN_CPU_DISPLAY
	index = ope_GetSOEIndex(GY_R13,index);
#endif
    if(index == -1)
		return NULL;
	else		
		return &Ram.Eeprom.SOESave.RunSOESave.soe[index];
	
}

void *OP_SOE_GetControlSOEPtr(uint8 index)
{
	L_ASSERT(index>=1);		
	L_ASSERT(index<=NUM_CONTROLSOE);	
	

	// 得到指定编号soe的序号
#ifdef _MAIN_CPU_DISPLAY
	index = ope_GetSOEIndex(GY_R14,index);
#endif
    if(index == -1)
		return NULL;
	else		
		return &Ram.Eeprom.SOESave.ControlSOESave.soe[index];
	
}

void *OP_SOE_GetStartUpSOEPtr(uint8 index)
{
	L_ASSERT(index>=1);		
	L_ASSERT(index<=NUM_MOTORSOE);	
	

	// 得到指定编号soe的序号
#ifdef _MAIN_CPU_DISPLAY
	index = ope_GetSOEIndex(GY_R19,index);
#endif
	if(index == -1)
		return NULL;
	else
		return &Ram.Eeprom.SOESave.MotorSOESave.soe[index];
	
}

//...
void *OP_SOE_GetTraceMainSOEPtr(uint8 index)
{
	L_ASSERT(index>=1);		
	L_ASSERT(index<=NUM_TRACESOE);	
	

	// 得到指定编号soe的序号
#ifdef _MAIN_CPU_DISPLAY
	index = ope_GetSOEIndex(GY_R52,index);
#endif
	if(index == -1)
		return NULL;
	else
		return &Ram.TraceSOEQueue.soe[index];
}

uint8 OP_GetAbnormalPosByType(uint8 type)
{
	 uint8  pos=0;
#ifdef _MAIN_CPU_DISPLAY
	 pos = GetAbnormalPosByType(type);
#endif
	 return pos;
}


/************************************************************************\
*   清除SOE事件
\************************************************************************/
uint8 OP_SOE_ClrActionSOE(void)
{
#ifdef _MAIN_CPU_DISPLAY
	eepwri_ClearActionSOE();
	soe_ClearNewSoe(SOE_ACTION);
#endif
	return TRUE;
}

uint8 OP_SOE_ClrAbnormalSOE(void)
{
#ifdef _MAIN_CPU_DISPLAY
	eepwri_ClearAbnormalSOE();
	soe_ClearNewSoe(SOE_ABNORMAL);
#endif
	return TRUE;
}

uint8 OP_SOE_ClrDigitalSOE(void)
{
#ifdef _MAIN_CPU_DISPLAY
	eepwri_ClearDigitalSOE();
	soe_ClearNewSoe(SOE_DIGITAL);
#endif
	return TRUE;
	
}

uint8 OP_SOE_ClrRunSOE(void)
{
#ifdef _MAIN_CPU_DISPLAY
	eepwri_ClearRunSOE();
	soe_ClearNewSoe(SOE_RUN);
#endif
	return TRUE;
	
}

uint8 OP_SOE_ClrControlSOE(void)
{
#ifdef _MAIN_CPU_DISPLAY
	eepwri_ClearControlSOE();
	soe_ClearNewSoe(SOE_CONTROL);
#endif
	return TRUE;
	
}

uint8 OP_SOE_ClrStartUpSOE(void)
{
#ifdef _MAIN_CPU_DISPLAY
	eepwri_ClearMotorSOE();
	soe_ClearNewSoe(SOE_MOTOR);
#endif
	return TRUE;
}

uint8 OP_soe_ClearNewSoe(uint8 soeType)
{
#ifdef _MAIN_CPU_DISPLAY
   soe_ClearNewSoe(soeType);
#endif
   return TRUE;	
}

/************************************************************************\
*   调试态下的操作
\************************************************************************/
// 进入调试态
uint8 OP_DEBUG_ENTER(void)
{
	OP_CTR_DbgSwitch(TRUE);
    return TRUE;	
}

// 退出调试态
uint8 OP_DEBUG_EXIT(void)
{
	OP_CTR_DbgSwitch(FALSE);
    return TRUE;	
	
}

// 生成SOE
uint8 OP_DEBUG_GENSOE(uint8 uEvent)
{
#ifdef _MAIN_CPU_DISPLAY
	ope_DebugCreateSOE(uEvent);
#endif
	return TRUE;
}

// 开出检查
uint8 OP_DEBUG_DOCHECK(uint8 nIndex, uint8 bClose )
{
#ifdef _MAIN_CPU_DISPLAY
	ope_DebugSetDO(nIndex, bClose);
#endif	
	return TRUE;
}

// 
uint8 OP_DEBUG_GETDO(uint8 nIndex)
{
	uint16 temp;
	temp=1<<nIndex;
	return ((Ram.udigital_out & temp)? 1:0);
}
// 4~20ma 输出检查
//uint8 OP_DEBUG_AOCHECK(uint8 , uint16 value)
//{
//	//控制4~20ma
//	hd_SetDAValue(value);

//	return TRUE;
//}

// 得到本次装置运行调试相关的一些信息
uint8 OP_DEBUG_GETDBGPARA(void)
{
	return TRUE;
}

/*-------------------------------------------------------
* 其他数据读取操作; yws@2015-10-01: Display模块与main模块数据交互层函数 
*--------------------------------------------------------*/
uint16 OP_GetDigiInIDByBitPos(uint16 nID)
{
	uint16 uid=0;
#ifdef _MAIN_CPU_DISPLAY
	uid = GetDigiInIDByBitPos(nID);
#endif
	return uid;
}

uint16 OP_GetDigiOutIDByBitPos(uint16 nID)
{
	uint16 uid=0;
#ifdef _MAIN_CPU_DISPLAY
	uid = GetDigiOutIDByBitPos(nID);
#endif
	return uid;	
}

int16 OP_NormalizeAngle(int16 angle)
{
	 int16 nangle=0;
#ifdef _MAIN_CPU_DISPLAY
	nangle = NormalizeAngle(angle);
#endif
	return nangle;
}

#endif	//_DISP_CPU

