/*===============================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : gpio.c
*@Brief    : DIDO驱动源文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*================================================================================*/

#include "stm32f10x.h"
#include "type.h"
#include "board.h"
#include "gpio.h"

//----private macro define ----------------------------------------
//----开入DI0~DI15的引脚编号，在使用时还需要区分各引脚所属的端口号 -------
uint16 DI_GPIO_Pin_X[] = {
	GPIO_Pin_8,
	GPIO_Pin_10,
	GPIO_Pin_6,
	GPIO_Pin_8,
	GPIO_Pin_8,
	GPIO_Pin_10,
	GPIO_Pin_12,
	GPIO_Pin_3,
    GPIO_Pin_15,
    GPIO_Pin_9,
	GPIO_Pin_11,
	GPIO_Pin_7,
	GPIO_Pin_9,
	GPIO_Pin_11,
	GPIO_Pin_11,
	GPIO_Pin_13
}; 
//----开出DO0~DO11的引脚编号，在使用时还需要区分各引脚所属的端口号 -------
uint16 DO_GPIO_Pin_X[] = {
	GPIO_Pin_1, 
	GPIO_Pin_6, 
	GPIO_Pin_3,    // 启动
    GPIO_Pin_5, 
	GPIO_Pin_2, 
	GPIO_Pin_8,
    GPIO_Pin_3, 
    GPIO_Pin_4,
    GPIO_Pin_9,
    GPIO_Pin_0,
	GPIO_Pin_5,
	GPIO_Pin_6    // 12个开出
}; 

/******************************************************************************
*@函 数 名： hd_DI_GPIO_init()
*@描    述： DI端口的GPIO配置
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
        1、yws@2020-11-06: 只配置了DI1~DI6，其它DI都作其它功能使用了。
******************************************************************************/
void hd_DI_GPIO_init(void)
{
	// GPIO结构定义 -----------------------
	GPIO_InitTypeDef GPIO_InitStructure;
		
	// init gpio clk ----------------------
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOC|RCC_APB2Periph_GPIOD, ENABLE); 
		
	//--Configure DI5(PA8),DI14(PA11) as input mode-----
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  //yws@20221007:开入引脚低电平表示有开入，所以采用输入上拉模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);  //初始化 GPIOA
    
    //--Configure DI9(PB15) as input mode-----
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  //yws@20221007:开入引脚低电平表示有开入，所以采用输入上拉模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);  //初始化 GPIOA	
                                            	
    //--Configure DI3(PC6),DI4(PC8),DI6(PC10),DI7(PC12),DI12(PC7),DI13(PC9),DI15(PC11,24V电源),DI16(PC13) as input mode-----
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_8|GPIO_Pin_10|GPIO_Pin_12|GPIO_Pin_7|GPIO_Pin_9|GPIO_Pin_11|GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  //yws@20221007:开入引脚低电平表示有开入，所以采用输入上拉模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);  //初始化 GPIOC

    //--Configure DI1(PD8),DI2(PD10),DI8(PD3),DI10(PD9),DI11(PD11) as input mode-----
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_8|GPIO_Pin_10|GPIO_Pin_9|GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  //yws@20221007:开入引脚低电平表示有开入，所以采用输入上拉模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);  //初始化 GPIOD
}

