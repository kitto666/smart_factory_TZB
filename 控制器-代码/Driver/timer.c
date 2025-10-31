/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : timer.c
*@Brief     : timer驱动源文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/

#include "board.h"


/*private valibale --------------------------------------------*/
static uint32 tick_count;            // 毫秒中断计数器


/******************************************************************************
*@函 数 名： hd_DelayUS(uint16)
*@描    述： 简单的延时函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void hd_DelayUS(uint16 ulTime)
{
    uint16 i = 0;
    
    while (ulTime--) {
        for (i = 0; i < 10; i++);
    }
}

/******************************************************************************
*@函 数 名： hd_DelayMS(uint32)
*@描    述： 简单的延时函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void hd_DelayMS(uint16 ms)
{
	/* 执行11059200次语句，花时3.570S，差不多每ms计算3097条语句 (重新测试)------*/
	uint32 count=3339;
	uint32 i, j;
	for (i=0;i<count;i++) {
		for(j=0; j<ms; j++);
	}
}

/******************************************************************************
*@函 数 名： tick_test()
*@描    述： 系统时针测试函数，在PE1上翻转输出方波
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void tick_test(void)
{
	static uint8 flag=0;
	
	if (flag == 0)
	{
		//GPIO_SetBits(GPIOE, GPIO_Pin_11);
		// SetDigiOut(DOCONFIG_WARNING);
		flag = 1;
	}
	else
	{
		//ClearDigiOut(DOCONFIG_WARNING);
		flag = 0;
	}
}

/******************************************************************************
* 函 数 名： tick_irq
* 描    述： 毫秒计数中断服务程序
* 输    入： 无
* 输    出： 无
* 返 回 值： 无
* 全局变量： 无
* 调用模块： 无
* 作    者： wshyao@126.com
* 创建日期： 2015.07.22
* 其    他： 
* 历    史：
*******************************************************************************/
void tick_irq(void)
{
    ++tick_count;
	tick_count = tick_count%60000000;
}

/******************************************************************************
* 函 数 名： tick_get_value(void)
* 描    述： 获取时间片
* 输    入： 无
* 输    出： 无
* 返 回 值： 无
* 全局变量： 无
* 调用模块： 无
* 作    者： wshyao@126.com
* 创建日期： 2015.07.22
* 其    他： 
* 历    史：
*******************************************************************************/
int64 tick_get_value(void)
{
	uint64 old_cnt;
	uint64 cnt;
	uint64 val;

	old_cnt = tick_count;
	val = SysTick->VAL;
	cnt = tick_count;
	if(cnt != old_cnt) {
		val = SysTick->VAL;
	}
	val = (SysTick->LOAD - val) * 1000 / (SystemCoreClock / 1000);
	val += cnt * 1000;	

	return val;
}

/******************************************************************************
* 函 数 名： tick_get_cnt
* 描    述： 获取时间片
* 输    入： 无
* 输    出： 无
* 返 回 值： 无
* 全局变量： 无
* 调用模块： 无
* 作    者： wshyao@126.com
* 创建日期： 2015.07.22
* 其    他： 
* 历    史：
*******************************************************************************/
uint32 tick_get_count(void)
{
	return tick_count;
}

/******************************************************************************
* 函 数 名： tick_set_count
* 描    述： 设置毫秒计时器
* 输    入： 无
* 输    出： 无
* 返 回 值： 无
* 全局变量： 无
* 调用模块： 无
* 作    者： wshyao@126.com
* 创建日期： 2015.07.22
* 其    他： 
* 历    史：
*******************************************************************************/
void tick_set_count(int64 cnt)
{
	tick_count = cnt;
}



/******************************************************************************
*@函 数 名： SysTick_Init()
*@描    述： 系统时针配置函数，产生ms中断的初始化函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史：  yws@2022-10-13: 系统毫秒定时器不使用systick内核时钟中断，改为使用定时器5中断
******************************************************************************/
void SysTick_Init(void)
{	
  /* Setup SysTick Timer for 1 msec interrupts -------------------*/
  /* SystemFrequency / 1000    1ms中断一次
    * SystemFrequency / 100000	 10us中断一次
    * SystemFrequency / 1000000 1us中断一次
    */
  if (SysTick_Config(SystemCoreClock / 100000))    // 配置为10us中断一次
  { 
    /* Capture error -----------------*/ 
    while (1);
  }  
 /* Configure the SysTick handler priority -----------------------*/
  NVIC_SetPriority(SysTick_IRQn, 0x0);//SysTick中断优先级设置
}

