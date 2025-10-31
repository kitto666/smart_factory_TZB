/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : watchdog.c
*@Brief    : 看门狗驱动源文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/

#include "board.h"

/******************************************************************************
*@函 数 名： hd_watchdog_init()
*@描    述： watchdog初始化函数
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
void hd_watchdog_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
	
	/* init GPIO clk ----------------*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE); 
	
	/* Configure watchdog(PE12) in output pushpull mode */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE, &GPIO_InitStructure);  //GPIOE口初始化
    
	GPIO_ResetBits(GPIOE,GPIO_Pin_12);//关闭所有的输出
}

/******************************************************************************
*@函 数 名： hd_watchdog_clear()
*@描    述： watchdog清狗函数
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
void hd_ClearWatchDog(void)
{
    GPIO_SetBits(GPIOE,GPIO_Pin_12);     // 拉高
    GPIO_ResetBits(GPIOE,GPIO_Pin_12);   // 拉低
}


#ifdef  DEBUG_WATCHDOG
/******************************************************************************
*@函 数 名： watchdog_test()
*@描    述： watchdog的测试函数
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
void  watchdog_test(void)
{
    
    static uint32 count = 0;
    if (count < 100)
    {
        hd_ClearWatchDog();
 //       USART_SEND_STRING("clear watchdog!\n");
    }
    else
    {
 //       USART_SEND_STRING("Don't clear watchdog!\n");
    }
    
    count = (++count)%40000;
    
}

#endif 

/* End of watchdog.c --------------------------------------------------------*/


