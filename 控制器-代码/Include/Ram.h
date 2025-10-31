///////////////////////////////////////////////////////////////
//	文 件 名 : Ram.h
//	文件功能 : 内存中的数据存放(MAIN)
//	作    者 : yws
//	时    间 : 2009年5月1日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _RAM_H
#define _RAM_H

#include "LmcInc.h"

#ifdef _MAIN_CPU
/************************************************************************/
//主模块内存分配
/************************************************************************/
#include "dido.h"
#include "Simple.h"
#include "MsgStruct.h"
#include "Eeprom.h"

//通讯缓冲区
extern TComm Comm;		//定义用于通讯的数据结构

//内存自检数据区域1
extern TRamCheck RamCheck1;

//ram中存储的数据
extern TRamMain Ram;

//EEPROM写操作缓冲
extern TWriteEeprom WriteEeprom;

//采样计算数据结构
extern TSimple Simple;

extern TDiChange DiChange;

//内存自检数据区域2
extern TRamCheck RamCheck2;

#else
//内存自检数据区域1
extern TRamCheck RamCheck1;

extern TRamMain Ram;

//内存自检数据区域2
extern TRamCheck RamCheck2;
#endif //_MAIN_CPU

#endif	
/* End of LmcTime.h ------------------------------------------------------------------------------------------------------------*/


