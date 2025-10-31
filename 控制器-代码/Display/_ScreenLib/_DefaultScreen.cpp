#include "MainInc.h"
#include "DispInc.h"
#include "DispInterface.h"
#include "_defaultscreen.h"
#ifdef _DISP_CPU

/************************************************************************\
* 用到的全局变量
\************************************************************************/
//定义需要自动弹出的SOE类型
uint16 _NeedAutoReportSoeType[]={
	SOE_ACTION,
	SOE_ABNORMAL
};
#define _NeedAutoReportSoeType_Count (sizeof(_NeedAutoReportSoeType)/sizeof(uint16))

//检查是否有新的SOE
uint8 CheckHaveNewSoeReport(void)
{
	for (int i=0;i<_NeedAutoReportSoeType_Count;i++)
	{
		if(OP_soe_GetNewSoeCount(_NeedAutoReportSoeType[i])>0)
		{
			return TRUE;
		}
	}

	return FALSE;
}

//==============================================================
// 缺省界面显示的测量量ID
// yws, 2009-12-7
//
const uint8 DispMeasIDArray[]={MEAS_MEAS_Uab1,MEAS_MEAS_Ubc1,MEAS_MEAS_Uca1,MEAS_MEAS_U01,MEAS_MEAS_Uab2,MEAS_MEAS_Ubc2,MEAS_MEAS_Uca2,MEAS_MEAS_U02};
const uint8 DispMeasNum = sizeof(DispMeasIDArray)/sizeof(uint8);
//const uint8 g_maxItems = 4;

enum  SIGNAL_TYPE
{
     SIGNAL_ALL,            // 信号量全部显示
     SIGNAL_SELECT,      // DI/DO菜单选择
     SIGNAL_DI,              // 单独显示DI信号
     SIGNAL_DO            // 单独显示DO信号
};

enum  SELECTION_TYPE
{
	SELECTION_DI,      // 选择DI
	SELECTION_DO      // 选择DO
};



///////////////////////////////////////////////////////////////
//	类    名 : TDefaultScreen
//	基    类 : TScreenBase
//	描    述 : 默认显示界面
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : 
//	时    间 : 
//	备    注 : 
///////////////////////////////////////////////////////////////
#define REFASH_TIMER	    1000		//重刷时间

TDefaultScreen::TDefaultScreen():TScreenBase( ID_MAIN, ID_DEFAULTSCREEN1, ID_STRING_NONE)
{
	
	//默认显示测量量，modified by yws, 2009-10-07
	m_bToggle       =  TRUE;     
	m_nCurrentTypeIndex=SIGNAL_ALL;
	m_nCurrentMeasIndex=0;

     // YWS@20250725: 为挑战杯界面修改而增加的成员变量
	m_nCurrentDI = 0;
	m_nCurrentDO = 0;
	m_nCurrentSelection = SELECTION_DI;

}

TDefaultScreen::~TDefaultScreen()
{
}


