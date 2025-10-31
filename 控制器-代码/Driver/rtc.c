/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : rtc.c
*@Brief    : rtc驱动源文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-23
*@Note     :
*
*=======================================================================*/

/* Include file --------------------------------------------------------*/
#include "board.h"

/* Function define -----------------------------------------------------*/
uint8 daysOfMon[]={31,28,31,30,31,30,31,31,30,31,30,31};
//====================================================
// FunctionName: Time_ConvUnixToCalendar()
// Description : Convert second count to date and time based on 2000-1-1
// Input       : uint32 secCount: second count will be converted
// Output      : TDateTime* dateTime: the convertion result about date and time
// Return      : void
// Attention   :
//====================================================
void Time_ConvUnixToCalendar(uint32 secCount, TDateTime* dateTime)
{
    uint32 secondOfYear=365*24*60*60;   //一年的秒数
    uint8  leapYears=0, year=0,mon=0, day,hour,min,sec;
    uint32 otherSecCount,value,temp;
    uint8 i;

    year = secCount/secondOfYear;      // 计算当前秒数距离2000-1-1的年数
    otherSecCount = secCount%secondOfYear;   // 计算当前秒数在本年的计数秒数
    // 计算闰年数量
    for (i=0; i<year; i++)
    {
        value = 2000+i;
        if((0==value%400)||((0==value%100) && (0!=value%4) ))
        {
            leapYears++;
        }
    }
    //根据leapYears的值计算years年还应该增加的秒数
    temp = leapYears*24*60*60;
    if (otherSecCount < temp)
    {
        // 如果otherSecCount<temp,则years应该减1
        year--;
        // 重新计算otherSecCount的值
        otherSecCount = secCount - secondOfYear*year;
        // 判断减去的这年是否为闰年，如果是，则leapYears应该少一天
        value = year+2000+1;
        if ((0==value%400)||((0==value%100) && (0!=value%4)))
        {
            otherSecCount -= (leapYears-1)*24*60*60;
        }
        else
        {
            otherSecCount -= temp;
        }
    }
    else
    {
        //如果otherSecCount>=temp,则可以直接减去闰年没计算的秒数;
        otherSecCount -= temp;
    }
    //计算当年的月值
    temp = 0;
    mon=1;
    for(i=0;i<12; i++)
    {
        temp = daysOfMon[i]*24*60*60;
        if (otherSecCount>=temp)
        {
            //如果otherSecCount>=temp，则表示当前是下一个月
            mon++;
            otherSecCount -= temp;
            // 如果是2月，还需要判断当前年是否是闰年，如果是，还需要减去一天的秒数
            if(i==1)
            {
                value = 2000+year+1;
                if ((0==value%400)||((0==value%100) && (0!=value%4)))
                {
                    otherSecCount -= 24*60*60;
                }
            }
        }
        else
        {
            //如果otherSecCount<temp,表示当前是本月，退出月的计算
            break;
        }
    }
    //计算当前月的日值
    temp = 24*60*60;    // 一天的秒数
    day = 1;
    for(i=0; i<daysOfMon[mon-1]; i++)
    {
        if(otherSecCount>=temp)
        {
            //如果otherSecCount>=temp, 则表示当前是第二天
            day++;
            otherSecCount -= temp;
        }
        else
        {
            //如果otherSecCount<temp, 则表示当前是本天，退出日的计算
            break;
        }
    }
    //计算当前天的小时值
    temp = 60*60;  // 一小时的秒数
    hour=0;
    for(i=0; i<24; i++)
    {
        if (otherSecCount>=temp)
        {
            //如果otherSecCount>=temp, 则表示当前是下一个小时
            hour++;
            otherSecCount -= temp;
        }
        else
        {
            //如果otherSecCount<temp, 则表示当前是本小时
            break;
        }
    }
    // 计算当前小时的分钟值
    temp = 60;   // 一分钟的秒数
    min = 0;
    for (i=0; i<60; i++)
    {
        if (otherSecCount>=temp)
        {
            //如果otherSecCount>=temp, 则表示当前是下一分钟
            min++;
            otherSecCount -= temp;
        }
        else
        {
            //如果otherSecCount<temp, 则表示当前是本分钟
            break;
        }
    }
    sec = otherSecCount;
    //将日期时间赋值给输出参数
    dateTime->y = year;
    dateTime->mon = mon;
    dateTime->d = day;
    dateTime->h = hour;
    dateTime->min = min;
    dateTime->s = sec;
    dateTime->ms = 0;
}

