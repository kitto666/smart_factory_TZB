#ifndef _HMICONST_H
#define _HMICONST_H
#ifdef _DISP_CPU

/************************************************************************\
* 界面常量定义
\************************************************************************/
#define PWDEFAULT 0000    //用户密码
#define SUPERPW   1111    //超级密码

enum
{
	ID_USERPW,            //用户密码
	ID_SUPERPW            //超级密码
};


enum tagMENUID                 //界面ID号
{
	ID_WINDOW_NULL=0,			//无定义窗口ID号 
	//一般画面
//	ID_START_WINDOW,			//启动画面	             静态画面	
	ID_PASSWORD,                //密码输入窗口           密码输入窗口
	ID_MODALDIALOG,             //信息显示对话框
    ID_DEFAULTSCREEN1,          //默认显示界面1          循环显示
	ID_REPORTAUTO,				//报告自动弹出对话框
	//主菜单
	ID_DESKTOP,                //主菜单＋                桌面样式
    ID_MAIN,                   //主菜单＋                菜单画面
    ID_CONTROL,                //控制显示                动态画面
	ID_STATUS,		           //测量显示＋              菜单画面
	ID_REPORT,		           //报告显示＋              菜单画面
	ID_PRTSET,			       //定值设置＋              菜单画面
	ID_REPORTCLR,	           //报告清除＋              菜单画面
	ID_SYSINFO,		           //系统信息                静态画面
	ID_SYSSET,		           //系统设置＋              菜单画面
	ID_DEVICEDEBUG,            //装置调试＋              菜单画面
	ID_OTHER,                  //其他设置＋              菜单画面

	//测量显示子菜单
	ID_MEASDISP,				//多个测量量显示		 动态画面
	
	//报告显示子菜单
	ID_REP_CUR_ABNORMAL,       //当前异常报告            静态画面
	ID_REP_ACT,		           //动作报告	             静态画面
	ID_REP_YX,		           //开入报告                静态画面
	ID_REP_ABNORMAL,	       //异常报告		         静态画面
	ID_REP_RUN,		           //运行报告	             静态画面
	ID_REP_CONTROL,            //控制报告                静态画面
	ID_REP_STAT,               //统计报告                静态画面
	ID_REP_START,              //启停报告                静态画面
	
	//定值操作界面
	ID_DEVSETTING_OP,          //工程选配定值            定值显示\修改画面
	
    //系统设置子菜单 
	ID_SYSSET_PWVALUE,          //用户密码               定值显示\修改画面
	ID_SYSSET_CLOCK,            //时钟设置               定值显示\修改画面	

    //装置调试
	ID_DEVICEDEBUG_PGAIM_AUTO, //精度系数自动调整
	ID_DEVICEDEBUG_PGAIN,	   //保护精度系数	         工程调试定值显示\修改画面
	ID_DEVICEDEBUG_MGAIN,	   //测量精度系数	         工程调试定值显示\修改画面
    ID_DEVICEDEBUG_GENSOE,     //生成SOE
	ID_DEVICEDEBUG_DICHECK,    //开入检查
	ID_DEVICEDEBUG_DOCHECK,    //开出检查
	ID_DEVICEDEBUG_AOCHECK,    //4～20mA输出
	ID_DEVICEDEBUG_COMMMONITOR,//端口监视
	ID_DEVICEMODEL,            //工程配置＋              
	
	//其他设置
	ID_OTHER_ENERGY,           //电能设置
	ID_OTHER_STAT,             //统计信息设置
    ID_OTHER_SCREEN_CONFIG,    //界面设置
    ID_OTHER_DISP_RESET,       //系统重新启动

	//工程配置子菜单
	ID_DEVMODL_DI,	           //开入预定义              工程配置定值显示\修改画面
	ID_DEVMODL_DO,	           //开出预定义              工程配置定值显示\修改画面
	ID_DEVMODL_INIEEPROM,      //恢复出厂设置
    ID_DEVMODL_TRACE,          //显示调试报告

	ID_TEST_SCREEN,            //控件测试窗口
	
	/*定义最大屏幕数*/
	MAXSCREEN
};

//消息定义
enum tagMessageDefine
{
	LCD_WM_INI=10,                 //初始化
	LCD_WM_REFRASH,                //画面重新刷新 
	LCD_WM_TIMER,                  //定时器消息
	LCD_WM_PASSWORD_RETURN,        //密码输入返回
	LCD_WM_PASSWORD_VALID,         //密码输入正确
	LCD_WM_PASSWORD_INVALID,       //密码输入不正确
		
	//键盘消息
	LCD_WM_KEYDOWN,     
		
	LCD_WM_SPECIAL_EVENT=100    //特殊消息。具体含义由各个画面定义 
};

//Notify消息定义
enum tagNotify{
	LCD_NF_MSGBOX_ENTER,		//消息框确认
	LCD_NF_MSGBOX_ESC,			//消息框取消
	LCD_NF_EDTBOX_ENTER,		//编辑框确认
	LCD_NF_EDTBOX_ESC,			//编辑框取消
	LCD_NF_EDTBOX_CHANGED,		//值发生变化
	LCD_NF_PASSWORD_OK,			//密码输入正确
	LCD_NF_PASSWORD_ERR,		//密码输入错误
	LCD_NF_PASSWORD_ABORT		//密码输入放弃	
};

#endif	//_DISP_CPU
#endif

/* End of HMIConst.h ----------------------------------------------------------------------------------------*/


