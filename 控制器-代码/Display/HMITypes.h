#ifndef _HMITYPES_H
#define _HMITYPES_H
#ifdef _DISP_CPU


/////////////////////////////////////////////////////////////////////////////
// TScreenBase - A simple Windows base class.

class TScreenBase
{
	//允许窗口管理类来管理各个界面
	friend class TScreenManage;
public:
	// Construction / destruction:
	TScreenBase(uint8 FatherID,uint8 CurrentID,uint16 nScreenName);
	virtual ~TScreenBase();
	
    //按键处理虚函数
	virtual void    OnKeyDown(uint16 keyCode);
	//消息处理虚函数
	virtual void    OnMessage(uint32 msg, uint32 param);
	//初始化窗口
	virtual void    OnInit(void);
	//退出时处理
	virtual void	OnDestory(void);
	//消息通知
	virtual void	OnNotify(uint32 nf);

public:	
	//本窗口现在是否激活
	uint8 IsCurrentWinActive(void) const{return (m_ActiveID == m_CurrentID);}
	//本窗口ID
	uint8 GetScreenID(void)const{return m_CurrentID;}
	//得到/设置本窗口父窗口ID
	uint8 GetFatherID(void) const{return m_FatherID;}
	void  SetFatherID(uint8 nID){m_FatherID = nID;}
    //得到/设置激活的窗口ID
	static uint8   GetActiveWinID(void) {return m_ActiveID;}   
	static void    SetActiveWinID(const uint8 id){m_ActiveID = id;}  
	
protected:
	static uint8    m_ActiveID;    //激活的窗口ID
	uint8           m_FatherID;    //父窗口ID号
	uint8           m_CurrentID;   //本窗口ID号
	uint16          m_nScreenName; //本窗口名称
	
};

/////////////////////////////////////////////////////////////////////////////
// TScreenManage - A simple class to manage all screens.

class TScreenManage
{
	
public:
	// Construction / destruction:
	TScreenManage();
	~TScreenManage();
public:
	
	// 加入一个新的屏幕到界面库中
	uint8 AppendScreen(TScreenBase *pScreen);
	// 判断序号ScreenID屏幕是否处于激活状态
	uint8 IsScreenActived(uint8 nScreenID) const
	{
		return (nScreenID == TScreenBase::GetActiveWinID());
	}
	// 得到指向序号ScreenID屏幕的指针
	TScreenBase* GetScreenPtr(uint8 nScreenID)
	{
		if((nScreenID >= MAXSCREEN) || (nScreenID == ID_WINDOW_NULL))
			return NULL;
		else
			return (m_ScreenArray[nScreenID]);
	}
	// 得到当前屏幕的指针
	TScreenBase* GetCurrentScreenPtr ()
	{
		return (m_ScreenArray[TScreenBase::GetActiveWinID()]);
	}
	// 得到界面总数
	uint8 GetNumOfScreens () const{return m_NumOfScreens;}	
	// 切换到序号ScreenID屏幕
	void SwitchScreen(uint8 nScreenID);
    // 按键处理
	void    OnKeyDown(uint16 keyCode); 
	// 消息处理
	void    OnMessage   (uint32 msg, uint32 param);  
	// 界面循检用
	void    CheckScreen(void);
	
protected:	
	TScreenBase  *m_ScreenArray[MAXSCREEN];   // 界面指针数组
	int 	     m_NumOfScreens;	          // 界面总数
};
extern TScreenManage  theScreenLib;

/////////////////////////////////////////////////////////////////////////////
// TWinTimer - A simple class to manage windows timers.

#define WIN_TIMER_NUM  8       // 窗口定时器个数
enum{
	
	// 通用窗口定时器，用在窗口定时处理中
    TIMER_0  ,
	TIMER_1  ,
	TIMER_2  ,
	TIMER_3  ,
	// 特殊定时器，只用在控件中
	TIMER_SP0,  // 分配给编辑框TEditBox用，用于光标动态显示
	TIMER_SP1,  // 
	TIMER_SP2,  // 
	TIMER_SP3   // 
		
};

#define TimerMask(timerID) (1<<(timerID))

class TWinTimer
{
public:
	TWinTimer();
	~TWinTimer();
	
public:
	// 设置定时器
	uint16  SetTimer  (uint16 nTimerID, uint16 nTime);
	// 关定时器
	void    KillTimer (uint16 nTimerID);
    // 哪些定时器事件到
	uint8   EventIDs(void);
	// 定时器计数
	void   TimerCountInMsISR(void);
	
protected:
	uint8      m_nEventIDs;                     // 哪些定时器时间到
	uint8      m_nUsed;                         // 当前有几个定时器
	typedef struct 
	{
		int32 count;		//时间计数器
		int32 max;			//触发点
		uint8 flag;			//时钟标志
		uint8 nID;			//时钟序号
	}TWinSoftTimer;
	TWinSoftTimer m_timer[WIN_TIMER_NUM];       // 提供的定时器数目
	
};


/////////////////////////////////////////////////////////////////////////////
// Messages process.

