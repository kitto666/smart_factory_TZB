/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : type.h
*@Brief     : 类型重定义头文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-20
*@Note      :
*
*=======================================================================*/

#ifndef _TYPE_H
#define _TYPE_H

/*Type define --------------------------------------*/

#ifndef NULL
	#ifdef  __cplusplus
	#define NULL    0
	#else
	#define NULL    ((void *)0)
	#endif
#endif

#ifndef TRUE
#define TRUE   1
#endif

#ifndef FALSE
#define FALSE  0
#endif	


#ifndef _MCU_TYPE_
#	define _MCU_TYPE_
typedef unsigned char  uint8;                   //无符号8位整型数
typedef signed   char  int8;                    //有符号8位整型数
typedef unsigned short uint16;                  //无符号16位整型数
typedef signed   short int16;                   //有符号16位整型数
typedef unsigned int   uint32;                  //无符号32位整型数
typedef signed   int   int32;                   //有符号32位整型数
typedef unsigned long long uint64;				      //无符号64位整型数
typedef signed long long int64;					        //有符号64位整型数
#ifndef WIN32
typedef unsigned long long uint64;				      //无符号64位整型数
typedef signed long long int64;	                //有符号64位整型数
#else
typedef unsigned __int64 uint64;				        //无符号64位整型数
typedef __int64 int64;					                //有符号64位整型数
#endif
typedef float          fp32;                    //float实型数
typedef double         fp64;                    //double实型数
#endif

#endif
/*End of definition type.h --------------------------------------------*/