/******************************************************************************
*@函 数 名： hd_GetDigitalIn()
*@描    述： 读取所有开入的值
*@输    入： 无
*@输    出： 无
*@返 回 值： uint32: 所有开入值，位为1--有开入；位为0--无开入
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
uint32 hd_GetDigitalIn(void)
{
	uint32 value=0;
	uint32 temp=0;
	
    //--下面注释中的所有DI索引是从1开始，所以程序中索引要减1----
    //--端口A有2个开入：DI5(PA8),DI14(PA11) -----
    temp = GPIOA->IDR & 0x900;  // 提取GPIOA的开入值
    value = value | (((temp>>8)& 0x01)<<4) | (((temp>>11)& 0x01)<<13);
    
    //--端口B有1个开入：DI9(PB15) -----
    temp = GPIOB->IDR & 0x8000;   // 提取GPIOB的开入值
    value = value | (((temp>>15)& 0x01)<<8);
     
    //--端口C有8个开入：DI3(PC6),DI4(PC8),DI6(PC10),DI7(PC12),DI12(PC7),DI13(PC9),DI16(PC11,24V电源),DI15(PC13)---
    temp = GPIOC->IDR & 0x3FC0;   // 提取GPIOC的开入值
    value = value | (((temp>>6)&0x01)<<2)| (((temp>>8)&0x01)<<3) |(((temp>>10)&0x01)<<5) 
                  |(((temp>>12)&0x01)<<6)|(((temp>>7)&0x01)<<11)|(((temp>>9)&0x01)<<12)
                  |(((temp>>11)&0x01)<<15)|(((temp>>13)&0x01)<<14) ;
	  
    //--端口D有5个开入: DI1(PD8),DI2(PD10),DI8(PD3),DI10(PD9),DI11(PD11)-----
    temp = GPIOD->IDR & 0xF08;    // 提取GPIOD的开入值
    value = value | (((temp>>8)&0x01)<<0)|(((temp>>10)&0x01)<<1)|(((temp>>3)&0x01)<<7)
                  |(((temp>>9)&0x01)<<9)|(((temp>>11)&0x01)<<10);                                                                         
	   
	value = ~value;
	return value;
}

/******************************************************************************
*@函 数 名： hd_DO_GPIO_init()
*@描    述： DO端口的GPIO配置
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
void hd_DO_GPIO_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	//--init GPIO clk ---------------
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE); 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
    //--configure DO4(PB5), DO6(PB8) ,DO9(PB9)as output pushpull mode------
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_8|GPIO_Pin_9; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);  //GPIOB口初始化
	GPIO_ResetBits(GPIOB,GPIO_Pin_5|GPIO_Pin_8|GPIO_Pin_9);//关闭所有的输出

    //--configure DO2(PD6) as output pushpull mode------
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &GPIO_InitStructure);  //GPIOD口初始化
	GPIO_ResetBits(GPIOD,GPIO_Pin_6);//关闭所有的输出

    //--configure DO1(PE1),DO5(PE2),DO7(PE3),DO8(PE4),DO10(PE0),DO11(PE5),DO12(PE6) as output pushpull mode------
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_0|GPIO_Pin_5|GPIO_Pin_6; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE, &GPIO_InitStructure);  //GPIOE口初始化
	GPIO_ResetBits(GPIOE,GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_0|GPIO_Pin_5|GPIO_Pin_6);//关闭所有的输出
}


/******************************************************************************
*@函 数 名： hd_SetDigitalOut(uint16 value)
*@描    述： 设置所有开出
*@输    入： uint16: 需要设置的16位开出值
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void hd_SetDigitalOut(uint16 value)
{
	uint8 i=0;
	uint16 temp=0;
	for(i=0; i<DO_MAXCOUNT; i++)
	{
		temp = (value>>i) & 0x01;
        
		switch(i) //程序中开出索引从0开始，这里注释中的开出索引从1开始
		{
			//--端口E的开出DO1(PE1),DO5(PE2),DO7(PE3),DO8(PE4),DO10(PE0),DO11(PE5),DO12(PE6)--------
            case 0:
                if (temp != 0)
                {
                    GPIO_SetBits(GPIOE,GPIO_Pin_1);
                }
                else
                {
                    GPIO_ResetBits(GPIOE,GPIO_Pin_1);
                }
                break;
            case 4:
                if (temp != 0)
                {
                    GPIO_SetBits(GPIOE,GPIO_Pin_2);
                }
                else
                {
                    GPIO_ResetBits(GPIOE,GPIO_Pin_2);
                }
                break;
			case 6:
                if (temp != 0)
                    GPIO_SetBits(GPIOE,GPIO_Pin_3);
                else
                    GPIO_ResetBits(GPIOE,GPIO_Pin_3);
                break;
            case 7:
                if (temp != 0)
                    GPIO_SetBits(GPIOE,GPIO_Pin_4);
                else
                    GPIO_ResetBits(GPIOE,GPIO_Pin_4);
                break;
			case 9:
                if (temp != 0)
                    GPIO_SetBits(GPIOE,GPIO_Pin_0);
                else
                    GPIO_ResetBits(GPIOE,GPIO_Pin_0);
                break;
            case 10:
                if (temp != 0)
                    GPIO_SetBits(GPIOE,GPIO_Pin_5);
                else
                    GPIO_ResetBits(GPIOE,GPIO_Pin_5);
                break;
            case 11:
                if (temp != 0)
                    GPIO_SetBits(GPIOE,GPIO_Pin_6);
                else
                    GPIO_ResetBits(GPIOE,GPIO_Pin_6);
                break;

			//端口D的开出 DO2(PD6) -----------------------
            case 1:
                if (temp != 0)
                {
                    GPIO_SetBits(GPIOD,GPIO_Pin_6);
                }
                else
                {
                    GPIO_ResetBits(GPIOD,GPIO_Pin_6);
                }
                break;
            //--端口B的开出DO4(PB5), DO6(PB8) ,DO9(PB9)----
            case 3:
                if (temp != 0)
                {
                    GPIO_SetBits(GPIOB,GPIO_Pin_5);
                }
                else
                {
                    GPIO_ResetBits(GPIOB,GPIO_Pin_5);
                }
                break;
			case 5:
				if (temp != 0)
					GPIO_SetBits(GPIOB,GPIO_Pin_8);
				else 
					GPIO_ResetBits(GPIOB,GPIO_Pin_8);
				break;
            case 8:
				if (temp != 0)
					GPIO_SetBits(GPIOB,GPIO_Pin_9);
				else 
					GPIO_ResetBits(GPIOB,GPIO_Pin_9);
				break;
		} // End of switch()
	}// End of for()
}


