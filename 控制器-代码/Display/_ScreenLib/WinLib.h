#ifndef _WINLIB_H
#define _WINLIB_H
#ifdef _DISP_CPU

#include "HMITypesEx.h"

// 建立窗口库
void     SetUpWinLib(void);
// 界面切换
void     LCDSwitchScreen(uint8 nScreenID);

#endif	//_DISP_CPU
#endif