//====================================================
// FunctionName: Time_ConvCalendarToUnix()
// Description : Convert date and time to second count based on 2000-1-1
// Input       : TDateTime* dateTime: date and time will be converted
// Output      : none
// Return      : uint32: the convertion result
// Attention   :
//====================================================
uint32 Time_ConvCalenderToUnix(TDateTime* dateTime)
{
    uint8 leaps,i;
    uint32 value;

    leaps=0;
    for (i=0; i<dateTime->y; i++)
    {
        value = 2000+i;
        if ((0==value%400)||((0==value%100) && (0!=value%4)))
        {
            leaps++;
        }
    }
    value = dateTime->y*365+leaps;  // 计算当前年的前一年距离2000年过去的天数
    // 累加当前年的当前月之前一个月过去的天数
    for (i=0; i<dateTime->mon-1; i++)
    {
        value += daysOfMon[i];
    }
    value += dateTime->d-1;   // 累加当前月过去的完整的天数
    //计算当前日期过去的完整天数的小时数
    value = value*24+dateTime->h;
    //计算当前时间过去的分钟数
    value = value*60+dateTime->min;
    //计算当前时间过去的秒数
    value = value*60+dateTime->s;

    return value;
}



/*******************************************************************************
* Function Name  : Time_GetUnixTime
* Description    : 
* Input          : None
* Output         : None
* Return         : time_t
* Attention		 : None
*******************************************************************************/
uint32 Time_GetUnixTime(void)
{
	return (uint32)RTC_GetCounter();
}

/*******************************************************************************
* Function Name  : Time_GetCalendarTime
* Description    : 
* Input          : None
* Output         : None
* Return         : struct tm
* Attention		 : None
*******************************************************************************/
TDateTime Time_GetCalendarTime(void)
{
	uint32 t_t;
	TDateTime t_tm;

	t_t = (uint32)RTC_GetCounter();
	Time_ConvUnixToCalendar(t_t,&t_tm);
	return t_tm;
}

/*******************************************************************************
* Function Name  : Time_SetUnixTime
* Description    : 
* Input          : uint32: second count 
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
void Time_SetUnixTime(uint32 t)
{
	RTC_WaitForLastTask();
	RTC_SetCounter(t);
	RTC_WaitForLastTask();
}

/*******************************************************************************
* Function Name  : Time_SetCalendarTime
* Description    : 
* Input          : - t: struct tm
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
void Time_SetCalendarTime(TDateTime t)
{
	Time_SetUnixTime(Time_ConvCalenderToUnix(&t));
}



/*******************************************************************************
* Function Name  : RTC_Configuration
* Description    : Configures the RTC.
* Input          : None
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static void RTC_Configuration(void)
{
  /* Enable PWR and BKP clocks */
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);

  /* Allow access to BKP Domain */
  PWR_BackupAccessCmd(ENABLE);

  /* Reset Backup Domain */
  BKP_DeInit();

  /* Enable LSE */
  RCC_LSEConfig(RCC_LSE_ON);
  /* Wait till LSE is ready */
  while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)
  {}

  /* Select LSE as RTC Clock Source */
  RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);

  /* Enable RTC Clock */
  RCC_RTCCLKCmd(ENABLE);

  /* Wait for RTC registers synchronization */
  RTC_WaitForSynchro();

  /* Wait until last write operation on RTC registers has finished */
  RTC_WaitForLastTask();

  /* Enable the RTC Second */
  //RTC_ITConfig(RTC_IT_SEC, ENABLE);    // yws@20221011使能RTC的秒中断

  /* Wait until last write operation on RTC registers has finished */
  //RTC_WaitForLastTask();

  /* Set RTC prescaler: set RTC period to 1sec */
  RTC_SetPrescaler(32767); /* RTC period = RTCCLK/RTC_PR = (32.768 KHz)/(32767+1) */

  /* Wait until last write operation on RTC registers has finished */
  RTC_WaitForLastTask();
}



