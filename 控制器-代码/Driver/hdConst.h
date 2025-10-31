/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : hdConst.h
*@Brief     : 硬件平台相关常量定义
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/

#ifndef  _HD_CONST_H
#define  _HD_CONST_H

/*I2C地址 --------------------------------------*/
#define   EEPROM_U64 0xA0

/*lcd、key和led地址定义 ------------------------*/
#define  KEY_CS_ADDR     (*((unsigned char*)0x60010000))          // 低电平有效
#define  LED_CS_ADDR     (*((unsigned char*)0x60080000))          // 低电平有效

#define  LCD_CS1_ADDR    (*((unsigned char*)0x60040000))             
#define  LCD_CS2_ADDR    (*((unsigned char*)0x60020000))          // 现在没有使用，LCD使用GPIO控制


/*Key值定义--------------------------------------*/
enum{
	KEY_NONE	=	0x00,	//	无
	KEY_LEFT	=	0x10,	//	左键
	KEY_RIGHT	=	0x08,	//  右键	
	KEY_DOWN	=	0x02,	//	下键
	KEY_UP		=	0x40,	//	上键
	KEY_ESC	    =	0x01,	//	取消
	KEY_ENTER	=	0x04,	//	确认
	KEY_RESET	=	0x20,	//	复归
	KEY_LONGRESET = 0x0102	//  长按复归键产生的复位键
};


//===========================================================================
// 按键不同，规格不同
//===========================================================================
/* LCD内部地址定义 ----------------------------*/
#define LCD_PAGE_ADDR        0xB8
#define LCD_COL_ADDR         0x40
#define LCD_START_LINE       0xC0
#define LCD_DISP_ON          0x3F
#define LCD_DISP_OFF         0x3E
   

/* 液晶参数定义 -----------------------------*/
#define ADDR_GRAPH		0x0000	/*0x0000-0x3FF(1128*8-1)	*/
#define ADDR_TEXT		  0x400	  /*0x400 -0x48016*8 - 1)	*/
#define AREA_T_WIDTH	0x10    // 128/8 = 0x10       一行显示所占用的字节数
#define AREA_G_WIDTH 	0x80    //  8*128/8 = 0x80   一行显示所占用的字节数

/* 定义液晶长宽 ------------------------------*/
#define LCD_WIDTH       128
#define LCD_HEIGHT      64

#define LCD_MAX_COLS    16    // (LCD_WIDTH>>3)
#define LCD_MAX_ROWS    8     // (LCD_HEIGHT>>3)

//==========================================================================
// 不同液晶尺寸规格导致显示的内容差异
//==========================================================================
#define   DEFAULTSCREEN_ITEMS        3                             // 默认显示界面一屏能显示的项数
#define   MEASSCREEN_ITEMS             4                             // 测量显示界面一屏能显示的项数
#define   ACTREPORT_ITEMS                 4                             // 动作报告界面一屏能显示的项数



#endif 
/* End of definition hdConst.h ----------------------------------------*/

