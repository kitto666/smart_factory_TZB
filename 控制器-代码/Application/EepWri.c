///////////////////////////////////////////////////////////////
//	文 件 名 : EepWri.c
//	文件功能 : 写EEPROM中各数据的接口
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "EepWri.h"
#include "Eeprom.h"
#include "SelfChk.h"
#include <string.h>
#include "Simple.h"
#include "ProtLogic.h"
#include "init.h"
///////////////////////////////////////////////////////////////
//	函 数 名 : eepwri_Crc16Check
//	函数功能 : 写EEPROM中各CRC校验的接口
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint16 Block
///////////////////////////////////////////////////////////////
static void _Crc16Check(uint16 Block)
{
	uint16 * pCrc=NULL;
	switch(Block) {
	case EEPROM_BLOCK_SETTING:
		pCrc=&Ram.Eeprom.Settings_CRC;
		break;
	case EEPROM_BLOCK_SYSCFG:
		pCrc=&Ram.Eeprom.SysCfg_CRC;
		break;
	case EEPROM_BLOCK_PRECPROT:
		pCrc=&Ram.Eeprom.Precision_Prot_CRC;
		break;
	case EEPROM_BLOCK_PRECMEAS:
		pCrc=&Ram.Eeprom.Precision_Meas_CRC;
		break;
	case EEPROM_BLOCK_DEVICEMODEL:
		pCrc=&Ram.Eeprom.DeviceModel_CRC;
		break;
	case EEPROM_BLOCK_DIDOCONFIG:
		pCrc=&Ram.Eeprom.DiDoConfig_CRC;
		break;
	case EEPROM_BLOCK_SOE:
		pCrc=&Ram.Eeprom.soe_CRC;
		break;
	case EEPROM_BLOCK_SAVE:
		pCrc=&Ram.Eeprom.save_CRC;
		break;
	}

	if(pCrc!=NULL)
	{
		*pCrc=EepromCRC16(Block);
		eeprom_WriteByRamAddr(pCrc, sizeof(uint16));
	}
}

//修改定值
static inline void _SetSetting(uint16 uID, uint16 val)
{
	uint16 * pSet=&Ram.Eeprom.Settings.Arr[uID];
	L_ASSERT(uID<NUM_SETTINGS);
	ram_SetSettingValue(uID, val);
	eeprom_WriteByRamAddr(pSet, sizeof(uint16));
}

//修改系统设置
static inline void _SetSysCfg(uint16 uID, uint16 val)
{
	uint16 * pSet=&Ram.Eeprom.SysCfg.Arr[uID];
	L_ASSERT(uID<NUM_SYSCFGS);
	*pSet=val;
	eeprom_WriteByRamAddr(pSet, sizeof(uint16));
}

//修改工程配置
static inline void _SetDeviceModel(uint16 uID, uint16 val)
{
	uint16 * pSet=&Ram.Eeprom.DeviceModel.Arr[uID];
	L_ASSERT(uID<NUM_DEVICEMODELS);
	*pSet=val;
	eeprom_WriteByRamAddr(pSet, sizeof(uint16));
}

//修改保护精度系数
static inline void _SetPrecisionProt(uint16 uID, int16 val)
{
	int16 * pSet=&Ram.Eeprom.Precision_Prot.Arr[uID];
	L_ASSERT(uID<NUM_PRECISIONS);
	*pSet=val;
	eeprom_WriteByRamAddr(pSet, sizeof(int16));
}

//修改测量精度系数
static inline void _SetPrecisionMeas(uint16 uID, int16 val)
{
	int16 * pSet=&Ram.Eeprom.Precision_Meas.Arr[uID];
	L_ASSERT(uID<NUM_PRECISIONS);
	*pSet=val;
	eeprom_WriteByRamAddr(pSet, sizeof(int16));
}

//修改DI
static inline void _SetDiConfig(uint16 uID, uint16 val)
{
	uint16 * pSet=&Ram.Eeprom.DiDoConfig.DiConfig[uID];
	L_ASSERT(uID<DI_MAXCOUNT);
	*pSet=val;
	eeprom_WriteByRamAddr(pSet, sizeof(uint16));
}

