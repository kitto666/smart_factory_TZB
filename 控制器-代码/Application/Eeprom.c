///////////////////////////////////////////////////////////////
//	文 件 名 : Eeprom.c
//	文件功能 : EEPROM操作
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "Eeprom.h"
#include <string.h>
#include "board.h"

//等待，知道EEPROM操作空闲
#define WAIT_EEPROM_CANWRITE() while(!hd_EepromCanWrite()){hd_ClearWatchDog();}

//根据Eeprom地址，获取当前页的下一页首地址
inline uint16 GetEepromNextPageBegin(uint16 Addr)
{
	return (((Addr>>5)+1)<<5);	//(Addr/32+1)*32
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Initial_WriteEeprom
//	函数功能 : 初始化Eeprom写缓冲区
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Initial_WriteEeprom(void)
{
	WriteEeprom.bWrite=FALSE;
	WriteEeprom.begin=WriteEeprom.end=0;
	//初始化两个指针
	WriteEeprom.pEeprom=(uint8 *)&Ram.Eeprom;
}	

uint8 eeprom_HaveOperator(void)
{
	return WriteEeprom.bWrite;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WriteEepromProc_InMainCycle
//	函数功能 : 主循环中调用写EEPROM处理函数
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void WriteEepromProc_InMainCycle(void)
{
	TWriteBuffer * pBuff;
	uint16 temp;

	if(WriteEeprom.bWrite && hd_EepromCanWrite())	//检查是否写进行中
	{
		if(WriteEeprom.bNeedDelay)
		{
			if(GetSoftTimerStatus(EEPROM_TIMER)==TIMER_FLAG_DISABLE)
			{
				InitSoftTimer(EEPROM_TIMER, EEPROM_DELAYTIME);
				return;
			}
			else if(GetSoftTimerStatus(EEPROM_TIMER)==TIMER_FLAG_TRIGGER)
			{
				CloseSoftTimer(EEPROM_TIMER);
				WriteEeprom.bNeedDelay=FALSE;
				//下面就开始下一次写EEPROM
			}
			else
			{
				return;	//延时还没有结束，需要继续等待
			}
		}

		if(WriteEeprom.begin!=WriteEeprom.end)
		{
			//还有数据需要写
			L_ASSERT(WriteEeprom.begin<=EEPROM_WRBUF_MASK);
			
			pBuff=&WriteEeprom.wrBuf[WriteEeprom.begin];
			temp=GetEepromNextPageBegin(pBuff->Addr)-pBuff->Addr;
			if(temp>=pBuff->len)
			{
				WriteEeprom.CurrentBuf=*pBuff;
				WriteEeprom.begin = (WriteEeprom.begin+1) & EEPROM_WRBUF_MASK;
			}
			else
			{
				WriteEeprom.CurrentBuf.Addr=pBuff->Addr;
				WriteEeprom.CurrentBuf.I2C_sla=pBuff->I2C_sla;
				WriteEeprom.CurrentBuf.pRamAddr=pBuff->pRamAddr;
				WriteEeprom.CurrentBuf.len=temp;

				pBuff->len-=temp;
				pBuff->pRamAddr=(uint8 *)pBuff->pRamAddr+temp;
				pBuff->Addr=pBuff->Addr+temp;
			}
			
			//需要延时
			WriteEeprom.bNeedDelay=TRUE;
			//写数据到EEPROM
			hd_EepromWriteByteArray(WriteEeprom.CurrentBuf.I2C_sla,
										WriteEeprom.CurrentBuf.Addr, 
										WriteEeprom.CurrentBuf.len,
										WriteEeprom.CurrentBuf.pRamAddr);

		}
		else
		{
			WriteEeprom.bWrite=FALSE;
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : hd_EepromReadByteArray
//	函数功能 : 读取EEPROM一串数据的函数
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint16 StartAddress,		读取EEPROM开始地址
//				 uint16 len,			数据长度
//				 uint8 * buff			返回数据存放地址
///////////////////////////////////////////////////////////////
void hd_EepromReadByteArray(uint8 sla, uint16 StartAddress, uint16 len, void * buff)
{
	L_ASSERT(len>0 && buff!=NULL);
	//等待到EEPROM没有操作
	WAIT_EEPROM_CANWRITE();
	//yws@2015-10-04: 带外置RTC的读数据函数，现在使用STM32F207内部RTC
//	hd_I2C_ReadNByte(sla, hd_I2C_GetAddrLen(sla), StartAddress, buff, len); 
	sEE_ReadBuffer((uint8*)buff, StartAddress, &len);

	WAIT_EEPROM_CANWRITE();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : hd_EepromWriteByteArray
//	函数功能 : 写一串数据的接口
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint16 StartAddress,
//				 uint16 len,   len<=32，硬件限制，一次最长写32字节
//				 uint8 * buff
///////////////////////////////////////////////////////////////
void hd_EepromWriteByteArray(uint8 sla, uint16 StartAddress, uint16 len, void * buff)
{
	L_ASSERT(len>0 && buff!=NULL);
	L_ASSERT(len<=EEPROM_WRPER_MAXLEN);
	//yws@2015-10-04: 带外置RTC的读数据函数，现在使用STM32F207内部RTC
//	hd_I2C_WriteNByte(sla, hd_I2C_GetAddrLen(sla), StartAddress, buff, len);
    sEE_WriteBuffer((uint8*)buff,StartAddress,len);
    //等待I2C写完成
    WAIT_EEPROM_CANWRITE();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : eeprom_SynWriteByteArray
//	函数功能 : 同步写一串数据的函数，数据长度大小没有限制
//	处理过程 : 
//	备    注 : 由于EEPROM写多个数据时只能分页写，每页最大32，并且区间固定
//				0~31,32~63,...
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint8 * StartAddress,
//				 uint16 len,
//				 uint8 * buff
///////////////////////////////////////////////////////////////
void eeprom_SynWriteByteArray(uint8 sla, uint16 StartAddress, uint16 len, void * buff)
{
	uint16 EeAddr=StartAddress;
	uint16 l;
	uint16 temp;
	L_ASSERT(len>0 && buff!=NULL);
	//等待到EEPROM可以写数据
	WAIT_EEPROM_CANWRITE();
	
	while(len)
	{
		temp=GetEepromNextPageBegin(EeAddr);
		l=temp-EeAddr;
		if(l>=len)
		{
			hd_EepromWriteByteArray(sla, EeAddr, len, ((uint8 *)buff)+EeAddr-StartAddress);
			len=0;

			EeAddr+=len;
		}
		else
		{
			hd_EepromWriteByteArray(sla, EeAddr, l, ((uint8 *)buff)+EeAddr-StartAddress);
			len-=l;
			EeAddr+=l;
		}
		//等待到EEPROM写数据完成
		WAIT_EEPROM_CANWRITE();

		//等待一段延时继续
		hd_DelayMS(EEPROM_DELAYTIME);
	}
}


///////////////////////////////////////////////////////////////
//	函 数 名 : eeprom_WriteByEepromAddr
//	函数功能 : 根据EEPROM中数据地址写EEPROM
//	处理过程 : 
//	备    注 : 异步写数据
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint8 * pEepromAddress,
//				 uint16 len
///////////////////////////////////////////////////////////////
void eeprom_WriteByEepromAddr(uint8 sla, uint16 EepromAddress,void * pRamAddr, uint16 len)
{
	if( WriteEeprom.begin==((WriteEeprom.end+1) & EEPROM_WRBUF_MASK))
	{
		//数据区满
		L_ASSERT(FALSE);

		//死等，保证数据不丢失
		while (WriteEeprom.begin==((WriteEeprom.end+1) & EEPROM_WRBUF_MASK)) {
			WriteEepromProc_InMainCycle();

			//清狗
			hd_ClearWatchDog();
		}
	}

	L_ASSERT(WriteEeprom.begin!=((WriteEeprom.end+1) & EEPROM_WRBUF_MASK));

	//增加一个数据
	WriteEeprom.wrBuf[WriteEeprom.end].I2C_sla=sla;
	WriteEeprom.wrBuf[WriteEeprom.end].pRamAddr=pRamAddr;
	WriteEeprom.wrBuf[WriteEeprom.end].Addr=EepromAddress;
	WriteEeprom.wrBuf[WriteEeprom.end].len=len;

	WriteEeprom.end = (WriteEeprom.end+1) & EEPROM_WRBUF_MASK;
	WriteEeprom.bWrite=TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : eeprom_WriteByRamAddr
//	函数功能 : 根据内存中的映射地址写EEPROM
//	处理过程 : 
//	备    注 : 异步写数据
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : uint8 * pRamAddress,
//				 uint16 len
///////////////////////////////////////////////////////////////
void eeprom_WriteByRamAddr(void * pRamAddress, uint16 len)
{
	uint8 sla;
	uint16 Addr;
	uint8 * pRam=pRamAddress;
	
	if(pRam>=WriteEeprom.pEeprom && pRam<(WriteEeprom.pEeprom+sizeof(TEeprom)))
	{
		sla=EEPROM_U64;
		Addr=pRam-WriteEeprom.pEeprom;
	} 
	else
	{
		L_ASSERT(FALSE);
		return;
	}
	
	eeprom_WriteByEepromAddr(sla, Addr,pRam,len);
}

void eeprom_SynWriteArrayByRamAddr(void * pRamAddress, uint16 len)
{
	uint8 sla;
	uint16 Addr;
	uint8 * pRam=pRamAddress;
	
	if(pRam>=WriteEeprom.pEeprom && pRam<(WriteEeprom.pEeprom+sizeof(TEeprom)))
	{
		sla=EEPROM_U64;
		Addr=pRam-WriteEeprom.pEeprom;
	} 
	else
	{
		L_ASSERT(FALSE);
		return;
	}

	eeprom_SynWriteByteArray(sla, Addr, len, pRam);
}

