///////////////////////////////////////////////////////////////
//	文 件 名 : KeyPress.c
//	文件功能 : 按键处理模块
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcWatch
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "MainInc.h"
#include <string.h>
#include "KeyPress.h"

#ifdef _DISP_CPU

/************************************************************************/
// 按键缓冲区数据结构定义
/************************************************************************/
#define KEY_BUFFER_MASK 0x1F
#define KEYPRESS_MS		20 //5		//定义多少毫秒处理一次按键
#define KEYPRESS_DELAY	(50/KEYPRESS_MS)		//去抖动延时50 MS
#define KEYPRESS_RE_FIRST 	(500/KEYPRESS_MS)	//第一次连按触发时间 600MS
#define KEYPRESS_RE_SECOND	(300/KEYPRESS_MS)	//第二次连按触发时间 300MS
#define KEYPRESS_LONGPRESS	(4000/KEYPRESS_MS)	//长按时间间隔 4S

typedef struct{
	/*按键缓冲*/
	uint16 Key[KEY_BUFFER_MASK+1];
	uint8 begin;			//当前缓冲区头指针
	uint8 end;				//当前缓冲区尾指针
	/*按键去抖动处理*/
	int16 count;			//延时去抖动
	uint16 CurrentKey;		//当前按键
	uint16 PrevKey;			//上一个按键
}TKeyBuffer;

volatile TKeyBuffer KeyBuffer;

//初始化按键处理数据
void Initial_KeyPress(void)
{
	memset((void *)&KeyBuffer, 0, sizeof(TKeyBuffer));
}

//添加一个Key
inline static void _AddOneKey(uint16 key)
{
	//检查数据区是否已经满了，如果满了，则抛弃该按键
	if(KeyBuffer.begin != (((KeyBuffer.end+1) & KEY_BUFFER_MASK)))
	{
		KeyBuffer.Key[KeyBuffer.end]=key;
		KeyBuffer.end =(KeyBuffer.end+1) & KEY_BUFFER_MASK;	
	}
}

//中断中按键处理部分
void KeyPressProc_InMsInt(void)
{
	uint16 key_now;

	static uint16 ims=0;
	ims++;

	/*---------------------------------------
	* yws@2015-12-12: 按键处理是在中断中完成，当处理按键时会影响lcd刷屏，导致清屏不干净和写数据不完整，
	*                 所以必须在没有刷屏的情况下才处理按键。
	*/
	 if(Ram.IsLcdFreshFlag == 1)
	 {
	 	 return ;
	 }
	 
	if ((ims % KEYPRESS_MS)==0)		//每KEYPRESS_MS毫秒处理一次
	{
	    //当前按键
		key_now=hd_GetKey();
		

		if(key_now==KeyBuffer.CurrentKey)
		{
			KeyBuffer.count--;	//去抖动
		}
		else
		{
			KeyBuffer.count=KEYPRESS_DELAY;
			KeyBuffer.CurrentKey=key_now;			
		}

		if(key_now!=KEY_NONE && KeyBuffer.count<=0)
		{
			//去抖动完成
			if(KeyBuffer.PrevKey==key_now && key_now==KEY_RESET)
			{
				//长按RESET键产生 KEY_LONGRESET 报文
				_AddOneKey(KEY_LONGRESET);		//
				KeyBuffer.count=KEYPRESS_LONGPRESS;
			}
			else
			{
				_AddOneKey(key_now);
				if(key_now==KEY_RESET)
				{
					KeyBuffer.count=KEYPRESS_LONGPRESS;	
				}
				else 
				if(KeyBuffer.PrevKey==key_now)	//第二次延时
				{
					KeyBuffer.count=KEYPRESS_RE_SECOND;	
				}
				else
				{
					KeyBuffer.count=KEYPRESS_RE_FIRST;		//第一次延时	
				}
			}

			KeyBuffer.PrevKey=key_now;
			
		}
		else if(key_now==KEY_NONE && KeyBuffer.count==0)
		{
			//无任何按键
			KeyBuffer.count=KEYPRESS_DELAY;
			KeyBuffer.PrevKey=key_now;
		}
	}
}

uint16 GetKey(void)
{
	uint16 key=KEY_NONE;
	if(KeyBuffer.begin!=KeyBuffer.end)
	{
		key=KeyBuffer.Key[KeyBuffer.begin];
		KeyBuffer.begin =(KeyBuffer.begin+1) & KEY_BUFFER_MASK;	
	}
	return key;
}

#endif //_DISP_CPU


