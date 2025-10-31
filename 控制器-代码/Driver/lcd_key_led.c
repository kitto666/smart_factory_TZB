/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : lcd_key_led.c
*@Brief     : LCD液晶、key和led驱动源文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/

#include "stm32f10x.h"
#include "type.h"
#include "hdConst.h"
#include "timer.h"
#include "lcd_key_led.h"

//=======================================================================
//@函数名: hd_LcdKeyLed_FSMC_GPIO_Config()
//@描  述: lcd\Key\Led的GPIO配置
//@输  入: 无
//@输  出: 无
//@返回值: 无
//@全局变量: 无
//@调用模块: 无
//@作  者: yws
//@创建日期: 2022-10-22
//@历  史: 
//  (1) 2023-03-17: yws, 增加了Key_CS和LCD_CS配置，在800B中，KEY\LCD\LED都采用总线方式操作 
//=======================================================================
void hd_LcdKeyLed_FSMC_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

	//----使能GPIO时钟------------------------
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE,ENABLE);

     //----FSMC数据总线对应GPIO引脚配置----
     //  FSMC_D0		PD14	    PIN61
     //  FSMC_D1		PD15	    PIN62
     //  FSMC_D2		PD0	      PIN81
     //  FSMC_D3		PD1	      PIN82
     //  FSMC_D4		PE7	      PIN38
     //  FSMC_D5		PE8	      PIN39
     //  FSMC_D6		PE9	      PIN40
     //  FSMC_D7		PE10	    PIN41
	 //----端口D的四根数据总线配置 -----------------
  	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  // yws@20221011将引脚配置位配置为复用推免输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
    GPIO_Init(GPIOD, &GPIO_InitStructure);
	
	//----端口E的四根数据总线配置 -----------------*/
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;   // yws@20221011将引脚配置位配置为复用推免输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    //----key\led控制总线配置----------------------
	//----端口B的两个根片选线配置 -----------------
	//		KEY_CS		PB14    配置为输出
	//		LED_CS		PB13    配置为输出
	//------------------------------------------
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14 ;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //yws@20221011将引脚配置为推免输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOB,GPIO_Pin_13);
    GPIO_SetBits(GPIOB,GPIO_Pin_14);    // 设置Key_cs为高电平

    //----Lcd的控制总线配置----
    //  /LCD_CS1		PD13	PIN60		FSMC_A18    0x60040000
    //  /LCD_CS2		PD12	PIN59		FSMC_A17    0x60020000
    //  LCDRST			PB12	PIN51		配为输出
    //  LCD_C/D			PE15	PIN46		配为输出
    //  LCDCL			PE13	PIN44		配为输出
    //  DIR				PE14	PIN45		数据方向控制线，当采用I/O方式时使用
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_12 ;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //yws@20221011将引脚配置为推免输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOD,GPIO_Pin_13 | GPIO_Pin_12);

    //----端口B的一个线配置 ----------------------
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   //yws@20221011将引脚配置为推免输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_SetBits(GPIOB,GPIO_Pin_12);      // 拉高，使得lcd不在复位状态

    //----端口E的三根线配置-----------------------
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;    //yws@20221011将引脚配置为推免输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
    GPIO_Init(GPIOE, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOE,GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15);

	//----FSMC读写控制线配置 ---------------------
    //---------------------------------------
    //    FSMC_NOE		PD4	PIN85		配为 FSMC_NOE
    //    FSMC_WE		PD5	PIN86		配为 FSMC_WE
    //    FSMC_NE1		PD7	PIN88		配为 FSMC_NE1
    //----------------------------------------
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7 ;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;    //yws@20221011将引脚配置为推免输出
    GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz; 
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_SetBits(GPIOD,GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7);

    //---lcd点背光 -----------------------------
    GPIO_SetBits(GPIOE, GPIO_Pin_13);
}

