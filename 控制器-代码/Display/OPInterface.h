///////////////////////////////////////////////////////////////
//	文 件 名 : OPInterface.h
//	文件功能 : 界面操作的接口
//	作    者 : 
//	创建时间 : 
//	项目名称 : 
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////

#ifndef _OPINTERFACE_H
#define _OPINTERFACE_H

#ifdef _DISP_CPU

/************************************************************************\
 * 单个定值操作接口(读操作)
\************************************************************************/
uint8 OP_GetSettingValue  (uint8 uID, int32 &val);
uint8 OP_GetSysCfg        (uint8 uID, int32 &val);
uint8 OP_GetDeviceModel   (uint8 uID, int32 &val);
uint8 OP_GetPrecisionProt (uint8 uID, int32 &val);
uint8 OP_GetPrecisionMeas (uint8 uID, int32 &val);
uint8 OP_GetDiConfig      (uint8 uID, int32 &val);
uint8 OP_GetDoConfig      (uint8 uID, int32 &val);
uint8 OP_GetStaticis      (uint8 uID, int32 &val);

/************************************************************************\
 * 单个定值操作接口(写操作)
\************************************************************************/
uint8 OP_SetSettingValue  (uint8 uID, int32 val);
uint8 OP_SetSysCfg        (uint8 uID, int32 val);
uint8 OP_SetDeviceModel   (uint8 uID, int32 val);
uint8 OP_SetPrecisionProt (uint8 uID, int32 val);
uint8 OP_SetPrecisionMeas (uint8 uID, int32 val);
uint8 OP_SetDiConfig      (uint8 uID, int32 val);
uint8 OP_SetDoConfig      (uint8 uID, int32 val);
uint8 OP_SetStaticis      (uint8 uID, int32 val);

/************************************************************************\
 * 控制操作接口
\************************************************************************/
uint8 OP_CTR_CorrectTime  (TDateTime     *pTime);
uint8 OP_CTR_CorrectEnergy(TTotalEnergy  *pEnergy);
uint8 OP_CTR_LocalControl (uint8 nControlNo,  uint8 nControlTyoe);
//uint8 OP_CTR_RemoteControl(uint8 nControlNo,  uint8 nControlType);
uint8 OP_CTR_DbgSwitch    (uint8 bEnter);
uint8 OP_CTR_Reset        (void);// 信号复归
uint8 OP_CTR_ReStart      (void);// 重新启动
uint8 OP_InitEEprom       (uint8 nEeprom);
void *OP_GetEnergyPtr     (void);
uint8 OP_PrecisionAuto    (uint8 nPrecisionType);

/************************************************************************\
 * 报告读取操作接口
\************************************************************************/
void OP_SOE_CetCurrentAbnormal(TAbnormal& abl);
int16 OP_soe_GetSOEEventType(uint16 uEvent);           //yws@2015-10-01: Display模块与main模块数据交互层函数 

/************************************************************************\
*	得到SOE事件实际数目的接口
\************************************************************************/
uint8  OP_SOE_GetCurrentAblSOECount  (uint8 &nCount);
uint8  OP_SOE_GetActionSOECount      (uint8 &nCount);
uint8  OP_SOE_GetAbnormalSOECount    (uint8 &nCount);
uint8  OP_SOE_GetDigitalSOECount     (uint8 &nCount);
uint8  OP_SOE_GetRunSOECount         (uint8 &nCount);
uint8  OP_SOE_GetControlSOECount     (uint8 &nCount);
uint8  OP_SOE_GetStartUpSOE          (uint8 &nCount);
uint8  OP_SOE_GetTraceMainSOECount   (uint8 &nCount); 
//uint8  OP_SOE_GetTraceDispSOECount   (uint8 &nCount);
uint16  OP_soe_GetNewSoeCount         (uint16 nCount);       //yws@2015-10-01: Display模块与main模块数据交互层函数 

/************************************************************************\
*	得到指定SOE事件编号的存储单元
\************************************************************************/
uint8 OP_SOE_GetCurrentAblSOEType    (uint8 index); // 得到当前指定序号异常类型
void *OP_SOE_GetActionSOEPtr         (uint8 index);
void *OP_SOE_GetAbnormalSOEPtr       (uint8 index);
void *OP_SOE_GetDigitalSOEPtr        (uint8 index);
void *OP_SOE_GetRunSOEPtr            (uint8 index);
void *OP_SOE_GetControlSOEPtr        (uint8 index);
void *OP_SOE_GetStartUpSOEPtr        (uint8 index);
void *OP_SOE_GetTraceMainSOEPtr      (uint8 index);
//void *OP_SOE_GetTraceDispSOEPtr      (uint8 index);
uint8 OP_GetAbnormalPosByType(uint8 type);           // yws@2015-10-01: Display模块与main模块数据交互层函数 

/************************************************************************\
*   清除SOE事件
\************************************************************************/
uint8 OP_SOE_ClrActionSOE    (void);
uint8 OP_SOE_ClrAbnormalSOE  (void);
uint8 OP_SOE_ClrDigitalSOE   (void);
uint8 OP_SOE_ClrRunSOE       (void);
uint8 OP_SOE_ClrControlSOE   (void);
uint8 OP_SOE_ClrStartUpSOE   (void);
uint8 OP_soe_ClearNewSoe(uint8 soeType);        // yws@2015-10-01: Display模块与main模块数据交互层函数 

/*-----------------------------------------------------------------------
* 其他数据读取操作; yws@2015-10-01: Display模块与main模块数据交互层函数 
*------------------------------------------------------------------------*/
int16 OP_NormalizeAngle(int16 angle);         // yws@2015-10-01: Display模块与main模块数据交互层函数 
uint16 OP_GetDigiInIDByBitPos(uint16);        // yws@2015-10-01: Display模块与main模块数据交互层函数 
uint16 OP_GetDigiOutIDByBitPos(uint16);       // yws@2015-10-01: Display模块与main模块数据交互层函数 
/************************************************************************\
*   调试态下的操作
\************************************************************************/
// 进入调试态
uint8 OP_DEBUG_ENTER     (void);
// 退出调试态
uint8 OP_DEBUG_EXIT      (void);
// 生成SOE
uint8 OP_DEBUG_GENSOE(uint8 uEvent);
// 开出检查
uint8 OP_DEBUG_DOCHECK   (uint8 nIndex, uint8 bClose );
uint8 OP_DEBUG_GETDO(uint8 nIndex);
// 4~20ma 输出检查
//uint8 OP_DEBUG_AOCHECK   (uint8 nPort, uint16 value);
// 得到本次装置运行调试相关的一些信息
uint8 OP_DEBUG_GETDBGPARA(void);




#endif	//_DISP_CPU
#endif

