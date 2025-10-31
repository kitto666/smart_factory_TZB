///////////////////////////////////////////////////////////////
//	文 件 名 : Init.h
//	文件功能 : 初始化模块
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _INIT_C
#define _INIT_C

//冷热启动检测
enum{
	RAM_CHECK		=0xaa55,		//内存标志
	START_COOL		=0x0101,		//冷启动
	START_HOT		=0xa5a5		//热启动或看门狗动作
	//START_RETURN	=0x5a5a			//复归，人工复归
};

//信号复归
void SignalReset(uint16 reset_type);

//装置重启,相当于冷启动
void ResetAndReturn(uint16 reset_type);

void Initial_All(void);
void InitEeprom(void);
void Initial_ModelSelect(void);
uint16 CoolOrHot(void);
#endif
