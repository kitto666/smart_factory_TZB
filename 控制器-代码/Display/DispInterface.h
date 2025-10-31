///////////////////////////////////////////////////////////////
//	文 件 名 : DispInterface.h
//	文件功能 : 主模块调用显示操作模块的接口
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _DISP_INTERFACE_H
#define _DISP_INTERFACE_H
#ifdef _DISP_CPU


//初始化接口
void Initial_Disp(void);
//主循环处理接口
void DispProc_InMainCycle(void);
//毫秒中断处理接口
void DispProc_InMsInt(void);
//点亮液晶
void TurnLedOn(void);
#endif	//_DISP_CPU

#endif
