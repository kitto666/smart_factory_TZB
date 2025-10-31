///////////////////////////////////////////////////////////////
//	文 件 名 : Modbus.h
//	文件功能 : modbus通讯部分
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _MODBUS_H
#define _MODBUS_H

void Modbus_OnRecieve(TBuffModbus * pBuff, void * pData, uint16 uLen);
void Modbus_ProcInMainCycle(TBuffModbus * pBuff);
#endif