//修改DO
static inline void _SetDoConfig(uint16 uID, uint16 val)
{
	uint16 * pSet=&Ram.Eeprom.DiDoConfig.DoConfig[uID];
	L_ASSERT(uID<DO_MAXCOUNT);
	*pSet=val;
	eeprom_WriteByRamAddr(pSet, sizeof(uint16));
}

//修改动作SOE
static inline void _SetActionSoe(uint16 index, TActionSOE * pSoe)
{
	TActionSOE * pDescSOE=&Ram.Eeprom.SOESave.ActionSOESave.soe[index];
	L_ASSERT(index<NUM_ACTIONSOE);
	*pDescSOE=*pSoe;
	eeprom_WriteByRamAddr(pDescSOE, sizeof(TActionSOE));
}

//异常SOE
static inline void _SetAbnormalSoe(uint16 index, TAbnormalSOE * pSoe)
{
	TAbnormalSOE * pDescSOE=&Ram.Eeprom.SOESave.AbnormalSOESave.soe[index];
	L_ASSERT(index<NUM_ABNORMALSOE);
	*pDescSOE=*pSoe;
	eeprom_WriteByRamAddr(pDescSOE, sizeof(TAbnormalSOE));
}

//开入变位SOE
static inline void _SetDigitalSoe(uint16 index, TDigitalSOE * pSoe)
{
	TDigitalSOE * pDescSOE=&Ram.Eeprom.SOESave.DigitalSOESave.soe[index];
	L_ASSERT(index<NUM_DIGITALSOE);
	*pDescSOE=*pSoe;
	eeprom_WriteByRamAddr(pDescSOE, sizeof(TDigitalSOE));
}

//运行SOE
static inline void _SetRunSoe(uint16 index, TRunSOE * pSoe)
{
	TRunSOE * pDescSOE=&Ram.Eeprom.SOESave.RunSOESave.soe[index];
	L_ASSERT(index<NUM_RUNSOE);
	*pDescSOE=*pSoe;
	eeprom_WriteByRamAddr(pDescSOE, sizeof(TRunSOE));
}

//控制SOE
static inline void _SetControlSoe(uint16 index, TControlSOE * pSoe)
{
	TControlSOE * pDescSOE=&Ram.Eeprom.SOESave.ControlSOESave.soe[index];
	L_ASSERT(index<NUM_CONTROLSOE);
	*pDescSOE=*pSoe;
	eeprom_WriteByRamAddr(pDescSOE, sizeof(TControlSOE));
}

//电机启动SOE
static inline void _SetMotorSoe(uint16 index, TMotorSOE * pSoe)
{
	TMotorSOE * pDescSOE=&Ram.Eeprom.SOESave.MotorSOESave.soe[index];
	L_ASSERT(index<NUM_MOTORSOE);
	*pDescSOE=*pSoe;
	eeprom_WriteByRamAddr(pDescSOE, sizeof(TMotorSOE));
}

//设置动作SOE保存结构中的索引
static inline void _SetActionIndex(uint16 index_type, uint8 value)
{
	uint8 * pIndex=NULL;
	
	L_ASSERT(value<NUM_ACTIONSOE);
	if(index_type==SOE_INDEX_LAST)
	{
		pIndex=&Ram.Eeprom.SOESave.ActionSOESave.current_index;
	}
    else if(index_type<NUM_COMM_PORT)
    {
        pIndex=&Ram.Eeprom.SOESave.ActionSOESave.comm_index;
    }
	else
		L_ASSERT(FALSE);

	if(pIndex)
	{
		*pIndex=value;
		eeprom_WriteByRamAddr(pIndex, sizeof(uint8));
	}
}

//设置异常SOE保存结构中的索引
static inline void _SetAbnormalIndex(uint16 index_type, uint8 value)
{

	uint8 * pIndex=NULL;
	L_ASSERT(value<NUM_ABNORMALSOE);
	
	if(index_type==SOE_INDEX_LAST)
	{
		pIndex=&Ram.Eeprom.SOESave.AbnormalSOESave.current_index;
	}
    else if(index_type<NUM_COMM_PORT)
    {
        pIndex=&Ram.Eeprom.SOESave.AbnormalSOESave.comm_index;
    }
	else
		L_ASSERT(FALSE);

	if(pIndex)
	{
		*pIndex=value;
		eeprom_WriteByRamAddr(pIndex, sizeof(uint8));
	}
}