//=======================================================================
//@函数名: hd_LcdKeyLed_FSMC_Config()
//@描  述: lcd\Key\Led的FSMC配置
//@输  入: 无
//@输  出: 无
//@返回值: 无
//@全局变量: 无
//@调用模块: 无
//@作  者: yws
//@创建日期: 2022-10-22
//@历  史: 
//=======================================================================
void hd_LcdKeyLed_FSMC_Config()
{
    FSMC_NORSRAMInitTypeDef  FSMC_NORSRAMInitStructure;
    FSMC_NORSRAMTimingInitTypeDef  Timing_read, Timing_write;

    /* Enable FSMC clock */
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);

    /* FSMC Configuration ----------------------------*/
    /* FSMC_Bank1_NORSRAM1 configuration(NE1)-------- */
    Timing_read.FSMC_AddressSetupTime = 0x9;
    Timing_read.FSMC_AddressHoldTime = 0;  
    Timing_read.FSMC_DataSetupTime = 0x8; 
    Timing_read.FSMC_BusTurnAroundDuration = 0;
    Timing_read.FSMC_CLKDivision = 0;
    Timing_read.FSMC_DataLatency = 0;
    Timing_read.FSMC_AccessMode = FSMC_AccessMode_A;    

    Timing_write.FSMC_AddressSetupTime = 0x1;           
    Timing_write.FSMC_AddressHoldTime = 0;  
    Timing_write.FSMC_DataSetupTime = 0x3;	  
    Timing_write.FSMC_BusTurnAroundDuration = 0;
    Timing_write.FSMC_CLKDivision = 0;
    Timing_write.FSMC_DataLatency = 0;  
    Timing_write.FSMC_AccessMode = FSMC_AccessMode_A; 

  /* Color LCD configuration ------------------------------------
     LCD configured as follow:
        - Data/Address MUX = Disable
        - Memory Type = SRAM
        - Data Width = 8bit
        - Write Operation = Enable
        - Extended Mode = Enable
        - Asynchronous Wait = Disable */

    FSMC_NORSRAMInitStructure.FSMC_Bank = FSMC_Bank1_NORSRAM2;
    FSMC_NORSRAMInitStructure.FSMC_DataAddressMux = FSMC_DataAddressMux_Disable;
    FSMC_NORSRAMInitStructure.FSMC_MemoryType = FSMC_MemoryType_PSRAM;
    FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_8b;
    FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode = FSMC_BurstAccessMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;
    FSMC_NORSRAMInitStructure.FSMC_WrapMode = FSMC_WrapMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive = FSMC_WaitSignalActive_BeforeWaitState;
    FSMC_NORSRAMInitStructure.FSMC_WriteOperation = FSMC_WriteOperation_Enable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignal = FSMC_WaitSignal_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ExtendedMode = FSMC_ExtendedMode_Enable;//FSMC_ExtendedMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WriteBurst = FSMC_WriteBurst_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &Timing_read;
    FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct = &Timing_write;

    FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure);   

    /* BANK 1 (of NOR/SRAM Bank 1~4) is enabled */
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM2, ENABLE);

    hd_DelayMS(50);
}

//=======================================================================
//@函数名: hd_LcdKeyLed_init()
//@描  述: lcd液晶、key和led初始化函数
//@输  入: 无
//@输  出: 无
//@返回值: 无
//@全局变量: 无
//@调用模块: 无
//@作  者: yws
//@创建日期: 2022-10-22
//@历  史: 
//=======================================================================
void hd_LcdKeyLed_init(void)
{
	hd_LcdKeyLed_FSMC_GPIO_Config();

	hd_LcdKeyLed_FSMC_Config();

}


