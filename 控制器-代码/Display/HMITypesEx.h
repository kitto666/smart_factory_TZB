#ifndef _HMITYPES_EX_H
#define _HMITYPES_EX_H
#ifdef _DISP_CPU

/////////////////////////////////////////////////////////////////////////////
// TScreenEdit		提供编辑功能，消息框显示功能的窗口


class TScreenEdit : public TScreenBase 
{
	//允许窗口管理类来管理各个界面
	friend class TScreenManage;
public:
	// Construction / destruction:
	TScreenEdit(uint8 FatherID,uint8 CurrentID,uint16 nScreenName);
	virtual ~TScreenEdit();

public:
	TEditBoxEx& GetEditBox(){return m_EditBox;}
	TMessageBox& GetMessageBox(){return m_messageBox;}
	
	//显示消息
	void ShowMessage(const char  sstring[], uint8 mode=LCD_MB_NONE);
	void ShowMessage(uint16  nID, uint8 mode=LCD_MB_NONE);
	
	void EnableEdit(uint8 bEdit);

protected:
    //按键处理虚函数
	virtual void    OnKeyDown(uint16 keyCode);
	//消息处理虚函数
	virtual void    OnMessage(uint32 msg, uint32 param);
	//初始化窗口
	virtual void    OnInit(void);
	//退出时处理
	virtual void	OnDestory(void);
	//通知消息处理
	virtual void	OnNotify(uint32 nf);

	void	SetState(uint16 nState){m_nState |=nState;}
	void	ClrState(uint16 nState){m_nState &= ~nState ;}

protected:	
	/* 内部控件 */
	TEditBoxEx       m_EditBox;
    TMessageBox      m_messageBox;
	
	/* 内部状态 */
	enum{
		STATE_NORMAL	=0x00,		//正常状态
		STATE_EDIT		=0x01,		//正在编辑态
		STATE_MSG		=0x02,		//正在弹出消息框状态
		STATE_PASS		=0x04		//正在输入密码状态
	};
	uint16 m_nState;
};

/////////////////////////////////////////////////////////////////////////////
// TPassScreen		提供密码输入功能的对话框
// 使用方法1:
// 1.  在需要探出密码框的地方用 LCDSwitchScreen(ID_PASSWORD);
// 2.  在使用上函数的类中编写OnNotify函数处理LCD_NF_PASSWORD_OK LCD_NF_PASSWORD_ERR LCD_NF_PASSWORD_ABORT消息
// 3.  使用方法见TScreenDeviceDebug类

class TPassScreen : public TScreenEdit
{
public:
	// Construction / destruction:
	TPassScreen();
	virtual ~TPassScreen();
	
public:
	enum{
		PASS_ABORT,		//放弃
		PASS_OK,		//密码正确
		PASS_ERR		//密码错误
	};
	//密码输入框返回值
	uint8 GetReturn(void) const {return m_bReturn;}
    //密码输入类型
    uint8 GetInputPwType(void)const{return m_nPwType;}
protected:
	//初始化窗口
	virtual void    OnInit(void);
	//通知消息处理
	virtual void	OnNotify(uint32 nf);
	
private:
	uint8 m_bReturn;
	uint8 m_nPwType;
};

// 得到密码输入框输入密码的类型
#define  GetPassWordType(ingore) \
((TPassScreen*)theScreenLib.GetScreenPtr(ID_PASSWORD))->GetInputPwType()


/////////////////////////////////////////////////////////////////////////////
// TModalDlg  提供一般模式对话框功能
// 使用方法:
// 1. 在需要探出模式对话框的地方使用AfxMessageBox1 AfxMessageBox2 探出对话框
// 2. 在使用上函数的类中编写OnNotify函数处理LCD_NF_MSGBOX_ENTER LCD_NF_MSGBOX_ESC消息 只是显示信息框时可以不响应
// 3.

class TModalDlg : public TScreenEdit
{
public:
	// Construction / destruction:
	TModalDlg();
	virtual ~TModalDlg();
	
protected:
	//初始化窗口
	virtual void    OnInit(void);
	//通知消息处理
	virtual void	OnNotify(uint32 nf);
};

#define AfxMessageBox(str, mode)\
	LCDSwitchScreen(ID_MODALDIALOG);\
((TModalDlg*)theScreenLib.GetScreenPtr(ID_MODALDIALOG))->ShowMessage(str,mode);


#endif //_DISP_CPU
#endif