//开入变位SOE
static inline void _SetDigitalIndex(uint16 index_type, uint8 value)
{

	uint8 * pIndex=NULL;
	L_ASSERT(value<NUM_DIGITALSOE);
	
	if(index_type==SOE_INDEX_LAST)
	{
		pIndex=&Ram.Eeprom.SOESave.DigitalSOESave.current_index;
	}
	else if(index_type<NUM_COMM_PORT)
	{
		pIndex=&Ram.Eeprom.SOESave.DigitalSOESave.comm_index;
	}
	else
		L_ASSERT(FALSE);

	if(pIndex)
	{
		*pIndex=value;
		eeprom_WriteByRamAddr(pIndex, sizeof(uint8));
	}
}

//运行SOE
static inline void _SetRunIndex(uint16 index_type, uint8 value)
{

	uint8 * pIndex=NULL;
	L_ASSERT(value<NUM_RUNSOE);

	if(index_type==SOE_INDEX_LAST)
	{
		pIndex=&Ram.Eeprom.SOESave.RunSOESave.current_index;
	}
	else if(index_type<NUM_COMM_PORT)
	{
		pIndex=&Ram.Eeprom.SOESave.RunSOESave.comm_index;
	}
	else
		L_ASSERT(FALSE);

	if(pIndex)
	{
		*pIndex=value;
		eeprom_WriteByRamAddr(pIndex, sizeof(uint8));
	}
}

//控制SOE
static inline void _SetControlIndex(uint16 index_type, uint8 value)
{

	uint8 * pIndex=NULL;
	L_ASSERT(value<NUM_CONTROLSOE);

	if(index_type==SOE_INDEX_LAST)
	{
		pIndex=&Ram.Eeprom.SOESave.ControlSOESave.current_index;
	}
	else if(index_type<NUM_COMM_PORT)
	{
		pIndex=&Ram.Eeprom.SOESave.ControlSOESave.comm_index;
	}
	else
		L_ASSERT(FALSE);

	if(pIndex)
	{
		*pIndex=value;
		eeprom_WriteByRamAddr(pIndex, sizeof(uint8));
	}
}

//电机启动SOE
static inline void _SetMotorIndex(uint16 index_type, uint8 value)
{

	uint8 * pIndex=NULL;
	L_ASSERT(value<NUM_MOTORSOE);

	if(index_type==SOE_INDEX_LAST)
	{
		pIndex=&Ram.Eeprom.SOESave.MotorSOESave.current_index;
	}
	else if(index_type<NUM_COMM_PORT)
	{
		pIndex=&Ram.Eeprom.SOESave.MotorSOESave.comm_index;
	}
	else
		L_ASSERT(FALSE);

	if(pIndex)
	{
		*pIndex=value;
		eeprom_WriteByRamAddr(pIndex, sizeof(uint8));
	}
}

//清空动作SOE
static inline void _ClearActionSOE(void)
{
	void * pSoeSave=&Ram.Eeprom.SOESave.ActionSOESave;
	memset(pSoeSave, 0, sizeof(TActionSOESave));
	eeprom_WriteByRamAddr(pSoeSave, sizeof(TActionSOESave));
}


//清空异常SOE
static inline void _ClearAbnormalSOE(void)
{
	void * pSoeSave=&Ram.Eeprom.SOESave.AbnormalSOESave;
	memset(pSoeSave, 0, sizeof(TAbnormalSOESave));
	eeprom_WriteByRamAddr(pSoeSave, sizeof(TAbnormalSOESave));
}

//清空开入变位SOE
static inline void _ClearDigitalSOE(void)
{
	void * pSoeSave=&Ram.Eeprom.SOESave.DigitalSOESave;
	memset(pSoeSave, 0, sizeof(TDigitalSOESave));
	eeprom_WriteByRamAddr(pSoeSave, sizeof(TDigitalSOESave));
}

//清空运行SOE
static inline void _ClearRunSOE(void)
{
	void * pSoeSave=&Ram.Eeprom.SOESave.RunSOESave;
	memset(pSoeSave, 0, sizeof(TRunSOESave));
	eeprom_WriteByRamAddr(pSoeSave, sizeof(TRunSOESave));
}

