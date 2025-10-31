/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : LmcInc.h
*@Brief     : 信息定义包含文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/



#ifndef _LCM_INCLUDE_H
#define _LCM_INCLUDE_H

#ifdef __cplusplus
extern "C"
{
#endif
	
#include "type.h"
#include "DataStruct.h"
#include "StructM.h"
#include "Setting.h"
#include "Func.h"
#include "GYDefine.h"
#include "ModbusDefine.h"
#include "LmcTime.h"
#include "trace.h"
#include "Ram.h"


#include "LpcRes.h"
#include "ZikuL.h"
//#include "Icon.h"
#include "Icon16_8.h"
//#include "asc8_8.h"
#include "asc16_8.h"

/*引用外部函数声明 --------------------------------------------------*/
#ifdef _MAIN_CPU
extern void InitialProtLogicSetting(uint16 uID);          // 保护逻辑模块的函数声明(protlogic)
#endif

#ifdef __cplusplus
}
#endif

#endif

/* End of LmcInc.h ---------------------------------------------------------------------------------------------*/

