///////////////////////////////////////////////////////////////
//	文 件 名 : Operate.h
//	文件功能 : 主模块操作接口，用于通讯处理和显示操作模块
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _OPERATE_H
#define _OPERATE_H

#ifdef CONTROL_OBJECT_TWO
uint8 ope_CommControl2(uint8 nCommand);		//通讯控制指令
#endif

#ifdef CONTROL_OBJECT_THREE
uint8 ope_CommControl3(uint8 nCommand);		//通讯控制指令
#endif 

//#ifdef CONTROL_OBJECT_ONE
uint8 ope_CommControl(uint8 nCommand);		//通讯控制指令
//#endif

void ope_EepromReInitial(void);				//EEPROM重新初始化
int16 ope_GetSOEIndex(uint16 soe_type, uint16 soe_serial);	//得到某一SOE信息索引

void ope_DebugCreateSOE(uint16 uEvent);		//生成SOE
void ope_DebugSetDO(uint8 uID, uint8 bClosed);		//控制开出

#endif

