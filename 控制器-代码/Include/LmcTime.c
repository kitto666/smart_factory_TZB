/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : LmcTime.c
*@Brief    : 时间处理函数源文件,系统时间、软件定时器等
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-27
*@Note     :
*
*=======================================================================*/
#include "DataStruct.h"
#include "LmcTime.h"
#include "Ram.h"
#include "trace.h"
#include "time.h"

#include "board.h"    // 包含底层驱动层


///////////////////////////////////////////////////////////////
//	函 数 名 : SoftTimer_Initial
//	函数功能 : 软件定时器初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SoftTimer_Initial(void)
{
	int i;
	for (i=0;i<SOFTTIMER_NUM;i++) {
		CloseSoftTimer(i);
	}
	for (i=0;i<NUM_MSTIMERS;i++) {
		ClearMs(i);
	}
}

// One-based array of days in year at month start
const int16 _MonthDays[13] =
	{0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};

//判断是否是闰年
/*
闰年有两种情况，设年份为year，则：

（1）当year是400的整倍数时为闰年，条件表示为：

year%400= =0

（2）当year是4的整倍数，但不是100的整倍数时为闰年，条件为：

    year%4= =0 && year%100 != 0
*/

#define IsLeapYear(nYear) ((((nYear) & 3) == 0) && (((nYear) % 100) != 0 || ((nYear) % 400) == 0))

//计算某年某月有多少天
#define GetDaysInMonth(nYear, nMon) (_MonthDays[nMon] - _MonthDays[(nMon)-1] + (((nMon) == 2 && IsLeapYear(nYear)) ? 1 : 0))

