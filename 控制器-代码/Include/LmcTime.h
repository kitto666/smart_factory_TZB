/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : LmcTime.h
*@Brief    : 时间处理函数源文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-27
*@Note     :
*
*=======================================================================*/


#ifndef _TIME_H
#define _TIME_H

void SoftTimer_Initial(void);
void SystemTimeProc_InMsInt(void);
//void GpsTimeProc_InMsInt(void);
void SoftTimerProc_InMsInt(void);
uint16 SetDeviceSystemTime(TDateTime * pTime);
uint16 CheckTime(TDateTime * pTime);


void RtcTime2DateTime(const TRtcTime * pRtcTime, TDateTime * pTime);
void DateTime2RtcTime(const TDateTime * pTime, TRtcTime * pRtcTime);

uint8 GetDateTimeBetween(TDateTime* TimeBegin, TDateTime* TimeEnd, int32 * pS, int32 * pMS);
uint8 GetWeekdayOfDateTime(TDateTime* time);                             
///////////////////////////////////////////////////////////////
//	函 数 名 : Now
//	函数功能 : 得到系统当前时间
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	时    间 : 2009年5月1日
//	返 回 值 : TDateTime
//	参数说明 : void
///////////////////////////////////////////////////////////////
#define Now(ignore)	Ram.now


//读取毫秒计数器信息
#define GetMs(nMsTimerID)	Ram.MsTimer[nMsTimerID]
//清毫秒时间
#define ClearMs(nMsTimerID)	(Ram.MsTimer[nMsTimerID] = 0)


///////////////////////////////////////////////////////////////
//	函 数 名 : CloseSoftTimer
//	函数功能 : 关闭定时器
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	时    间 : 2009年5月1日
//	返 回 值 : void
//	参数说明 : uint16 TimerID
///////////////////////////////////////////////////////////////
#define CloseSoftTimer(TimerID) \
	L_ASSERT((TimerID)<SOFTTIMER_NUM);	\
	Ram.SoftTimer[TimerID].flag=TIMER_FLAG_DISABLE;

///////////////////////////////////////////////////////////////
//	函 数 名 : GetSoftTimerFlag
//	函数功能 : 返回软件时钟当前状态
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	时    间 : 2009年5月1日
//	返 回 值 : uint8
//	参数说明 : uint16 TimerID
///////////////////////////////////////////////////////////////
#define GetSoftTimerStatus(TimerID)	Ram.SoftTimer[TimerID].flag

///////////////////////////////////////////////////////////////
//	函 数 名 : InitSoftTimer
//	函数功能 : 软件定时器初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	时    间 : 2009年5月1日
//	返 回 值 : void
//	参数说明 : uint16 TimerID
///////////////////////////////////////////////////////////////
#define InitSoftTimer(TimerID, nTime)	\
	L_ASSERT((TimerID)<SOFTTIMER_NUM);	\
	Ram.SoftTimer[TimerID].max=nTime;	\
	Ram.SoftTimer[TimerID].count=0;	\
	Ram.SoftTimer[TimerID].flag=TIMER_FLAG_ENABLE;

#define InitSoftTimerEx(TimerID, nTime, nInitCount)	\
	L_ASSERT((TimerID)<SOFTTIMER_NUM);	\
	Ram.SoftTimer[TimerID].max=nTime;	\
	Ram.SoftTimer[TimerID].count=nInitCount;	\
	Ram.SoftTimer[TimerID].flag=TIMER_FLAG_ENABLE;

#endif
/* End of LmcTime.h ------------------------------------------------------------------------------------------*/


