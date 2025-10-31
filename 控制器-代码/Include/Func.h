///////////////////////////////////////////////////////////////
//	文 件 名 : Func.h
//	文件功能 : 定义一些通用函数
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _FUNC_H
#define _FUNC_H

#include <stdarg.h>

//CRC16校验函数
uint16 crc16(uint8 * buf,uint32 len);
void crc16_ex(uint8 * buf, uint32 len, uint16 * crc);

//24点傅立叶计算
void Forier24(int16 * ac, int32 * R, int32 * X);
//计算角度的函数
int16 arctanF(int16 R, int16 X);	//R:实部，X虚部 返回0.0~360.0
int16 arccos(int16 val);//val精确到小数点后4位, 输出0.0 ~ 180.0
int16 cos(int16 angle);//angle 小数点后一位，输出小数点后四位 

uint16 Sqrt(uint32 v);
uint32 Sqrt64(uint64 v);

#define aabs(a) (a)>0?(a):(0-(a))

//带四舍五入的除法
#define RoundDiv(a,b) ( ((a)/(b)) + ((a)%(b))*2/(b))

#ifndef max
#	define max(a,b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#	define min(a,b) (((a) < (b)) ? (a) : (b))
#endif

#define max3(a,b,c) max(max((a),(b)),(c))
#define min3(a,b,c) min(min((a),(b)),(c))

#ifndef MAKEWORD
#	define MAKEWORD(a, b)      ((uint16)(((uint8)(a)) | ((uint16)((uint8)(b))) << 8))
#endif

#ifndef MAKEDWORD
#	define MAKEDWORD(a, b)      ((uint32)(((uint16)(a)) | ((uint32)((uint16)(b))) << 16))
#endif

#ifndef LOWORD
#	define LOWORD(l)           ((uint16)(l))
#endif

#ifndef HIWORD
#	define HIWORD(l)           ((uint16)(((uint32)(l) >> 16) & 0xFFFF))
#endif

#ifndef LOBYTE
#	define LOBYTE(w)           ((uint8)(w))
#endif

#ifndef HIBYTE
#	define HIBYTE(w)           ((uint8)(((uint16)(w) >> 8) & 0xFF))
#endif

//将BCD码装换为16进制实际值
#define BCD2HEX(b) ((((b)>>4)&0xF)*10+((b)&0xF))
#define HEX2BCD(b) ((((uint8)(b))/10*0x10)+((uint8)(b))%10)

char * ivsprintf(const char * format, va_list args);
char * isprintf(const char * format, ...);

TDateTime GetBuildTime(void);
#endif
