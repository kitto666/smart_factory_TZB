#include "MainInc.h"
#include "DispInc.h"
#include  "winlib.h"
//窗口的实现
//#include "_Branding.h"
#include "_sysinfo.h"
#include "_defaultscreen.h"
#include "_mainmenu.h"
#include "_measmenu.h"
#include "_protectMenu.h"
#include "_reportmenu.h"
#include "_sysconfig.h"
#include "_otherConfig.h"
#include "_reportclrMenu.h"
#include "_deviceDebug.h"
#include "_deviceMode.h"


#ifdef _DISP_CPU

// 要用到的窗口对象
//static TScreenBranding       branding;       // 版本声明画面
static TScreenSysInfo        sysInfo;        // 系统信息画面
static TPassScreen			 password;	     //	密码输入对话框
static TModalDlg             modalDlg;       // 用于模式对话框的直接显示功能 直接使用AfxMessageBox1函数
static TDefaultScreen        defaultScreen;  // 默认显示界面
static TReportAutoScreen     rptAuto;		 // 报告自动弹出
static TScreenMainMenu       mainMenu;       // 主菜单
static TScreenMeasMenu       measMenu;       // 测量显示菜单 
static TScreenReportMenu     rptMenu;        // 报告显示菜单
static TScreenProtectMenu    prtMenu;        // 定值设置菜单及操作界面 
static TScreenSysConfig      syscfg;         // 系统配置菜单
static TScreenOtherConfig    othercfg;       // 其他配置菜单
static TScreenReportClrMenu  rptClrMenu;     // 报告清除菜单
static TScreenDeviceDebug    devDbg;         // 装置调试
static TScreenDeviceMenu     devMode;        // 工程配置菜单


// 测量显示子菜单
static TScreenMeasDisp		measdisp;

// 报告子菜单
static TRPT_CURRENT_ABNOL    rpt_curabnormal;  // 当前异常报告显示画面
static TRPT_ACT              rpt_act;          // 动作报告显示画面
static TRPT_DI               rpt_di;           // 开入报告显示画面
static TRPT_ABNORMAL         rpt_abnormal;     // 异常报告显示画面
static TRPT_RUN              rpt_run;          // 运行报告报告显示画面
static TRPT_CONTROL          rpt_control;      // 控制报告显示画面
static TRPT_STATICIS         rpt_staticis;     // 统计报告显示画面
static TRPT_STARTUP          rpt_startUp;      // 启动报告显示画面

// 装置调试子菜单
static TPRECISION_AUTO       dbg_precisionAuto;// 精度系数自动调整
static TPRECISION_OP         devDbg_prt (ID_DEVICEDEBUG,ID_DEVICEDEBUG_PGAIN,ID_STRING_DEVICEMODEL_PROTPRECIS,ID_PRECISION_PROT);   // 保护精度系数手动调整
static TPRECISION_OP         devDbg_meas(ID_DEVICEDEBUG,ID_DEVICEDEBUG_MGAIN,ID_STRING_DEVICEMODEL_MEASPRECIS,ID_PRECISION_MEAS);   // 测量精度系数手动调整
static TDEBUG_GENSOE         dbg_genSOE;       // 生成SOE
static TDEBUG_DOCHECK        dbg_doCheck;      // 开出检查
static TDEBUG_DICHECK        dbg_diCheck;      // 开入检查
static TDEBUG_AOCHECK        dbg_aoCheck;      // 4~20ma输出检查
static TDEBUG_COMMMONITOR    dbg_commMonitor;  // 端口监视

// 系统设置子菜单
static TSYSCFG_PW            sys_pw;              // 用户密码
static TClockConfig          sys_timeCfg;       // 时钟设置

// 工程选配子菜单
static TSETTING_DEVMODE      devMode_devCfg;   // 工程选配
static TDiDoConfig           devMode_di(ID_DEVICEMODEL, ID_DEVMODL_DI, ID_STRING_DEVICEMODEL_DI, SCREEN_DI); // 开入预定义
static TDiDoConfig           devMode_do(ID_DEVICEMODEL, ID_DEVMODL_DO, ID_STRING_DEVICEMODEL_DI, SCREEN_DO); // 开出预定义
static TInitEEprom           devMode_IniEEprom;// 恢复出厂设置
static TRPT_TRACE            devMode_trace;    // 调试信息

// 其他设置菜单
static TOther_EgyCfg         other_EgyCfg;     // 电能设置菜单
static TOther_StatCfg        other_statCfg;    // 统计信息设置
static TOther_RESET          other_reset;      // 系统重启

TScreenBase * const screens[]={
//	&branding,				//启动画面
	&sysInfo,               //系统信息画面
	&password,				//密码输入对话框
	&modalDlg,              //模式对话框
    &defaultScreen,         //默认显示界面
	&rptAuto,				//报告自动弹出
    &mainMenu,              //主菜单
	&measMenu,              //测量显示菜单
	&rptMenu,               //报告显示菜单
	&prtMenu,               //定值设置菜单及操作界面
	&syscfg,                //系统配置菜单
	&othercfg,              //其他配置菜单
	&rptClrMenu,            //报告清除菜单
    &devDbg,                //装置调试
    &devMode,               //工程配置菜单
	
	// 测量子菜单
	&measdisp,

	// 报告子菜单
    &rpt_curabnormal,       //当前异常报告显示画面
	&rpt_act,               //动作报告显示画面      
    &rpt_di,                //开入报告显示画面
    &rpt_abnormal,          //异常报告显示画面
	&rpt_run,               //运行报告报告显示画面
	&rpt_control,           //控制报告显示画面
	&rpt_staticis,          //统计报告显示画面
    &rpt_startUp,           //启动报告显示画面

	// 装置调试子菜单
	&dbg_precisionAuto,     //精度系数自动调整
	&devDbg_prt,            //保护精度系数手动调整
	&devDbg_meas,           //测量精度系数手动调整
	&dbg_genSOE,            //生成SOE
	&dbg_doCheck,           //开出检查
    &dbg_diCheck,           //开入检查
    &dbg_aoCheck,           //4~20ma输出检查
	&dbg_commMonitor,       //端口监视

	// 系统设置子菜单
	&sys_pw,                //用户密码
    &sys_timeCfg,           //时钟设置

	// 工程选配子菜单
	&devMode_devCfg,        //工程选配
	&devMode_di,            //开入预定义
	&devMode_do,            //开出预定义
    &devMode_IniEEprom,     //恢复出厂设置
	&devMode_trace,         //调试信息
	
	// 其他设置菜单
	&other_EgyCfg,          //电能设置菜单
    &other_statCfg,         //统计信息设置
	&other_reset,           //系统重新启动
};


// 建立窗口库
void     SetUpWinLib(void)
{
	//初始化窗口管理
	for (int i=0;i<sizeof(screens)/sizeof(TScreenBase * );i++) {
		theScreenLib.AppendScreen(screens[i]);
	}

	//进入默认画面
    theScreenLib.SwitchScreen(ID_DEFAULTSCREEN1); //ID_START_WINDOW);
	
}

//液晶界面切换函数
void LCDSwitchScreen(uint8 nScreenID)
{
	theScreenLib.SwitchScreen(nScreenID);
}

#endif	//_DISP_CPU

