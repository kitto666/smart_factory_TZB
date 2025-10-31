/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : watchdog.h
*@Brief    : 看门狗驱动头文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/

#ifndef  _WATCHDOG_H
#define  _WATCHDOG_H

void hd_watchdog_init(void);
void hd_ClearWatchDog(void);


#ifdef  DEBUG_WATCHDOG
void  watchdog_test(void);
#endif

#endif
/* End of define: watchdog.h ------------------------------------------*/


