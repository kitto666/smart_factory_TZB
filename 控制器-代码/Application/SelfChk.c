///////////////////////////////////////////////////////////////
//	文 件 名 : selfchk.c
//	文件功能 : 装置自检模块
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "selfchk.h"
#include "EepWri.h"
#include "soe.h"

typedef void (*SelfChk_Func)(void);
const SelfChk_Func SelfChkFunc[]={
	SelfChk_Ram,					//内存自检
	SelfChk_Clock,					//时钟自检
	SelfChk_Setting,				//定值自检
	SelfChk_PrecisionProt,			//保护精度系数自检
	SelfChk_PrecisionMeas,			//测量精度自检
	SelfChk_SysCfg,					//系统设置自检
	SelfChk_DeviceModel,			//工程配置自检
	SelfChk_DiDoConfig,				//开入开出定义自检
	SelfChk_DoPower				//开出电源自检
//	SelfChk_Connection				//外部接线自检
};


///////////////////////////////////////////////////////////////
//	函 数 名 : SelfChk_InMainCycle
//	函数功能 : 自检函数，在主循环中调用
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SelfChk_InMainCycle(void)
{
	//全部自检完成需时 0.158 ms 2005-11-09 by zhongwei
	static uint16 uCurrentChk=0;
	if(uCurrentChk>=(sizeof(SelfChkFunc)/sizeof(SelfChk_Func)))
	{
		uCurrentChk=0;
	}

	SelfChkFunc[uCurrentChk++]();
}

