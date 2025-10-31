///////////////////////////////////////////////////////////////
//	文 件 名 : selfchk.h
//	文件功能 : 装置自检模块
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _SELFCHK_H
#define _SELFCHK_H

void SelfChk_InMainCycle(void);		//自检主函数
uint16 EepromCRC16(uint16 uBlock);	//EEPROM CRC校验
uint8 * GetEepromBlock(uint16 uBlock, int16 * block_len);
void SelfChk_Abnormal(uint16 type);

void SelfChk_Ram(void);			//内存自检
void SelfChk_Clock(void);
void SelfChk_Setting(void);
void SelfChk_PrecisionProt(void);
void SelfChk_PrecisionMeas(void);
void SelfChk_SysCfg(void);
void SelfChk_DeviceModel(void);
void SelfChk_DiDoConfig(void);
void SelfChk_DoPower(void);
void SelfChk_Connection(void);

void SelfChk_All(void);

//根据异常类型，得到其异常在TAbnormal中的位
#define GetAbnormalPosByType(nType) ((nType)-ABNORMAL_FIRST)
//更具异常位置返回异常类型
#define GetAbnormalTypeByPos(bit_pos) ((bit_pos)+ABNORMAL_FIRST)

#endif

