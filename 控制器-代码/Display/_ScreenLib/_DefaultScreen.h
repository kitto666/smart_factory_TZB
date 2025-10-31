///////////////////////////////////////////////////////////////
//	文 件 名 : _DefaultScreen.h
//	文件功能 : 侧值循环显示界面
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef __CONTROLOP_H
#define __CONTROLOP_H
#ifdef _DISP_CPU


///////////////////////////////////////////////////////////////
//	类    名 : TDefaultScreen
//	基    类 : TScreenBase
//	描    述 : 默认显示界面
//	功    能 : 循环显示测量量及报告状况
//	历史记录 : 
//	使用说明 : 
//	作    者 : 
//	时    间 : 
//	备    注 : 
///////////////////////////////////////////////////////////////
class TDefaultScreen:public TScreenBase
{
public:
	// Construction / destruction:
	TDefaultScreen();
	virtual ~TDefaultScreen();

	//初始化窗口
	virtual void    OnInit(void);
	//退出时处理
	virtual void	OnDestory(void);		
    //按键处理虚函数
	virtual void    OnKeyDown(uint16 keyCode); 
	//消息处理虚函数
	virtual void    OnMessage(uint32 msg, uint32 param);   
	
private:

    //本窗口要使用的各种资源
	uint8           m_bToggle;                 //切换循环显示
	
	int16			m_nCurrentTypeIndex;         //当前显示信号量类型:  SIGNAL_ALL, SIGNAL_DI, SIGNAL_DO
	int16			m_nCurrentMeasIndex;		//当前显示信号量的索引: 只有DO单独显示时需要

	//=====================================
	// yws@20250725: 专门用于只显示信号量而增加的一些成员变量
	//=====================================
	int8     m_nCurrentDI;                 // 当前页面显示DI的序号
	int8     m_nCurrentDO;                //  当前页面显示DO的序号
	int8     m_nCurrentSelection;       //   当前选择的操作类型:   SELECTION_DI, SELECTION_DO

	//TTMenuStruct m_Menu;               //  选择DI/DO的菜单操作

private:
	
	// 循环显示模式时根据循环显示数据类型循环显示
	void LoopDisp   (uint8 bRefash);
};

//报告自动弹出对话框
class TReportAutoScreen:public TScreenBase
{
public:
	// Construction / destruction:
	TReportAutoScreen();
	virtual ~TReportAutoScreen();

	//初始化窗口
	virtual void    OnInit(void);
	//退出时处理
	virtual void	OnDestory(void);		
    //按键处理虚函数
	virtual void    OnKeyDown(uint16 keyCode); 
	//消息处理虚函数
	virtual void    OnMessage(uint32 msg, uint32 param);   
	
private:
	int m_nCurrentReportIndex;		//当前显示的新SOE类型索引
	int m_nCurrentReportSoeType;	//当前SOE类型

private:
	void RefreshCurrent(void);
	void FindNext(void);
	void FindPrev(void);
};

#endif	//_DISP_CPU
#endif

