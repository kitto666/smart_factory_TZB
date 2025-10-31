/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : lcd_key_led.h
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/

#ifndef _LCD_H
#define _LCD_H

 
/* marco  definition ------------------------------*/


void hd_LcdKeyLed_init(void);

void hd_SetLed(uint8 uLed);            // led操作函数

uint8 hd_GetKey(void);                 // key操作函数

void hd_LcdBackLight(uint8 On);        // lcd背光操作函数

#define hd_LCD_SetLed(ignore) (hd_LcdBackLight(1))       // 开液晶背光
#define hd_LCD_ClrLed(ignore) (hd_LcdBackLight(0))       // 关液晶背光



void hd_LcdReset(void);                // lcd复位函数
void hd_LCD_ClearScreen(void);         // lcd清屏函数
void hd_LCD_ClearSomeScreen(uint8 x0, uint8 y0, uint8 x1, uint8 y1); // lcd清部分屏函数
void hd_LCD_WriteData(uint8 x, uint8 y, uint8 data);  // lcd写数据函数
void hd_Lcd_Init(void);                // lcd初始化函数


#ifdef  DEBUG_LCD
void lcd_test(void);
void  led_key_test(void);
#endif 

#endif 

/* End of definition lcd.h  --------------------------------------------*/

