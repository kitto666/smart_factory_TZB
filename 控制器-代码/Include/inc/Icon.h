///////////////////////////////////////////////////////////////
//	文 件 名 : Icon.h
//	文件功能 : 资源文件
//	作    者 : YWS
//	创建时间 : 2025-08-11 10:40:42
//	项目名称 : 
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
//资源文件
#ifndef _ICON_H
#define _ICON_H

#define ID_ICON_F                                       	0   	

#define ID_ICON_E                                       	1   	

#define ID_ICON_D                                       	2   	

#define ID_ICON_C                                       	3   	

#define ID_ICON_B                                       	4   	

#define ID_ICON_A                                       	5   	

#define ID_ICON_CIRCLE_FILL                             	6   	

#define ID_ICON_CIRCLE_EMPTY                            	7   	

#define ID_ICON_LEFT                                    	8   	

#define ID_ICON_CLOSE                                   	9   	

#define ID_ICON_OPEN                                    	10  	

#define ID_ICON_TRUE                                    	11  	

#define ID_ICON_FALSE                                   	12  	

#define ID_ICON_RIGHT                                   	13  	

#define ID_ICON_DOWN                                    	14  	

#define ID_ICON_UP                                      	15  	

#define ID_ICON_INFO                                    	16  	

#define ID_ICON_WARN                                    	17  	


#ifdef _DISP_CPU

typedef struct{
	uint8 nWidth;
	uint8 nHeight;
	const uint8 * pBmp;
}TIconResource;

extern const TIconResource IconRes[];

extern const uint16 NUM_ICON;
#endif

#endif