//=======================================================================
//@函数名: hd_LcdKeyLed_init()
//@描  述: lcd液晶、key和led初始化函数
//@输  入: 无
//@输  出: 无
//@返回值: 无
//@全局变量: 无
//@调用模块: 无
//@作  者: yws
//@创建日期: 2022-10-22
//@历  史: 
//=======================================================================
void hd_LcdReset(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
	hd_DelayUS(20);
	GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

//=======================================================================
//@函数名: hd_LcdBackLight()
//@描  述: lcd背光操作函数
//@输  入: uint8 On: 1--开背光，0--关背光
//@输  出: 无
//@返回值: 无
//@全局变量: 无
//@调用模块: 无
//@作  者: yws
//@创建日期: 2022-10-22
//@历  史: 
//=======================================================================
void hd_LcdBackLight(uint8 On)
{
	if (On != 0)
	{
		GPIO_SetBits(GPIOE, GPIO_Pin_13);
	}
	else
	{
		GPIO_ResetBits(GPIOE, GPIO_Pin_13);
	}
}


/******************************************************************************
*@函 数 名： _ZXM12864_LCDCS1_WriteData(uint8 data)
*@描    述： lcd写数据函数
*@输    入： uint8 data: 将要写入的数据
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void _ZXM12864_LCDCS1_WriteData(uint8 data)
{
//	/* 禁用led的cs=1 ------------------------*/
	GPIO_ResetBits(GPIOB,GPIO_Pin_13);

	/*选择左屏CS2地址 不选择--------------------*/	
	 GPIO_SetBits(GPIOD,GPIO_Pin_12);

	/*step1: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);

	/*step2: 使能信号线设置为低电平----------------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);

	/*step4: 方向信号线设置为写: 1高电平---------------------*/
	GPIO_SetBits(GPIOE,GPIO_Pin_14);
	
	/*step3: 读写信号线选择为写: 0低电平 --------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_5);	
	
	/*选择左屏CS1地址 --------------------*/		
	GPIO_ResetBits(GPIOD,GPIO_Pin_13);    // cs1:0低电平有效
	
	hd_DelayUS(2);
	
	/* 数据命令线选择为数据线:1高电平------------------*/
	GPIO_SetBits(GPIOE,GPIO_Pin_15);		

	/*step5: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);
	
	hd_DelayUS(10);
	/* 数据写入到数据线:总线方式-----------------------*/
	LCD_CS1_ADDR = data;	//总线控制使用IO，所以左屏右屏的地址可以使用同一个地址
	
	hd_DelayUS(2); //hd_DelayUS(2); 
	/*step6: 使能信号线改为低电平，产生下降沿----------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);
	
	/*step7: 读写信号线选择为读: 1高电平---------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_5);
	
	/*不选择左屏CS1地址 --------------------*/		
	GPIO_SetBits(GPIOD,GPIO_Pin_13);    // cs1:1，低电平有效

	/*step7: 方向信号线设置为写: 0低电平---------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_14);

	/*step8: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);

	/* 数据命令线选择为数据线:0 低电平------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_15);		
	

}

/******************************************************************************
*@函 数 名： _ZXM12864_LCDCS1_WriteCommand(uint8 data)
*@描    述： lcd写数据函数
*@输    入： uint8 data: 将要写入的数据
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void _ZXM12864_LCDCS1_WriteCommand(uint8 cmd)
{
//	/* 禁用led的cs=1 ------------------------*/
	GPIO_ResetBits(GPIOB,GPIO_Pin_13);

	/*选择左屏CS2地址 不选择--------------------*/	
	 GPIO_SetBits(GPIOD,GPIO_Pin_12);

	/*step1: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);

	/*step2: 使能信号线设置为低电平----------------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);
	
	/*step4: 方向信号线设置为写: 1高电平---------------------*/
	GPIO_SetBits(GPIOE,GPIO_Pin_14);
		/* 数据命令线选择为命令线:0高电平------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_15);

	/*step3: 读写信号线选择为写: 0低电平 --------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_5);	
	
	/*选择左屏CS1地址 --------------------*/		
	GPIO_ResetBits(GPIOD,GPIO_Pin_13);    // cs1:0低电平有效
	
	hd_DelayUS(2);  

		/*step5: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);
	

	hd_DelayUS(10);
	/* 命令写入到数据线:总线方式-----------------------*/
	LCD_CS1_ADDR = cmd;   //总线控制使用IO，所以左屏右屏的地址可以使用同一个地址
	
	hd_DelayUS(2);
	/*step6: 使能信号线改为低电平，产生下降沿----------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);
	
	/*step7: 读写信号线选择为读: 1高电平---------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_5);
	
		/*不选择左屏CS1地址 --------------------*/		
	GPIO_SetBits(GPIOD,GPIO_Pin_13);    // cs1:1，低电平有效

	/*step7: 方向信号线设置为写: 0低电平---------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_14);

	/*step8: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);
}





/******************************************************************************
*@函 数 名： _ZXM12864_LCDCS2_WriteData(uint8 data)
*@描    述： lcd写数据函数
*@输    入： uint8 data: 将要写入的数据
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void _ZXM12864_LCDCS2_WriteData(uint8 data)
{
//	/* 禁用led的cs=1 ------------------------*/
	GPIO_ResetBits(GPIOB,GPIO_Pin_13);

	/*选择左屏CS1地址 不选择--------------------*/	
	 GPIO_SetBits(GPIOD,GPIO_Pin_13);

	/*step1: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);

	/*step2: 使能信号线设置为低电平----------------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);

	/*step4: 方向信号线设置为写: 1高电平---------------------*/
	GPIO_SetBits(GPIOE,GPIO_Pin_14);
	
	/*step3: 读写信号线选择为写: 0低电平 --------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_5);	
	
			/*选择左屏CS2地址 --------------------*/		
	GPIO_ResetBits(GPIOD,GPIO_Pin_12);    // cs2:0低电平有效
	
		/* 数据命令线选择为数据线:1高电平------------------*/
	GPIO_SetBits(GPIOE,GPIO_Pin_15);	
	
   hd_DelayUS(2);	
	/*step5: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);
	
	hd_DelayUS(10);
	/* 数据写入到数据线:总线方式-----------------------*/
	LCD_CS1_ADDR = data;	//总线控制使用IO，所以左屏右屏的地址可以使用同一个地址
	
	hd_DelayUS(2);
	/*step6: 使能信号线改为低电平，产生下降沿----------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);
	
	/*step7: 读写信号线选择为读: 1高电平---------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_5);
	
	/*不选择左屏CS2地址 --------------------*/		
	GPIO_SetBits(GPIOD,GPIO_Pin_12);    // cs2:1，低电平有效

	/*step7: 方向信号线设置为写: 0低电平---------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_14);

	/*step8: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);

			/* 数据命令线选择为数据线:0高电平------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_15);	

}

/******************************************************************************
*@函 数 名： _ZXM12864_LCDCS2_WriteCommand(uint8 data)
*@描    述： lcd写数据函数
*@输    入： uint8 data: 将要写入的数据
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void _ZXM12864_LCDCS2_WriteCommand(uint8 cmd)
{
//	/* 禁用led的cs=1 ------------------------*/
	GPIO_ResetBits(GPIOB,GPIO_Pin_13);	

	/*选择左屏CS1地址 不选择--------------------*/	
	 GPIO_SetBits(GPIOD,GPIO_Pin_13);

	/*step1: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);

	/*step2: 使能信号线设置为低电平----------------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);
	
	/*step4: 方向信号线设置为写: 1高电平---------------------*/
	GPIO_SetBits(GPIOE,GPIO_Pin_14);
		/* 数据命令线选择为命令线:0高电平------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_15);

	/*step3: 读写信号线选择为写: 0低电平 --------------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_5);	
	
			/*选择左屏CS2地址 --------------------*/		
	GPIO_ResetBits(GPIOD,GPIO_Pin_12);    // cs2:0低电平有效

  hd_DelayUS(2);
		/*step5: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);
	

	hd_DelayUS(10);
	/* 命令写入到数据线:总线方式-----------------------*/
	LCD_CS1_ADDR = cmd;   //总线控制使用IO，所以左屏右屏的地址可以使用同一个地址
	
	hd_DelayUS(2);
	/*step6: 使能信号线改为低电平，产生下降沿----------------*/
	GPIO_ResetBits(GPIOD,GPIO_Pin_4);
	
	/*step7: 读写信号线选择为读: 1高电平---------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_5);
	
		/*不选择左屏CS2地址 --------------------*/		
	GPIO_SetBits(GPIOD,GPIO_Pin_12);    // cs2:1，低电平有效

	/*step7: 方向信号线设置为写: 0低电平---------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_14);

	/*step8: 使能信号线先为高电平----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_4);
}



/******************************************************************************
*@函 数 名： hd_Lcd_WriteData(uint8 x, uint8 y, uint8 data)
*@描    述： lcd写数据函数
*@输    入： uint8 x: 写数据的横坐标
*@           uint8 y: 写数据的纵坐标
*@           uint8 data: 将要写入的数据
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void hd_LCD_WriteData(uint8 x, uint8 y, uint8 data)
{
//	/* 禁用led的cs=1 ------------------------*/
//	GPIO_ResetBits(GPIOB,GPIO_Pin_13);
//	/* 禁用key的cs=1 ------------------------*/
//	GPIO_SetBits(GPIOB,GPIO_Pin_14);

   
	/*根据x坐标来判定数据应该写在左屏还是右屏-----------------*/
	if (x <= 63)
	{
		GPIO_SetBits(GPIOD,GPIO_Pin_12);
		/*选择左屏CS1地址 --------------------*/		
//		GPIO_ResetBits(GPIOD,GPIO_Pin_13);    // cs1:0低电平有效
		hd_DelayUS(5);
		_ZXM12864_LCDCS1_WriteCommand(LCD_PAGE_ADDR + y);
		_ZXM12864_LCDCS1_WriteCommand(LCD_START_LINE);
		_ZXM12864_LCDCS1_WriteCommand(LCD_COL_ADDR+x);
		_ZXM12864_LCDCS1_WriteData(data);
		hd_DelayUS(5);
		GPIO_SetBits(GPIOD,GPIO_Pin_13);
	}
	else
	{
		GPIO_SetBits(GPIOD,GPIO_Pin_13);
		/*选择右屏CS2地址 --------------------*/
//		GPIO_ResetBits(GPIOD,GPIO_Pin_12);    // cs2:0低电平有效
		hd_DelayUS(5);
		_ZXM12864_LCDCS2_WriteCommand(LCD_PAGE_ADDR + y);
		_ZXM12864_LCDCS2_WriteCommand(LCD_START_LINE);
		_ZXM12864_LCDCS2_WriteCommand(LCD_COL_ADDR+x-64);
		_ZXM12864_LCDCS2_WriteData(data);
		hd_DelayUS(5);
		GPIO_SetBits(GPIOD,GPIO_Pin_12);
	}
}