/******************************************************************************
* 函 数 名： SysTick_irq()
* 描    述： 系统tick中断处理函数，也就是ms中断处理函数
* 输    入： 无
* 输    出： 无
* 返 回 值： 无
* 全局变量： 无
* 调用模块： 无
* 作    者： wshyao@126.com
* 创建日期： 2015.07.22
* 其    他：
* 历    史：yws@2022-10-13: 系统毫秒定时器不使用systick内核时钟中断，改为使用定时器5中断
******************************************************************************/
void SysTick_irq(void)
{
     static  uint16  systick_count=0;//, cnt_10us=0;  
	systick_count++;


   //----Modbus通信用的10us计时一次--------------------------------------------------
//	if (systick_count%10 == 0)
	{
	     //----Modbus协议通信的字符间隔计时处理:10us处理计时一次-----------------------
	     Comm.MsgBuff.BuffModbus.modbusBetweenBytesTime += 10;   // us计时器，每次中断加10us
	}
	
	//系统时间中断没有达到1ms，则直接返回
	if (systick_count<100)
		return ;
	systick_count=0;
	/* 毫秒定时器中断处理 ---------------------------*/
	//软件定时器
	SoftTimerProc_InMsInt();
	//开入处理
	DiChangeProc_InMsInt();
	//GPS校时
//		GpsTimeProc_InMsInt();
	//系统时钟
	SystemTimeProc_InMsInt();
	//通讯中时间处理
	comm_Proc_InMsInt();

#ifdef _DISP_CPU
  	//显示操作部分处理;
	DispProc_InMsInt();
#endif 	
}

//=======================================================================
// 定时器4在本系统中配置为毫秒中断
//=======================================================================
/******************************************************************************
*@函 数 名： timer4_ms_Init()
*@描    述： timer4中断配置函数，产生ms中断的初始化函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
*@note: yws@20210708: timer5的毫秒中断没有使用
******************************************************************************/
void timer4_ms_Init(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;//定义结构体变量

    //使能timer5的时针 ----------------------------------
    //yws@2022-10-13: APB1低速外设时钟频率为30MHZ -------
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
    //配置timer4 ----------------------------------------	
    TIM_DeInit(TIM4);//复位时钟TIM5，恢复到初始状态
    TIM_TimeBaseStructure.TIM_Period=999;   // yws@2022-10-13:周期就是指自动重载的值，设置到TIMx->ARR
    TIM_TimeBaseStructure.TIM_Prescaler=71;
    TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; //TIM5时钟分频 yws@2022-10-13:几个时钟周期计数一次
    TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //计数方式
    // 定时时间T计算公式：
    // T=(TIM_Period)*(TIM_Prescaler+1)/TIMxCLK=(999+1)*(71+1)/72MHz=1000us=1ms;  
    TIM_TimeBaseInit(TIM4,&TIM_TimeBaseStructure); //初始化
    
    
	/* 配置timer2中断 ------------------------------------*/
	TIM_ClearFlag(TIM4,TIM_FLAG_Update);                  //清除标志
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);              //使能中断源
	
	/*选择中断通道。注意：固件库中为XXX_IRQChannel，但该程序预定义为XXX_IRQn，所以要特别注意 */
	NVIC_InitStructure.NVIC_IRQChannel=TIM4_IRQn;
	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=MS_Time4_Priority;	//抢占优先级
	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=MS_Time4_Subpriority;	    //响应优先级	
	
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;			//使能中断向量配置
	
	NVIC_Init(&NVIC_InitStructure);	
	
   
    TIM_Cmd(TIM4,ENABLE);                    //使能TIM5
}

/******************************************************************************
* 函 数 名： timer4_ms_irq()
* 描    述： timer4中断处理函数，也就是ms中断处理函数
* 输    入： 无
* 输    出： 无
* 返 回 值： 无
* 全局变量： 无
* 调用模块： 无
* 作    者： wshyao@126.com
* 创建日期： 2015.07.22
* 其    他：
* 历    史：
******************************************************************************/
void timer4_ms_irq(void)
{
//  static  uint16   cnt_10us=0;
//  static uint8 flag=0;
	
	if(TIM_GetITStatus(TIM4, TIM_IT_Update) == SET) {
         
//		 cnt_10us++;

		 // 对动作灯PB14翻转，用于测试定时器频率,调试用
/*		 if (flag)
		 	{
		 	    GPIO_SetBits(GPIOE,GPIO_Pin_1);
			    flag = 0;
		 	}
		 else
		 	{
		 	    GPIO_ResetBits(GPIOE,GPIO_Pin_1);
			    flag = 1;
		 	}
*/		 
		 //测试定时器频率代码结束
		 
        //----Modbus通信用的10us计时一次--------------------------------------------------
        //----Modbus协议通信的字符间隔计时处理:10us处理计时一次-----------------------
//        Comm.MsgBuff.BuffModbus.modbusBetweenBytesTime += 10;   // us计时器，每次中断加10us
	
	    //系统时间中断没有达到1ms，则直接返回
//      if (cnt_10us<100)
//      {
//        //  TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
//  	    return ;
//      }
//      cnt_10us=0;
	    
		/* 毫秒定时器中断处理 ---------------------------*/
		//软件定时器
		SoftTimerProc_InMsInt();
		//开入处理
		DiChangeProc_InMsInt();
		//GPS校时
	//		GpsTimeProc_InMsInt();
		//系统时钟
		SystemTimeProc_InMsInt();
		//通讯中时间处理
		comm_Proc_InMsInt();

#ifdef _DISP_CPU
		//显示操作部分处理;
		DispProc_InMsInt();
#endif
       TIM_ClearITPendingBit(TIM4, TIM_IT_Update); 	
	}
}
//=======================================================================
// End: SysTick在本系统中没有使用为毫秒中断
//=======================================================================
// End of timer.c -------------------------------------------------------

