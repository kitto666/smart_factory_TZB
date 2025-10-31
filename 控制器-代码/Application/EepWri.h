///////////////////////////////////////////////////////////////
//	文 件 名 : EepWri.h
//	文件功能 : 写EEPROM数据
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _EEPROM_WRITE_H
#define _EEPROM_WRITE_H

#include "LmcInc.h"
/************************************************************************/
//	修改单个设置值的接口
/************************************************************************/
void eepwri_SetSetting(uint16 uID, uint16 val);
void eepwri_SetSysCfg(uint16 uID, uint16 val);
void eepwri_SetDeviceModel(uint16 uID, uint16 val);
void eepwri_SetPrecisionProt(uint16 uID, uint16 val);
void eepwri_SetPrecisionMeas(uint16 uID, uint16 val);
void eepwri_SetDiConfig(uint16 uID, uint16 val);
void eepwri_SetDoConfig(uint16 uID, uint16 val);
void eepwri_SetStatistic(uint16 uID, uint16 val);

/************************************************************************/
//	新增一个SOE的接口
/************************************************************************/
void eepwri_AddActionSOE(TActionSOE * pSoe);
void eepwri_AddAbnormalSOE(TAbnormalSOE * pSoe);
void eepwri_AddDigitalSOE(TDigitalSOE * pSoe);
void eepwri_AddRunSOE(TRunSOE * pSoe);
void eepwri_AddControlSOE(TRunSOE * pSoe);
void eepwri_AddMotorSOE(TMotorSOE * pSoe);
/************************************************************************/
//	已发送一个SOE的接口
/************************************************************************/
void eepwri_SentOneActionSOE(uint16 index_type);
void eepwri_SentOneAbnormalSOE(uint16 index_type);
void eepwri_SentOneDigitalSOE(uint16 index_type);
void eepwri_SentOneRunSOE(uint16 index_type);
void eepwri_SentOneControlSOE(uint16 index_type);
void eepwri_SentOneMotorSOE(uint16 index_type);
/************************************************************************/
//	清空SOE的接口
/************************************************************************/
void eepwri_ClearActionSOE(void);
void eepwri_ClearAbnormalSOE(void);
void eepwri_ClearDigitalSOE(void);
void eepwri_ClearRunSOE(void);
void eepwri_ClearControlSOE(void);
void eepwri_ClearMotorSOE(void);
/************************************************************************/
//  通过报文修改设置的接口
/************************************************************************/
void eepwri_ModifySettingsByComm(uint8 * pData, uint16 nLen);
void eepwri_ModifySysCfgsByComm(uint8 * pData, uint16 nLen);
void eepwri_ModifyDeviceModelsByComm(uint8 * pData, uint16 nLen);
void eepwri_ModifyDiConfigsByComm(uint8 * pData, uint16 nLen);
void eepwri_ModifyDoConfigsByComm(uint8 * pData, uint16 nLen);
void eepwri_ModifyPrecisionMeasByComm(uint8 * pData, uint16 nLen);
void eepwri_ModifyPrecisionProtByComm(uint8 * pData, uint16 nLen);

/************************************************************************/
//  整体设置的接口
/************************************************************************/
void eepwri_SetPrecisionMeasWhole(TPrecision * pPrec);
void eepwri_SetPrecisionProtWhole(TPrecision * pPrec);

/************************************************************************/
//  EEPROM中保存量的接口
/************************************************************************/
void eepwri_ModifyEnergy(TTotalEnergy * pTotalE);
/************************************************************************/
//  RTC时钟修改 , 
//  yws@2015-10-04: STM32F207自己有RTC，所以不需要外部RTC，去掉外部RTC写函数
/************************************************************************/
//void eepwri_ModeifyRTCTime(TDateTime * pDate);

/************************************************************************/
//  统计信息增加一次的接口
/************************************************************************/
void eepwri_StatisticPlus(uint16 uID);

#endif

