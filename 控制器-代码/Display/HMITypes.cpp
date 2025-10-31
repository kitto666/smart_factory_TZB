#include "MainInc.h"
#include "DispInc.h"
#include <string.h>
#ifdef _DISP_CPU


/////////////////////////////////////////////////////////////////////////////
// TScreenBase - A simple Windows base class.

uint8 TScreenBase::m_ActiveID           = ID_WINDOW_NULL;          //激活的窗口ID

TScreenBase::TScreenBase(uint8 FatherID,uint8 CurrentID,uint16 nScreenName)
{
	m_FatherID    =  FatherID;    //父窗口ID号
	m_CurrentID   =  CurrentID;   //本窗口ID号
	m_nScreenName =  nScreenName; //本窗口名称
}

TScreenBase::~TScreenBase()
{
	
}

void TScreenBase::OnKeyDown(uint16)
{

}

void TScreenBase::OnMessage(uint32, uint32)
{

}

void TScreenBase::OnInit(void)
{
	OnMessage(LCD_WM_INI, NULL);
}

void TScreenBase::OnDestory(void)
{
	
}

void TScreenBase::OnNotify(uint32)
{

}
/////////////////////////////////////////////////////////////////////////////
// TScreenManage - A simple class to manage all screens.
TScreenManage::TScreenManage()
{
	for(int i=0; i<MAXSCREEN; i++)
		m_ScreenArray[i] = NULL;                        // 界面指针数组

	m_NumOfScreens	         = 0;                       // 界面总数
}


TScreenManage::~TScreenManage()
{	

}

// 加入一个新的屏幕到界面库中
uint8 TScreenManage::AppendScreen(TScreenBase *pScreen)
{
	L_ASSERT(pScreen != NULL);
	if( m_NumOfScreens >= MAXSCREEN)
		return FALSE;
	else
	{
		m_NumOfScreens++;
		m_ScreenArray[pScreen->GetScreenID()] =pScreen;  
		return TRUE;
	}	
}

// 切换到序号ScreenID屏幕
void TScreenManage::SwitchScreen(uint8 nScreenID)
{
	TScreenBase* pScreen=GetCurrentScreenPtr();
	
	//首先销毁原窗口
	if(pScreen!=NULL)
	{
		pScreen->OnDestory();
	}
		
	//切换到下一窗口
	pScreen=GetScreenPtr(nScreenID); 
	//如果切换到密码输入框保存密码输入框返回窗口
	if(nScreenID == ID_PASSWORD || nScreenID == ID_MODALDIALOG)
		pScreen->SetFatherID(TScreenBase::GetActiveWinID());
	TScreenBase::SetActiveWinID(nScreenID);
	
	//清除屏幕,模式对话框因为要保存上个界面的图形所有不进行清屏
	if(nScreenID != ID_MODALDIALOG)
    		theDC.ClearScreen();
	if(pScreen != NULL)
		pScreen->OnInit();// 界面默认初始化代码，比如建立资源

}

//按键处理
void    TScreenManage::OnKeyDown(uint16 keyCode)
{
	TScreenBase* pScreen = GetCurrentScreenPtr();
	
	if(pScreen != NULL)
	    pScreen->OnKeyDown(keyCode);
}

//消息处理
void    TScreenManage::OnMessage   (uint32 msg, uint32 param)
{
	TScreenBase* pScreen = GetCurrentScreenPtr();
	
	if(pScreen != NULL)
		pScreen->OnMessage(msg,param);
}

/////////////////////////////////////////////////////////////////////////////
// TWinTimer - A simple class to manage windows timers.

TWinTimer::TWinTimer()
{
	uint8 i;
	
	m_nEventIDs = 0;
	m_nUsed    = FALSE;
	
	for(i =0; i<WIN_TIMER_NUM; i++){
		m_timer[i].max   =0;	
		m_timer[i].count =0;	
		m_timer[i].flag  =TIMER_FLAG_DISABLE;
		m_timer[i].nID   =i;
	}
}
TWinTimer::~TWinTimer()
{
	
}

// 设置定时器
uint16    TWinTimer::SetTimer  (uint16 nTimerID, uint16 nTime)
{
	L_ASSERT((nTimerID)<WIN_TIMER_NUM);
	if(m_timer[nTimerID].flag == TIMER_FLAG_DISABLE)
		m_nUsed ++;
	
	m_timer[nTimerID].max   =nTime;	
	m_timer[nTimerID].count =0;	
	m_timer[nTimerID].flag  =TIMER_FLAG_ENABLE;	
	
	return nTimerID;
}

// 关定时器
void    TWinTimer::KillTimer (uint16 nTimerID)
{
	L_ASSERT((nTimerID)<WIN_TIMER_NUM);
	
	if(m_timer[nTimerID].flag == TIMER_FLAG_ENABLE)
		m_nUsed --;
	
	m_timer[nTimerID].count =0;	
	m_timer[nTimerID].flag  =TIMER_FLAG_DISABLE;		
	
}

// 哪定时器事件到
uint8   TWinTimer::EventIDs(void)
{
	uint8 nEvent=m_nEventIDs;
	m_nEventIDs=0;
	return nEvent;
}

