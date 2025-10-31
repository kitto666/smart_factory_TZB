///////////////////////////////////////////////////////////////
//	文 件 名 : ZikuL.h
//	文件功能 : 字库头文件
//	作    者 : YWS
//	创建时间 : 2025-08-11 10:40:42
//	项目名称 : 
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef ZIKUL_H
#define ZIKUL_H

#ifdef _ZILIB	//如果需要自己处理汉字库

typedef struct
{
   uint16 code;			//内码
   uint8 m[32];			//字摸
}TZiKu;

#define ZIKUNUM 256		//提供的汉字个数

extern const TZiKu zilib[];

#endif	//_ZILIB

#endif	//ZIKUL_H
