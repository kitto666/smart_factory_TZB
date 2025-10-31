#include "LmcInc.h"
#include "dido.h"
#include "Public.h"
#include "board.h"
#include "MsgStruct.h"
#include "Eeprom.h"
#include <string.h>
#include "eepwri.h"

#include "DispInterface.h"

/****************************************************************************
* 名称：IRQ_MsTime()
* 功能：定时器1中断服务程序，ms中断。
* 入口参数：无
* 出口参数：无
****************************************************************************/
//void __irq  IRQ_MsTimer(void)
//{
//	if((PWMIR & 0x01) != 0)		//ms中断
//	{
//		//软件定时器
//		SoftTimerProc_InMsInt();
//		//开入处理
//		DiChangeProc_InMsInt();
//		//GPS校时
//		GpsTimeProc_InMsInt();
//		//系统时钟
//		SystemTimeProc_InMsInt();
//		//通讯中时间处理
//		comm_Proc_InMsInt();

//#ifdef _DISP_CPU
//		//显示操作部分处理;
//		DispProc_InMsInt();
//#endif

//		PWMIR = 0x01;	    			            	// 清除ms中断标志
//	}

//	VICVectAddr = 0x00;				            // 通知VIC中断处理结束
//}

//TIMER1捕获测频
//void __irq  IRQ_FreqCapture(void)
//{
//	uint32 count;
//	uint16 index1,index2, index3;
//	uint32 temp;
//	
//	if((T1IR & 0x10) != 0)		//测频中断
//	{
//		/*****填相应的测频代码******/
//		count=T1CR0-Simple.fData.prev_count;
//		
//		InitSoftTimer(FOVER_TIMER, F_OVERTIME);
//		
//		if(count>=(13*MS_T1MR0) && count<(40*MS_T1MR0))	//如果上一次上升延和上升延之差小于13ms，则说明是一个抖动，不做处理
//		{
//			//计算上次到这一次，共过了多少个时间周期
//			Simple.fData.f_cur_count=Simple.fData.f_count[Simple.fData.index++]=count;
//			if(Simple.fData.index>=NUM_FDATA_COUNT)
//			{
//				Simple.fData.index=0;
//			}

//			Simple.fData.prev_count=T1CR0;
//		}
//		else if(count>=(40*MS_T1MR0))
//		{
//			Simple.fData.prev_count=T1CR0;
//		}

//		//----------------------------------
//		// yws@20110824:
//		// 1、保存频率值
//		// 2、保存频率的时间值
//		//----------------------------------
//		index1 = (Simple.fData.index+NUM_FDATA_COUNT-1)%NUM_FDATA_COUNT;
//		temp = 0;
//		for (index2 = 0; index2 < 5; index2++)
//		{
//			index3 = (index1 + NUM_FDATA_COUNT -index2)%NUM_FDATA_COUNT;
//			temp += Simple.fData.f_count[index3];
//		}
//		temp /= 5;
//		Simple.Freq_Data[Simple.dfdt_index] = Ram.ProtMeasure.Prot_F =100UL*Fpclk/temp;     // 保护频率值
//		// 采样四舍五入的方式计算采样周期
//		Simple.Freq_Time_ms[Simple.dfdt_index++] = RoundDiv(count*1000UL, Fpclk);  //    count*1000UL/Fpclk +( (count*1000UL)%Fpclk)*2/Fpclk;
//		Simple.dfdt_index = Simple.dfdt_index%NUM_FREQ;
//		
//		T1IR = 0x10;     // 清中断标志    
//		
//	}
//	VICVectAddr = 0x00;				            // 通知VIC中断处理结束
//}

///////////////////////////////////////////////////////////////
//	函 数 名 : SaveToEeprom
//	函数功能 : 重要数据写到EEPROM中
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SaveToEeprom(void)
{
	/***把电能信息保存的EEPROm中***/
	//比较是否一样
	if(memcmp(&Ram.TotalEnergy, &Ram.Eeprom.save.TotalEnergy, sizeof(TTotalEnergy))!=0)
	{
		//写入
		eepwri_ModifyEnergy(&Ram.TotalEnergy);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SaveToEepromOnTimin
//	函数功能 : 定时将重要数据写到EEPROM中
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SaveToEepromOnTiming(void)
{
//定义定时写时间为30分钟 30*60*1000
#define EEPROM_WRITE_TIMER_COUNT 1800000UL

	//写EEPROM时间到
	if(GetSoftTimerStatus(EEPROM_WRITE_TIMER)==TIMER_FLAG_TRIGGER)
	{
		SaveToEeprom();

		InitSoftTimer(EEPROM_WRITE_TIMER, EEPROM_WRITE_TIMER_COUNT);
	}
	else if(GetSoftTimerStatus(EEPROM_WRITE_TIMER)==TIMER_FLAG_DISABLE)
	{
		InitSoftTimer(EEPROM_WRITE_TIMER, EEPROM_WRITE_TIMER_COUNT);
	}
}

/************************************************************************/
// 按键处理部分
/************************************************************************/