// 定时器计数
void   TWinTimer::TimerCountInMsISR(void)
{
	uint8 i;
    uint8 nEventIDs=m_nEventIDs;
	
	for (i=0; i<WIN_TIMER_NUM; i++) 
	{
		if (m_nUsed) {
			if(m_timer[i].flag==TIMER_FLAG_ENABLE){
				m_timer[i].count++;
				if(m_timer[i].count>=m_timer[i].max){
					m_timer[i].count =0;	
                    			nEventIDs |= (1<<i);
				}
			}//if
			
		}//if
		
	}//for	
	
	m_nEventIDs = nEventIDs;

	// 有定时器消息到
	if(m_nEventIDs){
        	PostMessage(LCD_WM_TIMER);
	}
}


/////////////////////////////////////////////////////////////////////////////
// Messages process.

static TMessageFlag sMessageFlag;

//发送消息 低八位代表消息 高八位代表消息所带的参数（如键盘所带键盘按键码）
void PostMessage(uint32 msg)
{

	switch(LOWORD(msg))
	{
	case LCD_WM_INI:
		{
			sMessageFlag.WM_INI_FLAG = TRUE;
		}
		break;
	case LCD_WM_REFRASH:
		{
			sMessageFlag.WM_REFRASH_FLAG = TRUE;
		}
		break;
	case LCD_WM_TIMER:
		{
			sMessageFlag.WM_TIMER_FLAG = TRUE;		
		}
		break;		
	case LCD_WM_KEYDOWN:
		{
			sMessageFlag.sKeyCode = HIWORD(msg);
			sMessageFlag.WM_KEYDOWN_FLAG = TRUE;
		}
		break;
	case LCD_WM_PASSWORD_RETURN:
		{
			sMessageFlag.WM_PASSWORD_RETURN = TRUE;			
		}
		break;		
	case LCD_WM_PASSWORD_VALID:
		{
			sMessageFlag.WM_PASSWORD_VALID = TRUE;			
		}
		break;		
	case LCD_WM_PASSWORD_INVALID:
		{
			sMessageFlag.WM_PASSWORD_INVALID = TRUE;			
		}
		break;		
		
	default:
		break;
	}

}


//处理消息
void HandleMessage(void)
{
	// 进入窗口更新
	if(sMessageFlag.WM_INI_FLAG == TRUE)
	{
		sMessageFlag.WM_INI_FLAG = FALSE;
		theScreenLib.OnMessage(LCD_WM_INI, NULL);
	}
	
	// 刷新窗口
	if(sMessageFlag.WM_REFRASH_FLAG == TRUE)
	{
		sMessageFlag.WM_REFRASH_FLAG = FALSE;
		theScreenLib.OnMessage(LCD_WM_REFRASH, NULL);
	}

	// 定时器消息
	if (sMessageFlag.WM_TIMER_FLAG == TRUE) 
	{
		sMessageFlag.WM_TIMER_FLAG = FALSE;
		theScreenLib.OnMessage(LCD_WM_TIMER, theWinTimer.EventIDs());
	}

	// 键盘处理
	if(sMessageFlag.WM_KEYDOWN_FLAG == TRUE)
	{
		sMessageFlag.WM_KEYDOWN_FLAG = FALSE;
		theScreenLib.OnKeyDown(sMessageFlag.sKeyCode);
	}

	//密码输入返回
	if (sMessageFlag.WM_PASSWORD_RETURN == TRUE) 
	{
		sMessageFlag.WM_PASSWORD_RETURN = FALSE;
		theScreenLib.OnMessage(LCD_WM_PASSWORD_RETURN, NULL);
	}
	
	//密码输入正确
	if (sMessageFlag.WM_PASSWORD_VALID == TRUE) 
	{
		sMessageFlag.WM_PASSWORD_VALID = FALSE;
		theScreenLib.OnMessage(LCD_WM_PASSWORD_VALID, NULL);
	}

	//密码输入不正确
	if (sMessageFlag.WM_PASSWORD_INVALID == TRUE) 
	{
		sMessageFlag.WM_PASSWORD_INVALID = FALSE;
		theScreenLib.OnMessage(LCD_WM_PASSWORD_INVALID, NULL);
	}
	
}

/////////////////////////////////////////////////////////////////////////////
// Base class for controls.

TControlBase::TControlBase()
{
	m_bFocus=FALSE;
	m_block.SetRectEmpty();
}


TControlBase::~TControlBase()
{
	
}

void TControlBase::Create(const LCDRECT& rect)
{
	m_block=rect;
}

void TControlBase::Destroy()
{
	//控件删除
	//擦除画面信息
	BackErase();
}

void TControlBase::BackErase()
{
//	theDC.DrawBlock(m_block,COLOR_BK);
       theDC.ClearScreen();
       
}

////////////////////////////////////////////////////////////////////////
// TTMenuStruct class for Menu structure

TTMenuStruct::TTMenuStruct()
{
	m_MenuCount = 0;
    memset(m_MenuLink,0,MAXMENU_ITEMS*sizeof(TMenuStruct));
	m_CurrentItem=0;
}



TTMenuStruct::~TTMenuStruct()
{

}

