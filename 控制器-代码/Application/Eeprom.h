///////////////////////////////////////////////////////////////
//	文 件 名 : Eeprom.h
//	文件功能 : EEPROM操作接口
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _EEPROM_H
#define _EEPROM_H

#define EEPROM_WRBUF_MASK 0x3F   //0011,1111

#define EEPROM_WRPER_MAXLEN 32		//EEPROM用page write方式写数据时，一次最大写的个数

typedef struct{
	uint8 I2C_sla;		//I2C器件地址
	void * pRamAddr;	//内存地址
	uint16 Addr;		//写数据地址,EEPROM相对地址
	uint16 len;			//写数据长度
}TWriteBuffer;

//eeprom处理数据结构
typedef struct{
	uint8 bWrite;						//标识当前是否需要写
	uint8 bNeedDelay;					//是否需要进行延时处理
	TWriteBuffer CurrentBuf;			//当前正在处理的缓冲区
	//EEPROM处理缓冲区,存储哪些需要写
	TWriteBuffer wrBuf[EEPROM_WRBUF_MASK+1];
	uint8 begin;						//指向头数据
	uint8 end;							//指向末端数据
	/***I2C接口芯片在内存中的映射地址***/
	uint8 * pEeprom;					//Eeprom数据地址
//	uint8 * pRtc;						//RTC内存中映射的地址
}TWriteEeprom;

void Initial_WriteEeprom(void);

uint8 eeprom_HaveOperator(void);	//检查EEPROM是否有数据需要写

//当前EEPROM是否可写，用于判断上一次写操作有没有完成
#define hd_EepromCanWrite(ignore) (!hd_I2C_HaveOperator())

//从EEPROM读取一串数据
void hd_EepromReadByteArray(uint8 sla, uint16 StartAddress, uint16 len, void * buff);

//写一串字节的数据到EEPROM，最长支持32个字节数据
void hd_EepromWriteByteArray(uint8 sla, uint16 StartAddress, uint16 len, void * buff);

//EEPROM写一串数据同步操作，等数据写完才返回
void eeprom_SynWriteByteArray(uint8 sla, uint16 StartAddress, uint16 len, void * buff);

//对外接口，从内存映射中写数据到EEPROM
void eeprom_WriteByEepromAddr(uint8 sla, uint16 EepromAddress,void * pRamAddr, uint16 len);
void eeprom_WriteByRamAddr(void * pRamAddress, uint16 len);

//在主循环中检测是否有数据要写到EEPROM的函数
void WriteEepromProc_InMainCycle(void);

//同步写数据，从内存映射
void eeprom_SynWriteArrayByRamAddr(void * pRamAddress, uint16 len);

#endif

