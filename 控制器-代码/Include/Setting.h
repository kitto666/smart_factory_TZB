///////////////////////////////////////////////////////////////
//	文 件 名 : Setting.h
//	文件功能 : 设置相关模块
//	作    者 : yws
//	时    间 : 2009年5月1日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _SETTING_H
#define _SETTING_H

extern uint16 GetDefaultSettingValue(uint16 SettingID);

uint16 GetDefaultDeviceModelValue(uint16 DeviceModelID);
uint16 GetDefaultSysCfgValue(uint16 SysCfgID);
int16 GetDefaultPrecisionValue(uint16 PrecisionID);
const TSNumber * GetIeRange(uint16 MotorIe);
uint16 CheckSettingValue(uint16 SettingID, int32 val);
uint16 CheckDeviceModelValue(uint16 DeviceModelID, int32 val);
uint16 CheckSysCfgValue(uint16 SysCfgID, int32 val);
uint16 CheckPrecisionValue(uint16 PrecisionID, int32 val);
uint16 CheckDiConfigValue(uint16 diconfig);
uint16 CheckDoConfigValue(uint16 doconfig);

const TSettingDefine * FindSettingDefine(const TSettingDefine def[], uint16 num, uint16 uid );
const TProtTypes * FindProtTypeDefine(uint16 idProtType);
//读取定值的接口
#define GetSettingValue(SettingID) (Ram.Eeprom.Settings.Arr[SettingID])

//经过处理后的定值
#define GetLogicSettingValue(SettingID) (Ram.SettingsInLogic[SettingID])

//读取系统设置的接口
#define GetSysCfgValue(SysCfgID) (Ram.Eeprom.SysCfg.Arr[SysCfgID])

//读取工程配置的接口
#define GetDeviceModelValue(DeviceModelID) (Ram.Eeprom.DeviceModel.Arr[DeviceModelID])


//读取保护精度系数的接口
#define GetProtPrecisionValue(PrecisionID) (Ram.Eeprom.Precision_Prot.Arr[PrecisionID])

//读取测量精度系数的接口
#define GetMeasPrecisionValue(PrecisionID) (Ram.Eeprom.Precision_Meas.Arr[PrecisionID])

#ifdef GY_670
   //检测这个模式是否适合与当前模式选择
   #define IsAdaptCurrentModel(uModel)	((uModel)==MODEL_S) 
#else
//检测这个模式是否适合与当前模式选择
#define IsAdaptCurrentModel(uModel)		\
			(((uModel)==MODEL_S) ||		\
			((uModel)==MODEL_SP && GetDeviceModelValue(ID_DEVICEMODEL_MODEL_P)==MODEL_HAVE))
#endif
			
//检测当前状态下保护类型是否有效
#define IsProtTypeInUse(idProtType) (Ram.ProtInUse[(idProtType)-ID_SET_PROTTYPE])

#define IsSettingInUse(idSetting) (Ram.SettingInUse[idSetting])

//读取统计信息的接口
#define GetStatisticValue(StatisID) (Ram.Eeprom.save.Statistic.Arr[StatisID])

//增加调试统计信息的一些计数
#define DebugParamPlus(id) (Ram.DebugParam.Arr[id]++)
#define DebugParamAdd(id, count) (Ram.DebugParam.Arr[id]+=(count))

#ifdef _MAIN_CPU
void ram_SetSettingValue(uint16 uID, uint16 val);
#endif

const TSValue * FindEnumValue(const TSEnum * pSenum, uint16 val);

#endif