// 创建单级菜单管理
void    TTMenuStruct::Create(const LCDRECT& m_block)
{
	TControlBase::Create(m_block);
	
	//该控件窗口中列能显示的行数
	m_MaxShowLines = ((m_block.bottom - m_block.top + 1)/16);
	if( m_MaxShowLines<=0)
		m_MaxShowLines=1;
           
	//该控件窗口中行能显示的字符数
	m_MaxShowChars = ((m_block.right - m_block.left + 1)/8);
	if( m_MaxShowChars<=0)
		m_MaxShowChars=1;
	
	m_MenuCount=0;
	m_CurrentItem=0;

	m_bShowScrollBar=FALSE;
}

void  TTMenuStruct::Create(const LCDRECT& m_block, const LCDRECT& rcScrollBar)
{
	Create(m_block);
	m_rcScrollBar=rcScrollBar;
	m_bShowScrollBar=TRUE;
}

void    TTMenuStruct::OnMessage   (uint32 msg, uint32)
{

	switch(msg)
	{
	case LCD_WM_INI:
	case LCD_WM_REFRASH:
		{
			DispMenu();
		}
		break;
	default:
		break;
	}	
}

void    TTMenuStruct::OnKeyDown(uint16 keyCode)
{
	switch(keyCode)
	{
	case KEY_UP:
		{
			// 上移一个菜单项
			UpKeyMenu();
		}
		break;
	case KEY_DOWN:
		{
			// 下移一个菜单项
			DownKeyMenu();
		}
		break;
	default:
		break;
	}	
}

void TTMenuStruct::DispScrollBar (void)
{
	// 清空滚动条区域
//	theDC.DrawBlock(m_rcScrollBar,COLOR_BK);
	
	// 数值显示方式
	theDC.DrawString(m_rcScrollBar.left,m_rcScrollBar.top,isprintf("%d ",m_CurrentItem+1)); 
//	theDC.DrawString(m_rcScrollBar.left,m_rcScrollBar.top+8,isprintf("%d ",m_MenuCount));	
   	theDC.DrawString(m_rcScrollBar.left,m_rcScrollBar.top+16,isprintf("%d ",m_MenuCount));   //英文字符用16*8的格式显示
}

void  TTMenuStruct::DispMenu    (void)
{
	// 无菜单项
	theDC.ClearScreen();

	if(m_MenuCount == 0)
	{
		
        theDC.DrawString(m_block.left,m_block.top,"NO MENU ITEM");
		return;
	}
	
	uint8 i,start,end;
		
	// 显示菜单
	start = m_CurrentItem/m_MaxShowLines*m_MaxShowLines;
	end   = start + m_MaxShowLines-1;
	if(end>=m_MenuCount)
		end = m_MenuCount-1;
	
	for( i = start; i <= end; i++)
	{
		int row=i-start;
		theDC.DrawString(m_block.left,m_block.top+row*16,">");
		
		// 反白显示菜单选择
		if( i== m_CurrentItem)
		{
           		 // 显示黑块
            		//m_block.right-8是为了减去滚动条的宽度(两个字符:16个像素), modified by yws, 2009-10-06
			//theDC.DrawBlock(m_block.left+8,m_block.top+row*16,m_block.right-16,m_block.top+(row+1)*16);//-1
			// 显示菜单名称，以反显方式突出当前选中的菜单项
			theDC.DrawString(m_block.left+8,m_block.top+row*16,m_MenuLink[i].nResourceID,PEN_NOT); //PEN_XOR);		
		}
		else
		{
			// 显示菜单名称
			theDC.DrawString(m_block.left+8,m_block.top+row*16,m_MenuLink[i].nResourceID);		
		}
	}
	
	if(m_bShowScrollBar)
	{
		DispScrollBar();
	}
}

void  TTMenuStruct::UpKeyMenu   (void)
{

	//当前菜单位置	
	m_CurrentItem--;
	if(m_CurrentItem<0)
	{
		m_CurrentItem=m_MenuCount -1;
	}

	DispMenu();	
}

void  TTMenuStruct::DownKeyMenu (void)
{
	
	//当前菜单位置	
	m_CurrentItem++;
	if(m_CurrentItem>=m_MenuCount)
	{
		m_CurrentItem=0;
	}
	
	DispMenu();
}

void TTMenuStruct::AddItem(const TMenuStruct& rMenuItem)
{
	AddItem(&rMenuItem);
}

void TTMenuStruct::AddItem(const TMenuStruct * pMenuItem)
{
	L_ASSERT(pMenuItem!=NULL && m_MenuCount<MAXMENU_ITEMS);
	m_MenuLink[m_MenuCount++]=*pMenuItem;
}

void TTMenuStruct::AddItem(uint16 nMenuID, uint16 nResourceID)
{
	TMenuStruct Item;
	Item.nMenuID=nMenuID;
	Item.nResourceID=nResourceID;
	AddItem(Item);
}

void TTMenuStruct::AddItem(const TMenuStruct Items[], uint16 nItemCount)
{
	for (int i=0;i<nItemCount;i++)
	{
		AddItem(Items[i]);
	}
}