/******************************************************************************
*@函 数 名： hd_Lcd_ClearScreen()
*@描    述： lcd清屏函数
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
void hd_LCD_ClearScreen(void)
{
    
	uint8 i,j;

//	/* 禁用led的cs=1 ------------------------*/
//	GPIO_ResetBits(GPIOB,GPIO_Pin_13);
	/* 清右屏CS2=1 ---------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_12);
	/* 选择左屏CS1=0 -------------------------*/
//	GPIO_ResetBits(GPIOD,GPIO_Pin_13);    // cs1:0低电平有效
		hd_DelayUS(5);
	for (i=0; i<8; i++)
	{
		_ZXM12864_LCDCS1_WriteCommand(LCD_PAGE_ADDR+i);
		_ZXM12864_LCDCS1_WriteCommand(LCD_COL_ADDR);
		for (j=0; j<64; j++)
		{
			_ZXM12864_LCDCS1_WriteData(0x00);
		}
	}
  hd_DelayUS(5);
    /* 清左屏CS1=1 ----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_13);
 
	/* 选择右屏CS2=0 --------------------------*/
//	GPIO_ResetBits(GPIOD,GPIO_Pin_12);    // cs2:0低电平有效
	hd_DelayUS(5);
	for (i=0; i<8; i++)
	{
		_ZXM12864_LCDCS2_WriteCommand(LCD_PAGE_ADDR+i);
		_ZXM12864_LCDCS2_WriteCommand(LCD_COL_ADDR);
		for (j=0; j<64; j++)
		{
			_ZXM12864_LCDCS2_WriteData(0x00);
		}
	}	

	/* 清右屏CS2=1 ---------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_12);      //by yaozhs
   hd_DelayUS(5);
}

/******************************************************************************
*@函 数 名： hd_Lcd_ClearSomeScreen()
*@描    述： lcd清部分屏函数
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
void hd_LCD_ClearSomeScreen(uint8 x0, uint8 y0, uint8 x1, uint8 y1)
{
	uint8  bb,dd;

//	/* 禁用led的cs=1 ------------------------*/
//	GPIO_ResetBits(GPIOB,GPIO_Pin_13);	
	/*坐标判断 ------------------------*/
	if (x1>=LCD_WIDTH)
		x1 =  LCD_WIDTH-1;
	if (y1>= LCD_MAX_ROWS)
		y1= LCD_MAX_ROWS-1;
	
	/*清除文本显示区域 ---------------*/
	for (dd=y0; dd<=y1; dd++)
	{
		for (bb=x0; bb<=x1; bb++)
		{
			hd_LCD_WriteData(bb,dd, 0x00);
		}
	}	

}

