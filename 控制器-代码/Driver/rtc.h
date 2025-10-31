/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : rtc.h
*@Brief    : rtc驱动头文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/

#ifndef  _RTC_H
#define  _RTC_H

/* marco define -------------------------------------*/
#define RTC_CLOCK_SOURCE_LSE

/* Function declare ---------------------------------*/
void  hd_rtc_init(void);
void hd_rtc_write_time(TDateTime* datetime);
void hd_rtc_read_time(TDateTime*);

#ifdef DEBUG_RTC
void rtc_test(void);
#endif

#endif
/* End of definition rtc.h -------------------------------------------*/

