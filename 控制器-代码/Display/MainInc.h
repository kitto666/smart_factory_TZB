///////////////////////////////////////////////////////////////
//	文 件 名 : MainInc.h
//	文件功能 : 显示部分调用主模块接口
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"

#ifdef __cplusplus
extern "C"
{
#endif

#include "board.h"              // 包含板级驱动头文件

#include "Public.h"             // 公共操作宏和函数声明
	
#define _MAIN_CPU_DISPLAY     //如果界面模块要操作main模块，则定义该宏
/*主模块接口头文件*/
#ifdef _MAIN_CPU_DISPLAY	
#include "CtrlLogic.h"
#include "dido.h"
#include "GY10.h"
#include "Eeprom.h"
#include "EepWri.h"
#include "Init.h"
#include "Modbus.h"
#include "MsgStruct.h"
#include "SelfChk.h"
#include "soe.h"
#include "ProtLogic.h"
#include "Simple.h"
#include "Operate.h"
#endif
	
#ifdef __cplusplus
}
#endif

/* End of MainInc.h -----------------------------------------------------------------------------------*/