/******************************************************************************
*@函 数 名： hd_Lcd_Init()
*@描    述： lcd初始化函数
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
void hd_Lcd_Init(void)
{
	// 液晶复位
	hd_LcdReset();        
	/* 清左屏CS1=1 ----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_13);
	/* 清右屏CS2=1 ----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_12);
	
	/* 选择左屏CS1=0 --------------------------*/
//	GPIO_ResetBits(GPIOD,GPIO_Pin_13);    
	
	_ZXM12864_LCDCS1_WriteCommand(LCD_DISP_OFF);	
	_ZXM12864_LCDCS1_WriteCommand(LCD_PAGE_ADDR);// 设置显示页地址	
	_ZXM12864_LCDCS1_WriteCommand(LCD_START_LINE);// 设置显示行地址	
	_ZXM12864_LCDCS1_WriteCommand(LCD_COL_ADDR);// 设置Y地址	
	_ZXM12864_LCDCS1_WriteCommand(LCD_DISP_ON); //开液晶显示

	/* 清左屏CS1=1 ----------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_13);
	
	/* 选择右屏CS2=0 --------------------------*/
//	GPIO_ResetBits(GPIOD,GPIO_Pin_12); 
	
	_ZXM12864_LCDCS2_WriteCommand(LCD_DISP_OFF); 	
	_ZXM12864_LCDCS2_WriteCommand(LCD_PAGE_ADDR);// 设置显示页地址	
	_ZXM12864_LCDCS2_WriteCommand(LCD_START_LINE);// 设置显示行地址	
	_ZXM12864_LCDCS2_WriteCommand(LCD_COL_ADDR);// 设置Y地址	
	_ZXM12864_LCDCS2_WriteCommand(LCD_DISP_ON); //开液晶显示

	/* 清右屏CS2=1 ---------------------------*/
	GPIO_SetBits(GPIOD,GPIO_Pin_12);
	/* 液晶清屏 ------------------------------*/
	hd_LCD_ClearScreen();

}