//按键处理虚函数 
void TDefaultScreen::OnKeyDown(uint16 keyCode)   
{
 	//--------------------------------------------------------------------------
	//缺省界面只显示设定的几个测量量的形式,需要显示的测量量ID由数组DispMeasIDArray[]构成.
	//需要显示的测量量个数由DispMeasNum决定；
//	uint8 nLoopDispNum = DispMeasNum;
	//--------------------------------------------------------------------------
	// 缺省界面显示所有测量量的形式
	
	theWinTimer.SetTimer(TIMER_0,REFASH_TIMER);

	switch(keyCode)
	{
	case KEY_ENTER:
		{	//  YWS@20250725: 只有DO单独显示界面需要相应确认按键，用于触发DO状态变化
			if (m_nCurrentTypeIndex == SIGNAL_DO)
			{
			     // 设置当前m_nCurrentDO的状态翻转
			     //切换开出
				OP_DEBUG_DOCHECK(m_nCurrentDO, !OP_DEBUG_GETDO(m_nCurrentDO));
				OnMessage(LCD_WM_REFRASH, NULL);
			}
			else if (m_nCurrentTypeIndex == SIGNAL_ALL)
			{
			     m_nCurrentTypeIndex = SIGNAL_SELECT;
			     OnMessage(LCD_WM_INI, NULL);
			}
			else if (m_nCurrentTypeIndex == SIGNAL_SELECT)
			{
				if (m_nCurrentSelection == SELECTION_DI)
				{
				      m_nCurrentTypeIndex= SIGNAL_DI;
				}
				else
				{
				      m_nCurrentTypeIndex= SIGNAL_DO;
				}
				OnMessage(LCD_WM_INI, NULL);
			}
		}
		break;
	case KEY_ESC:
		{	// 退出该窗口，进入父窗口
		     if (m_nCurrentTypeIndex == SIGNAL_ALL)
		     	{
		        	LCDSwitchScreen(m_FatherID);	
		     	}
			else
			{
				m_nCurrentTypeIndex = SIGNAL_ALL;
				OnMessage(LCD_WM_INI,NULL);
			}			
		}
		break;
	case KEY_UP:
		{
			if (m_nCurrentTypeIndex == SIGNAL_SELECT)
			{
			    if (m_nCurrentSelection == SELECTION_DO)
			    {
					m_nCurrentSelection = SELECTION_DI;
					OnMessage(LCD_WM_INI,NULL);		
			     }				
			}
			else
			{
				if (m_nCurrentTypeIndex == SIGNAL_DI)
				{
				    if (m_nCurrentDI >= 2)
				    	{
						 m_nCurrentDI -= 2;
				    	}
				}
				else if (m_nCurrentTypeIndex == SIGNAL_DO)
				{
				    if (m_nCurrentDO >0)
				    	{
						m_nCurrentDO -= 1;
				    	}
				}				
				OnMessage(LCD_WM_INI,NULL);	
			}
		}
		break;
	case KEY_DOWN:
		{
			if (m_nCurrentTypeIndex == SIGNAL_SELECT)
			{
			    if (m_nCurrentSelection == SELECTION_DI)
			    	{
					m_nCurrentSelection = SELECTION_DO;
					OnMessage(LCD_WM_INI,NULL);		
				}				
			}
			else
			{
				if (m_nCurrentTypeIndex == SIGNAL_DI)
				{
				    if (m_nCurrentDI+2 < DI_MAXCOUNT)
				    	{
						m_nCurrentDI += 2;
				    	}
				}
				else if (m_nCurrentTypeIndex == SIGNAL_DO)
				{
				    if (m_nCurrentDO < DO_MAXCOUNT-1)
				    { 
				           m_nCurrentDO += 1;
				    }
				}
				OnMessage(LCD_WM_INI,NULL);		
			}
		}
		break;
	case KEY_LEFT:
/*		{
			// 选择循环显示的模式
			m_nCurrentTypeIndex--;
			if(m_nCurrentTypeIndex<0)
			{
				m_nCurrentTypeIndex = MeasDispType.MeasTypeCount;
			}
			InitDispNum(m_nCurrentTypeIndex);
		}*/
		break;
	case KEY_RIGHT:
/*		{
			// 选择循环显示的模式
			m_nCurrentTypeIndex++;
			if(m_nCurrentTypeIndex>MeasDispType.MeasTypeCount)
			{
				m_nCurrentTypeIndex = 0;
			}
			InitDispNum(m_nCurrentTypeIndex);
		}*/
		break;
	default:
		break;
	}
}


//消息处理虚函数
void TDefaultScreen::OnMessage(uint32 msg, uint32 param)  
{
	//--------------------------------------------------------------------------
	//缺省界面只显示设定的几个测量量的形式,需要显示的测量量ID由数组DispMeasIDArray[]构成.
	//需要显示的测量量个数由DispMeasNum决定；
	
	switch(msg)
	{
	case LCD_WM_INI:
		{
                 LoopDisp(1);    // 显示初始化
		}
	      break;
	case LCD_WM_REFRASH:
		{
			// 刷新界面测量量显示
			LoopDisp(0);
		}
		break;
	case LCD_WM_TIMER:
		// 开定时器0,重新更新显示
		if(param & TimerMask(TIMER_0))
		{
			LoopDisp(0);			
		}
		break;
	default:
		break;
	}
}

