///////////////////////////////////////////////////////////////
//	文 件 名 : Init.c
//	文件功能 : 软件初始化模块
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "Init.h"
#include "SelfChk.h"
#include "Eeprom.h"
#include "EepWri.h"
#include <string.h>
#include <stdio.h>
#include "soe.h"
#include "CtrlLogic.h"
#include "ProtLogic.h"
#include "board.h"
#include "MsgStruct.h"
#include "Public.h"


extern void Reset_Handler(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : InitHotRamAram
//	函数功能 : 上电内存检查区域初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void InitHotRamAram(void)
{
	int16 i;

	//自检内存区域1
	for (i=0;i<NUM_HOTRAMAREA;i++) {
		RamCheck1.hotRamArea[i]=RAM_CHECK;
	}
	RamCheck1.cpuflag=START_HOT;
	RamCheck1.reset_type=0;

	//	自检内存区域2
	for (i=0;i<NUM_HOTRAMAREA;i++) {
		RamCheck2.hotRamArea[i]=RAM_CHECK;
	}
	RamCheck2.cpuflag=START_HOT;
	RamCheck2.reset_type=0;

}

///////////////////////////////////////////////////////////////
//	函 数 名 : CoolOrHot
//	函数功能 : 上电状态冷热启动判断
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : uint16
//	参数说明 : void
///////////////////////////////////////////////////////////////
uint16 CoolOrHot(void)
{
	int16 i;
	//标志位不是热启动标志也不是复归标志，则为冷启动
	//需要两块内存区域的标志都检测
	if(RamCheck1.cpuflag!=START_HOT)
	{
		return START_COOL;
	}
	
	//如果两块内存标志不相同，则表示是冷启动
	if(RamCheck1.cpuflag!=RamCheck2.cpuflag)
	{
		return START_COOL;
	}

	//内存上电检查区域如果不符合要求，也是冷启动
	for (i=0;i<NUM_HOTRAMAREA;i++) {
		if(RamCheck1.hotRamArea[i]!=RAM_CHECK)
		{
			return START_COOL;
		}
	}

	for (i=0;i<NUM_HOTRAMAREA;i++) {
		if(RamCheck2.hotRamArea[i]!=RAM_CHECK)
		{
			return START_COOL;
		}
	}

	return RamCheck1.cpuflag;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadEeprom
//	函数功能 : EEPROM初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ReadEeprom(void)
{
	TEeprom * pEepromInRam=&Ram.Eeprom;
	uint8 * pBlockStart;
	int16 nBlockLen;
	
	Initial_WriteEeprom();

	//读取Eeprom记录到内存映射
	hd_EepromReadByteArray(EEPROM_U64, 0, sizeof(TEeprom), pEepromInRam);

	//如果定值校验不对，则延时一段时间，重新读取EEPROM
	hd_DelayMS(1000);
	
	if(pEepromInRam->Settings_flag!=EEPROM_FLAG)
	{
		L_ASSERT("ReadEeprom : EEPROM Read Error First!");
		//如果定值校验不对，则延时一段时间，重新读取EEPROM
		hd_DelayMS(1000);
		hd_EepromReadByteArray(EEPROM_U64, 0, sizeof(TEeprom), pEepromInRam);

		if(pEepromInRam->Settings_flag!=EEPROM_FLAG)
		{
			L_ASSERT("ReadEeprom : EEPROM Read Error Second!");
			//如果定值校验不对，则延时一段时间，重新读取EEPROM
			hd_DelayMS(1000);
			hd_EepromReadByteArray(EEPROM_U64, 0, sizeof(TEeprom), pEepromInRam);
		}
	}

/************************************************************************/
//	在初始化部分允许进行同步写EEPROM操作
/************************************************************************/
	/*
		装置上电时，只做SOE和SAVE的检查
	*/

	//SOE
	if(pEepromInRam->soe_flag!=EEPROM_FLAG)
	{
		//重新初始化该区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_SOE, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);
		
		pEepromInRam->soe_flag=EEPROM_FLAG;

		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->soe_flag, nBlockLen+2*sizeof(uint16));
	}
  hd_DelayMS(1000);
	
	//SAVE
	if(pEepromInRam->save_flag!=EEPROM_FLAG)
	{
		//重新初始化该区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_SAVE, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);

		pEepromInRam->save_flag=EEPROM_FLAG;
		
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->save_flag, nBlockLen+2*sizeof(uint16));
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Initial_Variable
//	函数功能 : 变量初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Initial_Variable(void)
{
	//测量值初始化
	memset(&Ram.ProtMeasure, 0, sizeof(TProtMeasure));
	memset(&Ram.CurrentMeasure, 0, sizeof(TMeasure));
	//初始化系统频率为50Hz
	Ram.CurrentMeasure.Stu.f=5000;

	//开入开出初始化
	//硬件
	Ram.udigital_in=0;
	Ram.udigital_out=0;
	//内部量
	Ram.din=0;
//	Ram.dinEx=0;
#ifdef HAVE_CLOSE
	Ram.Close_Flag=0;
	Ram.Close_Charge_Flag = 0;
#endif

	Ram.dout=0;
	Ram.uLed=0;
	//装置异常情况初始化
	Ram.abnormal.i=0;
	//总信号清除
	Ram.TotalSignal.i=0;
	//电能量初始化
	Ram.TotalEnergy=Ram.Eeprom.save.TotalEnergy;
	
#ifdef IS_MOTOR
	//电机运行时间
	Ram.MotorRunDay=GetStatisticValue(STATIS_MOTORRUNDAY);
	Ram.MotorRunHour=GetStatisticValue(STATIS_MOTORRUNHOUR);
#endif
	//异常
	Ram.abnormal.i=0;
	//Trace SOE 初始化
	memset(&Ram.TraceSOEQueue, 0, sizeof(TTraceSOEQueue));

	memset(&Ram.DebugParam, 0, sizeof(TDebugParam));
	
	//SOE计数初始化
	memset(&Ram.nNewSoeCount, 0, sizeof(uint16)*SOE_TYPECOUNT);
}


///////////////////////////////////////////////////////////////
//	函 数 名 : Initial_ModelSelect
//	函数功能 : 根据装置的功能选配情况初始化定值，保护等信息
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Initial_ModelSelect(void)
{
	int i;
	const TMeasureDefine * pDef;
	
	memset(Ram.ProtInUse, 0, MAX_PROTTYPES*sizeof(uint8) );
	memset(Ram.SettingInUse, 0, NUM_SETTINGS*sizeof(uint8) );
	

	for (i=0;i<NUM_SETTINGTYPES;i++) 
	{
		if(IsAdaptCurrentModel(ProtTypes[i].uModel))
		{
			Ram.ProtInUse[i]=TRUE;
		}
	}

	for (i=0;i<NUM_SETTINGS;i++) {
		if(IsProtTypeInUse(SettingDefine[i].ProtType))
		{
			Ram.SettingInUse[i]=TRUE;
		}
	}
	
	//处理外部通讯需要传送的测值
	Ram.MeasureSend.nCount=0;
//	if(Ram.ConfigFlashPaser.nMeasureLen && Ram.ConfigFlashPaser.pMeasure)
//	{
//		for (i=0;i<Ram.ConfigFlashPaser.nMeasureLen;i++)
//		{
//			if(GetMeasPosByID(Ram.ConfigFlashPaser.pMeasure[i]) < NUM_MEASURES)
//				Ram.MeasureSend.Meas[Ram.MeasureSend.nCount++]=Ram.ConfigFlashPaser.pMeasure[i];
//		}
//	}
//	else
	{
		//按照默认发送
		for (i=0;i<NUM_MEASURES;i++) {
			pDef=&MeasDefine[i];
			if(pDef->bSend)
			{
				Ram.MeasureSend.Meas[Ram.MeasureSend.nCount++]=pDef->idMeasure;
			}
		}
	}
	
	//开入开出配置初始化
	DiDoConfig_Initial();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : PowerOn_Check
//	函数功能 : 上电检查配置信息，等
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void PowerOn_Check(void)
{
	int i;
	//内存自检
	SelfChk_Ram();
	
	//EEPROM第一个标志位出错，说明EEPROM都是错误的
	if(Ram.Eeprom.Settings_flag!=EEPROM_FLAG)
	{
		SelfChk_Abnormal(ABNORMAL_EEPROM);
		L_TRACE("EEPROM PowerOn flag Check Error");		
	}
	//定值自检
	SelfChk_Setting();
	//保护精度系数自检
	SelfChk_PrecisionProt();
	//测量精度系数自检
	SelfChk_PrecisionMeas();
	//系统设置自检
	SelfChk_SysCfg();
	//工程配置自检
	SelfChk_DeviceModel();
	//DI.DO设置自检
	SelfChk_DiDoConfig();
	//时钟检查
	SelfChk_Clock();
	
	//定值合法性检查
	if(!Ram.abnormal.b.setting)
	{
		for (i=0;i<NUM_SETTINGS;i++) {
			if(!CheckSettingValue(i, Ram.Eeprom.Settings.Arr[i]))
			{
				SelfChk_Abnormal(ABNORMAL_SETTING);
				L_TRACE("Setting PowerOn Check Error");
				break;
			}
		}
	}
	
	//工程配置的值合法性检查
	if(!Ram.abnormal.b.dbgcfg)
	{
		for (i=0;i<NUM_DEVICEMODELS;i++) {
			if(!CheckDeviceModelValue(i, Ram.Eeprom.DeviceModel.Arr[i]))
			{
				SelfChk_Abnormal(ABNORMAL_DBGCFG);
				L_TRACE("DeviceModel PowerOn Check Error");
				break;
			}
		}
	}

	//系统设置的值合法性检查
	if (!Ram.abnormal.b.syscfg) 
	{
		for (i=0;i<NUM_SYSCFGS;i++) {
			if(!CheckSysCfgValue(i, Ram.Eeprom.SysCfg.Arr[i]))
			{
				SelfChk_Abnormal(ABNORMAL_SYSCFG);
				L_TRACE("SystemConfig PowerOn Check Error");
				break;
			}
		}
	}

	//DI.DO设置的合法性检查
	if(!Ram.abnormal.b.didoconfig)
	{
		for (i=0;i<DI_MAXCOUNT;i++) {
			if(!CheckDiConfigValue(Ram.Eeprom.DiDoConfig.DiConfig[i]))
			{
				SelfChk_Abnormal(ABNORMAL_DIDOCONFIG);
				L_TRACE("DiConfig PowerOn Check Error");
				break;
			}
		}

		for (i=0;i<DO_MAXCOUNT;i++) {
			if(!CheckDoConfigValue(Ram.Eeprom.DiDoConfig.DoConfig[i]))
			{
				SelfChk_Abnormal(ABNORMAL_DIDOCONFIG);
				L_TRACE("DoConfig PowerOn Check Error");
				break;
			}
		}
	}

	//保护精度系数合法性检查
	if(!Ram.abnormal.b.prot_precision)
	{
		for (i=0;i<NUM_PRECISIONS;i++) 
		{
			if(!CheckPrecisionValue(i, GetProtPrecisionValue(i)))
			{
				SelfChk_Abnormal(ABNORMAL_PROT_PRECISION);
				L_TRACE("PrecisionProt PowerOn Check Error");
				break;
			}
		}
	}

	//测量精度系数合法性检查
	if (!Ram.abnormal.b.meas_precision) 
	{
		for (i=0;i<NUM_PRECISIONS;i++) {
			if(!CheckPrecisionValue(i, GetMeasPrecisionValue(i)))
			{
				SelfChk_Abnormal(ABNORMAL_MEAS_PRECISION);
				L_TRACE("PrecisionMeas PowerOn Check Error");
				break;
			}
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SystemTime_Initial
//	函数功能 : 系统时钟初始化
//	处理过程 : 
//	备    注 : 在软件初始化时进行 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SystemTime_Initial(void)
{
	TDateTime time;
//memset(&Ram.Rtc,0,sizeof(TRtc));
	//从RTC中读取时钟当前时钟信息
//	hd_EepromReadByteArray(RTC, 0, sizeof(TRtc), &Ram.Rtc);
	//RTC读出的是BCD信息，也就是 如果值为0x12，则实际的就是12月

	//转换时钟信息到当前
//	RtcTime2DateTime(&Ram.Rtc.RtcTime, &time);
	hd_rtc_read_time(&time);   // yws@2015-10-04: 读取内部RTC的值
	//检查RTC时钟是否正确  
	if(CheckTime(&time))
	{
		Ram.now=time;
	}
	else
	{
		SelfChk_Abnormal(ABNORMAL_CLOCK);
		L_TRACE("Clock PowerOn Check Error");
		time.y=15;
		time.mon=10;
		time.d=5;
		time.h=0;
		time.min=0;
		time.s=0;
		
		Ram.now=time;
	}
}

uint8 CheckExeCodeSum(uint32 uExeCodeLen, uint32 uCheckSum)
{
	uint32 uSum=0;
	int i;
	char * p=(char *)CHIPFLASH_BEGIN;
	for (i=0;i<uExeCodeLen;i++) {
		uSum+=p[i];
	}

	return (uCheckSum==uSum);
}

//初始化软件加载时间
void SoftLoadTime_Initial(void)
{
//	uint32 uPtr=*((volatile uint32 *)PRT_CRP_ADDR);
//	TFlashInfo * pFlashInfo;
	//清零
	memset(&Ram.dtBuildTime, 0, sizeof(TDateTime));
	memset(&Ram.dtLoadTime, 0, sizeof(TDateTime));
	
	/** 获取加载时间 **/
/*	if(uPtr!=0x87654321 && uPtr>CHIPFLASH_BEGIN && uPtr<CHIPFLASH_END)
	{
		pFlashInfo=(TFlashInfo *)uPtr;
		
		if(pFlashInfo->begin_flag==FLASHINFO_FLAG &&
			pFlashInfo->end_flag==FLASHINFO_FLAG)
		{
			//本段代码有效
			
			//获取加载时间
			Ram.dtLoadTime=pFlashInfo->dtUploadTime;

			//检测代码校验和
			if(!CheckExeCodeSum(pFlashInfo->uExeCodeLen, pFlashInfo->uCheckSum))
			{
				SelfChk_Abnormal(ABNORMAL_EXECODE);
			}
		}
	}
*/	
	/***获取编译时间***/
	Ram.dtBuildTime=GetBuildTime();
}

//解析波特率
void cf_PaserBaudRate(void)
{
//	const uint8 * pBuadRate;
//	if(Ram.ConfigFlashPaser.nBaudRateLen>=4 && Ram.ConfigFlashPaser.pBaudRate)
//	{
//		pBuadRate=Ram.ConfigFlashPaser.pBaudRate;
//		Ram.ConfigFlashPaser.nBaudRate=pBuadRate[0]+(pBuadRate[1]<<8)+
//						(pBuadRate[2]<<16)+(pBuadRate[3]<<24);
//	}
}

//解析工程选配信息
void cf_PaserDeviceModel(void)
{
//	const uint8 * pData;
//	uint16 nCount;
//	int i;
//	uint8 nID;
//	uint16 nValue;
//	if(Ram.ConfigFlashPaser.nDeviceModelLen>0 && Ram.ConfigFlashPaser.pDeviceModel)
//	{
//		pData=Ram.ConfigFlashPaser.pDeviceModel;
//		nCount=Ram.ConfigFlashPaser.nDeviceModelLen/3;
//		for (i=0;i<nCount;i++)
//		{
//			nID=pData[i*3];
//			nValue=MAKEWORD(pData[i*3+1], pData[i*3+2]);
//			if(nID<NUM_DEVICEMODELS)
//			{
//				if(CheckDeviceModelValue(nID, nValue))
//				{
//					Ram.Eeprom.DeviceModel.Arr[nID]=nValue;
//				}
//			}
//		}
//	}
}

//解析开入配置
void cf_PaserDiConfig(void)
{
//	const uint8 * pData;
//	uint16 nCount;
//	int i;
//	uint8 nID;
//	uint16 nValue;
//	if(Ram.ConfigFlashPaser.nDiConfigLen>0 && Ram.ConfigFlashPaser.pDiConfig)
//	{
//		pData=Ram.ConfigFlashPaser.pDiConfig;
//		nCount=Ram.ConfigFlashPaser.nDiConfigLen/2;
//		for (i=0;i<nCount;i++)
//		{
//			nID=pData[i*2];
//			nValue=pData[i*2+1];
//			if(nID<DI_REALCOUNT)
//			{
//				if(CheckDiConfigValue(nValue))
//				{
//					Ram.Eeprom.DiDoConfig.DiConfig[nID]=nValue;
//				}
//			}
//		}
//	}	
}

//解析开出配置
void cf_PaserDoConfig(void)
{
//	const uint8 * pData;
//	uint16 nCount;
//	int i;
//	uint8 nID;
//	uint16 nValue;
//	if(Ram.ConfigFlashPaser.nDoConfigLen>0 && Ram.ConfigFlashPaser.pDoConfig)
//	{
//		pData=Ram.ConfigFlashPaser.pDoConfig;
//		nCount=Ram.ConfigFlashPaser.nDoConfigLen/2;
//		for (i=0;i<nCount;i++)
//		{
//			nID=pData[i*2];
//			nValue=pData[i*2+1];
//			if(nID<DO_MAXCOUNT)
//			{
//				if(CheckDoConfigValue(nValue))
//				{
//					Ram.Eeprom.DiDoConfig.DoConfig[nID]=nValue;
//				}
//			}
//		}
//	}	
}

static void PaserConfigFlashAddr(int nType, const uint8 * pBuff, int nDataLen)
{
//	switch(nType) {
//	case CONFIG_FLASH_DEVICEMODEL:		//装置选型配置
//		{
//			Ram.ConfigFlashPaser.pDeviceModel=pBuff;
//			Ram.ConfigFlashPaser.nDeviceModelLen=nDataLen;
//		}
//		break;
//	case CONFIG_FLASH_MEASURE:			//装置测量值配置
//		{
//			Ram.ConfigFlashPaser.pMeasure=pBuff;
//			Ram.ConfigFlashPaser.nMeasureLen=nDataLen;			
//		}
//		break;
//	case CONFIG_FLASH_DICONFIG:		//开入配置
//		{
//			Ram.ConfigFlashPaser.pDiConfig=pBuff;
//			Ram.ConfigFlashPaser.nDiConfigLen=nDataLen;
//		}
//		break;
//	case CONFIG_FLASH_DOCONFIG:		//开出配置
//		{
//			Ram.ConfigFlashPaser.pDoConfig=pBuff;
//			Ram.ConfigFlashPaser.nDoConfigLen=nDataLen;
//		}
//		break;
//	case CONFIG_FLASH_SETTING:			//定值配置
//		{
//
//		}
//		break;
//	case CONFIG_FLASH_SYSCFG:			//系统设置配置
//		{
//
//		}
//		break;
//	case CONFIG_FLASH_DBGPORT_BAUD:		//显示接口波特率
//		{
//			Ram.ConfigFlashPaser.pBaudRate=pBuff;
//			Ram.ConfigFlashPaser.nBaudRateLen=nDataLen;			
//		}
//		break;
//	case CONFIG_FLASH_DESC:				//描述性信息
//		{
//			Ram.ConfigFlashPaser.pDescString=pBuff;
//			Ram.ConfigFlashPaser.nDescStringLen=nDataLen;				
//		}
//		break;
//	}
}

static void LoadDataBuffer(const uint8 * pBuff, int nDataLen)
{
	//TLV结构
	int nIndex=0;
	uint8 nType,nLen;
	const uint8 * pData;
	while (nIndex<nDataLen) 
	{
		//类型
		nType=pBuff[nIndex];
		//长度
		nLen=pBuff[nIndex+1];

		pData=&pBuff[nIndex+2];

		nIndex+=nLen+2;

		if(nIndex <= nDataLen)
		{
			//解析数据存储地址划分
			PaserConfigFlashAddr(nType,pData, nLen);
		}
	}
}

//Flash中硬件配置信息初始化
void ConfigFlash_Initial(void)
{
//	const TConfigFlash * pConfigFlash=Ram.pConfigFlash=(const TConfigFlash *)CONFIG_FLASH_ADDR;
//	uint32 nDataLen;
//	uint16 crc;
//
//	memset(&Ram.ConfigFlashPaser, 0, sizeof(TConfigFlashPaser));
//
//	//调试口波特率默认值
//	Ram.ConfigFlashPaser.nBaudRate=9600;
//	
//	//开始解析配置
//
//	//前4字节的校验位检查
//	if(pConfigFlash->flag!=FLASHINFO_FLAG)
//	{
//		return;
//	}
//
//	//数据区长度
//	nDataLen= pConfigFlash->nDataLen;
//	if(nDataLen==0)
//	{
//		//TRACE("数据区大小为零\n");
//		return;
//	}
//
//	//CRC校验
//	crc=MAKEWORD(pConfigFlash->Data[nDataLen], pConfigFlash->Data[nDataLen+1]);
//	if(crc16((uint8 *)pConfigFlash, nDataLen+8)!=crc)
//	{
//		//TRACE("CRC16校验失败\n");
//		return;
//	}
//
//	LoadDataBuffer(pConfigFlash->Data, nDataLen);
	
	//解析波特率设定
	//cf_PaserBaudRate();

}

///////////////////////////////////////////////////////////////
//	函 数 名 : Initial_All
//	函数功能 : 装置上电软件初始化接口函数
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月12日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Initial_All(void)
{
	TRunSOE soe;
	uint16 uCoolOrHot=CoolOrHot();		//首先判断冷热启动
	//uint16 reset_type=RamCheck1.reset_type;
	InitHotRamAram();					//重新初始化冷热内存区域	

	if(uCoolOrHot!=START_HOT)			//复归或者冷启动
	{	
		//Config Flash
		ConfigFlash_Initial();
		//EEPROM初始化
		ReadEeprom();
		
		//变量初始化
		Initial_Variable();	

		//初始化时钟信息
		SystemTime_Initial();

		//初始化功能选配
		Initial_ModelSelect();

		//DI开入处理初始化
		DiChange_Initial();
		
		//上电检查合法性
		PowerOn_Check();

		Initial_ProtLogic();

		SoftLoadTime_Initial();
	}
	
	//软件定时器初始化
	SoftTimer_Initial();
	
	//AD采样初始化
	ADSimple_Initial();
	
	//控制逻辑初始化
	Initial_CtrlLogic();

	//全部初始化完成后处理运行事件
	if(uCoolOrHot==START_COOL)
	{
		//冷启动
		soe.time=Now();
		soe.type=RUN_COOL_STARTUP;
		soe_AddRunSOE(&soe);

		L_TRACE("Cool Start");
	}
	else									//看门狗复位
	{
		L_TRACE("Watch Dog Reset");
	}
}

//信号复归
void SignalReset(uint16 reset_type)
{
	//首先生成SOE
	TRunSOE soe;
	soe.time=Now();
	soe.type=reset_type;
	soe_AddRunSOE(&soe);

	/*装置不重启，只是复位信号*/
	//自检异常复归
	Ram.abnormal.i=0;
	ClearDigiOut(DOCONFIG_SELFTEST);

	//告警信号出口复归
	Reset_ProtLogic();

	// 传送带物品数量复归
	Clear_Production_Num();
}

//装置重启,相当于冷启动
void ResetAndReturn(uint16 reset_type)
{
	RamCheck1.reset_type=RamCheck2.reset_type=reset_type;
	RamCheck1.cpuflag=RamCheck2.cpuflag=START_COOL;
	//点亮所有灯，通知装置重启了
	hd_SetLed(0xffff);
	
	//保存数据
	SaveToEeprom();

	//将全部EERPOM数据都写完再复归
	ClearMs(ONE_MSTIMER);
	//复归最大等待时间为5S ，并且复归至少等待200ms
	while( (GetMs(ONE_MSTIMER)<=5000 && eeprom_HaveOperator())|| (GetMs(ONE_MSTIMER)< 200))
	{
		//EEPROM写操作处理
		WriteEepromProc_InMainCycle();

		//清狗
		hd_ClearWatchDog();
	}
	//reset 复位
	Reset_Handler();
}

extern void cf_PaserDeviceModel(void);
extern void cf_PaserDiConfig(void);
extern void cf_PaserDoConfig(void);

void InitEeprom(void)
{
	int i;
	uint16 crc;
	TEeprom * pEepromInRam=&Ram.Eeprom;
	uint8 * pBlockStart;
	int16 nBlockLen;
	
	/*首先等待EEPROM操作完成*/
	
	RamCheck1.reset_type=RamCheck2.reset_type=RUN_RESET_LOCAL;
	RamCheck1.cpuflag=RamCheck2.cpuflag=START_COOL;
	//点亮所有灯，通知装置准备重启了
	hd_SetLed(0xffff);

	//将全部EERPOM数据都写完

	//复归最大等待时间为5S ，并且复归至少等待200ms
	while(eeprom_HaveOperator())
	{
		//EEPROM写操作处理
		WriteEepromProc_InMainCycle();

		//清狗
		hd_ClearWatchDog();
	}
	
	//等待20MS
	hd_DelayMS(20);
	
	/*首先清除全部数据*/
	memset(pEepromInRam, 0, sizeof(TEeprom));
	/*软件版本*/
	{
		//重写软件版本，和做其他一些处理
		strcpy(pEepromInRam->version, main_soft_ver);
		//写EEPROM ...
		eeprom_SynWriteArrayByRamAddr(pEepromInRam->version, MAX_VERSIONCHAR);
	}

	
	/****系统设置和工程选配必须在定值前***/
	//系统设置检查
	//重新初始化区域
	{
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_SYSCFG, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);
		
		for (i=0;i<NUM_SYSCFGS;i++) {
			pEepromInRam->SysCfg.Arr[i]=GetDefaultSysCfgValue(i);
		}
		
		//CRC
		crc=EepromCRC16(EEPROM_BLOCK_SYSCFG);
		pEepromInRam->SysCfg_CRC=crc;
		
		pEepromInRam->SysCfg_flag=EEPROM_FLAG;
		//写EEPROM
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->SysCfg_flag, nBlockLen+2*sizeof(uint16));
	}

	/*工程选配*/
	{
		//重新初始化区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_DEVICEMODEL, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);
		
		for (i=0;i<NUM_DEVICEMODELS;i++) {
			pEepromInRam->DeviceModel.Arr[i]=GetDefaultDeviceModelValue(i);
		}

		//根据Flash信息初始化工程选配
		cf_PaserDeviceModel();

		//CRC
		crc=EepromCRC16(EEPROM_BLOCK_DEVICEMODEL);
		pEepromInRam->DeviceModel_CRC=crc;
		
		pEepromInRam->DeviceModel_flag=EEPROM_FLAG;
		//写EEPROM
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->DeviceModel_flag, nBlockLen+2*sizeof(uint16));
	}	
	
	//DI.DO配置
	{
		//重新初始化区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_DIDOCONFIG, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);
		
		//初始化值
		for (i=0;i<DI_MAXCOUNT;i++) {
			pEepromInRam->DiDoConfig.DiConfig[i]=DICONFIG_NONE;
		}
		for (i=0;i<DO_MAXCOUNT;i++) {
			pEepromInRam->DiDoConfig.DoConfig[i]=DOCONFIG_NONE;
		}
		
		cf_PaserDiConfig();
		cf_PaserDoConfig();

		//CRC
		crc=EepromCRC16(EEPROM_BLOCK_DIDOCONFIG);
		pEepromInRam->DiDoConfig_CRC=crc;
		
		pEepromInRam->DiDoConfig_flag=EEPROM_FLAG;
		//写EEPROM
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->DiDoConfig_flag, nBlockLen+2*sizeof(uint16));
	}

	//定值检查
	{
		//重新初始化区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_SETTING, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);

		//初始化定值
		for (i=0;i<NUM_SETTINGS;i++) {
			pEepromInRam->Settings.Arr[i]=GetDefaultSettingValue(i);
		}

		//CRC
		crc=EepromCRC16(EEPROM_BLOCK_SETTING);
		pEepromInRam->Settings_CRC=crc;
		
		pEepromInRam->Settings_flag=EEPROM_FLAG;
		//写EEPROM
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->Settings_flag, nBlockLen+2*sizeof(uint16));
	}

	//SOE
	{
		//重新初始化该区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_SOE, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);
		
		pEepromInRam->soe_flag=EEPROM_FLAG;

		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->soe_flag, nBlockLen+2*sizeof(uint16));
	}

	//SAVE
	{
		//重新初始化该区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_SAVE, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);

		pEepromInRam->save_flag=EEPROM_FLAG;
		
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->save_flag, nBlockLen+2*sizeof(uint16));
	}

	//保护精度系数
	{
		//重新初始化区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_PRECPROT, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);	
		//初始化精度系数
		for (i=0;i<NUM_PRECISIONS;i++) {
			pEepromInRam->Precision_Prot.Arr[i]=GetDefaultPrecisionValue(i);
		}
		
		//CRC
		crc=EepromCRC16(EEPROM_BLOCK_PRECPROT);
		pEepromInRam->Precision_Prot_CRC=crc;

		pEepromInRam->Precision_Prot_flag=EEPROM_FLAG;
		//写EEPROM
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->Precision_Prot_flag, nBlockLen+2*sizeof(uint16));

	}

	//测量精度系数
	{
		//重新初始化区域
		pBlockStart=GetEepromBlock(EEPROM_BLOCK_PRECMEAS, &nBlockLen);
		memset(pBlockStart, 0, nBlockLen);	
		//初始化精度系数
		for (i=0;i<NUM_PRECISIONS;i++) {
			pEepromInRam->Precision_Meas.Arr[i]=GetDefaultPrecisionValue(i);
		}
		
		//CRC
		crc=EepromCRC16(EEPROM_BLOCK_PRECMEAS);
		pEepromInRam->Precision_Meas_CRC=crc;

		pEepromInRam->Precision_Meas_flag=EEPROM_FLAG;
		//写EEPROM
		eeprom_SynWriteArrayByRamAddr(&pEepromInRam->Precision_Meas_flag, nBlockLen+2*sizeof(uint16));
	}	
	
	//reset 复位
	Reset_Handler();
}