/******************************************************************************
*@函 数 名： hd_SetLed(uint8 uLed)
*@描    述： led操作函数
*@输    入： uint8 uLed: 灯的状态，1--开指示灯，0--关指示灯
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.20
*@其    他：
*@历    史： 
******************************************************************************/
void hd_SetLed(uint8 uLed)
{
	
    uint8 temp = uLed;
	/* 选择方向线为1高电平 ------------------*/
	GPIO_SetBits(GPIOE,GPIO_Pin_14);
	
	/* 选择led的cs=0 ------------------------*/
	GPIO_SetBits(GPIOB,GPIO_Pin_13); 
	
	/* 写灯的值 -----------------------------*/
	uLed  = (temp&0x01)<<3;  // D0=>D3    
	uLed |= (temp&0x02)<<1;  // D1=>D2
	uLed |= (temp&0x04)>>1;  // D2=>D1
	uLed |= (temp&0x08)>>3;  // D3=>D0
	uLed |= (temp&0x10)<<3;  // D4=>D7
	uLed |= (temp&0x20)<<1;  // D5=>D6
	uLed |= (temp&0x40)>>1;  // D6=>D5
	uLed |= (temp&0x80)>>3;  // D7=>D4
	
	LCD_CS1_ADDR = ~uLed;
	
	hd_DelayUS(1000);
	
	/* 禁用led的cs=1 ------------------------*/
	GPIO_ResetBits(GPIOB,GPIO_Pin_13); 
}