//清空控制SOE
static inline void _ClearControlSOE(void)
{
	void * pSoeSave=&Ram.Eeprom.SOESave.ControlSOESave;
	memset(pSoeSave, 0, sizeof(TControlSOESave));
	eeprom_WriteByRamAddr(pSoeSave, sizeof(TControlSOESave));
}

//清空电机启动SOE
static inline void _ClearMotorSOE(void)
{
	void * pSoeSave=&Ram.Eeprom.SOESave.MotorSOESave;
	memset(pSoeSave, 0, sizeof(TMotorSOESave));
	eeprom_WriteByRamAddr(pSoeSave, sizeof(TMotorSOESave));
}

/************************************************************************/
//	下面提供对外的接口
/************************************************************************/
///////////////////////////////////////////////////////////////
//	函 数 名 : eepwri_SetSetting
//	函数功能 : 修改单个定值的函数
//	处理过程 : 修改定值，重新进行CRC校验
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint16 uID,
//				 uint16 val
///////////////////////////////////////////////////////////////
void eepwri_SetSetting(uint16 uID, uint16 val)
{
	TRunSOE soe;
	_SetSetting(uID, val);
	_Crc16Check(EEPROM_BLOCK_SETTING);
	
	//生成修改定值SOE
	soe.time=Now();
	soe.type=RUN_SETTING;
	eepwri_AddRunSOE(&soe);

	//保护定值逻辑初始化
	InitialProtLogicSetting(uID);

#ifdef HAVE_RATEI
		//如果是电流定值，还需要初始化采样计算
		if(uID==ID_SET_RATEDI)
		{
			MeasCalcParam_Initial();
		}
#endif
}

void eepwri_SetSysCfg(uint16 uID, uint16 val)
{
	_SetSysCfg(uID, val);

	//通讯地址统一到一个地址
//  if(uID==ID_SYS_COMM1_ADDRESS)
//  {
//  	_SetSysCfg(ID_SYS_COMM2_ADDRESS, val);
//  }
//  else if(uID==ID_SYS_COMM2_ADDRESS)
//  {
//  	_SetSysCfg(ID_SYS_COMM1_ADDRESS, val);
//  }
//  else
    if(uID == IS_SYS_SCREENSAVER)
	{
		if(GetSysCfgValue(IS_SYS_SCREENSAVER)>0)
		{
			InitSoftTimer(LCD_LED_TIMER, GetSysCfgValue(IS_SYS_SCREENSAVER)*1000);
		}
		else
		{
			CloseSoftTimer(LCD_LED_TIMER);
		}		
	}

	_Crc16Check(EEPROM_BLOCK_SYSCFG);
}

void eepwri_SetDeviceModel(uint16 uID, uint16 val)
{
	_SetDeviceModel(uID, val);
	_Crc16Check(EEPROM_BLOCK_DEVICEMODEL);
}

void eepwri_SetPrecisionProt(uint16 uID, uint16 val)
{
	_SetPrecisionProt(uID, val);
	_Crc16Check(EEPROM_BLOCK_PRECPROT);
}

void eepwri_SetPrecisionMeas(uint16 uID, uint16 val)
{
	_SetPrecisionMeas(uID, val);
	_Crc16Check(EEPROM_BLOCK_PRECMEAS);
}

void eepwri_SetDiConfig(uint16 uID, uint16 val)
{
	_SetDiConfig(uID, val);
	_Crc16Check(EEPROM_BLOCK_DIDOCONFIG);
}

void eepwri_SetDoConfig(uint16 uID, uint16 val)
{
	_SetDoConfig(uID, val);
	_Crc16Check(EEPROM_BLOCK_DIDOCONFIG);
}