//初始化窗口
void  TDefaultScreen::OnInit(void)
{
	// 开1s定时循环显示定时器
	theWinTimer.SetTimer(TIMER_0,REFASH_TIMER);

	TScreenBase::OnInit();

}

//退出时处理
void  TDefaultScreen::OnDestory(void)		
{
	theWinTimer.KillTimer(TIMER_0);	
	TScreenBase::OnDestory();	
}


// 循环显示模式时根据循环显示数据类型循环显示
void TDefaultScreen::LoopDisp(uint8 bRefash/*=TRUE*/)
{
	const TMeasureDefine * pMeasDef=NULL;	//测值定义	
	
    //==================================================================
    // yws@20250725: 整个界面只显示信号量
    //==================================================================    
   //int  nPageDoCount = DO_MAXCOUNT/2 + ((DO_MAXCOUNT%2)?1:0);   //开出单独显示需要的页数
	//开入开出信号量,每页显示三个
	if(m_nCurrentTypeIndex == SIGNAL_ALL)
	{
            if (bRefash)
            {
			theDC.ClearSomeScreen(0,0,GetLCDWidth()-1,GetLCDHeight()-1);    // 	
			theDC.DrawString(GetLCDWidth()/2,0,ID_STRING_SYSTEM_NAME,PEN_COPY,ALIGN_CENTER);
            }
	           
		//DIDO统一显示 , 
		if(bRefash)
			theDC.DrawString((2*8),16,"123456789ABCDE");
		//===========================================
           //显示DI状态值
           if (bRefash)
           	{
           	     theDC.DrawString(0,32,"DI");
           	}
		   
		for(int k=0; k<DI_REALCOUNT; k++)
		{
			//该位为1显示的图标
			if( GetMeasValue(MEAS_SIGNAL_DI) & ((uint16)0x01<<k) )
				theDC.DrawIcon((2+k)<<3,32,ID_ICON_CLOSE);
			else
				theDC.DrawIcon((2+k)<<3,32,ID_ICON_OPEN);
		}
		//==========================================
		// 显示DO状态值
		if (bRefash)
           	{
           	     theDC.DrawString(0,48,"DO");
           	}
		   
		for(int k=0; k<DO_MAXCOUNT; k++)
		{
			//该位为1显示的图标
			if( GetMeasValue(MEAS_SIGNAL_DO) & ((uint16)0x01<<k) )
				theDC.DrawIcon((2+k)<<3,48,ID_ICON_CLOSE);
			else
				theDC.DrawIcon((2+k)<<3,48,ID_ICON_OPEN);
		}		
	}
	else if (m_nCurrentTypeIndex ==  SIGNAL_SELECT)
	{
	      if (bRefash)
	      {
	             // YWS@20250725: 只清楚显示状态的部分
	             theDC.ClearSomeScreen(0,0,GetLCDWidth()-1,GetLCDHeight()-1);    // 
	             if (m_nCurrentSelection == SELECTION_DI)
		       {
		             theDC.DrawString(0,16,">显示DI",PEN_NOT,ALIGN_LEFT);
			       theDC.DrawString(0,48,">显示DO",PEN_COPY,ALIGN_LEFT);
		       }
		       else if (m_nCurrentSelection == SELECTION_DO)
		       {
		             theDC.DrawString(0,16,">显示DI",PEN_COPY,ALIGN_LEFT);
			       theDC.DrawString(0,48,">显示DO",PEN_NOT,ALIGN_LEFT);
		       }
	      }
	      
	}
	else if(m_nCurrentTypeIndex == SIGNAL_DI)   // DI单独显示
	{	     
           if (bRefash)
           	{
           	      //---新的DI显示清除屏幕内容-----
           	      theDC.ClearSomeScreen(0,0,GetLCDWidth()-1,GetLCDHeight()-1);    // 
           	      //一页显示两个开入
			// 第一个开入名称显示
			//第几个开入
			theDC.DrawString(0,0,isprintf("DI%d:",m_nCurrentDI+1));				
			//开入名称
			uint16 nID=OP_GetDigiInIDByBitPos(m_nCurrentDI);				
			int16 nEnumIndex = EnumFind((TSEnum*)&Def_DiName, nID);
			theDC.DrawString(GetLCDWidth()-32,16,Def_DiName.pSValue[nEnumIndex].NameID,PEN_COPY,ALIGN_RIGHT);

			//当最后一页开入个数不够时，只显示一个开入
			//第二个开入名称显示
			if ((m_nCurrentDI+2)<=DI_REALCOUNT)
			{
				//第几个开入
				theDC.DrawString(0,32,isprintf("DI%d:",m_nCurrentDI+2));								
				//开入名称
				nID=OP_GetDigiInIDByBitPos(m_nCurrentDI+1);	 //(n+1); 							
				nEnumIndex = EnumFind((TSEnum*)&Def_DiName, nID);
				theDC.DrawString(GetLCDWidth()-32,48,Def_DiName.pSValue[nEnumIndex].NameID,PEN_COPY,ALIGN_RIGHT);
			}
           	}
		
		//该页的开入1状态
		if(GetMeasValue(MEAS_SIGNAL_DI) & (uint16)1<<m_nCurrentDI)  
			theDC.DrawIcon(GetLCDWidth()/2,0,ID_ICON_CLOSE);
		else
			theDC.DrawIcon(GetLCDWidth()/2,0,ID_ICON_OPEN);
		//当最后一页开入个数不够时，只显示一个开入
		if ((m_nCurrentDI+2)<=DI_REALCOUNT)
		{		     
			//该页的开入2状态
			if(GetMeasValue(MEAS_SIGNAL_DI) & (uint16)1<<(m_nCurrentDI+1)) 
				theDC.DrawIcon(GetLCDWidth()/2,32,ID_ICON_CLOSE);
			else
				theDC.DrawIcon(GetLCDWidth()/2,32,ID_ICON_OPEN);
		}		
	}
	else if (m_nCurrentTypeIndex == SIGNAL_DO)   //  单独显示DO，包含操作功能
	{
	     //一页显示两个开出
		int8 nDO = m_nCurrentDO%2==0? m_nCurrentDO : m_nCurrentDO-1;
	     if (bRefash)
	     	{
	     	      //---新的DI显示清除屏幕内容-----
           	      theDC.ClearSomeScreen(0,0,GetLCDWidth()-1,GetLCDHeight()-1);    // 
           	      
			//第几个开出
			theDC.DrawString(0,0,isprintf("DO%d:",nDO+1));				
			//开出名称
			uint16 nID=OP_GetDigiOutIDByBitPos(nDO);				
			int16 nEnumIndex = EnumFind((TSEnum*)&Def_DoName, nID);
			theDC.DrawString(8,16,Def_DoName.pSValue[nEnumIndex].NameID,PEN_COPY,ALIGN_LEFT);			

			//当最后一页开出不够时，只显示一个开出
			if ((nDO+2)<=DO_MAXCOUNT)
			{
				//第几个开出
				theDC.DrawString(0,32,isprintf("DO%d:",nDO+2));				
				//开出名称
				nID=OP_GetDigiOutIDByBitPos(nDO+1); 			
				nEnumIndex = EnumFind((TSEnum*)&Def_DoName, nID);
				theDC.DrawString(8,48,Def_DoName.pSValue[nEnumIndex].NameID,PEN_COPY,ALIGN_LEFT);
			}
	     	}
		if (nDO == m_nCurrentDO)
		{
			//该页开出1状态
			if (OP_DEBUG_GETDO(nDO))
			{
				theDC.DrawIcon(GetLCDWidth()/2,0,ID_ICON_CLOSE);
				// 显示操作
				theDC.DrawString(GetLCDWidth(),16, "断开",PEN_NOT,ALIGN_RIGHT);
			}
			else
			{
				theDC.DrawIcon(GetLCDWidth()/2,0,ID_ICON_OPEN);
				// 显示操作
				theDC.DrawString(GetLCDWidth(),16, "闭合",PEN_NOT,ALIGN_RIGHT);
			}
			//当最后一页开出不够时，只显示一个开出
			if ((nDO+2)<=DO_MAXCOUNT)
			{
				//该页开出2状态
				if (OP_DEBUG_GETDO(nDO+1))
				{
					theDC.DrawIcon(GetLCDWidth()/2,32,ID_ICON_CLOSE);
					// 显示操作
				      theDC.DrawString(GetLCDWidth(),48, "断开",PEN_COPY,ALIGN_RIGHT);
				}
				else
				{
					theDC.DrawIcon(GetLCDWidth()/2,32,ID_ICON_OPEN);
					// 显示操作
				     theDC.DrawString(GetLCDWidth(),48, "闭合",PEN_COPY,ALIGN_RIGHT);
				}
			}
		}
		else 
		{
			//该页开出1状态
			if (OP_DEBUG_GETDO(nDO))
			{
				theDC.DrawIcon(GetLCDWidth()/2,0,ID_ICON_CLOSE);
				// 显示操作
				theDC.DrawString(GetLCDWidth(),16, "断开",PEN_COPY,ALIGN_RIGHT);
			}
			else
			{
				theDC.DrawIcon(GetLCDWidth()/2,0,ID_ICON_OPEN);
				// 显示操作
				theDC.DrawString(GetLCDWidth(),16, "闭合",PEN_COPY,ALIGN_RIGHT);
			}
			//当最后一页开出不够时，只显示一个开出
			if ((nDO+2)<=DO_MAXCOUNT)
			{
				//该页开出2状态
				if (OP_DEBUG_GETDO(nDO+1))
				{
					theDC.DrawIcon(GetLCDWidth()/2,32,ID_ICON_CLOSE);
					// 显示操作
				      theDC.DrawString(GetLCDWidth(),48, "断开",PEN_NOT,ALIGN_RIGHT);
				}
				else
				{
					theDC.DrawIcon(GetLCDWidth()/2,32,ID_ICON_OPEN);
					// 显示操作
				     theDC.DrawString(GetLCDWidth(),48, "闭合",PEN_NOT,ALIGN_RIGHT);
				}
			}
		}
	}
}