/******************************************************************************
*@函 数 名： hd_GetKey(void)
*@描    述： 按键读取函数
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
//	KEY_NONE	=	0x00,	//	无
//	KEY_LEFT	=	0x10,	//	左键
//	KEY_RIGHT	=	0x08,	//  右键	
//	KEY_DOWN	=	0x02,	//	下键
//	KEY_UP		=	0x40,	//	上键
//	KEY_ESC	    =	0x01,	//	取消
//	KEY_ENTER	=	0x04,	//	确认
//	KEY_RESET	=	0x20,	//	复归
//	KEY_LONGRESET = 0x0102	//  长按复归键产生的复位键
//----------------------------------------------------------
uint8 hd_GetKey(void)
{
	uint8 keyValue=0;

	/* 禁用led的cs=1 ------------------------*/
	GPIO_ResetBits(GPIOB,GPIO_Pin_13);
	
	/* 选择方向线为0低电平 ------------------*/
	GPIO_ResetBits(GPIOE,GPIO_Pin_14);
	
	/* 选择key的cs=0 ------------------------*/
	GPIO_ResetBits(GPIOB,GPIO_Pin_14); 
	
	/* 读key的值 ----------------------------*/
	keyValue = LCD_CS1_ADDR;
	
	/* 禁用key的cs=1 ------------------------*/
	GPIO_SetBits(GPIOB,GPIO_Pin_14);
	
	keyValue = keyValue&0x7F;     // 只有7个按键
	
	return keyValue;
}


#ifdef DEBUG_LCD
/******************************************************************************
*@函 数 名： lcd_test(void)
*@描    述： 液晶测试函数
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
uint8 one[]={0x00,0x00,0x10,0x20,0x10,0x20,0xF8,0x3F,0x00,0x20,0x00,0x20,0x00,0x00,0x00,0x00};   // '1'
void lcd_test(void)
{
    uint32 i,j;
    uint32 row, col;
    
//    hd_LcdReset(); // 复位
//    hd_LcdBackLight(0);  // 关背光
//    hd_LcdBackLight(1);  // 开背光
    hd_LCD_ClearScreen();
    for(i=0; i<4; i++)
    {
        for(j=0; j<16; j++)
        {
            for(row=0; row<8; row++)
               for(col=0; col<2; col++)
               hd_LCD_WriteData(j*8+row,i*2+col, one[row*2+col]);
        }
    }
}

/******************************************************************************
*@函 数 名： led_key_test(void)
*@描    述： 按键和led测试函数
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
void  led_key_test(void)
{
    uint32 i,j,k;
    static uint8 di;
    
    for(i=0; i<8; i++)
    {
        di = hd_GetKey();
    }
    
    hd_SetLed(0x01);		
    for(i=1; i<8; i++)
    {
        
        hd_SetLed((0x01<<i) | 0x01);
        for(k=0; k<1000; k++)
           for(j=0; j<500; j++);
    }
}

#endif 