/******************************************************************************
*@函 数 名： hd_rtc_init()
*@描    述： rtc初始化函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2022.12.29
*@其    他：
*@历    史： 
******************************************************************************/
void  hd_rtc_init(void)
{
    TDateTime  datetime={0,1,1,1,1,0,0};

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE);	//使能PWR和BKP外设时钟   
    PWR_BackupAccessCmd(ENABLE);	//使能后备寄存器访问  

    if (BKP_ReadBackupRegister(BKP_DR1) != 0x5050)		//从指定的后备寄存器中读出数据:读出了与写入的指定数据不相乎
    {
        BKP_DeInit();	//复位备份区域 	
		RCC_LSEConfig(RCC_LSE_ON);	//设置外部低速晶振(LSE),使用外设低速晶振
		while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)	//检查指定的RCC标志位设置与否,等待低速晶振就绪
		{
		}
		
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);		//设置RTC时钟(RTCCLK),选择LSE作为RTC时钟    
		RCC_RTCCLKCmd(ENABLE);	//使能RTC时钟  
		RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成
		RTC_WaitForSynchro();		//等待RTC寄存器同步  
		//RTC_ITConfig(RTC_IT_SEC, ENABLE);		//使能RTC秒中断
		RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成
		RTC_EnterConfigMode();/// 允许配置	
		RTC_SetPrescaler(32767); //设置RTC预分频的值
		RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成
        hd_rtc_write_time(&datetime); // 设置时间
		RTC_ExitConfigMode(); //退出配置模式  
		BKP_WriteBackupRegister(BKP_DR1, 0X5050);	//向指定的后备寄存器中写入用户程序数据    
    }
    else
    {
        // Wait for RTC registers synchronization 
        RTC_WaitForSynchro();	//等待最近一次对RTC寄存器的写操作完成
		// Wait until last write operation on RTC registers has finished 
		RTC_WaitForLastTask();	//等待最近一次对RTC寄存器的写操作完成
    }
  
   /* Clear reset flags */
  RCC_ClearFlag();
}



/******************************************************************************
*@函 数 名： hd_rtc_write_time()
*@描    述： rtc写时间操作函数
*@输    入： TDateTime* datetime: 当前系统时间
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.27
*@其    他：
*@历    史： 
******************************************************************************/
void hd_rtc_write_time(TDateTime* datetime)
{
    uint32  secCount;
	secCount = Time_ConvCalenderToUnix(datetime);
	
	RTC_WaitForLastTask();
	RTC_SetCounter(secCount);
	RTC_WaitForLastTask();
}


/******************************************************************************
*@函 数 名： hd_rtc_read_time()
*@描    述： rtc读时间操作函数
*@输    入： 无
*@输    出： TDateTime*: 当前rtc的时间值
*@返 回 值： void
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.27
*@其    他：
*@历    史： 
******************************************************************************/
void  hd_rtc_read_time(TDateTime* datetime)
{
    uint32 secCount;	

	secCount = (uint32)RTC_GetCounter();
	Time_ConvUnixToCalendar(secCount, datetime);
}


#ifdef  DEBUG_RTC
/******************************************************************************
*@函 数 名： rtc_test()
*@描    述： rtc读写时间测试函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.27
*@其    他：
*@历    史： 
******************************************************************************/
void rtc_test(void)
{
    TDateTime  datetime;
    char buff[100];
    static uint32 count=0; // flag=FALSE;
    TDateTime  tm;
      
    count++;   
    
    if (count == 10)
    {
        datetime.y = 15;
        datetime.mon = 7;
        datetime.d = 28;
        datetime.h = 17;
        datetime.min = 25;
        datetime.s = 0;

        hd_rtc_write_time(&datetime);
    }

    else if (count == 5)
    {
        datetime.y = 10;
        datetime.mon = 2;
        datetime.d = 1;
        datetime.h = 0;
        datetime.min = 0;
        datetime.s = 0;

        hd_rtc_write_time(&datetime);

    }
    
    if (count%5 != 0)
    {
        /* 读取当前的日期时间 --------------------------*/
  		hd_rtc_read_time(&tm);
        sprintf(buff,"The current data and time is :  %0.2d-%0.2d-%0.2d : %0.2d:%0.2d:%0.2d:%0.2d \n",
                    datetime.y, datetime.mon, datetime.d, datetime.h,datetime.min ,datetime.s,datetime.ms);
        //USART_SEND_STRING(buff);

        count %= 10;
    }
}

#endif

/* End of rtc.c ------------------------------------*/