uint16 TTMenuStruct::GetCurrentMenuID(void) const
{
	const TMenuStruct& menu=GetItem(GetCurrentItem());
	return menu.nMenuID;
}
///////////////////////////////////////////////////////////////
//	类    名 : TEditBox
//	基    类 : TControlBase
//	描    述 : 数值型和控制型变量编辑框
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	备    注 : 
///////////////////////////////////////////////////////////////
uint16 EnumFind(TSEnum * pSEnum, uint16 nValue)
{
	uint16 i;
	for (i=0;i<pSEnum->count;i++) {
		if(pSEnum->pSValue[i].n==nValue)
		{
			return i;
		}
	}

	return 0;//否则返回第一个值
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
TEditBox::TEditBox()
{
	uint8 i;
	m_Type=EDIT_TYPE_NUMBER;
	m_NumberCharCur=0;

	for(i=0; i<MAX_CHARNUMBER; i++){
		m_NumberChar[i].ch   = ' ';
		m_NumberChar[i].type = CHAR_NONE;
	}

    m_bEditable = TRUE;
}

TEditBox::~TEditBox()
{

}


void TEditBox::Create(const LCDRECT& m_block, int32 nMax, int32 nMin, uint8 point, int32 nValue, uint8 bEditable)
{
	int i;
	TControlBase::Create(m_block);

	// 清空原来的显示
	for(i=0; i<MAX_CHARNUMBER; i++){
		m_NumberChar[i].ch   = ' ';
		m_NumberChar[i].type = CHAR_NONE;
	}

	m_Type=EDIT_TYPE_NUMBER;
	m_nValue=nValue;
	m_nMax  = nMax;
	m_nMin  = nMin;
	m_nPoint= point;
    m_bEditable = bEditable; 

	//处理值信息
	if(m_nValue>m_nMax)
	{
		m_nValue=m_nMax;
	}
	else if(m_nValue<m_nMin)
	{
		m_nValue= m_nMax;  //将m_nValue=m_nMin, modified by yws , 2009-10-06
	}
	
	/* 对SNumber进行重新整理 */
	int index=0;
	//小数点位
	if(point>0)
	{
		m_NumberChar[point].type=CHAR_DOT;
		m_NumberChar[point].ch='.';

		//小数点位数字的处理
		for (i=0;i<point;i++) {
			m_NumberChar[i].type=CHAR_NUMBER;
			m_NumberChar[i].ch='0';
		}
		
		//处理到m_SNumber.point
		index=point+1;
	}
	
	//计算字长
	uint32 nV=max(aabs(nMax), aabs(nMin));
	int nLen=0;
	while (nV!=0) {
		nV=nV/10;
		nLen++;
	}
	
	if(nLen==point)
	{
		nLen++;
	}

	//整数位的处理
	for (i=0;i<(nLen-point);i++) {
		m_NumberChar[index].type=CHAR_NUMBER;
		m_NumberChar[index].ch='0';
		index++;
	}
	
	//符号位的处理
	if(nMax<0 || nMin<0)
	{
		m_NumberChar[index].type=CHAR_SIGN;
		if(nValue<0)
		   m_NumberChar[index].ch='-';
		else
			m_NumberChar[index].ch=' ';
		
		index++;
	}
	
	for (;index<MAX_CHARNUMBER;index++) {
		m_NumberChar[index].type=CHAR_NONE;
	}
	

	//填充m_NumberChar数据
	nV=aabs(m_nValue);
	for (i=0;i<MAX_CHARNUMBER;i++) {
		if(m_NumberChar[i].type==CHAR_NUMBER)
		{
			m_NumberChar[i].ch='0'+(nV%10);
			nV/=10;
		}
		else if(m_NumberChar[i].type==CHAR_NONE)
		{
			break;
		}
	}
	
	//聚焦点为0
	m_NumberCharCur=0;
	
	//初始化光标闪烁定时器
	theWinTimer.SetTimer(TIMER_SP0, 766);
}

void TEditBox::Create(const LCDRECT& m_block, const TSEnum  *pSEnum, int32 nValue, uint8 bEditable )
{
	TControlBase::Create(m_block);

	m_pSEnum     =  (TSEnum  *)pSEnum;
	m_Type       =  EDIT_TYPE_ENUM;
	m_nValue     =  nValue;
	m_bEditable  = bEditable;
	
	m_nEnumIndex = EnumFind(m_pSEnum, nValue);
	

	//初始化光标闪烁定时器
	theWinTimer.SetTimer(TIMER_SP0, 766);
}

void TEditBox::Destroy()
{
	theWinTimer.KillTimer(TIMER_SP0);
}

//消息处理
void TEditBox::OnMessage(uint32 msg, uint32 param)
{
	uint16 index;
	
	if(m_Type==EDIT_TYPE_ENUM)
	{
		switch(msg) {
		case LCD_WM_INI:
		case LCD_WM_REFRASH:
		case LCD_WM_SPECIAL_EVENT:
			{
				if(m_bEditable)
				{// 可编辑状态时
					//擦除背景
				//	theDC.DrawBlock(m_block,COLOR_BK);
					theDC.ClearSomeScreen(m_block.left,m_block.top,m_block.right,m_block.bottom);
					//写上文字信息
					theDC.DrawString(m_block.right, m_block.top, m_pSEnum->pSValue[m_nEnumIndex].NameID, PEN_NOT, ALIGN_RIGHT);						
				}
				else
				{
					//擦除背景
				//	theDC.DrawBlock(m_block,COLOR_BK);
					theDC.ClearSomeScreen(m_block.left,m_block.top,m_block.right,m_block.bottom);
					//写上文字信息
					theDC.DrawString(m_block.right, m_block.top, m_pSEnum->pSValue[m_nEnumIndex].NameID, PEN_COPY, ALIGN_RIGHT);											
				}
			}
			break;
		default:
			break;
		}
	}
	else if(m_Type==EDIT_TYPE_NUMBER)
	{
		switch(msg) {
		case LCD_WM_INI:
			{
				m_nEnumIndex = 0;
				m_NumberCharCur=0;
			}
		case LCD_WM_REFRASH:
			{
		                if(!m_bEditable)
				{
			                   // 不可编辑状态时只显示数值
					   char str[32];
					   Int32FloatToString(GetValue(),m_nPoint,str);
					   theDC.DrawString(m_block.right,m_block.top,str,PEN_COPY,ALIGN_RIGHT);
		              }
				else
				{
					// 可编辑状态时显示每个位置数值包括符合位
					for(index=0;index<MAX_CHARNUMBER;index++)
					{
						LcdPos x=m_block.right-(index+1)*8;
						
						theDC.DrawEnChar(x,m_block.top, m_NumberChar[index].ch, (index==m_nEnumIndex?PEN_NOT:PEN_COPY ));
					}
				}
			}
			break;
		case LCD_WM_SPECIAL_EVENT:
			{
				LcdPos x=m_block.right-(m_nEnumIndex+1)*8;
				theDC.DrawEnChar(x,m_block.top, m_NumberChar[m_nEnumIndex].ch, (index==m_nEnumIndex?PEN_NOT:PEN_COPY));
			}
			break;
		case LCD_WM_TIMER:
			{
				// 可编辑状态时才响应定时器消息
				if(m_bEditable && (param&TimerMask(TIMER_SP0))){
					LcdPos x=m_block.right-(m_nEnumIndex+1)*8;
//					theDC.DrawBlockEx(x,m_block.top, x+7, m_block.top+7, COLOR_FR, PEN_XOR);
		                  //因为装置的英文字符由8*8=>16*8,所以进行了修改。
		                  //modified by yws, 2009-10-06
					theDC.DrawBlockEx(x,m_block.top, x+7, m_block.top+15, COLOR_FR, PEN_XOR);
				}
			}
			break;
		}
	}				
}

//键盘处理部分
void TEditBox::OnKeyDown(uint16 keyCode)
{
	if(m_Type==EDIT_TYPE_ENUM)
	{
		// 不可编辑状态时不响应按键消息
		if(!m_bEditable)
			return;

		switch(keyCode)
		{
		case KEY_UP:
		case KEY_LEFT:
			{
				m_nEnumIndex--;
				if(m_nEnumIndex<0)
				{
					m_nEnumIndex=m_pSEnum->count-1;
				}

				m_nValue=m_pSEnum->pSValue[m_nEnumIndex].n;
			}
			break;
		case KEY_DOWN:
		case KEY_RIGHT:
			{
				m_nEnumIndex++;
				if(m_nEnumIndex>=m_pSEnum->count)
				{
					m_nEnumIndex=0;
				}

				m_nValue=m_pSEnum->pSValue[m_nEnumIndex].n;				
			}
			break;
		default:
			return;
			break;
		}

		//重刷修改
		OnMessage(LCD_WM_SPECIAL_EVENT, EVENT_DRAWRECT);
	}
	else if(m_Type==EDIT_TYPE_NUMBER)
	{
		// 不可编辑状态时不响应按键消息
		if(!m_bEditable)
			return;
		
		switch(keyCode)
		{
		case KEY_LEFT:
			{
				int index=m_nEnumIndex+1;
				for (;index<MAX_CHARNUMBER;index++) {
					if(m_NumberChar[index].type==CHAR_SIGN ||
						m_NumberChar[index].type==CHAR_NUMBER)
					{
						m_nEnumIndex=index;
						break;
					}
				}
				
				//全部重画
				OnMessage(LCD_WM_REFRASH, NULL);

			}
			break;
		case KEY_RIGHT:
			{
				int index=m_nEnumIndex-1;
				for (;index>=0;index--) {
					if(m_NumberChar[index].type==CHAR_SIGN ||
						m_NumberChar[index].type==CHAR_NUMBER)
					{
						m_nEnumIndex=index;
						break;
					}
				}	
				
				OnMessage(LCD_WM_REFRASH, NULL);
			}
			break;
		case KEY_UP:
			{
				//+1
				if(m_NumberChar[m_nEnumIndex].type==CHAR_NUMBER)
				{
					int n=m_NumberChar[m_nEnumIndex].ch-'0';
					n++;
					if(n>=10) n=0;
					m_NumberChar[m_nEnumIndex].ch='0'+n;
	
				}
				else if(m_NumberChar[m_nEnumIndex].type==CHAR_SIGN)
				{
					m_NumberChar[m_nEnumIndex].ch=(m_NumberChar[m_nEnumIndex].ch==' ')?'-':' ';
					
				}
				//重刷修改
				OnMessage(LCD_WM_SPECIAL_EVENT, EVENT_DRAWRECT);

			}
			break;
		case KEY_DOWN:
			{
				//-1
				if(m_NumberChar[m_nEnumIndex].type==CHAR_NUMBER)
				{
					int n=m_NumberChar[m_nEnumIndex].ch-'0';
					n--;
					if(n<0) n=9;
					m_NumberChar[m_nEnumIndex].ch='0'+n;

				}
				else if(m_NumberChar[m_nEnumIndex].type==CHAR_SIGN)
				{
					m_NumberChar[m_nEnumIndex].ch=(m_NumberChar[m_nEnumIndex].ch==' ')?'-':' ';
				}				
				//重刷修改
				OnMessage(LCD_WM_SPECIAL_EVENT, EVENT_DRAWRECT);

			}
			break;	
		}		
	}
}

int32 TEditBox::GetValue(void) const
{
	int32 nValue=0;
	if(m_Type==EDIT_TYPE_NUMBER)
	{
		int index=0;
		for (int i=0;i<MAX_CHARNUMBER;i++) {
			if(m_NumberChar[i].type==CHAR_NUMBER)
			{
				nValue+=(m_NumberChar[i].ch-'0')*TenMultiple[index];
				index++;
			}
			else if(m_NumberChar[i].type==CHAR_SIGN)
			{
				if(m_NumberChar[i].ch=='-')
				{
					nValue=0-nValue;	
				}

				break;
			}
			else if(m_NumberChar[i].type==CHAR_NONE)
			{
				break;
			}
		}

		return nValue;
	}
	else if(m_Type==EDIT_TYPE_ENUM)
	{
		return m_pSEnum->pSValue[m_nEnumIndex].n;
	}

	return 0;
}

// 有效性检查
uint8 TEditBox::DDX(void)
{
	m_nValue = GetValue();

	if(m_Type==EDIT_TYPE_NUMBER){
		if((m_nValue>m_nMax) || (m_nValue<m_nMin))
			return FALSE;
		else
			return TRUE;
	}
	else if (m_Type==EDIT_TYPE_ENUM) {
		if((m_nEnumIndex>m_pSEnum->count) || (m_nEnumIndex<0))
			return FALSE;
		else
			return TRUE;
	}
	
	return FALSE;
	
}

// 得到编辑框的数值，返回数值的有效性
uint8  TEditBox::GetValue(int32& nValue)
{
	uint8 bValid=DDX();
	nValue = m_nValue;
	return bValid;
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
TEditBoxEx::TEditBoxEx()
{
	m_bShowToolTip = TRUE;
	m_bShowCaption = TRUE;
	m_bShowUnit    = TRUE;
	m_nCaptionID   = ID_STRING_NONE;
	m_pUint        = NULL;
}


TEditBoxEx::~TEditBoxEx()
{
	
}

void TEditBoxEx::Create(const LCDRECT& m_block, int32 nMax, int32 nMin, 
						uint8 point, int32 nValue, uint8 bEditable , uint16 nCaptionID, const char* pUnit)
{
	  
    m_nCaptionID = nCaptionID;
	m_pUint      = pUnit;
	TEditBox::Create(m_block, nMax, nMin, point, nValue, bEditable);

	// 控件重画
    OnMessage(LCD_WM_INI, NULL);

}
void TEditBoxEx::Create(const LCDRECT& m_block, const TSEnum *pSEnum, int32 nValue, 
						uint8 bEditable , uint16 nCaptionID)
{
    m_nCaptionID = nCaptionID;
	TEditBox::Create(m_block, pSEnum, nValue, bEditable );

	//--------------------------------------
	//     因为枚举类型数据没有单位，所以设置为NULL，
	//否则会使得在刷新时显示一次单位
	//modified by yws, 2009-10-23
	m_pUint = NULL;
	// 控件重画
    OnMessage(LCD_WM_INI, NULL);
	
}


//重画
void TEditBoxEx::OnMessage(uint32 msg, uint32 param)
{
	
	switch(msg) 
	{
	case LCD_WM_INI:
	case LCD_WM_REFRASH:
		{			
			// 显示编辑框的帮助信息
			if(m_bShowToolTip && m_bEditable)
				DispTooltip(LCD_POINT_EDIT_TOOLTIP.x,LCD_POINT_EDIT_TOOLTIP.y);
			// 显示编辑框名字
			if(m_bShowCaption && (m_nCaptionID!=ID_STRING_NONE))
				DispCaption(LCD_POINT_EDIT_CAPTION.x,LCD_POINT_EDIT_CAPTION.y,m_nCaptionID);
            		// 显示定值单位
			if(m_bShowUnit && m_pUint!=NULL)
				DispUnit(LCD_POINT_EDIT_UNIT.x,LCD_POINT_EDIT_UNIT.y,m_pUint);
		}
		break;
	}
	
	TEditBox::OnMessage(msg, param);
}

void  TEditBoxEx::OnKeyDown(uint16 keyCode)
{
	TEditBox::OnKeyDown(keyCode);
}


// 显示该编辑框提示信息
void TEditBoxEx::DispTooltip(uint8 x, uint8 y)
{
    
	if (m_Type==EDIT_TYPE_NUMBER) {

		//最小值
		theDC.NumberValue(x,y,m_nMin,m_nPoint, (LCD_MAX_COLS-2)/2);
		//最大值
       	theDC.NumberValue(x+(GetLCDWidth())/2+8,y,m_nMax,m_nPoint,(LCD_MAX_COLS-2)/2);

		//[   ~   ]
		theDC.DrawLine(x,y,x,y+15);//,COLOR_FR,PEN_OR);
	    	theDC.DrawLine(x,y,x+3,y);//,COLOR_FR,PEN_OR);
		theDC.DrawLine(x,y+15,x+3,y+15);//,COLOR_FR,PEN_OR);

		//   输出~
		theDC.DrawCnCharCode(x+(GetLCDWidth())/2-8,y,0xABA1);

	       theDC.DrawLine(GetLCDWidth()-4, y, GetLCDWidth()-1,y);//,COLOR_FR,PEN_OR);   //]
	       theDC.DrawLine(GetLCDWidth()-1,y,GetLCDWidth()-1,y+15);//,COLOR_FR,PEN_OR);  //|
	       theDC.DrawLine(GetLCDWidth()-4,y+15, GetLCDWidth()-1, y+15);//,COLOR_FR,PEN_OR);//
	}
	else if(m_Type==EDIT_TYPE_ENUM){
		return;	
	}
	
}

void  TEditBoxEx::DispCaption(uint8 x, uint8 y, uint16 nCaptionID)
{
	theDC.DrawString(x,y,nCaptionID);
}

void  TEditBoxEx::DispUnit(uint8 x, uint8 y, const char *pUnit)
{
	theDC.DrawString(x,y,pUnit);
}

/************************************************************************/
//  
/************************************************************************/
void ShowMessageBox(const char * sstring, uint8 mode)
{
	theDC.ClearScreen();

	//消息分两行显示:第一行是消息的文字，第二行是消息的图标
	//消息显示位置为: 液晶的中间位置往上一行，往下一行
	//消息框在消息内容显示区域外扩2个点
	// yws@2013-08-15
	theDC.DrawString(GetLCDWidth()/2, GetLCDHeight()/2-16, sstring, PEN_COPY,ALIGN_CENTER);
	
	// 图标及按钮
	if(mode & LCD_MB_YESNO)  // 有YES NO按键
	{
	     /*yws@2015-12-19
	    *因为英文版显示时，确认复归的英文字符串分两行显示的，YES和NO图标覆盖了第二行的几个英文字母，所以将图标向两边各移动16个像素
	    */
		theDC.DrawRect(GetLCDWidth()/4-18, GetLCDHeight()/2+6, GetLCDWidth()/4-6, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4-16, GetLCDHeight()/2+8, ID_ICON_FALSE);
		theDC.DrawRect(GetLCDWidth()/4*3+6, GetLCDHeight()/2+6, GetLCDWidth()/4*3+18, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4*3+8, GetLCDHeight()/2+8, ID_ICON_TRUE);
/*		没有考虑英文是分两行显示的问题
		theDC.DrawRect(GetLCDWidth()/4-2, GetLCDHeight()/2+6, GetLCDWidth()/4+10, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4, GetLCDHeight()/2+8, ID_ICON_FALSE);
		theDC.DrawRect(GetLCDWidth()/4*3-10, GetLCDHeight()/2+6, GetLCDWidth()/4*3+2, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4*3-8, GetLCDHeight()/2+8, ID_ICON_TRUE);
*/				
	}
	//英文字符
	else if(mode & LCD_MB_OK) // 有确认按键
	{
		theDC.DrawRect(GetLCDWidth()/2-10, GetLCDHeight()/2-2, GetLCDWidth()/2+10, GetLCDHeight()/2+10);
		theDC.DrawString(GetLCDWidth()/2-8,GetLCDHeight()/2, "OK");
	}
	
	if(mode & LCD_MB_INFO) // 有信息图标
	{
		theDC.DrawIcon(GetLCDWidth()/2-8, GetLCDHeight()/2,ID_ICON_INFO);
	}
	else if(mode & LCD_MB_WARN) // 有告警图标
	{
		theDC.DrawIcon(GetLCDWidth()/2-8, GetLCDHeight()/2,ID_ICON_WARN);
	}
	
	// 显示边框
	theDC.DrawRect(0,GetLCDHeight()/2-18,GetLCDWidth()-1,GetLCDHeight()/2+20);	
}

void ShowMessageBox(uint16  nID, uint8 mode)
{

	theDC.ClearScreen();
	
	theDC.DrawString(GetLCDWidth()/2, GetLCDHeight()/2-16, nID, PEN_COPY,ALIGN_CENTER);
	
	// 图标及按钮
	if(mode & LCD_MB_YESNO)  // 有YES NO按键
	{
	    /*yws@2015-12-19
	    *因为英文版显示时，确认复归的英文字符串分两行显示的，YES和NO图标覆盖了第二行的几个英文字母，所以将图标向两边各移动16个像素
	    */
		theDC.DrawRect(GetLCDWidth()/4-18, GetLCDHeight()/2+6, GetLCDWidth()/4-6, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4-16, GetLCDHeight()/2+8, ID_ICON_FALSE);
		theDC.DrawRect(GetLCDWidth()/4*3+6, GetLCDHeight()/2+6, GetLCDWidth()/4*3+18, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4*3+8, GetLCDHeight()/2+8, ID_ICON_TRUE);
/* 没有考虑英文是分两行显示的问题
		theDC.DrawRect(GetLCDWidth()/4-2, GetLCDHeight()/2+6, GetLCDWidth()/4+10, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4, GetLCDHeight()/2+8, ID_ICON_FALSE);
		theDC.DrawRect(GetLCDWidth()/4*3-10, GetLCDHeight()/2+6, GetLCDWidth()/4*3+2, GetLCDHeight()/2+18);
		theDC.DrawIcon(GetLCDWidth()/4*3-8, GetLCDHeight()/2+8, ID_ICON_TRUE);
*/	
	}
	else if(mode & LCD_MB_OK) // 有确认按键
	{
		theDC.DrawRect(GetLCDWidth()/2-10, GetLCDHeight()/2-2, GetLCDWidth()/2+10, GetLCDHeight()/2+10);
		theDC.DrawString(GetLCDWidth()/2-8,GetLCDHeight()/2, "OK");
	}
	
	if(mode & LCD_MB_INFO) // 有信息图标
	{
		theDC.DrawIcon(GetLCDWidth()/2-8, GetLCDHeight()/2,ID_ICON_INFO);
	}
	else if(mode & LCD_MB_WARN) // 有告警图标
	{
		theDC.DrawIcon(GetLCDWidth()/2-8, GetLCDHeight()/2,ID_ICON_WARN);
	}
	
	// 显示边框
	theDC.DrawRect(0,GetLCDHeight()/2-18,GetLCDWidth()-1,GetLCDHeight()/2+20); 
}
///////////////////////////////////////////////////////////////
//	类    名 : TMessageBox
//	基    类 : TControlBase
//	描    述 : 信息框
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : 
//	时    间 : 
//	备    注 : 
///////////////////////////////////////////////////////////////
TLcdBuffer TMessageBox::m_LcdSave;

TMessageBox::TMessageBox()
{
	const LCDRECT block={0,0,GetLCDWidth()-1,GetLCDHeight()-1};
	//初始化信息框
	Create(block);
	
}

TMessageBox::~TMessageBox()
{
	
}

void TMessageBox::ShowMessage(const char  sstring[], uint8 mode)
{
	//首先保存当前窗口信息
	theDC.SaveScreen(m_LcdSave);
	
	ShowMessageBox(sstring, mode);
	
}

void TMessageBox::ShowMessage(uint16  nID, uint8 mode)
{
	theDC.SaveScreen(m_LcdSave);

	ShowMessageBox(nID, mode);
}

void TMessageBox::HideMessage()
{
	//恢复窗口保存的信息
	theDC.RestoreScreen(m_LcdSave);
}

/************************************************************************/
//  几个元件位置定义
/************************************************************************/

//const LCDRECT LCD_RECT_MENU={0,0,GetLCDWidth()-1,GetLCDHeight()-1};	//菜单位置
//const LCDRECT LCD_RECT_VARBAR={GetLCDWidth()-16,0,GetLCDWidth()-1,GetLCDHeight()-1};//滚动条位置
//const LCDRECT LCD_RECT_NUMEDIT={8,GetLCDHeight()-32,GetLCDWidth()-40,GetLCDHeight()-16};		//数字编辑框位置
//const LCDRECT LCD_RECT_ENUMEDIT={8, GetLCDHeight()-32, GetLCDWidth()-24,GetLCDHeight()-16}; 		//枚举编辑框位置
//
//const LCDPOINT LCD_POINT_EDIT_TOOLTIP={0,16};		//定义编辑框提示信息位置
//const LCDPOINT LCD_POINT_EDIT_UNIT={GetLCDWidth()-40,GetLCDHeight()-32};			//定义编辑框单位信息位置
//const LCDPOINT LCD_POINT_EDIT_CAPTION={0,0};		//定义编辑框标题信息位置

const LCDRECT LCD_RECT_MENU={0,0,GetLCDWidth()-1,GetLCDHeight()-1};	//菜单位置
const LCDRECT LCD_RECT_VARBAR={GetLCDWidth()-16,0,GetLCDWidth()-1,GetLCDHeight()-1};//滚动条位置
const LCDRECT LCD_RECT_NUMEDIT={8,GetLCDHeight()/2+16,GetLCDWidth()-40,GetLCDHeight()/2+32};		//数字编辑框位置
const LCDRECT LCD_RECT_ENUMEDIT={8, GetLCDHeight()/2+16, GetLCDWidth()-24,GetLCDHeight()/2+32}; 		//枚举编辑框位置

const LCDPOINT LCD_POINT_EDIT_TOOLTIP={0,GetLCDHeight()/2-16};		//定义编辑框提示信息位置
const LCDPOINT LCD_POINT_EDIT_UNIT={GetLCDWidth()-40,GetLCDHeight()/2+16};			//定义编辑框单位信息位置
const LCDPOINT LCD_POINT_EDIT_CAPTION={0,GetLCDHeight()/2-32};		//定义编辑框标题信息位置


#endif //_DISP_CPU