//全部自检
void SelfChk_All(void)
{
	int i;
	for (i=0;i<(sizeof(SelfChkFunc)/sizeof(SelfChk_Func));i++) {
		SelfChk_InMainCycle();
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetEepromBlock
//	函数功能 : 获得 Eeprom中数据块详细信息
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : *		数据块头指针
//	参数说明 : uint16 uBlock,		数据块类型
//				 int16 * block_len	用于返回数据块长度
///////////////////////////////////////////////////////////////
uint8 * GetEepromBlock(uint16 uBlock, int16 * block_len)
{
	uint8 * pStart=0;			//数据起始地址
	int16 ulen=0;			//数据长度
	switch(uBlock) {
	case EEPROM_BLOCK_SETTING:
		pStart=(uint8 *)&Ram.Eeprom.Settings;
		ulen=(uint8 *)&Ram.Eeprom.Settings_CRC-pStart;
		break;
	case EEPROM_BLOCK_SYSCFG:
		pStart=(uint8 *)&Ram.Eeprom.SysCfg;
		ulen=(uint8 *)&Ram.Eeprom.SysCfg_CRC-pStart;
		break;
	case EEPROM_BLOCK_PRECPROT:
		pStart=(uint8 *)&Ram.Eeprom.Precision_Prot;
		ulen=(uint8 *)&Ram.Eeprom.Precision_Prot_CRC-pStart;
		break;
	case EEPROM_BLOCK_PRECMEAS:
		pStart=(uint8 *)&Ram.Eeprom.Precision_Meas;
		ulen=(uint8 *)&Ram.Eeprom.Precision_Meas_CRC-pStart;
		break;
	case EEPROM_BLOCK_DEVICEMODEL:
		pStart=(uint8 *)&Ram.Eeprom.DeviceModel;
		ulen=(uint8 *)&Ram.Eeprom.DeviceModel_CRC-pStart;
		break;
	case EEPROM_BLOCK_DIDOCONFIG:
		pStart=(uint8 *)&Ram.Eeprom.DiDoConfig;
		ulen=(uint8 *)&Ram.Eeprom.DiDoConfig_CRC-pStart;
		break;
	case EEPROM_BLOCK_SOE:
		pStart=(uint8 *)&Ram.Eeprom.SOESave;
		ulen=(uint8 *)&Ram.Eeprom.soe_CRC-pStart;
		break;
	case EEPROM_BLOCK_SAVE:
		pStart=(uint8 *)&Ram.Eeprom.save;
		ulen=(uint8 *)&Ram.Eeprom.save_CRC-pStart;
		break;
	default:
		L_ASSERT(FALSE);
	}
	
	*block_len=ulen;
	return pStart;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : EepromCRC16
//	函数功能 : EEPROM中数据CRC校验
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 uBlock
///////////////////////////////////////////////////////////////
uint16 EepromCRC16(uint16 uBlock)
{
	uint8 * pStart;			//数据起始地址
	int16 ulen;			//数据长度
	
	pStart=GetEepromBlock(uBlock, &ulen);

	L_ASSERT(ulen>0);

	return crc16(pStart, ulen);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SelfChk_Abnormal
//	函数功能 : 有异常检测到，置相应的异常位，并产生SOE异常报文
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint16 type	异常类型
///////////////////////////////////////////////////////////////
void SelfChk_Abnormal(uint16 type)
{
	TAbnormalSOE soe;
	uint16 temp=1<<GetAbnormalPosByType(type);
	
	if(!(Ram.abnormal.i & temp))	//第一次检测到异常
	{
		Ram.abnormal.i |= temp;	//置相应的异常

		//生成异常SOE
		soe.time=Now();	//时间
		soe.type=type;		//类型
		soe_AddAbnormalSOE(&soe);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SelfChk_Ram
//	函数功能 : 内存自检
//	处理过程 : 通过读写Ram.RamCheck.selfcheck_Ram一块区域完成
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SelfChk_Ram(void)
{
	uint16 i;
	uint16 chk;
	if(!Ram.abnormal.b.ram)		//没有内存异常
	{
		//开始自检
		for (i=0;i<NUM_SELFCHECK_RAM;i++) {
			switch(i%4) {
			case 0:
				chk=0xAA55;
				break;
			case 1:
				chk=0x55AA;
				break;
			case 2:
				chk=0xFFFF;
				break;
			case 3:
				chk=0x0000;
				break;
			}
			
			//写内存1
			RamCheck1.selfcheck_Ram[i]=chk;
			//写内存2
			RamCheck2.selfcheck_Ram[i]=chk;

			//读内存，校验
			if(RamCheck1.selfcheck_Ram[i]!=chk || RamCheck2.selfcheck_Ram[i]!=chk)
			{
				SelfChk_Abnormal(ABNORMAL_RAM);
				L_TRACE("Ram SelfChk Error");
				return;
			}
		}
	}
}

//时钟自检
void SelfChk_Clock(void)
{
	TDateTime t;
	if(!Ram.abnormal.b.clock)		//没有异常
	{
		t=Now();
		//开始自检
		if (!CheckTime(&t))
		{
			SelfChk_Abnormal(ABNORMAL_CLOCK);
			L_TRACE("Clock SelfChk Error");
		}
	}	
}

//定值自检
void SelfChk_Setting(void)
{
	uint16 crc;
	if(!Ram.abnormal.b.setting)		//没有异常
	{
		//检查定值标志位
		if(Ram.Eeprom.Settings_flag!=EEPROM_FLAG)
		{
			SelfChk_Abnormal(ABNORMAL_SETTING);
			L_TRACE("Setting Flag SelfChk  Error");
			return;
		}
		//定值CRC校验
		crc=EepromCRC16(EEPROM_BLOCK_SETTING);
		if(crc!=Ram.Eeprom.Settings_CRC)
		{
			//CRC16校验错
			SelfChk_Abnormal(ABNORMAL_SETTING);
			L_TRACE("Setting CRC SelfChk Error");
			return;
		}
	}	
}

//保护精度系数自检
void SelfChk_PrecisionProt(void)
{
	uint16 crc;
	if(!Ram.abnormal.b.prot_precision)		//没有异常
	{
		//检查精度标志位
		if(Ram.Eeprom.Precision_Prot_flag!=EEPROM_FLAG)
		{
			SelfChk_Abnormal(ABNORMAL_PROT_PRECISION);
			L_TRACE("PrecisionProt Flag SelfChk  Error");
			return;
		}
		//CRC校验
		crc=EepromCRC16(EEPROM_BLOCK_PRECPROT);
		if(crc!=Ram.Eeprom.Precision_Prot_CRC)
		{
			//CRC16校验错
			SelfChk_Abnormal(ABNORMAL_PROT_PRECISION);
			L_TRACE("PrecisionProt CRC SelfChk  Error");
			return;
		}
	}	
}

//测量精度自检
void SelfChk_PrecisionMeas(void)
{
	uint16 crc;
	if(!Ram.abnormal.b.meas_precision)		//没有异常
	{
		//检查精度标志位
		if(Ram.Eeprom.Precision_Meas_flag!=EEPROM_FLAG)
		{
			SelfChk_Abnormal(ABNORMAL_MEAS_PRECISION);
			L_TRACE("PrecisionMeas Flag SelfChk  Error");
			return;
		}
		//CRC校验
		crc=EepromCRC16(EEPROM_BLOCK_PRECMEAS);
		if(crc!=Ram.Eeprom.Precision_Meas_CRC)
		{
			//CRC16校验错
			SelfChk_Abnormal(ABNORMAL_MEAS_PRECISION);
			L_TRACE("PrecisionMeas CRC SelfChk  Error");
			return;
		}
	}	
}

//系统设置自检
void SelfChk_SysCfg(void)
{
	uint16 crc;
	if(!Ram.abnormal.b.syscfg)		//没有异常
	{
		//检查标志位
		if(Ram.Eeprom.SysCfg_flag!=EEPROM_FLAG)
		{
			SelfChk_Abnormal(ABNORMAL_SYSCFG);
			L_TRACE("SystemConfig Flag SelfChk  Error");
			return;
		}
		//CRC校验
		crc=EepromCRC16(EEPROM_BLOCK_SYSCFG);
		if(crc!=Ram.Eeprom.SysCfg_CRC)
		{
			//CRC16校验错
			SelfChk_Abnormal(ABNORMAL_SYSCFG);
			L_TRACE("SystemConfig CRC SelfChk  Error");
			return;
		}
	}	
}

//工程配置
void SelfChk_DeviceModel(void)
{
	uint16 crc;
	if(!Ram.abnormal.b.dbgcfg)		//没有异常
	{
		//检查标志位
		if(Ram.Eeprom.DeviceModel_flag!=EEPROM_FLAG)
		{
			SelfChk_Abnormal(ABNORMAL_DBGCFG);
			L_TRACE("DeviceModel Flag SelfChk  Error");
			return;
		}
		//CRC校验
		crc=EepromCRC16(EEPROM_BLOCK_DEVICEMODEL);
		if(crc!=Ram.Eeprom.DeviceModel_CRC)
		{
			//CRC16校验错
			SelfChk_Abnormal(ABNORMAL_DBGCFG);
			L_TRACE("DeviceModel CRC SelfChk  Error");
			return;
		}
	}
}

//输入输出定义自检
void SelfChk_DiDoConfig(void)
{
	uint16 crc;
	if(!Ram.abnormal.b.didoconfig)		//没有异常
	{
		//检查标志位
		if(Ram.Eeprom.DiDoConfig_flag!=EEPROM_FLAG)
		{
			SelfChk_Abnormal(ABNORMAL_DIDOCONFIG);
			L_TRACE("DiDoConfig Flag SelfChk  Error");
			return;
		}
		//CRC校验
		crc=EepromCRC16(EEPROM_BLOCK_DIDOCONFIG);
		if(crc!=Ram.Eeprom.DiDoConfig_CRC)
		{
			//CRC16校验错
			SelfChk_Abnormal(ABNORMAL_DIDOCONFIG);
			L_TRACE("DiDoConfig CRC SelfChk  Error");
			return;
		}
	}	
}

//开出电源自检
void SelfChk_DoPower(void)
{
	static int16 count=0;				//延时计数，连续几次检测到开出电源失电，才报，躲开装置失电时24V先丢失的情况
	if(!Ram.abnormal.b.do_power)		//没有异常
	{
		//+24V开入检测无信号，说明开出失压了
		if(GetDigiIn(DICONFIG_24V)==DI_OFF)
		{
			count++;
			if(count>=50)				//延时50次
			{	
				SelfChk_Abnormal(ABNORMAL_DO_POWER);
				L_TRACE("DoPower SelfChk Error");
			}
		}
		else
		{
			count=0;
		}
	}
}

/*
//外部接线自检
void SelfChk_Connection(void)
{
	static uint8 bInit=FALSE;
	static uint8 bBreakerDI1=FALSE;
	static uint8 bBreakerDI2=FALSE;	
	static uint8 bBreakerDI3=FALSE; //开关返回节点是否接入
	int i;
	uint8 temp;
	static uint16 nCount1=0;
	static uint16 nCount2=0;
	static uint16 nCount3=0;

	if(bInit==FALSE)
	{
		bInit=TRUE;
		temp=0;

		//检查合跳位是否都定义到开入
		for (i=0; i<DI_REALCOUNT; i++)
		{ 
#ifdef  CONTROL_OBJECT_ONE    // 只有一个控制对象
			if(GetDigiInIDByBitPos(i)==DICONFIG_TRIPPOS)
			{
				temp |= 0x01;
			}
			else if(GetDigiInIDByBitPos(i)==DICONFIG_CLOSEPOS)
			{
				temp |= 0x02;
			}
#endif
#ifdef CONTROL_OBJECT_TWO   //  有两个控制对象
			else if(GetDigiInIDByBitPos(i)==DICONFIG_TRIPPOS_II)
			{
				temp |= 0x04;
			}
			else if(GetDigiInIDByBitPos(i)==DICONFIG_CLOSEPOS_II)
			{
				temp |= 0x08;
			}
#endif
#ifdef  CONTROL_OBJECT_THREE   // 有三个控制对象
			else if(GetDigiInIDByBitPos(i)==DICONFIG_TRIPPOS_III)
			{
				temp |= 0x10;
			}
			else if(GetDigiInIDByBitPos(i)==DICONFIG_CLOSEPOS_III)
			{
				temp |= 0x20;
			}
#endif
		}
#ifdef  CONTROL_OBJECT_ONE    // 只有一个控制对象
		//开关1
		if( (temp&0x03) == 0x03)	//0011
		{
			bBreakerDI1=TRUE;
		}
		else
		{
			bBreakerDI1=FALSE;
		}
#endif
#ifdef CONTROL_OBJECT_TWO   //  有两个控制对象
		//开关2
		if((temp&0x0C) == 0x0C)     //1100
		{
			bBreakerDI2=TRUE;
		}
		else
		{
			bBreakerDI2=FALSE;
		}
#endif
#ifdef  CONTROL_OBJECT_THREE   // 有三个控制对象
		//开关3
		if ( (temp&0x30) == 0x30 )   //110000
		{
			bBreakerDI3 = TRUE;
		}
		else
		{
			bBreakerDI3 = FALSE;
		}
#endif
	}

#ifdef  CONTROL_OBJECT_ONE       // 第一个控制对象 
	if (!Ram.abnormal.b.connection_1DL)     //  1 DL没有异常
	{
		if (GetDeviceModelValue(ID_DEVICEMODEL_BREAKERPOS)==DM_BRKPOS_BYBOTHPOS) 
		{
			if (bBreakerDI1)
			{
				if (GetDigiIn(DICONFIG_TRIPPOS)==GetDigiIn(DICONFIG_CLOSEPOS)) 
				{
					nCount1++;
					if(nCount1>20)
					{
						//接线错误
						SelfChk_Abnormal(ABNORMAL_CONNECTION_1DL);
					}
				}
				else
					nCount1 = 0;
			}
		}
	}
#endif
#ifdef CONTROL_OBJECT_TWO   //  有两个控制对象	
	if (!Ram.abnormal.b.connection_2DL)   //  2DL没有异常
	{
		if (GetDeviceModelValue(ID_DEVICEMODEL_BREAKERPOS)==DM_BRKPOS_BYBOTHPOS) 
		{
			if (bBreakerDI2)
			{
				if (GetDigiIn(DICONFIG_TRIPPOS_II)==GetDigiIn(DICONFIG_CLOSEPOS_II)) 
				{
					nCount2++;
					if(nCount2>20)
					{
						//接线错误
						SelfChk_Abnormal(ABNORMAL_CONNECTION_2DL);
					}
				}
				else
					nCount2 = 0;
			}
		}
	}
#endif
#ifdef  CONTROL_OBJECT_THREE   // 有三个控制对象
	//
	if (!Ram.abnormal.b.connection_3DL)   //  3DL没有异常
	{
		if (GetDeviceModelValue(ID_DEVICEMODEL_BREAKERPOS)==DM_BRKPOS_BYBOTHPOS) 
		{
			if (bBreakerDI3)
			{
				if (GetDigiIn(DICONFIG_TRIPPOS_III)==GetDigiIn(DICONFIG_CLOSEPOS_III)) 
				{
					nCount3++;
					if(nCount3>20)
					{
						//接线错误
						SelfChk_Abnormal(ABNORMAL_CONNECTION_3DL);
					}
				}
				else
					nCount3 = 0;
			}
		}
	}
#endif

}
*/

