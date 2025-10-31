/*===============================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : gpio.h
*@Brief    : DIDO驱动头文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*================================================================================*/

#ifndef  _GPIO_DIDO_H
#define  _GPIO_DIDO_H


/* Include file -----------------------------------------*/
//#include "stm32f10x.h"
//#include "type.h"

/* gpio operator struct define --------------------------*/


/* macro define -----------------------------------------*/


/* Function declare -------------------------------------*/

void hd_DI_GPIO_init(void);  // gpio_di初始化函数
void hd_DO_GPIO_init(void);  // gpio_do初始化函数

uint32 hd_GetDigitalIn(void);   // 读取所有DI的值
void hd_SetDigitalOut(uint16 value); // 设置DO的值
	


#endif 
/*End of definition gpioDIDO.h ----------------------------------------*/