//////////////////////////////////////////////////////////////////////////////////
// yws@20250725: 此功能去掉，所以下面的代码不会运行
//////////////////////////////////////////////////////////////////////////////////

//报告自动弹出对话框
TReportAutoScreen::TReportAutoScreen():TScreenBase( ID_DEFAULTSCREEN1, ID_REPORTAUTO, ID_STRING_NONE)
{
	
}

TReportAutoScreen::~TReportAutoScreen()
{
	
}

//初始化窗口
void  TReportAutoScreen::OnInit(void)
{
	m_nCurrentReportIndex=0;
	m_nCurrentReportSoeType=_NeedAutoReportSoeType[m_nCurrentReportIndex];
	if(OP_soe_GetNewSoeCount(m_nCurrentReportSoeType)==0)
	{
		FindNext();
	}

	OnMessage(LCD_WM_REFRASH, NULL);
	// 开1s定时循环显示定时器
	theWinTimer.SetTimer(TIMER_0,REFASH_TIMER);

	TurnLedOn();
	TScreenBase::OnInit();
}

//退出时处理
void  TReportAutoScreen::OnDestory(void)		
{
	theWinTimer.KillTimer(TIMER_0);	
	TScreenBase::OnDestory();	
}

void  TReportAutoScreen::OnKeyDown(uint16 keyCode)
{
	switch(keyCode) {
	case KEY_ESC:
		{
			//首先清楚所有新SOE
			for (int i=0;i<SOE_TYPECOUNT;i++) {
				OP_soe_ClearNewSoe(i);
			}
			//返回
			LCDSwitchScreen(m_FatherID);			
		}
		break;
	case KEY_ENTER:
		{
			//进入对应的SOE报告画面
			if(m_nCurrentReportSoeType<SOE_TYPECOUNT)
			{
				if(OP_soe_GetNewSoeCount(m_nCurrentReportSoeType)>0)
				{
					switch(m_nCurrentReportSoeType) {
					case SOE_ACTION:
						LCDSwitchScreen(ID_REP_ACT);
						break;
					case SOE_ABNORMAL:
						LCDSwitchScreen(ID_REP_ABNORMAL);
						break;
					case SOE_DIGITAL:
						LCDSwitchScreen(ID_REP_YX);
						break;
					case SOE_RUN:
						LCDSwitchScreen(ID_REP_RUN);
						break;
					case SOE_CONTROL:
						LCDSwitchScreen(ID_REP_CONTROL);
						break;
					case SOE_MOTOR:
						LCDSwitchScreen(ID_REP_START);
						break;
					}

					return;
				}
			}
		}
		break;
	case KEY_UP:
		FindPrev();
		break;
	case KEY_DOWN:
		FindNext();
		break;
	}
	TScreenBase::OnKeyDown(keyCode);
}