void eepwri_SetStatistic(uint16 uID, uint16 val)
{
	uint16 * pSet=&Ram.Eeprom.save.Statistic.Arr[uID];
	L_ASSERT(uID<NUM_STATISTICS);
	*pSet=val;
	eeprom_WriteByRamAddr(pSet, sizeof(uint16));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : eepwri_AddActionSOE
//	函数功能 : 新增动作SOE的接口
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : TActionSOE * pSoe
///////////////////////////////////////////////////////////////
void eepwri_AddActionSOE(TActionSOE * pSoe)
{
	uint8 Index=Ram.Eeprom.SOESave.ActionSOESave.current_index;
	if(Index>=NUM_ACTIONSOE)
	{
		Index=0;
	}
	_SetActionSoe(Index, pSoe);
	
	Index++;
	if(Index>=NUM_ACTIONSOE)
	{
		Index=0;
	}
	
	_SetActionIndex(SOE_INDEX_LAST, Index);

}

void eepwri_AddAbnormalSOE(TAbnormalSOE * pSoe)
{
	uint8 Index=Ram.Eeprom.SOESave.AbnormalSOESave.current_index;
	if(Index>=NUM_ABNORMALSOE)
	{
		Index=0;
	}
	_SetAbnormalSoe(Index, pSoe);
	
	Index++;
	if(Index>=NUM_ABNORMALSOE)
	{
		Index=0;
	}

	_SetAbnormalIndex(SOE_INDEX_LAST, Index);

}

void eepwri_AddDigitalSOE(TDigitalSOE * pSoe)
{
	uint8 Index=Ram.Eeprom.SOESave.DigitalSOESave.current_index;
	if(Index>=NUM_DIGITALSOE)
	{
		Index=0;
	}
	_SetDigitalSoe(Index, pSoe);
	Index++;
	if(Index>=NUM_DIGITALSOE)
	{
		Index=0;
	}
	_SetDigitalIndex(SOE_INDEX_LAST, Index);
}

void eepwri_AddRunSOE(TRunSOE * pSoe)
{
	uint8 Index=Ram.Eeprom.SOESave.RunSOESave.current_index;
	if(Index>=NUM_RUNSOE)
	{
		Index=0;
	}
	_SetRunSoe(Index, pSoe);
	Index++;
	if(Index>=NUM_RUNSOE)
	{
		Index=0;
	}
	_SetRunIndex(SOE_INDEX_LAST, Index);
}

void eepwri_AddControlSOE(TRunSOE * pSoe)
{
	uint8 Index=Ram.Eeprom.SOESave.ControlSOESave.current_index;
	if(Index>=NUM_CONTROLSOE)
	{
		Index=0;
	}
	_SetControlSoe(Index, pSoe);
	Index++;
	if(Index>=NUM_CONTROLSOE)
	{
		Index=0;
	}
	_SetControlIndex(SOE_INDEX_LAST, Index);
}

void eepwri_AddMotorSOE(TMotorSOE * pSoe)
{
	uint8 Index=Ram.Eeprom.SOESave.MotorSOESave.current_index;
	if(Index>=NUM_MOTORSOE)
	{
		Index=0;
	}
	_SetMotorSoe(Index, pSoe);
	Index++;
	if(Index>=NUM_MOTORSOE)
	{
		Index=0;
	}
	_SetMotorIndex(SOE_INDEX_LAST, Index);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : eepwri_SentOneActionSOE
//	函数功能 : 通讯发送一条SOE的接口
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void eepwri_SentOneActionSOE(uint16 index_type)
{
	uint8 Index;

	L_ASSERT(index_type<NUM_COMM_PORT);
	
	Index=Ram.Eeprom.SOESave.ActionSOESave.comm_index;

	Index++;

	if(Index>=NUM_ACTIONSOE)
	{
		Index=0;
	}

	_SetActionIndex(index_type, Index);
}

void eepwri_SentOneAbnormalSOE(uint16 index_type)
{
	uint8 Index;

	L_ASSERT(index_type<NUM_COMM_PORT);
	
	Index=Ram.Eeprom.SOESave.AbnormalSOESave.comm_index;

	Index++;

	if(Index>=NUM_ABNORMALSOE)
	{
		Index=0;
	}

	_SetAbnormalIndex(index_type, Index);
}

void eepwri_SentOneDigitalSOE(uint16 index_type)
{
	uint8 Index;

	L_ASSERT(index_type<NUM_COMM_PORT);
	
	Index=Ram.Eeprom.SOESave.DigitalSOESave.comm_index;

	Index++;

	if(Index>=NUM_DIGITALSOE)
	{
		Index=0;
	}

	_SetDigitalIndex(index_type, Index);
}

void eepwri_SentOneRunSOE(uint16 index_type)
{
	uint8 Index;

	L_ASSERT(index_type<NUM_COMM_PORT);
	
	Index=Ram.Eeprom.SOESave.RunSOESave.comm_index;

	Index++;

	if(Index>=NUM_RUNSOE)
	{
		Index=0;
	}

	_SetRunIndex(index_type, Index);
}

void eepwri_SentOneControlSOE(uint16 index_type)
{
	uint8 Index;

	L_ASSERT(index_type<NUM_COMM_PORT);
	
	Index=Ram.Eeprom.SOESave.ControlSOESave.comm_index;

	Index++;

	if(Index>=NUM_CONTROLSOE)
	{
		Index=0;
	}

	_SetControlIndex(index_type, Index);
}

void eepwri_SentOneMotorSOE(uint16 index_type)
{
	uint8 Index;

	L_ASSERT(index_type<NUM_COMM_PORT);
	
	Index=Ram.Eeprom.SOESave.MotorSOESave.comm_index;

	Index++;

	if(Index>=NUM_MOTORSOE)
	{
		Index=0;
	}

	_SetMotorIndex(index_type, Index);
}

//清空动作SOE
void eepwri_ClearActionSOE(void)
{
	_ClearActionSOE();
}


//清空异常SOE
void eepwri_ClearAbnormalSOE(void)
{
	_ClearAbnormalSOE();
}

//清空开入变位SOE
void eepwri_ClearDigitalSOE(void)
{
	_ClearDigitalSOE();
}

//清空运行SOE
void eepwri_ClearRunSOE(void)
{
	_ClearRunSOE();
}

//清空控制SOE
void eepwri_ClearControlSOE(void)
{
	_ClearControlSOE();
}

//清空电机启动SOE
void eepwri_ClearMotorSOE(void)
{
	_ClearMotorSOE();
}
/************************************************************************/
//  通过报文修改设置的接口
/************************************************************************/
void eepwri_ModifySettingsByComm(uint8 * pData, uint16 nLen)
{
	TRunSOE soe;
	uint16 nCount=nLen /3;
	int16 i;
	for (i=0;i<nCount;i++) {
		_SetSetting(pData[i*3], MAKEWORD(pData[i*3+1],pData[i*3+2]));
		//保护定值逻辑初始化
		InitialProtLogicSetting(pData[i*3]);
#ifdef HAVE_RATEI
		//如果是电流定值，还需要初始化采样计算
		if(pData[i*3]==ID_SET_RATEDI)
		{
			MeasCalcParam_Initial();
		}
#endif
	}

	_Crc16Check(EEPROM_BLOCK_SETTING);
	
	//生成修改定值SOE
	soe.time=Now();
	soe.type=RUN_SETTING;
	eepwri_AddRunSOE(&soe);
}

void eepwri_ModifySysCfgsByComm(uint8 * pData, uint16 nLen)
{
	uint16 nCount=nLen /3;
	int16 i;
	for (i=0;i<nCount;i++) {
		_SetSysCfg(pData[i*3], MAKEWORD(pData[i*3+1], pData[i*3+2]));
		
		//通讯地址统一到一个地址
//  	if(pData[i*3]==ID_SYS_COMM1_ADDRESS)
//  	{
//  		_SetSysCfg(ID_SYS_COMM2_ADDRESS, MAKEWORD(pData[i*3+1], pData[i*3+2]));
//  	}
//  	else if(pData[i*3]==ID_SYS_COMM2_ADDRESS)
//  	{
//  		_SetSysCfg(ID_SYS_COMM1_ADDRESS, MAKEWORD(pData[i*3+1], pData[i*3+2]));
//  	}
	}

	_Crc16Check(EEPROM_BLOCK_SYSCFG);
}

void eepwri_ModifyDeviceModelsByComm(uint8 * pData, uint16 nLen)
{
	uint16 nCount=nLen /3;
	int16 i;
	for (i=0;i<nCount;i++) {
		_SetDeviceModel(pData[i*3], MAKEWORD(pData[i*3+1], pData[i*3+2]));
	}

	_Crc16Check(EEPROM_BLOCK_DEVICEMODEL);
	
	//装置选型初始化
	Initial_ModelSelect();
}

void eepwri_ModifyDiConfigsByComm(uint8 * pData, uint16 nLen)
{
	uint16 nCount=nLen /2;
	int16 i;
	for (i=0;i<nCount;i++) {
		_SetDiConfig(pData[i*2], pData[i*2+1]);
	}

	_Crc16Check(EEPROM_BLOCK_DIDOCONFIG);

	//开入开出配置初始化
	DiDoConfig_Initial();
}

void eepwri_ModifyDoConfigsByComm(uint8 * pData, uint16 nLen)
{
	uint16 nCount=nLen /2;
	int16 i;
	for (i=0;i<nCount;i++) {
		_SetDoConfig(pData[i*2], pData[i*2+1]);
	}

	_Crc16Check(EEPROM_BLOCK_DIDOCONFIG);

	//开入开出配置初始化
	DiDoConfig_Initial();
}

void eepwri_ModifyPrecisionMeasByComm(uint8 * pData, uint16 nLen)
{
	uint16 nCount=nLen /3;
	int16 i;
	for (i=0;i<nCount;i++) {
		_SetPrecisionMeas(pData[i*3], MAKEWORD(pData[i*3+1], pData[i*3+2]));
	}

	_Crc16Check(EEPROM_BLOCK_PRECMEAS);

	//重新初始化采样计算系数，这个与精度系数相关

	MeasCalcParam_Initial();
}

void eepwri_ModifyPrecisionProtByComm(uint8 * pData, uint16 nLen)
{
	uint16 nCount=nLen /3;
	int16 i;
	for (i=0;i<nCount;i++) {
		_SetPrecisionProt(pData[i*3], MAKEWORD(pData[i*3+1], pData[i*3+2]));
	}

	_Crc16Check(EEPROM_BLOCK_PRECPROT);

	//重新初始化采样计算系数，这个与精度系数相关

	MeasCalcParam_Initial();
}

//整体设置精度系数
void eepwri_SetPrecisionMeasWhole(TPrecision * pPrec)
{
	Ram.Eeprom.Precision_Meas=*pPrec;
	
	eeprom_WriteByRamAddr(&Ram.Eeprom.Precision_Meas, sizeof(TPrecision));
	_Crc16Check(EEPROM_BLOCK_PRECMEAS);
	//重新初始化采样计算系数，这个与精度系数相关

	MeasCalcParam_Initial();
}

//整体设置精度系数
void eepwri_SetPrecisionProtWhole(TPrecision * pPrec)
{
	Ram.Eeprom.Precision_Prot=*pPrec;
	
	eeprom_WriteByRamAddr(&Ram.Eeprom.Precision_Prot, sizeof(TPrecision));
	_Crc16Check(EEPROM_BLOCK_PRECPROT);
	//重新初始化采样计算系数，这个与精度系数相关

	MeasCalcParam_Initial();
}

void eepwri_ModifyEnergy(TTotalEnergy * pTotalE)
{
	Ram.Eeprom.save.TotalEnergy=*pTotalE;
	if(&Ram.TotalEnergy!=pTotalE)
	{
		Ram.TotalEnergy=*pTotalE;
	}
	
	//同时还需要将电能累计的小值给清掉
	memset(&Simple.PerEnergy,0,sizeof(TTotalEnergy));

	eeprom_WriteByRamAddr(&Ram.Eeprom.save.TotalEnergy, sizeof(TTotalEnergy));
}

//修改RTC时钟
/*
void eepwri_ModeifyRTCTime(TDateTime * pDate)
{
	TRtc rtc;
	DateTime2RtcTime(pDate, &Ram.Rtc.RtcTime);
	eeprom_WriteByRamAddr(&Ram.Rtc.RtcTime, sizeof(TRtcTime));
//从RTC中读取时钟当前时钟信息
	hd_EepromReadByteArray(0xD0, 0, sizeof(TRtc), &rtc);  //RTC
}
*/

void eepwri_StatisticPlus(uint16 uID)
{
	uint16 val=1+Ram.Eeprom.save.Statistic.Arr[uID];
	L_ASSERT(uID<NUM_STATISTICS);
	eepwri_SetStatistic(uID, val);
}


