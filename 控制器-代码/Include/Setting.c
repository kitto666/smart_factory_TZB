///////////////////////////////////////////////////////////////
//	文 件 名 : Setting.c
//	文件功能 : 设置相关模块
//	作    者 : yws
//	时    间 : 2009年5月1日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "DataStruct.h"
#include "Setting.h"
#include "Ram.h"
#include "trace.h"

///////////////////////////////////////////////////////////////
//	函 数 名 : GetDefaultValue
//	函数功能 : 返回默认值
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : TSettingDefine * pDefine
///////////////////////////////////////////////////////////////
uint16 GetDefaultValue(const TSettingDefine * pDefine)
{
	const TSNumber * pSNumber;
	const TSEnum * pSEnum;

	L_ASSERT(pDefine!=NULL);
	
	switch(pDefine->uType) {
	case SET_TYPE_NUMBER:
		{
			pSNumber=pDefine->pts;
			L_ASSERT(pSNumber!=NULL);
			return pSNumber->def;
		}
		break;
	case SET_TYPE_ENUM:
		{
			pSEnum=pDefine->pts;
			L_ASSERT(pSEnum!=NULL);
			return pSEnum->def;
		}
		break;
	default:
		L_ASSERT(FALSE);
	}
	
	return 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetDefaultSettingValue
//	函数功能 : 读取定值默认值
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint8 SettingID
///////////////////////////////////////////////////////////////
uint16 GetDefaultSettingValue(uint16 SettingID)
{
	const TSettingDefine * pDef=FindSettingDefine(SettingDefine, NUM_SETTINGS, SettingID);
	
	L_ASSERT(pDef!=NULL);

	if(pDef!=NULL)
	{
		return GetDefaultValue(pDef);
	}

	return 0;
}

//读取工程配置默认值
uint16 GetDefaultDeviceModelValue(uint16 DeviceModelID)
{
	const TSettingDefine * pDef=FindSettingDefine(DeviceModelDefine, NUM_DEVICEMODELS, DeviceModelID);
	
	L_ASSERT(pDef!=NULL);

	if(pDef!=NULL)
	{
		return GetDefaultValue(pDef);
	}

	return 0;
}

//读取系统设置默认值
uint16 GetDefaultSysCfgValue(uint16 SysCfgID)
{
	const TSettingDefine * pDef=FindSettingDefine(SysCfgDefine, NUM_SYSCFGS, SysCfgID);
	
	L_ASSERT(pDef!=NULL);

	if(pDef!=NULL)
	{
		return GetDefaultValue(pDef);
	}

	return 0;
}

//读取精度系数默认值
int16 GetDefaultPrecisionValue(uint16 PrecisionID)
{
	int i;
	for (i=0;i<NUM_PRECISIONS;i++) {
		if(PrecisionDefine[i].idSetting==PrecisionID)
			return PrecisionDefine[i].def;
	}

	L_ASSERT(FALSE);

	return 0;
}

const TSettingDefine * FindSettingDefine(const TSettingDefine def[], uint16 num, uint16 uid )
{
	int i;
	for (i=0;i<num;i++) {
		if(def[i].idSetting==uid)
		{
			return &def[i];
		}
	}

	return NULL;
}

const TProtTypes * FindProtTypeDefine(uint16 idProtType)
{
	int i;
	for (i=0;i<NUM_SETTINGTYPES;i++) {
		if(idProtType==ProtTypes[i].idProtType)
		{
			return &ProtTypes[i];
		}
	}

	return NULL;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckValue
//	函数功能 : 检查值是否合法
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : const TSettingDefine * pDefine,
//				 uint16 val
///////////////////////////////////////////////////////////////
uint16 CheckValue(const TSettingDefine * pDefine, int32 val)
{
	const TSNumber * pSNumber;
	const TSEnum * pSEnum;
	int i;

	L_ASSERT(pDefine!=NULL);

	switch(pDefine->uType) {
	case SET_TYPE_NUMBER:
		{
			pSNumber=pDefine->pts;
			L_ASSERT(pSNumber!=NULL);
			if(val>=pSNumber->min && val<=pSNumber->max)
			{
				return TRUE;
			}
		}
		break;
	case SET_TYPE_ENUM:
		{
			pSEnum=pDefine->pts;
			L_ASSERT(pSEnum!=NULL);
			for (i=0;i<pSEnum->count;i++) {
				if(val==pSEnum->pSValue[i].n)
					return TRUE;
			}
		}
		break;
	default:
		L_ASSERT(FALSE);
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckSettingValue
//	函数功能 : 检查定值的合法性
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 SettingID,		定值ID
//				 uint16 val				值
///////////////////////////////////////////////////////////////
uint16 CheckSettingValue(uint16 SettingID, int32 val)
{
	const TSettingDefine * pDef=FindSettingDefine(SettingDefine, NUM_SETTINGS, SettingID);
	
	L_ASSERT(pDef!=NULL);

	if(pDef!=NULL)
	{
		return CheckValue(pDef, val);
	}
	else
		return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckDeviceModelValue
//	函数功能 : 检查工程配置的合法性
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 DeviceModelID,
//				 uint16 val
///////////////////////////////////////////////////////////////
uint16 CheckDeviceModelValue(uint16 DeviceModelID, int32 val)
{
	const TSettingDefine * pDef=FindSettingDefine(DeviceModelDefine, NUM_DEVICEMODELS, DeviceModelID);

	L_ASSERT(pDef!=NULL);

	if(pDef!=NULL)
	{
		return CheckValue(pDef, val);
	}
	else
		return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckSysCfgValue
//	函数功能 : 检查系统设置的合法性
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 SysCfgID,
//				 uint16 val
///////////////////////////////////////////////////////////////
uint16 CheckSysCfgValue(uint16 SysCfgID, int32 val)
{
	const TSettingDefine * pDef=FindSettingDefine(SysCfgDefine, NUM_SYSCFGS, SysCfgID);

	L_ASSERT(pDef!=NULL);
	
	if(pDef!=NULL)
	{
		return CheckValue(pDef, val);
	}
	else
		return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckPrecisionValue
//	函数功能 : 检查精度系数的合法性
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 PrecisionID,
//				 int16 val
///////////////////////////////////////////////////////////////
uint16 CheckPrecisionValue(uint16 PrecisionID, int32 val)
{
	int i;
	for (i=0;i<NUM_PRECISIONS;i++) {
		if(PrecisionDefine[i].idSetting==PrecisionID)
		{
			if(val>=PrecisionDefine[i].min && val<=PrecisionDefine[i].max)
			{
				return TRUE;
			}
		}
	}
	
	L_ASSERT(FALSE);

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckDiConfigValue
//	函数功能 : 检查DI配置的合法性
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 diconfig
///////////////////////////////////////////////////////////////
uint16 CheckDiConfigValue(uint16 diconfig)
{
	int i;
	for (i=0;i<Def_DiName.count;i++) {
		if(Def_DiName.pSValue[i].n==diconfig)
			return TRUE;
	}
	
	return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : CheckDoConfigValue
//	函数功能 : 检查DO配置的合法性
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 doconfig
///////////////////////////////////////////////////////////////

uint16 CheckDoConfigValue(uint16 doconfig)
{
	int i;
	for (i=0;i<Def_DoName.count;i++) {
		if(Def_DoName.pSValue[i].n==doconfig)
			return TRUE;
	}

	return FALSE;
}

#ifdef _MAIN_CPU
///////////////////////////////////////////////////////////////
//	函 数 名 : ram_SetSettingValue
//	函数功能 : 设置内存中的定值，并且相应的更新保护逻辑中的定值项
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint16 uID,
//				 uint16 val
///////////////////////////////////////////////////////////////
void ram_SetSettingValue(uint16 uID, uint16 val)
{
	L_ASSERT(uID<NUM_SETTINGS);

	Ram.Eeprom.Settings.Arr[uID]=val;
	InitialProtLogicSetting(uID);
}
#endif

const TSValue * FindEnumValue(const TSEnum * pSenum, uint16 val)
{
	int i;
	const TSValue * pSValue;
	for (i=0;i<pSenum->count;i++)
	{
		pSValue=&pSenum->pSValue[i];
		if(val==pSValue->n)
		{
			return pSValue;
		}
	}
	
	return NULL;
}