//时间增加一秒
inline static void Time_AddSecond(TDateTime * pNow)
{
	uint16 nDaysInMonth;
	pNow->s++;
	if(pNow->s >= 60)
	{
		pNow->s = 0;
		pNow->min++;
		if(pNow->min >= 60)
		{
			pNow->min = 0;
			pNow->h++;
			if(pNow->h >= 24)
			{
				pNow->h = 0;
				pNow->d++;
				
				//计算当前月有多少天
				nDaysInMonth =GetDaysInMonth(pNow->y, pNow->mon);
				
				if(pNow->d > nDaysInMonth)	//超过一个月
				{
					if(pNow->mon==12)
					{
						//下一年
						pNow->d = 1;
						pNow->mon = 1;
						pNow->y++;
					}
					else
					{
						pNow->d = 1;
						pNow->mon++;
					}
				}
			}
		}
	}		
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DiChangeProc_InMsInt
//	函数功能 : 毫秒中断中，对时钟进行计时处理
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SystemTimeProc_InMsInt(void)
{
	Ram.now.ms++;
	if(Ram.now.ms>=1000)
	{
		Ram.now.ms=0;
		//增加一秒
		Time_AddSecond((TDateTime *)&Ram.now);
	}
}


#ifdef _MAIN_CPU
///////////////////////////////////////////////////////////////
//	函 数 名 : GpsTimeProc_InMsInt
//	函数功能 : GPS校时处理
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////

//#define GPS_DOWNEDGE		//如果需要下降延对时，开放这个宏定义

//void GpsTimeProc_InMsInt(void)
//{
//#ifndef GPS_DOWNEDGE
//	static uint16 gps_last=1;		//GPS上一次的状态
//#else
//	static uint16 gps_last=0;		//GPS上一次的状态
//#endif
//	static volatile TDateTime * pNow=&Ram.now;
//	
//	uint16 gps=hd_GetGPSSignal();	//GPS当前状态
//	
//	/*
//		不加+24V时，返回为0
//		当外部有GPS信号时（24V有源），返回为1，开始校时
//	*/

///*
//	if(gps)
//	{
//		//点亮GPS灯
//		SetLed(LED_GPS);
//	}
//	else
//	{
//		//熄灭GPS灯
//		ClearLed(LED_GPS);
//	}*/


//#ifndef GPS_DOWNEDGE
//	if(gps && !gps_last)		//上升延
//#else
//	if(!gps && gps_last)		//下降延
//#endif
//	{
//		//如果时间处于触发状态（时钟已到）时钟处于未计时状态
//		if(GetSoftTimerStatus(GPS_TIMER)!=TIMER_FLAG_ENABLE)
//		{
//			//进行对时
//			if(pNow->ms>=500)
//			{
//				pNow->ms=0;
//				//增加一秒
//				Time_AddSecond((TDateTime *)pNow);
//			}
//			else
//				pNow->ms=0;
//				
//			//增加一次GPS对时正确计数
//			DebugParamPlus(DBGP_GPS_UPEDGE);
//	
//			//点亮GPS灯
////			SetLed(LED_GPS);
//		
//			//重新开始GPS计数
//			InitSoftTimer(GPS_TIMER, 600);	//600ms计数
//		}
//	}
//	else
//	{
//		if(GetSoftTimerStatus(GPS_TIMER)==TIMER_FLAG_TRIGGER)
//		{	
//			//熄灭GPS灯
////			ClearLed(LED_GPS);
//			CloseSoftTimer(GPS_TIMER);
//		}
//	}

//	gps_last=gps;
//}

#endif
///////////////////////////////////////////////////////////////
//	函 数 名 : SoftTimerProc_InMsInt
//	函数功能 : 软件定时器
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SoftTimerProc_InMsInt(void)
{
	int i;
	for (i=0;i<SOFTTIMER_NUM;i++) {
		if(Ram.SoftTimer[i].flag==TIMER_FLAG_ENABLE)
		{
			Ram.SoftTimer[i].count++;
			if(Ram.SoftTimer[i].count>=Ram.SoftTimer[i].max)
			{
				Ram.SoftTimer[i].flag=TIMER_FLAG_TRIGGER;;
			}
		}
	}

	for (i=0;i<NUM_MSTIMERS;i++) {
		Ram.MsTimer[i]++;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckTime
//	函数功能 : 检查时间是否合法
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : TDateTime * pTime
///////////////////////////////////////////////////////////////
uint16 CheckTime(TDateTime * pTime)
{
	// Validate year and month (ignore day of week and milliseconds)
	if (pTime->y > 99 || pTime->mon < 1 || pTime->mon > 12)
		return FALSE;
	
	// Finish validating the date
	if (pTime->d < 1 || pTime->d > GetDaysInMonth(pTime->y, pTime->mon) ||
		pTime->h > 23 || pTime->min > 59 ||
		pTime->s > 59 || pTime->ms>999)
	{
		return FALSE;
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetSystemTime
//	函数功能 : 设置系统时间
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : TDateTime * pTime
///////////////////////////////////////////////////////////////
uint16 SetDeviceSystemTime(TDateTime * pTime)
{
	if(CheckTime(pTime))
	{
		Ram.now=*pTime;

		//保存当前系统时间到STM32的RTC中
		hd_rtc_write_time(pTime);     

		return TRUE;
	}
	else
		return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RtcTime2DateTime
//	函数功能 : RTC时钟转换为可识别时钟信息
//	处理过程 : 
//	备    注 : RTC信息见DS1388器件说明书
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : TRtcTime * pRtcTime,
//				 TDateTime * pTime
///////////////////////////////////////////////////////////////
void RtcTime2DateTime(const TRtcTime * pRtcTime, TDateTime * pTime)
{
	//秒
	pTime->s=BCD2HEX(pRtcTime->sec&0x7F);	//第8位不是秒位，为控制CH位
	//分
	pTime->min=BCD2HEX(pRtcTime->min);
	//时
	//第6位为 12/24方式控制位，需要处理
	pTime->h=BCD2HEX(pRtcTime->hour&0x3F)+((pRtcTime->hour&D6)?12:0);	//转换为24小时形式
	//日
	pTime->d=BCD2HEX(pRtcTime->date);
	//月
	pTime->mon=BCD2HEX(pRtcTime->mon);
	//年
	pTime->y=BCD2HEX(pRtcTime->year);

	pTime->ms=0;
}

void DateTime2RtcTime(const TDateTime * pTime, TRtcTime * pRtcTime)
{
	//秒
	pRtcTime->sec=HEX2BCD(pTime->s);
	//分
	pRtcTime->min=HEX2BCD(pTime->min);
	//时
	pRtcTime->hour=HEX2BCD(pTime->h);
	//日
	pRtcTime->date=HEX2BCD(pTime->d);
	//月
	pRtcTime->mon=HEX2BCD(pTime->mon);
	//年
	pRtcTime->year=HEX2BCD(pTime->y);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : _SecondsFormDateTime
//	函数功能 : 计算dt所对应时间离2000.1.1有多少秒
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : int32
//	参数说明 : TDateTime dt
///////////////////////////////////////////////////////////////

static int32 _SecondsFormDateTime(const TDateTime * dt)
{
	//计算从2000.1.1到现在有多少天, 2000.1.1为1
	int32 nDate = 365L*dt->y + dt->y/4 - dt->y/100 + dt->y/400 +
		_MonthDays[dt->mon-1] + dt->d;
	
	//  If leap year and it's before March, subtract 1:
	if (dt->mon <= 2 && IsLeapYear(dt->y))
		--nDate;

	//计算多少秒
	return (nDate*86400L+3600L*dt->h+60L*dt->min+dt->s);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetDateTimeBetween
//	函数功能 : 计算两个时间相差多少秒，多少毫秒
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint8				合法返回TRUE，不合法返回FALSE
//	参数说明 : TDateTime* TimeBegin,
//				 TDateTime* TimeEnd,
//				 int32 * pS,		秒
//				 int32 * pMS		毫秒
///////////////////////////////////////////////////////////////
uint8 GetDateTimeBetween(TDateTime* TimeBegin, TDateTime* TimeEnd, int32 * pS, int32 * pMS)
{
	int32 S,MS;
	if(!CheckTime(TimeBegin) || !CheckTime(TimeEnd))
	{
		return FALSE;
	}

	//计算相差秒信息
	S=_SecondsFormDateTime(TimeEnd)-_SecondsFormDateTime(TimeBegin);

	//计算相差毫秒信息
	MS=((int32)TimeEnd->ms)-TimeBegin->ms;
	
	if(MS<0 && S>0)
	{
		S--;
		MS+=1000;
	}
	else if(MS>0 && S<0)
	{
		S++;
		MS-=1000;
	}
	
	*pS=S;
	*pMS=MS;

	return TRUE;
}

/******************************************************************************
*@函 数 名： GetWeekdayOfDateTime()
*@描    述： 计算2000年1月1日某个日期之后的某一天是周几, 2000年1月1日是周六
*@输    入： TDateTime* Time: 时间
*@输    出： 无
*@返 回 值： uint8 : 周几(1~7)
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.27
*@其    他： 计算周几的公式：( (当前日期-2000.1.1)的天数+2000.1.1的周几值(6) )%7
*@历    史： 
******************************************************************************/
uint8 GetWeekdayOfDateTime(TDateTime* time)
{
    uint8 weekday;
    uint64 value=0;
    uint32 i;
	
    /* 计算time.y之前的到2000年所有年间的累计天数 ------------------*/
	for (i = 00; i < time->y; i++)
    {
        if (IsLeapYear(i))
        {
            value += _MonthDays[12] + 1;
        }
        else
        {
            value += _MonthDays[12]; 
        }
    }
    /* 计算time.y这年的time.mon之前的累计天数 ----------------------*/
    if (IsLeapYear(time->y) && (time->mon > 2) )
    {
        value += _MonthDays[time->mon-1] + 1;
    }
    else
    {
        value += _MonthDays[time->mon-1];
    }

	value += time->d-1;   // 减1是为了去掉2000-1-1这天

	weekday = (value + 6) % 7;
    weekday = weekday == 0? 7:weekday;
    
    return weekday;
}


