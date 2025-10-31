/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : board.c
*@Brief     : 板级驱动程序源文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/

#include "board.h"


/******************************************************************************
*@函 数 名： hd_Debug_GPIO_Config()
*@描    述： JTAG调试口的GPIO配置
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
void hd_Debug_GPIO_Config()
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 使能GPIOA, GPIOB时钟 -------------*/
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB ,ENABLE);

    /*-----------------------------------
    TRST		PB4
    TDO			PB3
    TDA			PA15
    TCK			PA14
    TMS			PA13
    *-----------------------------------*/
    /* 端口A的三根数据总线配置 -----------------*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/******************************************************************************
*@函 数 名： hd_CPU_Init()
*@描    述： 板级初始化函数，用于初始化板子的所有资源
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
void hd_CPU_Init(void)
{  
//	  int i;
	/*
	  yws@2015-11-08: 当带电重启时，ADC定时器中断并没有复位，还是处于使能状态，从而会导致继续不断产生ADC采样，
	           进入ADC采样中断，从而需要将采样数据搬运到内存区域，而此时内存区域的值是无效的，所以会使得部分全局变量初始化之后
	           被不正确的修改。
	*/
    TIM_Cmd(TIM2,DISABLE);                    //禁止TIM2中断，也就是禁止ADC采样中断。

     TIM_Cmd(TIM1, DISABLE);                 // 禁止测频(TIM1_CH1)测频中断
     TIM_ITConfig(TIM1, TIM_IT_Update|TIM_IT_CC2, DISABLE);    
		 
	 TIM_Cmd(TIM4,DISABLE);                     // 禁止毫秒中断

	 // yws@20221014:设置中断分组，在这里设置，其他地方都不需要设置了,整个系统只设置一个优先级分组
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);       //设置优先分级组为2
    
    /*初始化DI -------------------------*/
    hd_DI_GPIO_init();

    /*初始化DO -------------------------*/
    hd_DO_GPIO_init();
        
    /* 初始I2C -----------------------*/
    sEE_Init();
        
    /* 初始化rtc --------------------*/
    hd_rtc_init();
    
    /* 初始化watchdog ---------------*/
    hd_watchdog_init();    
}


/******************************************************************************
*@函 数 名： hd_CPU_Init_after()
*@描    述： 硬件初始化以及一些变量的初始化之后的硬件配置，主要用于打开ADC中断，LCD处理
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
void hd_Cpu_Init_after(void)
{ 	
    uint32 i;
    /* 初始化lcd、key和led 配置---------*/
    hd_LcdKeyLed_init();

    /* 初始化lcd ----------------------*/
    hd_Lcd_Init();
	
    /* 开启系统ms中断 -----------------*/
    timer4_ms_Init();

     /* 初始化adc ---------------------*/
    hd_adc_init();
        
    /* 开启AD采用中断 -----------------*/
    timer2_ADC_init();

	for (i=0; i<10000; i++);

    /* 初始化测频timer1 -------------*/
    hd_frequency_init();
}