//消息标志结构体
typedef struct 
{
	
	uint8 WM_INI_FLAG;                //初始化
	uint8 WM_REFRASH_FLAG;            //画面重新刷新
	uint8 WM_TIMER_FLAG;              //定时器消息
	uint8 WM_PASSWORD_RETURN;         //密码输入取消
	uint8 WM_PASSWORD_VALID;          //密码输入正确
	uint8 WM_PASSWORD_INVALID;        //密码输入不正确
	uint8 WM_KEYDOWN_FLAG;            //如果有键盘消息，该标志位置1
	
	//按键码
	uint16 sKeyCode;
}TMessageFlag;

// 发送消息 低16位代表消息 高16位代表消息所带的参数（如键盘所带键盘按键码）
void PostMessage(uint32 msg);
// 处理消息
void HandleMessage(void);


/////////////////////////////////////////////////////////////////////////////
// Base class for controls.

class TControlBase
{
public:
	TControlBase();
	virtual ~TControlBase();
	
	virtual void Create(const LCDRECT& rect);
	virtual void Destroy();
	
	// 得到设置是否聚焦到此控件
	uint8 IsFocused(void) const{return m_bFocus;};
	void  SetFocus(void){m_bFocus=TRUE;};
	void  KillFocus(void){m_bFocus=FALSE;};
	
	//返回控件的位置信息
	LCDRECT GetControlBlock() const{return m_block;};
	
    //擦除背景
	void BackErase();	
protected:
	uint8           m_bFocus;       //是否聚焦到当前控件
	TRect			m_block;	    	//定义控件位置
	
public:
    //按键处理虚函数
	virtual void    OnKeyDown(uint16){}
	//消息处理虚函数
	virtual void    OnMessage  (uint32, uint32){}
protected:
	
};	

///////////////////////////////////////////////////////////////
//	类    名 : TTMenuStruct
//	基    类 : TControlBase
//	描    述 : 菜单管理数据结构
//	功    能 : 对菜单进行管理
//	历史记录 : 
//	使用说明 : 
//	作    者 : 
//	时    间 : 
//	备    注 : 
///////////////////////////////////////////////////////////////
#define MAXMENU_ITEMS 0x30    // 菜单最大有20个菜单项

class TTMenuStruct : public TControlBase  
{
	
public:
	TTMenuStruct();
	virtual ~TTMenuStruct();
	
	// 创建单级菜单管理,开始创建时是不显示的
	virtual void    Create(const LCDRECT& m_block);
    virtual void    Create(const LCDRECT& m_block, const LCDRECT& rcScrollBar);

	virtual void    OnMessage   (uint32 msg, uint32 param);
	virtual void    OnKeyDown	(uint16 keyCode);

public:
	void AddItem(const TMenuStruct& rMenuItem);
	void AddItem(const TMenuStruct * pMenuItem);
	void AddItem(const TMenuStruct Items[], uint16 nItemCount);
	void AddItem(uint16 nMenuID, uint16 nResourceID);
	
	uint16 GetCurrentItem(void) const{return m_CurrentItem;}
	uint16 GetCurrentMenuID(void) const;

	const TMenuStruct& GetItem(uint16 nItemIndex)const{return m_MenuLink[nItemIndex];}
	
	void SetCurrentItem(uint16 nItem)
	{
		if(nItem<m_MenuCount)
		{
			m_CurrentItem=nItem;
		}
	}

	uint16 GetMenuCount(void)const{return m_MenuCount;}
private:
	// 必须填充的变量
	TMenuStruct      m_MenuLink[MAXMENU_ITEMS]; //菜单链接
	uint16 m_MenuCount;

protected:
	int16            m_MaxShowChars;           //该控件窗口中能显示的字符数
	int16            m_MaxShowLines;           //该控件窗口中能显示的行数
	
private:
	void  DispMenu    (void);
	void  UpKeyMenu   (void);
	void  DownKeyMenu (void);
	
	void DispScrollBar (void);
/*动态滚动条*/
private:
	TRect m_rcScrollBar;		//滚动条位置
	uint8 m_bShowScrollBar;		//是否显示滚动条

private:
	int16 m_CurrentItem;		//当前聚焦行
};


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
#define MAX_CHARNUMBER 12
class TEditBox : public TControlBase  
{
public:
	TEditBox();
	virtual ~TEditBox();
	
	virtual void Create(const LCDRECT& m_block, int32 nMax, int32 nMin, uint8 point, int32 nValue, uint8 bEditable = TRUE);
	virtual void Create(const LCDRECT& m_block, const TSEnum *pSEnum, int32 nValue, uint8 bEditable = TRUE);
	virtual void Destroy();

	virtual void    OnMessage   (uint32 msg, uint32 param);
	virtual void    OnKeyDown	(uint16 keyCode);
    
	// 得到编辑框的数值，返回数值的有效性
	uint8  GetValue(int32& nValue);

