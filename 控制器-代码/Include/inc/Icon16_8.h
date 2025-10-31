///////////////////////////////////////////////////////////////
//	文 件 名 : Icon.h
//	文件功能 : 资源文件
//	作    者 : YWS
//	创建时间 : 2009-10-07 18:33:46
//	项目名称 : 
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
//资源文件
#ifndef _ICON_H
#define _ICON_H

#define ID_ICON_CHARGE                                  	0   	

#define ID_ICON_UNCHARGE                                	1   	

#define ID_ICON_UP                                      	2   	

#define ID_ICON_DOWN                                    	3   	

#define ID_ICON_RIGHT                                   	4   	

#define ID_ICON_FALSE                                   	5   	

#define ID_ICON_TRUE                                    	6   	

#define ID_ICON_OPEN                                    	7   	

#define ID_ICON_CLOSE                                   	8   	

#define ID_ICON_LEFT                                    	9   	

#define ID_ICON_CIRCLE_EMPTY                            	10  	

#define ID_ICON_CIRCLE_FILL                             	11  	

#define ID_ICON_A                                       	12  	

#define ID_ICON_B                                       	13  	

#define ID_ICON_C                                       	14  	

#define ID_ICON_D                                       	15  	

#define ID_ICON_E                                       	16  	

#define ID_ICON_F                                       	17  	

#define ID_ICON_WARN                                    	18  	

#define ID_ICON_INFO                                    	19  	


//#ifdef _DISP_CPU

typedef struct{
	uint8 nWidth;
	uint8 nHeight;
	const uint8 * pBmp;
}TIconResource;

extern const TIconResource IconRes[];

extern const uint16 NUM_ICON;
//#endif

#endif

