#include "MainInc.h"
#include "DispInc.h"
#include "HMITypesEx.h"

#ifdef _DISP_CPU

/////////////////////////////////////////////////////////////////////////////
// TScreenEdit		提供编辑功能，消息框显示功能的窗口

TScreenEdit::TScreenEdit(uint8 FatherID,uint8 CurrentID,uint16 nScreenName):
	TScreenBase(FatherID, CurrentID, nScreenName)
{
	m_nState=STATE_NORMAL;
}

TScreenEdit::~TScreenEdit()
{

}

void  TScreenEdit::OnInit(void)
{
	TScreenBase::OnInit();
	
	//初始化时为正常态
	m_nState=STATE_NORMAL;

	//编辑框的创建...  在派生类中完成
	// TEditBoxEx& edt=GetEditBox(); 
	// edt.Create(...)
}

void TScreenEdit::OnDestory(void)
{
	//状态返回正常态
	m_nState=STATE_NORMAL;
	
	//窗口销毁
	m_messageBox.Destroy();
	m_EditBox.Destroy();
	TScreenBase::OnDestory();	//父类的销毁处理
}

void TScreenEdit::OnKeyDown(uint16 keyCode)
{
	if(m_nState & STATE_MSG)
	{
		//消息框状态
		m_messageBox.OnKeyDown(keyCode);
		
		if(keyCode==KEY_ENTER || keyCode==KEY_ESC)
		{
			//退出消息框
			m_messageBox.HideMessage();
			if(keyCode==KEY_ENTER)
			{
				OnNotify(LCD_NF_MSGBOX_ENTER);
			}
			else
			{
				OnNotify(LCD_NF_MSGBOX_ESC);
			}
			
			//清除消息状态
			ClrState(STATE_MSG);
		}
	}
	else if(m_nState & STATE_EDIT)
	{
		//编辑框状态
		m_EditBox.OnKeyDown(keyCode);
		if(keyCode==KEY_ENTER)
		{
			OnNotify(LCD_NF_EDTBOX_ENTER);
		}
		else if(keyCode==KEY_ESC)
		{
			OnNotify(LCD_NF_EDTBOX_ESC);
		}
		else
		{
			OnNotify(LCD_NF_EDTBOX_CHANGED);
		}
	}

	TScreenBase::OnKeyDown(keyCode);
}

void TScreenEdit::OnMessage(uint32 msg, uint32 param)
{
	if(m_nState & STATE_MSG)
	{
		//消息框状态
		m_messageBox.OnMessage(msg, param);
	}
	else if(m_nState & STATE_EDIT)
	{
		//编辑框状态
		m_EditBox.OnMessage(msg, param);
	}	
	TScreenBase::OnMessage(msg,param);
}

void TScreenEdit::OnNotify(uint32 )
{

}

void TScreenEdit::ShowMessage(const char  sstring[], uint8 mode)
{
	SetState(STATE_MSG);
	m_messageBox.ShowMessage(sstring, mode);
}

void TScreenEdit::ShowMessage(uint16  nID, uint8 mode)
{
	SetState(STATE_MSG);
	m_messageBox.ShowMessage(nID, mode);
}

void TScreenEdit::EnableEdit(uint8 bEdit)
{
	if(bEdit)
	{
		SetState(STATE_EDIT);
	}
	else
	{
		ClrState(STATE_EDIT);
	}

	m_EditBox.SetEditable(bEdit);
}

/////////////////////////////////////////////////////////////////////////////
// TPassScreen		提供密码输入功能的对话框

TPassScreen::TPassScreen():TScreenEdit(ID_PASSWORD, ID_PASSWORD, ID_STRING_PASSWORD)
{
	m_bReturn=PASS_ABORT;
}

TPassScreen::~TPassScreen()
{
	
}

void TPassScreen::OnInit(void)
{
	TScreenBase::OnInit();
	
	m_bReturn=PASS_ABORT;

	const TSettingDefine * pDef=FindSettingDefine(SysCfgDefine, NUM_SYSCFGS, ID_SYS_PASSWORD);
	const TSNumber * pSNumber=(const TSNumber *)(pDef->pts);

	L_ASSERT(pDef!=NULL);
	
	TEditBoxEx& edt=GetEditBox();
	
	//创建编辑框
	//编辑框的位置与前面定义的一些位置一致
	edt.Create(LCD_RECT_NUMEDIT, pSNumber->max, pSNumber->min, pSNumber->point, 0,FALSE, ID_STRING_SYSSET_PWVALUE);

	EnableEdit(TRUE);
}

void TPassScreen::OnNotify(uint32 nf)
{
	switch(nf) {
	case LCD_NF_EDTBOX_ENTER:		//密码输入完成
		{
			TEditBoxEx& edt=GetEditBox();
			int32 nValue;
			if(edt.GetValue(nValue) && (nValue==GetSysCfgValue(ID_SYS_PASSWORD) || nValue == SUPERPW))
			{
				m_bReturn=PASS_OK;

				// 密码输入类型
				if(nValue==SUPERPW)
					m_nPwType = ID_SUPERPW;
				else
					m_nPwType = ID_USERPW ;

				// 通知父窗口进行通知消息响应
				SetActiveWinID(m_FatherID);
				theScreenLib.GetScreenPtr(m_FatherID)->OnNotify(LCD_NF_PASSWORD_OK);
			}
			else
			{
				m_bReturn=PASS_ERR;

				ShowMessage(ID_STRING_ERR_PASSWORD);
				ClrState(STATE_MSG);// 清显示信息状况
				 // 通知父窗口进行通知消息响应
				SetActiveWinID(m_FatherID);
				theScreenLib.GetScreenPtr(m_FatherID)->OnNotify(LCD_NF_PASSWORD_ERR);
			}
		}
		break;
	case LCD_NF_EDTBOX_ESC:
		{
			m_bReturn=PASS_ABORT;

			// 通知父窗口进行通知消息响应
			SetActiveWinID(m_FatherID);
			theScreenLib.GetScreenPtr(m_FatherID)->OnNotify(LCD_NF_PASSWORD_ABORT);
		}
		break;
	}
}


/////////////////////////////////////////////////////////////////////////////
// TModalDlg  模式对话框类

TModalDlg::TModalDlg():TScreenEdit(ID_MODALDIALOG, ID_MODALDIALOG, ID_STRING_NONE)
{
}

TModalDlg::~TModalDlg()
{
}

void TModalDlg::OnInit(void)
{
	TScreenBase::OnInit();
	
}

void TModalDlg::OnNotify(uint32 nf)
{
	switch(nf) {
	case LCD_NF_MSGBOX_ENTER:		//消息框确认
		{
			// 通知父窗口进行通知消息响应
			m_messageBox.HideMessage();
			SetActiveWinID(m_FatherID);
			theScreenLib.GetScreenPtr(m_FatherID)->OnNotify(LCD_NF_MSGBOX_ENTER);	
		}
		break;
	case LCD_NF_MSGBOX_ESC:         //消息框取消
		{		
			// 通知父窗口进行通知消息响应
			m_messageBox.HideMessage();
			SetActiveWinID(m_FatherID);
			theScreenLib.GetScreenPtr(m_FatherID)->OnNotify(LCD_NF_MSGBOX_ESC);
		}
		break;
	}
}



#endif //_DISP_CPU