    void SetEditable(uint8 bEditable){m_bEditable = bEditable;OnMessage(LCD_WM_INI, NULL);};
	uint8 GetEditable(void)const{return m_bEditable;}

protected:
	// 有效性检查
    uint8 DDX(void);
	int32 GetValue(void) const;
	
protected:
	/*EDIT控件用到的变量*/
	TSEnum  *m_pSEnum;
	int32   m_nValue;
	int16   m_nEnumIndex;
	int32   m_nMax;
	int32   m_nMin;
    uint8   m_nPoint;

	//EDIT控件的类型 数字型/控制字型
	enum{
		EDIT_TYPE_NUMBER,
		EDIT_TYPE_ENUM
	};

	uint8 m_Type;		//EDIT控件类型

	/*数字型控件需要用到的变量*/
	//各字符位置的数字意义
	enum{
		CHAR_NONE,		//无效位置
		CHAR_SIGN,		//符号位
		CHAR_NUMBER,	//数字位
		CHAR_DOT		//小数点位
		
	};

	typedef struct{
		char  ch;	//该处字符
		uint8 type;	//位置类型
	}TNumberChar;

	TNumberChar m_NumberChar[MAX_CHARNUMBER];
	uint8       m_NumberCharCur;		//聚焦点

	enum{
		EVENT_REDRAW,	//控件重画
		EVENT_DRAWRECT	//重刷修改
	};
protected:
	uint8  m_bEditable;             // 是否可编辑
};

///////////////////////////////////////////////////////////////
//	类    名 : TEditBoxEx
//	基    类 : TControlBase
//	描    述 : 带显示范围、单位、名称的编辑框，针对本装置单个定值显示和操作
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : 
//	时    间 : 
//	备    注 : 
///////////////////////////////////////////////////////////////
class TEditBoxEx : public TEditBox  
{
public:
	TEditBoxEx();
	virtual ~TEditBoxEx();

	virtual void Create(const LCDRECT& m_block, int32 nMax, int32 nMin, uint8 point, int32 nValue, uint8 bEditable = TRUE, uint16 nCaptionID=ID_STRING_NONE, const char* pUnit=NULL);
	virtual void Create(const LCDRECT& m_block, const TSEnum *pSEnum, int32 nValue, uint8 bEditable = TRUE, uint16 nCaptionID=ID_STRING_NONE);
	
	void            SetShowToolTip(uint8 bShow){m_bShowToolTip=bShow;};
	void            SetShowCaption(uint8 bShow){m_bShowCaption=bShow;};
	void            SetShowUnit(uint8 bShow){m_bShowUnit=bShow;};

	virtual void    OnMessage	(uint32 msg, uint32 param);
	virtual void    OnKeyDown	(uint16 keyCode);
	
protected:
	void    DispTooltip(uint8 x, uint8 y);
	void    DispCaption(uint8 x, uint8 y, uint16 nCaptionID);
	void    DispUnit(uint8 x, uint8 y, const char *pUnit);
private:
    uint8    m_bShowToolTip;
	uint8    m_bShowCaption;
	uint8    m_bShowUnit;
	uint16   m_nCaptionID;
	const char  *m_pUint;
};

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
// 消息框样式
enum{
	LCD_MB_NONE   = 0,    // 无
	LCD_MB_YESNO  = 1,    // 有YES NO按键
	LCD_MB_OK     = 2,    // 有确认按键
		
	LCD_MB_INFO   = 4,    // 有信息图标
	LCD_MB_WARN   = 8,    // 有告警图标
		
	LCD_MB_DSP    = 16    // 仅有描述信息，居中显示，每行不超过7个汉字
		
};


class TMessageBox : public TControlBase  
{
public:
	TMessageBox();
	virtual ~TMessageBox();
	
	void ShowMessage(const char  sstring[], uint8 mode=LCD_MB_NONE);
	void ShowMessage(uint16  nID, uint8 mode=LCD_MB_NONE);
	void HideMessage();
protected:

protected:
	static TLcdBuffer m_LcdSave;
};

/************************************************************************/
//  几个元件位置定义
/************************************************************************/
extern const LCDRECT LCD_RECT_MENU;	//菜单位置
extern const LCDRECT LCD_RECT_VARBAR;//滚动条位置
extern const LCDRECT LCD_RECT_NUMEDIT;		//数字编辑框位置
extern const LCDRECT LCD_RECT_ENUMEDIT;		//枚举编辑框位置

extern const LCDPOINT LCD_POINT_EDIT_TOOLTIP;		//定义编辑框提示信息位置
extern const LCDPOINT LCD_POINT_EDIT_UNIT;			//定义编辑框单位信息位置
extern const LCDPOINT LCD_POINT_EDIT_CAPTION;		//定义编辑框标题信息位置

/************************************************************************/
// 消息显示输出
/************************************************************************/
void ShowMessageBox(const char * sstring, uint8 mode);
void ShowMessageBox(uint16  nID, uint8 mode);

// 根据枚举ID查找枚举变量名
uint16 EnumFind(TSEnum * pSEnum, uint16 nValue);

#endif //_DISP_CPU
#endif