void   TReportAutoScreen::OnMessage(uint32 msg, uint32 param)
{
	switch(msg)
	{
	case LCD_WM_INI:
	case LCD_WM_REFRASH:
		{
			// 刷新界面测量量显示
			RefreshCurrent();
		}
		break;
	case LCD_WM_TIMER:
		// 开定时器0,重新更新显示
		if(param & TimerMask(TIMER_0))
		{
			RefreshCurrent();
		}
		break;
	default:
		break;
	}
}

//刷新当前
void TReportAutoScreen::RefreshCurrent(void)
{
	theDC.ClearScreen();
	
	if(OP_soe_GetNewSoeCount(m_nCurrentReportSoeType)==0)
	{
		// 显示无报告
		theDC.DrawString(GetLCDWidth()/2-24,GetLCDHeight()/2-8,ID_STRING_NOREPORT,PEN_COPY,ALIGN_CENTER);	 
	}
	else
	{
		//获取报告名称
		uint16 uStringID=0;
		switch(m_nCurrentReportSoeType) {
		case SOE_ACTION:
			uStringID=ID_STRING_REPORT_ACT;
			break;
		case SOE_ABNORMAL:
			uStringID=ID_STRING_REPORT_ABNORMAL;
			break;
		case SOE_DIGITAL:
			uStringID=ID_STRING_REPORT_DISOE;
			break;
		case SOE_RUN:
			uStringID=ID_STRING_REPORT_RUN;
			break;
		case SOE_CONTROL:
			uStringID=ID_STRING_REPORT_CTRLSOE;
			break;
		case SOE_MOTOR:
			uStringID=ID_STRING_REPORT_STARTUP;
			break;
		}
		
		//报告名称
		theDC.DrawString(0, GetLCDHeight()/2-16, uStringID);
		//数目
		theDC.DrawString(GetLCDWidth()-16, GetLCDHeight()/2, isprintf("%d", OP_soe_GetNewSoeCount(m_nCurrentReportSoeType)), PEN_COPY, ALIGN_RIGHT);

	}
}

//查找下面一个有新报告的事件类型
void TReportAutoScreen::FindNext(void)
{
	for (int i=1;i<_NeedAutoReportSoeType_Count;i++)
	{
		int index=(m_nCurrentReportIndex+i)%_NeedAutoReportSoeType_Count;
		uint16 nType=_NeedAutoReportSoeType[index];
		if(OP_soe_GetNewSoeCount(nType)>0)
		{
			m_nCurrentReportIndex=index;
			m_nCurrentReportSoeType=nType;
			return;
		}
	}
}

//查找前面一个有新报告的事件类型
void TReportAutoScreen::FindPrev(void)
{
	for (int i=1;i<_NeedAutoReportSoeType_Count;i++)
	{
		int index=(m_nCurrentReportIndex+_NeedAutoReportSoeType_Count-i)%_NeedAutoReportSoeType_Count;
		uint16 nType=_NeedAutoReportSoeType[index];
		if(OP_soe_GetNewSoeCount(nType)>0)
		{
			m_nCurrentReportIndex=index;
			m_nCurrentReportSoeType=nType;
			return;
		}
	}
}

#endif	//_DISP_CPU

