/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : DataStruct.h
*@Brief    : 项目数据结构头文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     : STM32F207平台项目
*
*=======================================================================*/

#ifndef  _DATASTRUCT_H
#define  _DATASTRUCT_H

/* Include file --------------------------------------------*/
#include "type.h"
#include "config.h"
#include "CompanyInfo.h"

/* 调试定义 ------------------------------------------------*/
//#define DEBUG
//#define DEBUG_ADC
//#define DEBUG_RTC
//#define DEBUG_USART
#define DEBUG_LCD
//#define DEBUG_I2C
//#define DEBUG_WATCHDOG
//#define DEBUG_FREQUENCY



//#define DEBUG_USING_USART1      // 调试信息发送使用usart1
//#define DEBUG_USING_USART3      // 调试信息发送使用usart3

#ifdef  DEBUG_USING_USART1
#define  USART_SEND_STRING     usart1_send_string
#endif

#ifdef  DEBUG_USING_USART3
#define  USART_SEND_STRING     usart3_send_string
#endif



/*与某种装置类型相关的宏定义---------------------------------------------------------------------------------------*/
#ifndef GY_862APT	   // PT并列保护装置
#define GY_862APT
/** 选项配置 **/
#define HAVE_PROTECT		//定义有保护动能
//#define CONTROL_OBJECT_ONE	//控制对象为1个,如果控制对象有两个，则这个表示第一个控制对象
//#define CONTROL_OBJECT_TWO    // 如果有第二个控制对象，则定义该宏

//#define HAVE_RATEI		                 //是否有额定电流
//#define HAVE_ENERGY                    // 如果装置具有计算电能和功率，则定义此宏
//#define HAVE_ENERGY_PULSE       // 如果装置具有电能脉冲，则定义此宏
//#define HAVE_REMOTE_CTRL         // 如果装置具有遥控功能，则定义此宏
#endif

//=================================================
//如果装置信息显示装置的中文名，则定义此宏
#define SYSTEM_NAME_ZW        //显示装置的中文名

//=========================================================
// 装置保护功能配置宏定义
//#define  HAVE_PROT_DI_I           // 如果有开入1保护功能，则定义此宏
//#define  HAVE_PROT_DI_II         // 如果有开入2保护功能，则定义此宏
//#define  HAVE_PROT_DI_III         // 如果有开入2保护功能，则定义此宏
//#define  HAVE_CTRL_BREAK_I    // 如果有控制回路断线1保护功能，则定义此宏
//#define  HAVE_CTRL_BREAK_II  // 如果有控制回路断线2保护功能，则定义此宏



/* 软件版本号 ---------------------------------------------------------------------------------------------------*/
extern const unsigned char  main_soft_data[];
extern const unsigned char  main_soft_time[];

#define MAX_VERSIONCHAR	        16		//版本字符串长
//主CPU软件版本
extern	const char main_soft_ver[MAX_VERSIONCHAR];


//===================================================================
// 传送带控制用的数据结构
//===================================================================
typedef  struct{
      uint8    beforeCheckInDIStatus;     // 前一次DI状态
      uint8    currentCheckInDIStatus;    //  当前DI状态

      uint8    beforeCheckOutDIStatus;     
	 uint8   currentCheckOutDIStatus;
	 uint8   currentProductionNum;               // 当前传送带上物品数量

	 uint8   GrabCMDStatus;    // 检测物品状态,1---指令发送，0---无物品

	 uint8   convoyer_before_status;   // 传送带前一次状态
}TagCtrlLogic;



/* DateTime 结构定义 --------------------------------------------------------------------------------------------*/
#ifndef _DATE_TIME
#define _DATE_TIME
/*---------------------------------------------------------
 *	日期时间，精确到毫秒
 *	年的表示方式为两位，比如2007年，就表示为y=7
 *---------------------------------------------------------*/
typedef struct {
	uint8 y;	//年
	uint8 mon;	//月
	uint8 d;	//日
	uint8 h;	//时
	uint8 min;	//分
	uint8 s;	//秒
	uint16 ms;	//毫秒
}TDateTime;
#endif

/*定值定义 -----------------------------------------------------------------------------------------------------*/
/*定值存储结构 --------------------------------------------*/
typedef struct{	
    // 传送带控制方式
    uint16  ConveyorCtrl_Mode;                           // 传送带控制方式: 自动和手动
    uint16  Conveyor_ProductionNum;                   // 传送带上允许的最大物品数量
    //一段母线过压保护
    uint16 MLine_UOver_I_U;                             // 电压定值
    uint16 MLine_UOver_I_T;                             // 时间定值
	uint16 MLine_UOver_I_Mode;                          // 动作方式
	//一段母线失压保护(PT失压保护)
	uint16 MLine_ULess_I_U;                             // 电压定值
	uint16 MLine_ULess_I_T;                             // 时间定值
	uint16 MLine_ULess_I_Mode;                          // 动作方式
	//一段母线接地告警
	uint16 MLine_Earthing_I_U0;							// 母线接地零序电压定值
	uint16 MLine_Earthing_I_T;							// 时间定值
	uint16 MLine_Earthing_I_Mode;						// 动作方式
	//一段母线断线告警(PT断线)
	uint16 MLine_PTDX_I_U;                  			// PT断线电压定值
	uint16 MLine_PTDX_I_T;                  			//PTDX时间整定值
	uint16 MLine_PTDX_I_Mode;               			//动作方式(投信/退出)
	//一段母线控制回路断线
#ifdef  HAVE_CTRL_BREAK_I
	uint16 MLine_KZHLCut_I_T;							//动作时间
	uint16 MLine_KZHLCut_I_Mode;						//动作方式
#endif
	//二段母线过压保护
    uint16 MLine_UOver_II_U;                             // 电压定值
    uint16 MLine_UOver_II_T;                             // 时间定值
	uint16 MLine_UOver_II_Mode;                          // 动作方式
	//二段母线失压保护
	uint16 MLine_ULess_II_U;							// 电压定值
	uint16 MLine_ULess_II_T;							// 时间定值
	uint16 MLine_ULess_II_Mode;							// 动作方式
	//二段母线接地告警
	uint16 MLine_Earthing_II_U0;						// 母线接地零序电压定值
	uint16 MLine_Earthing_II_T;							// 时间定值
	uint16 MLine_Earthing_II_Mode;						// 动作方式
	//二段母线断线告警(PT断线)
	uint16 MLine_PTDX_II_U;								//PT断线电压定值
	uint16 MLine_PTDX_II_T;								//PTDX时间整定值
	uint16 MLine_PTDX_II_Mode;							//动作方式(投信/退出)
	//二段母线控制回路断线
#ifdef  HAVE_CTRL_BREAK_II
	uint16 MLine_KZHLCut_II_T;							//动作时间
	uint16 MLine_KZHLCut_II_Mode;						//动作方式
#endif
#ifdef HAVE_DI_I_PROT	
	//开关量1保护
	uint16 DI_Prot_I_T;									//开关量1保护时间
	uint16 DI_Prot_I_Mode;								//开关量1保护动作方式
#endif
#ifdef HAVE_DI_II_PROT
	//开关量2保护
	uint16 DI_Prot_II_T;								//开关量2保护时间
	uint16 DI_Prot_II_Mode;								//开关量2保护动作方式
#endif
#ifdef HAVE_DI_III_PROT
	//开关量3保护
	uint16 DI_Prot_III_T;								//开关量3保护时间
	uint16 DI_Prot_III_Mode;							//开关量3保护动作方式
#endif
   uint16 PT_Pair_U;                               // PT并列电压定值
	uint16 PT_Pair_T;								// PT并列动作时间
	uint16 PT_Pair_Mode;							// 动作方式
//SDPT并列
	uint16 PT_SDPair_Mode;							// 动作方式
//SDPT解列
//	uint16 PT_Split_T;								// PT并列动作时间
//	uint16 PT_Split_Mode;							// 动作方式



/**其他配置**/

#ifdef HAVE_RATEI
	uint16 RatedI;                           //定值基准电流
#endif                                 
	uint16 SwitchOverTime;			//开关合跳超时时间
}S_Settings;//装置定值 58个

#define NUM_SETTINGS sizeof(S_Settings)/sizeof(uint16)    // 定值相数
typedef union{
	uint16 Arr[NUM_SETTINGS];
	S_Settings Stu;
}TSettings;

    
/*-------------------------------------------------------------- 
 * 各定值所对应的ID，主要用于标识各定值，在显示、通讯和保护逻辑中用于检索某个定值
 * 需要与S_Settings中定值的序号保持一致
 *--------------------------------------------------------------*/
enum{
     // 传送带控制方式
     ID_SET_CONVEYOR_CTRL_MODE,                            // 传送带控制方式
     ID_SET_CONVEYOR_PRODUCTION_NUM,                // 传送带上允许的最大物品数量
     //一段母线过压告警
	ID_SET_MLINE_UOVER_I_U,							// 电压定值
	ID_SET_MLINE_UOVER_I_T,							// 时间定值
	ID_SET_MLINE_UOVER_I_MODE,						// 动作方式
	//一段母线失压告警(PT断线)
	ID_SET_MLINE_ULESS_I_U,							// 电压定值
	ID_SET_MLINE_ULESS_I_T,							// 时间定值
	ID_SET_MLINE_ULESS_I_MODE,						// 动作方式
	//一段母线接地告警
	ID_SET_MLINE_EARTHING_I_U0,						// 母线接地零序电压定值
	ID_SET_MLINE_EARTHING_I_T,						// 时间定值
	ID_SET_MLINE_EARTHING_I_MODE,					// 动作方式
	//一段母线断线告警
	ID_SET_MLINE_PTDX_I_U,                  		// PT断线电压定值
	ID_SET_MLINE_PTDX_I_T,                  		//PTDX时间整定值
	ID_SET_MLINE_PTDX_I_MODE,               		//动作方式(投信/退出)
	//一段母线控制回路断线
#ifdef  HAVE_CTRL_BREAK_I
	ID_SET_MLINE_KZHLCUT_I_T,						//动作时间
	ID_SET_MLINE_KZHLCUT_I_MODE,					//动作方式
#endif
	//二段母线过压告警
	ID_SET_MLINE_UOVER_II_U,							// 电压定值
	ID_SET_MLINE_UOVER_II_T,							// 时间定值
	ID_SET_MLINE_UOVER_II_MODE,						// 动作方式
	//二段母线失压保护(PT断线)
	ID_SET_MLINE_ULESS_II_U,						// 电压定值
	ID_SET_MLINE_ULESS_II_T,						// 时间定值
	ID_SET_MLINE_ULESS_II_MODE,						// 动作方式
	//二段母线接地告警
	ID_SET_MLINE_EARTHING_II_U0,					// 母线接地零序电压定值
	ID_SET_MLINE_EARTHING_II_T,						// 时间定值
	ID_SET_MLINE_EARTHING_II_MODE,					// 动作方式
	//二段母线断线告警
	ID_SET_MLINE_PTDX_II_U,                  		// PT断线电压定值
	ID_SET_MLINE_PTDX_II_T,                  		//PTDX时间整定值
	ID_SET_MLINE_PTDX_II_MODE,               		//动作方式(投信/退出)
	//二段母线控制回路断线
#ifdef HAVE_CTRL_BREAK_II
	ID_SET_MLINE_KZHLCUT_II_T,						//动作时间
	ID_SET_MLINE_KZHLCUT_II_MODE,					//动作方式
#endif
#ifdef HAVE_DI_I_PROT
	//开关量1保护
	ID_SET_DI_PROT_I_T,                     //开关量1保护时间
	ID_SET_DI_PROT_I_MODE,                  //开关量1保护动作方式
#endif
#ifdef HAVE_DI_II_PROT
	//开关量2保护
	ID_SET_DI_PROT_II_T,                    //开关量2保护时间
	ID_SET_DI_PROT_II_MODE,                 //开关量2保护动作方式
#endif
#ifdef HAVE_DI_III_PROT
	//开关量3保护
	ID_SET_DI_PROT_III_T,                   //开关量3保护时间
	ID_SET_DI_PROT_III_MODE,                //开关量3保护动作方式
#endif
  ID_SET_PT_PAIR_U,                          // 电压定值
	ID_SET_PT_PAIR_T,
	ID_SET_PT_PAIR_MODE,

//SDPT并列
	ID_SET_PT_SDPAIR_MODE,
//PT解列
//	ID_SET_PT_SPLIT_T,
//	ID_SET_PT_SPLIT_MODE,

//通用定值
#ifdef HAVE_RATEI
	ID_SET_RATEDI,							//线路额定电流
#endif
	ID_SET_SWITCHOVERTIME					//开关合跳超时
};

/* 保护类型ID定义 ------------------------------------------------------*/
enum{
	ID_SET_PROTTYPE				=0x60,			//第一个保护
	ID_SET_CONVEYOR_CTRL        = 0X60,          // 传送带控制方式
	ID_SET_MLINE_UOVER_I_CUT = 0X61,     // 一段母线过压
	ID_SET_MLINE_ULESS_I_CUT,		         //一段PT失压告警
	ID_SET_MLINE_EARTHING_I_CUT,				//一段母线接地告警
	ID_SET_MLINE_PTDX_I_CUT,					//一段PT断线告警
#ifdef  HAVE_CTRL_BREAK_I
	ID_SET_MLINE_KZHL_I_CUT,					//一段母线控制回路断线告警
#endif
	ID_SET_MLINE_UOVER_II_CUT,                  // 二段母线过压
	ID_SET_MLINE_ULESS_II_CUT,					//二段PT失压告警
	ID_SET_MLINE_EARTHING_II_CUT,				//二段母线接地告警
	ID_SET_MLINE_PTDX_II_CUT,					//二段PT断线告警
#ifdef HAVE_CTRL_BREAK_II
	ID_SET_MLINE_KZHL_II_CUT,					//二段母线控制回路断线告警
#endif
#ifdef HAVE_DI_I_PROT
	ID_SET_DI_PROT_I,							//开关量1保护
#endif
#ifdef HAVE_DI_II_PROT
	ID_SET_DI_PROT_II,                          //开关量2保护
#endif
#ifdef HAVE_DI_III_PROT
	ID_SET_DI_PROT_III,                         //开关量3保护
#endif
	ID_SET_PT_PAIR,					// PT并列
	ID_SET_PT_SDPAIR,					//SD PT并列
//		ID_SET_PT_SPLIT,					// PT解列
	ID_SET_ELSE									 //其他定值
};
#define MAX_PROTTYPES	30               		//最大可能的投入的保护类型

/*定值预定义的数据结构 -------------------------------------------------*/
typedef struct{
	uint16	uStringID;				//定值名称的资源ID
	uint16  idSetting;				//定值ID
	uint8	uType;					//定值类型
	const char * unit;				//单位
	const void * pts;				//指向定值定义结构
	uint8	Character;				//定值特性
	uint8   ProtType;				//定值对应的保护类型
}TSettingDefine;
/*数字型定值，结构定义如下 ---------------------------------------------*/
typedef struct{
	uint16	max;					//最大值
	uint16	min;					//最小值
	uint16	step;					//步长
	uint8	point;					//小数点位
	uint8	witdh;					//定值宽（用于数字显示）
	uint16	def;					//默认值
}TSNumber;
/*枚举类型，结构定义如下 -----------------------------------------------*/
typedef struct{
	uint16	NameID;			//枚举名称
	uint16	n;				//值
}TSValue;//非数据类型的定值与数据值关联
typedef struct{
	uint16	count;			//枚举类型个数
	const TSValue * pSValue;		//指向枚举类型数组的指针
	uint16 def;				//默认值
}TSEnum;
/* 定值类型定义 -------------------------------------------------------*/
enum{
	SET_TYPE_NUMBER		=0,		//数值型
	SET_TYPE_ENUM		=1		//枚举类型
};
/*定值特性定义，主要用在定值预处理 -------------------------------------*/
enum{
	SET_CHARACTER_ELSE,		//其他定值，不需要做预处理
	SET_CHARACTER_I2,			//电流定值，保护逻辑中需要预处理，小数点对齐，以及应该是平方值做比较
	SET_CHARACTER_I,				//电流定值，保护逻辑中需要预处理，小数点对齐
	SET_CHARACTER_U2,			//电压值，也需要小数点对齐，和采用平方值做比较
	SET_CHARACTER_U,			//电压值，也需要小数点对齐
	SET_CHARACTER_TS,			//以秒为单位的时间定义，需要扩展1000倍，转化为ms
	SET_CHARACTER_TMS,			//以豪秒为单位的时间定义
	SET_CHARACTER_TMIN,		//以分为单位的时间定义，需要调整到秒
	SET_CHARACTER_PERCENT	//百分比
};
extern const TSettingDefine SettingDefine[NUM_SETTINGS];


/*用于定义各类型保护所对应的保护定值-------------------------------------------------*/
typedef struct{
	uint8 idProtType;				//保护类型ID
	uint16 uModel;					//对应的保护模式
	uint16 uStringID;				//保护名称
}TProtTypes;
extern const TProtTypes ProtTypes[];
extern const uint16 NUM_PROTTYPES;
extern const uint16 NUM_SETTINGTYPES;

/*几个预定义的定值的值 -------------------------------------------------------------*/
/*动作方式配置 ------------------------------------*/
enum{
	SETVAL_EXIT							= 0,	//退出
	SETVAL_WARNING						= 1,	//告警
	SETVAL_TRIP							= 2,	//停车
	SETVAL_DEVOTE						= 3,	//投入
	SETVAL_QJS                          = 4,    //前加速
	SETVAL_HJS                          = 5,    //后加速
	SETVAL_UNCHECK                      = 6,    // 不检定
	SETVAL_CHECK_U                      = 7,    // 检无压
	SETVAL_CHECK_T                      = 8,    // 检同期
	SETVAL_BEFORE                       = 9,    //正方向
	SETVAL_AFTER                        = 10//反方向
	
	
};

enum{ 
	SETVAL_MANUAL,                       // 手动方式
	SETVAL_AUTO                           // 自动方式
};

enum{
	TQ_UA   = 0,                             // ua
	TQ_UB   = 1,
	TQ_UC   = 2,
	TQ_UAB  = 3,
	TQ_UBC  = 4,
	TQ_UCA  = 5
	
};

/*PT并列类型------------------------------*/
enum{
	ID_PT_PAIR_NO,                             // 无PT并列动作
	ID_PT_PAIR_TYPE1,                       // 第一种PT并列动作
	ID_PT_PAIR_TYPE2                        // 第二种PT并列动作
};

/*热敏电阻类型 -----------------------------------*/
enum{
	RESISTTYPE_PTC						=1,	//PTC类型
	RESISTTYPE_NTC						=2	//NTC类型
};
/*过热保护曲线选择 -------------------------------*/
enum{
	OVERLOAD_TYPE_DEF					=1,	//定时限
	OVERLOAD_TYPE_IMDT				    =2	//超常反时限
};

/*系统配置参数定义 --------------------------------------------------------------------------------------------*/
#define NUM_COMM_PORT	2			//定义通讯端口数
enum{
	COMM_PORT_DBG		=0,			//调试口
	COMM_PORT_NET1		=1,			//现场总线1口
	COMM_PORT_NET2		=2			//现场总线2口
};
/*通讯配置---------------------------------------------------------*/
typedef struct{
	uint16 protocol;			//通讯协议
	uint16 address;			//地址
	uint16 baudrate;			//波特率
}TCommCfg;

typedef struct{
	uint16 integer;				//电度脉冲初值整数
	uint16 decimal;				//电度脉冲初值小数
	uint16 perWord;				//电度脉冲每字脉冲数
}TPulseCfg;					//电度脉冲配置
/*系统设置存储结构 ------------------------------------------------*/
typedef struct{
	uint16 Password;					//用户密码   /0-9/
	uint16 CT_Scale_One;					//CT变比
	uint16 CT_Scale_Two;					//CT变比
	uint16 PT_Scale_One;					//PT变比
	uint16 PT_Scale_Two;					//PT变比
	uint16 CT0_Scale_One;					//CT变比
	uint16 CT0_Scale_Two;					//CT变比
//	TCommCfg CommPortDbg;		//通讯调试口配置
	TCommCfg CommPort1;			//通讯端口1配置
//	TCommCfg CommPort2;			//通讯端口2配置
//	uint16 PulsePerWord1;			//电度脉冲1每字脉冲数
//	uint16 PulsePerWord2;			//电度脉冲2每字脉冲数
	uint16 Language;					//显示语言
	uint16 ScreenSaver;				//屏保时间
	uint16 PowerCalcMethod;                   // 功率计算方式: 两表法/三表法
	uint16 MaxEngyHigh;                          // 最大电能值高位
}S_SysCfg;

#define NUM_SYSCFGS sizeof(S_SysCfg)/sizeof(uint16)

typedef union{
	uint16 Arr[NUM_SYSCFGS];
	S_SysCfg Stu;
}TSysCfg;
extern const TSettingDefine SysCfgDefine[NUM_SYSCFGS];
extern const TProtTypes SysCfgFolder[];		//系统设置分组信息
extern const uint16 NUM_SYSCFGFOLDER;
/*******************************************************************/
//	定义各项系统设置所对应的ID
/*******************************************************************/
//同样需要保持顺序与TSysCfg一致
enum{
	ID_SYS_PASSWORD,				//用户密码
	ID_SYS_CT_SCALE_ONE,			// 一次侧CT额定值
	ID_SYS_CT_SCALE_TWO, 			// 二次侧CT额定值
	ID_SYS_PT_SCALE_ONE,			// 一次侧PT额定值
	ID_SYS_PT_SCALE_TWO,			// 二次侧PT额定值
	ID_SYS_CT0_SCALE_ONE,			// 一次侧CT0额定值
	ID_SYS_CT0_SCALE_TWO, 			// 二次侧CT0额定值
//	ID_SYS_COMMDBG_PROTOCOL,	//调试口通讯协议
//	ID_SYS_COMMDBG_ADDRESS,		//调试口通讯地址
//	ID_SYS_COMMDBG_BAUDRATE,	//调试口波特率
	ID_SYS_COMM1_PROTOCOL,		//端口1通讯协议
	ID_SYS_COMM1_ADDRESS,		//端口1通讯地址
	ID_SYS_COMM1_BAUDRATE,		//端口1波特率
//	ID_SYS_COMM2_PROTOCOL,		//端口2通讯协议
//	ID_SYS_COMM2_ADDRESS,		//端口2通讯地址
//	ID_SYS_COMM2_BAUDRATE,		//端口2波特率
//	ID_SYS_PULSE1_PERWORD,		//脉冲1 每字脉冲数
//	ID_SYS_PULSE2_PERWORD,		//脉冲2 每字脉冲数
	ID_SYS_LANGUAGE,			          //界面显示语言
	IS_SYS_SCREENSAVER,			    //屏保时间
	ID_SYS_POWERCALMETHOD,           // 功率计算方法
	ID_SYS_MAXENGY
};
//系统设置分组
enum{
	ID_SYSFOLDER_NONE = 0xF0,
//	ID_SYSFOLDER_COMMDBG,
	ID_SYSFOLDER_COMM1,
//	ID_SYSFOLDER_COMM2,
//	ID_SYSFOLDER_PULSE,
	ID_SYSFOLDER_CT,
	ID_SYSFOLDER_PT,
	ID_SYSFOLDER_CT0,
	ID_SYSFOLDER_TIME
};
/*******************************************************************/
//	通讯规约预定义
/*******************************************************************/
enum{
	PROTOCOL_NONE			=0,	//无通讯，通讯口不可用
	PROTOCOL_GY				=1,	//GY10规约
	PROTOCOL_MODBUS			=2	//485 Modbus规约
};
/*******************************************************************/
//	通讯波特率
/*******************************************************************/
enum{
	/*485对应的波特率*/
	BAUDRATE_4800			=0x01,
	BAUDRATE_9600			=0x02,
	BAUDRATE_19200			=0x04,
	BAUDRATE_38400			=0x08,
	BAUDRATE_57600			=0x0C,
	BAUDRATE_115200			=0x18,
	/*CAN对应的波特率*/
	BAUDRATE_CAN_MASK		=0x1000,
	BAUDRATE_10K				=BAUDRATE_CAN_MASK | 10,
	BAUDRATE_20K				=BAUDRATE_CAN_MASK | 20,
	BAUDRATE_50K				=BAUDRATE_CAN_MASK | 50,
	BAUDRATE_80K				=BAUDRATE_CAN_MASK | 80,
	BAUDRATE_100K			=BAUDRATE_CAN_MASK | 100,
	BAUDRATE_125K			=BAUDRATE_CAN_MASK | 125,
	BAUDRATE_250K			=BAUDRATE_CAN_MASK | 250,
	BAUDRATE_500K			=BAUDRATE_CAN_MASK | 500
};
//语言选择
enum{
	LANG_CN,				//中文
	LANG_EN					//英文
};
/*
// 4~20ma输出选择
enum{
	OUTPUTI_NONE		=0,	//无
	OUTPUTI_IA,				//Ia
	OUTPUTI_IB,				//Ib
	OUTPUTI_IC,				//Ic
	OUTPUTI_IAV,			//Iav 三相电流平均值
	OUTPUTI_UA,			//Ua
	OUTPUTI_UB,			//Ub
	OUTPUTI_UC,			//Uc
	OUTPUTI_UAV,			//Uav 三相电压平均值
	OUTPUTI_F				//F 频率
};
*/
// 远方/就地
enum{
	CTRL_YF,             // 远方
	CTRL_LOCAL           // 就地
};

// 功率计算方法
enum{
	POWER_CAL_CT_2,       // 两表法
	POWER_CAL_CT_3        // 三表法
};

/*================================================================================
==================================================================================
==	AD Simple
==	1. AD采样相关的存储结构
==	2. 每周采样点数定义
==	3. 采样后计算结果的存储（保护、测量）
==
==================================================================================
==================================================================================*/
/*******************************************************************/
//	傅立叶函数计算结果
/*******************************************************************/
typedef	struct
{
	int16 R;
	int16 X;
}TComplex;
/*******************************************************************/
//	提供给保护逻辑用的计算结果
/*******************************************************************/
typedef struct
{
	uint32 Y;		//有效值
	int16 R;
	int16 X;
}TForier;
typedef struct{
	/**一段母线**/
	TForier Ua1;		    //标么值1.0 值为10000
	TForier Ub1;
	TForier Uc1;
	TForier Uab1;		//标么值1.0 值为10000
	TForier Ubc1;
	TForier Uca1;
	/**三序电压***/
	TForier U01;         //外部通道进来or内部计算
	TForier U11;
	TForier U21;
	/***二段母线***/
	TForier Ua2;        //
	TForier Ub2;        //
	TForier Uc2;        //
	TForier Uab2;		//标么值1.0 值为10000
	TForier Ubc2;
	TForier Uca2;
	/**三序电压***/
	TForier U02;       //外部通道进来or内部计算
	TForier U12;
	TForier U22;
}TProtMeasure;
/*******************************************************************/
//	所有模拟量计算结果
//		1. 电流量、电压量都是以标么值的形式给出
//		2. 电流：当数值为1000时，表示100.0% IE，精确到小数点后1位
//		3. 电压：当数值为10000时，表示100.00% UE，精确到小数点后2位
//		4. 所有电压电流量都试用
//		6. 功率PQ，单位为KW，小数点后两位，因此在计算功率时需要 u*i*UE*IE/10
//		7. 功率因数fact，其实是tan的值，小数点后3位，如果么得到实际角度，需要arctan
//		8. 角度范围为：0～360，无小数点
//		9. 频率F，小数点后2位，单位位hz，默认为50.00HZ
/*******************************************************************/
typedef struct{
	//=======一段母线电压=======
	/** 三相电压 - 保护量***/
	int16 Prot_Ua1;
	int16 Prot_Ub1;
	int16 Prot_Uc1;
	/***三线电压 - 保护量***/
	int16 Prot_Uab1;				//100.00表示额定电压，小数点后两位
	int16 Prot_Ubc1;
	int16 Prot_Uca1;
	/*** 三序电压 - 保护量**/
	int16 Prot_U01;       //外部通道接入or内部计算
	int16 Prot_U11;
	int16 Prot_U21;
	//=======二段母线电压======
	int16 Prot_Ua2;     
	int16 Prot_Ub2;      
	int16 Prot_Uc2;     
	/***三线电压 - 保护量***/
	int16 Prot_Uab2;				//100.00表示额定电压，小数点后两位
	int16 Prot_Ubc2;
	int16 Prot_Uca2;
	/*** 三序电压 - 保护量**/
	int16 Prot_U02;       //外部通道接入or内部计算
	int16 Prot_U12;
	int16 Prot_U22;
	
	//=======一段母线电压=========
	/***三相电压 - 测量量***/
	int16 Meas_Ua1;				//100.00表示额定电压，小数点后两位
	int16 Meas_Ub1;
	int16 Meas_Uc1;
	//===线电压====
	int16 Meas_Uab1;
	int16 Meas_Ubc1;
	int16 Meas_Uca1;
	
	int16 Meas_U01;              //U0
	
	int16 Meas_Ua2;            
	int16 Meas_Ub2;            
	int16 Meas_Uc2; 
	//===线电压====
	int16 Meas_Uab2;
	int16 Meas_Ubc2;
	int16 Meas_Uca2;
	
	int16 Meas_U02;              //U0
	int16 Meas_Uav1;			//电压平均值
	int16 Meas_Uav2;			//电压平均值
	/**电能**/ 
#ifdef HAVE_ENERGY_PULSE
	//电度脉冲
//	uint16 Meas_Pulse1_L;		//电度脉冲1低位
//	uint16 Meas_Pulse1_H;		//电度脉冲1高位
//	uint16 Meas_Pulse2_L;		//电度脉冲2低位
//	uint16 Meas_Pulse2_H;		//电度脉冲2高位
#endif
	/***其他相关***/
	/***角度 ( 0.0~360.0 )***/
	int16 Phs_Ua1;				//Ua相角
	int16 Phs_Ub1;				//Ub相角
	int16 Phs_Uc1;				//Uc相角
	int16 Phs_Ua2;				//Ua相角
	int16 Phs_Ub2;				//Ub相角
	int16 Phs_Uc2;				//Uc相角
	
	/***其他***/
	int16 f;					    //频率 小数点后两位 5000表示50.00Hz
	//	int16 ThermRate;			//过热比 %表示，么有小数点
	/***电机状态量***/
	uint16 uLed;				//灯
	//	uint16 status;				//状态量
	/*** 信号量 F0开始****/
	uint16 udigital_in;			//开入
	uint16 udigital_in_ex;		//扩展开入
	uint16 uProt;				// 保护动作/报警 虚拟遥信
	uint16 uProt_ex;			// 保护动作/报警 虚拟遥信 - 预留
	uint16 selfchk;				//自检
	uint16 selfchk_ex;			//自检 - 预留
	uint16 uTotalSignal;		//总信号
	uint16 udigital_out;		//开出
}S_Measure;	//47
#define NUM_MEASURES	sizeof(S_Measure)/sizeof(uint16)
typedef union{
	int16 Arr[NUM_MEASURES];
	S_Measure Stu;
}TMeasure;
/*******************************************************************/
//	所有可能用到的测量量的定义
/*******************************************************************/
//顺序必须与TMeasure保持一致
enum{
	//======一段母线=========
	/** 三相电压 - 保护量***/
	MEAS_PROT_Ua1,				//Ua
	MEAS_PROT_Ub1,				//Ub
	MEAS_PROT_Uc1,				//Uc
	/***三线电压 - 保护量***/
	MEAS_PROT_Uab1,				//Uab
	MEAS_PROT_Ubc1,				//Ubc
	MEAS_PROT_Uca1,				//Uca
	/*** 三序电压 - 保护量**/
	MEAS_PROT_U01,
	MEAS_PROT_U11,
	MEAS_PROT_U21,
	//=======二段母线===========
	MEAS_PROT_Ua2,              
	MEAS_PROT_Ub2,             
	MEAS_PROT_Uc2,   
	/***三线电压 - 保护量***/
	MEAS_PROT_Uab2,				//Uab
	MEAS_PROT_Ubc2,				//Ubc
	MEAS_PROT_Uca2,				//Uca
	/*** 三序电压 - 保护量**/
	MEAS_PROT_U02,
	MEAS_PROT_U12,
	MEAS_PROT_U22,
	//========一段母线========
	/***三相电压 - 测量量***/
	MEAS_MEAS_Ua1,
	MEAS_MEAS_Ub1,
	MEAS_MEAS_Uc1,
	//===线电压===
	MEAS_MEAS_Uab1,
	MEAS_MEAS_Ubc1,
	MEAS_MEAS_Uca1,
	
	MEAS_MEAS_U01,
	//========二段母线=========
	MEAS_MEAS_Ua2,              //熔丝侧a相电压
	MEAS_MEAS_Ub2,              //熔丝侧b相电压
	MEAS_MEAS_Uc2,              //熔丝侧c相电压
	//===线电压===
	MEAS_MEAS_Uab2,
	MEAS_MEAS_Ubc2,
	MEAS_MEAS_Uca2,
	
	MEAS_MEAS_U02,
	
	MEAS_MEAS_Uav1,				//电压平均值
	MEAS_MEAS_Uav2,				//电压平均值
	/***电能***/
#ifdef  HAVE_ENERGY_PULSE
//	MEAS_ENERGY_BEGIN ,			//电能存储开始位置, 	
	/*** 脉冲电度 ***/
//	MEAS_PULSE1_L   =MEAS_ENERGY_BEGIN,
//	MEAS_PULSE1_H,
//	MEAS_PULSE2_L,
//	MEAS_PULSE2_H,
#endif
	/***其他电流相关***/	
	/***角度***/
	MEAS_PHS_Ua1,				//Ua相角
	MEAS_PHS_Ub1,				//Ub相角
	MEAS_PHS_Uc1,				//Uc相角
	MEAS_PHS_Ua2,				//Ua相角
	MEAS_PHS_Ub2,				//Ub相角
	MEAS_PHS_Uc2,				//Uc相角
	/***其他***/
	MEAS_MEAS_F,						//频率 f
	MEAS_COM_NUM1,               // Modbus 通信上传的测量数

	/***电机状态量***/
	MEAS_ELSE_LED=MEAS_COM_NUM1,				//灯

	/***信号量****/
	MEAS_SIGNAL_POS,			//信号量开始位置标记，位置预留
	MEAS_SIGNAL_ID_BEGIN	= 0xF0,
	MEAS_SIGNAL_DI		=	0xF0,	//开入遥信
	MEAS_SIGNAL_DIEX,				//扩展遥信		－ 预留
	MEAS_SIGNAL_PROT,				//保护动作信号1
	MEAS_SIGNAL_PROTEX,				//保护动作信号2  － 预留
	MEAS_SIGNAL_SELFCHK,			//自检信号1
	MEAS_SIGNAL_SELFCHKEX,			//自检信号2	－	预留
	MEAS_SIGNAL_TOTAL,				//总信号
	MEAS_SIGNAL_DO,					//开出信号
	MEAS_NONE			=0xFF	//无
};
/*** 测值 ID与索引转换得宏 ****/
//根据测值得索引返回测试对应得ID
#define GetMeasIDByPos(index) (((index)>=MEAS_SIGNAL_POS)?(MEAS_SIGNAL_ID_BEGIN+(index)-MEAS_SIGNAL_POS):(index))
//根据测值ID返回测值在数据结构TMeasure中得索引
#define GetMeasPosByID(uID) (((uID)>=MEAS_SIGNAL_ID_BEGIN)?(MEAS_SIGNAL_POS+(uID)-MEAS_SIGNAL_ID_BEGIN):(uID))
//取ID号测量值
#define GetMeasValue(uID)  Ram.CurrentMeasure.Arr[GetMeasPosByID(uID)]
//测量值定义，包括名称，类型等的定义，主要用于显示
typedef struct{
	uint16	uStringID;				//名称的资源ID
	uint16  idMeasure;				//ID
	uint16	uTypeID;					//测量值类型（相角/测量/保护...）
	uint16	uModel;					//对应的装置型号 MODEL_S/MODEL_SL...
	uint8	point;						//小数点位
	const char * pName;				//标识名称 Ia/Ib/Ic
	const char * unit;					//单位
	int16   invalid;						//无效值
	uint8	Character;				//特性（电流电压...）
	uint8	bSend;					//通讯是否在R3报文中传送
}TMeasureDefine;
enum{
	MEAS_CHARACTER_I,				//电流量，输出到实际电流值A，需要与额定电流做预算
	MEAS_CHARACTER_U,				//电压量，输出到实际电压V，需要和电压做运算
	MEAS_CHARACTER_UL,				//线电压量，输出到实际电压V，需要和电压做运算
	MEAS_CHARACTER_ELSE				//其他，不做处理
};	//定义测值特性
extern const TMeasureDefine MeasDefine[];

/*================================================================================
==================================================================================
==	MEASURE
==	1. 测量置测存储（用于通讯和存放在动作SOE快照中）
==	2. 测量置ID,用于通讯标识
==
==
==================================================================================
==================================================================================*/
#define NUM_MEASINSOE	20
typedef struct{
	uint8 MeasType;			//测量置类型
	int16 Measure;			//测量值的值
}S_MeasInSOE;
typedef struct{
	S_MeasInSOE Meas[NUM_MEASINSOE];
}TMeasInSOE;
//SOE中测量置类型定义
typedef struct{
	uint8 id;						//保护类型ID/或者控制模式ID
	const uint8 * pMeas;			//指向存放测值编号的BYTE数组
	uint8 nMeasCount;			//测值数目
}TMeasConfig;
extern const TMeasConfig ProtMeasInSOE[];
/*================================================================================
==================================================================================
==	SOE
==	1. 自检异常存储结构
==	2. SOE存储结构（动作，异常、运行、开入变位）
==	3. 事件的定义 enum
==	4. 四种SOE在EEPROM中的存储结构
==
==================================================================================
==  SOE类型值的范围
==  0x01~0x2F     :       开入变位SOE TDigitalSOE
==  0x30~0x3F     :       异常SOE TAbnormalSOE
==  0x60~0x7F     :       动作SOE TActionSOE
==  0x80~0x9F     :       运行SOE TRunSOE
==  0xA0~0xBF     :       控制SOE TControlSOE
==  0xC0~0xCF     :       电机起机SOE TMotorSOE
==================================================================================
==================================================================================*/
enum{
	SOE_DIGITAL,				//开入SOE
	SOE_ABNORMAL,			//异常SOE
	SOE_ACTION,				//动作SOE
	SOE_RUN,						//运行SOE
	SOE_CONTROL,				//控制SOE
	SOE_MOTOR,					//电机启动SOE
	SOE_TYPECOUNT			//SOE类型数量
};
//SOE类型定义
typedef struct{
	uint8 nSoeType;			//SOE类型
	uint16 nStringID;			//SOE类型名称
	uint8 nMin;				//最小值
	uint8 nMax;				//最大值
}TSOETypeDefine;
extern const TSEnum  SEnum_Event;
extern const TSOETypeDefine SoeTypeDefine[];
extern const uint16 SoeTypeCount;
/*******************************************************************/
//	异常数据结构  装置异常/外部接线异常
/*******************************************************************/
typedef struct{
	unsigned eeprom			:1;		//eeram异常				D0
	unsigned ram			:1;		//ram异常				D1
	unsigned clock			:1;		//时钟异常				D2
	unsigned setting		:1;		//定值错误				D3
	unsigned prot_precision	:1;		//保护精度错误			D4
	unsigned meas_precision :1;		//测量精度错误			D5
	unsigned syscfg			:1;		//系统设置错误			D6
	unsigned dbgcfg			:1;		//工程配置错误			D7
	unsigned didoconfig		:1;		//开入开出定义错误	    D8
	unsigned do_power		:1;		//开出电源失压			D9
	unsigned connection_1DL		:1;		//外部接线错误			D10
	unsigned execode		:1;		//可执行代码错误		    D11
}S_Abnormal;
typedef union{
	uint16 i;
	S_Abnormal b;
}TAbnormal;
//定义异常类型
enum{
	ABNORMAL_FIRST				=0x30,
	ABNORMAL_EEPROM				=0x30,
	ABNORMAL_RAM				=0x31,
	ABNORMAL_CLOCK				=0x32,
	ABNORMAL_SETTING			=0x33,
	ABNORMAL_PROT_PRECISION		=0x34,
	ABNORMAL_MEAS_PRECISION		=0x35,
	ABNORMAL_SYSCFG				=0x36,
	ABNORMAL_DBGCFG				=0x37,
	ABNORMAL_DIDOCONFIG			=0x38,
	ABNORMAL_DO_POWER			=0x39,
	ABNORMAL_CONNECTION_1DL			=0x3A,
	ABNORMAL_EXECODE			=0x3B
};
//自检异常不需要闭锁的项定义
// 0: 表示不需要闭锁
// 1: 表示需要闭锁
#define DISABLE_BLOCK_MASK	0x09FB		// 0000 1001 1101 1011 B
/*******************************************************************/
//	动作SOE
/*******************************************************************/
typedef struct{
	TDateTime time;				//动作时间
	uint8 type;					//动作原因 哪种保护动作了，对应于各种保护类型ID
	uint8 result;				//动作结果 成功/失败/失败原因
	TMeasInSOE measure;			//当前的测量值
}TActionSOE;
enum{
	ACT_RESULT_SUCCESS	=0,			//跳闸成功
	ACT_RESULT_TRIPFAIL,			//继电器据跳
	ACT_RESULT_CLOSEFAIL,			//继电器据合
	ACT_RESULT_WARNING,			    //告警
	ACT_RESULT_FAIL,				//失败
	ACT_RESULT_CLOSE_SUCCESS,        //合闸成功
	ACT_RESULT_PT_PAIR
};
extern const TSEnum  SEnum_ActionResult;	//结果定义
#define NUM_ACTIONSOE	12
typedef struct{
	uint8 current_index;									//SOE当前存储的索引
	TActionSOE soe[NUM_ACTIONSOE];
	uint8 comm_index;				//通讯发送指针
}TActionSOESave;									//动作SOE在EERAM中的存储结构
/*******************************************************************/
//	通用SOE类型
/*******************************************************************/
typedef struct{
	TDateTime time;				//时间
	uint8 type;				//异常类型
}TSOE;
/*******************************************************************/
//	异常事件SOE
/*******************************************************************/
typedef TSOE TAbnormalSOE;
#define NUM_ABNORMALSOE	12
typedef struct{
	uint8 current_index;									//SOE当前存储的索引
	TAbnormalSOE soe[NUM_ABNORMALSOE];
	uint8 comm_index;				//通讯发送指针
}TAbnormalSOESave;								//SOE在EERAM中的存储结构
/*******************************************************************/
//	开入变位SOE
/*******************************************************************/
typedef struct{
	TDateTime time;				//时间
	uint8 di;						//开入的点号(对应物理位置，从0开始)
	uint8 state;					//开入状态 0: 1->0 0xff:0->1
	uint8 type;					//开入类型(对应内部含义)
}TDigitalSOE;
enum{
	DI_STATE_ON	= 0xFFFF,
	DI_STATE_OFF= 0x0
};
//type的定义
//	(开入/开出ID)*2+2		由0->1
//	(开入/开出ID)*2+1		由1->0
//  例如，开入 DICONFIG_ASTARTUP=4
//	则 10 表示 开入量启动A由0->1，9表示 开入量启动A由1->0
//开入变位SOE   类型为 0x00 ~ 0x2F范围内
#define NUM_DIGITALSOE	24
typedef struct{
	uint8 current_index;									//SOE当前存储的索引
	TDigitalSOE soe[NUM_DIGITALSOE];
	uint8 comm_index;				//通讯发送指针
}TDigitalSOESave;									//SOE在EERAM中的存储结构
/** 由开入ID，以及开入0->1还是1->0，计算出开入的EVENT TYPE的值 **/
// OI=0 : 1->0  OI=1 :0->1
#define GetDigitalEventType(uDigiID, OI) (((OI)==0)?((uDigiID)*2+1):((uDigiID)*2+2))
//由变位类型得到开入的ID
#define GetDigitalIDByEventType(uEventType) (((uEventType)-1)/2)
//由开入事件得到变位状态 0: 1->0 1: 0->1
#define GetDigitalStateByEventType(uEventType) (((uEventType%2)==0)?DI_STATE_ON:DI_STATE_OFF)
/*******************************************************************/
//	遥控SOE
/*******************************************************************/
typedef TSOE TControlSOE;
enum{
	CONTROL_CLOSE_REMOTE		=0xA0,		//远方通讯合闸
	CONTROL_TRIP_REMOTE,					//远方通讯跳闸
	CONTROL_CLOSEFAIL,						//合闸失败
	CONTROL_TRIPFAIL						//跳闸失败
};
//遥控类型，用于通讯报文，以及控制
enum{
	CTRLCMD_OBJECT1		=1		//遥控对象1
};
//遥控命令，用于通讯报文，以及控制
enum{
	CTRLCMD_CLOSE		=2,		//合闸
	CTRLCMD_TRIP			=1		//跳闸
};
#define NUM_CONTROLSOE	6
typedef struct{
	uint8 current_index;									//SOE当前存储的索引
	TControlSOE soe[NUM_CONTROLSOE];
	uint8 comm_index;				//通讯发送指针
}TControlSOESave;									//SOE在EERAM中的存储结构
/*******************************************************************/
//	装置运行事件SOE
/*******************************************************************/
typedef TSOE TRunSOE;
//运行事件定义
enum{
	RUN_COOL_STARTUP	=0x80,			//冷启动
	RUN_RESET_LOCAL		=0x81,			//面板复归
	RUN_RESET_DI		=0x82,			//开入信号复归
	RUN_RESET_COMM		=0x83,			//通讯复归
	RUN_SETTING			=0x84,			//修改定值
	RUN_EEPROM_INIT		=0x85,			//重新初始化EEPROM1
	RUN_INTO_DEBUG		=0x87,			//进入调试态
	RUN_OUTOF_DEBUG		=0x88			//退出调试态
};
#define NUM_RUNSOE	24
typedef struct{
	uint8 current_index;									//SOE当前存储的索引
	TRunSOE soe[NUM_RUNSOE];
	uint8 comm_index;				//通讯发送指针
}TRunSOESave;										//SOE在EERAM中的存储结构
/*******************************************************************/
//	电机起机SOE
/*******************************************************************/
typedef struct{
	TDateTime time;				//电机启动时间
	uint8 type;					//启动类型 启动成功|启动失败
	uint16 StartupTime;			//启动用时 单位秒
	uint16 Imax;					//启动最大电流
	uint16 Index;					//启动次数（第几次启动）
}TMotorSOE;
#define NUM_MOTORSOE 8			//电机启动报文，存储8组
//事件定义
enum{
	MOTOR_STARTUP_SUCCESS		=0xC0,		//电机启动成功
	MOTOR_STARTUP_FAILURE		=0xC1,		//电机启动失败
	MOTOR_STOP						=0xC2		//电机停车
};
typedef struct{
	uint8 current_index;									//SOE当前存储的索引
	TMotorSOE soe[NUM_MOTORSOE];
	uint8 comm_index;				//通讯发送指针
}TMotorSOESave;									//SOE在EERAM中的存储结构
/*******************************************************************/
//	调试信息SOE，只从调试口发出
/*******************************************************************/
#define FILENAME_MAXLEN 16
#define DESC_MAXLEN 128
typedef struct{
	TDateTime time;								//时间
	char filename[FILENAME_MAXLEN];			//文件名	__FILE__
	uint16 line_num;								//行号		__LINE__
	uint8 type;
	char desc[DESC_MAXLEN];					//描述
}TTraceSOE;
//定义TRACE消息类型
enum{
	TRACE_TYPE_MSG			=0x01,		//信息
	TRACE_TYPE_ERR			=0x02,		//错误
	TRACE_TYPE_WARN		=0x03		//警告
};
#define NUM_TRACESOE 64			//最多存储TRACE SOE的数据
typedef struct{
	uint8 current_index;
	TTraceSOE soe[NUM_TRACESOE];
	uint8 dbg_index;
}TTraceSOEQueue;
/*******************************************************************/
//	以上所有SOE在EERAM中的存储结构
/*******************************************************************/
typedef struct{
	TActionSOESave ActionSOESave;
	TAbnormalSOESave AbnormalSOESave;
	TDigitalSOESave DigitalSOESave;
	TRunSOESave RunSOESave;
	TControlSOESave ControlSOESave;
	TMotorSOESave MotorSOESave;
}TSOESave;

enum{
	SOE_INDEX_LAST		=9		//current_index
	//COMM_PORT_DBG		=0,			//调试口
	//COMM_PORT_NET1		=1,			//现场总线1口
	//COMM_PORT_NET2		=2			//现场总线2口
};
/************************************************************************/
//统计信息
//	1. 运行时间
//	2. 分闸次数、合闸次数
//  3. 电机起停次数
/************************************************************************/
typedef struct{
	uint16 TripTimes;			//分闸次数
	uint16 CloseTimes;		//合闸次数
	uint16 ProtActTimes;		//保护动作次数（跳闸/告警）
}S_Statistic;
#define NUM_STATISTICS (sizeof(S_Statistic)/sizeof(uint16))
typedef union{
	uint16 Arr[NUM_STATISTICS];
	S_Statistic Stu;
}TStatistic;
enum{
	STATIS_TRIPTIMES,				//分闸次数
	STATIS_CLOSETIMES,				//合闸次数
	STATIS_PROTACTTIMES			//保护动作次数（跳闸/告警）
};
extern const TMeasureDefine StatisticDefine[NUM_STATISTICS];
/************************************************************************/
// 电能信息
/************************************************************************/
typedef struct{
	uint32 PE;						//有功电能
	uint32 QE;						//无功电能
	uint32 Pulse1_Energy;		//电能脉冲1 所对应电能
	uint32 Pulse2_Energy;		//电能脉冲2 所对应电能
}TTotalEnergy;				//电能量	单位KWH 小数点后两位
//电能量个数
#define ENERGY_COUNT (sizeof(TTotalEnergy)/sizeof(uint32))
#define ENERGY_MAX_VALUE 1000000000UL
/*================================================================================
==================================================================================
==	保护计算其他需要保存在Eeprom中的数据
==	1. 电能（有功/无功）
==	2.
==================================================================================
==================================================================================*/
typedef struct{
	TTotalEnergy TotalEnergy;			//电能
	TStatistic Statistic;					//统计信息
}TSave;

/*================================================================================
==================================================================================
==	Debug Config
==	1. 精度系数的存储（保护/调度）
==	2. 工程配置模式的存储以及定义
==	3. 开入开出配置预定义
==	4.
==================================================================================
==================================================================================*/
#define PRECISION_MULTIPLE	1000		//精度系数放大倍数
/*******************************************************************/
//	精度系数的存储格式
/*******************************************************************/
typedef struct{
	//电压
	int16 Ua1;				//A线电压精度系数
	int16 Ub1;				//B线电压精度系数
	int16 Uc1;				//C线电压精度系数
	int16 U01;				//一段母线零序电压精度系数
	int16 Ua2;              //熔丝侧A相电压
	int16 Ub2;              //熔丝侧B舷电压
	int16 Uc2;              //熔丝侧C相电压
	int16 U02;               //零序电压系数
	//int16 angle;			//功率因素补偿角
}S_Precision;
#define NUM_PRECISIONS sizeof(S_Precision)/sizeof(int16)
typedef union{
	int16 Arr[NUM_PRECISIONS];
	S_Precision Stu;
}TPrecision;
typedef struct{
	uint16	uStringID;				//名称的资源ID
	uint16  idSetting;					//ID
	int16 max;							//最大
	int16 min;							//最小
	int16 step;							//步长
	uint8 point;						//小数点位
	uint8 witdh;						//宽
	int16 def;							//默认值
	uint8 type;						//精度系数类型 测量/保护或者两种都有效
}TPrecisionDefine;
/*******************************************************************/
//	精度系数的编号，主要用于通讯
/*******************************************************************/
//必须顺序与S_Precision一致
enum{
	ID_PRECISION_UA1,				//A相电压精度系数
	ID_PRECISION_UB1,				//B相电压精度系数
	ID_PRECISION_UC1,				//C相电压精度系数
	ID_PRECISION_U01,				//零序电压精度系数
	ID_PRECISION_UA2,               //
	ID_PRECISION_UB2,               //熔丝侧B相电压精度系数
	ID_PRECISION_UC2,                //
	ID_PRECISION_U02                 //零序电压精度系数
//	ID_PRECISION_ANGLE				//功率因素补偿角，单位为度，用于角度补偿
};
enum{
	ID_PRECISION_MEAS	=0x01,		//测量精度系数
	ID_PRECISION_PROT	=0x02		//保护精度系数
};
extern const TPrecisionDefine PrecisionDefine[NUM_PRECISIONS];
/*******************************************************************/
//	工程选配配置的存储格式
/*******************************************************************/
typedef struct{
	uint16 MotorUe;			//电动机额定电压Ue
	uint16 MotorIe;			//电动机额定电流等级
	uint16 Comm;				//通讯配置 CAN/485
	/**保护功能选配**/
	uint16 Model_P;			//电能脉冲 有/无
	uint16 DiDoConfig;		//开入开出选择	默认/预定义/自定义
	uint16 BreakerPos;		//断路器状态判别
	uint16 DigitalTime;			//去抖动时间
	uint16 I0Mode;				//零序电流接入方式
	uint16 U0Mode;				//零序电压接入方式
}S_DeviceModel;
#define NUM_DEVICEMODELS sizeof(S_DeviceModel)/sizeof(uint16)
typedef union{
	uint16 Arr[NUM_DEVICEMODELS];
	S_DeviceModel Stu;
}TDeviceModel;
extern const TSettingDefine DeviceModelDefine[NUM_DEVICEMODELS];
/*******************************************************************/
//	工程配置的编号定义
/*******************************************************************/
//同样需要保持顺序与TDeviceModel一致
enum{
	ID_DEVICEMODEL_MOTORUE,						//电动机额定电压Ue
	ID_DEVICEMODEL_MOTORIE,						//电动机额定电流等级
	ID_DEVICEMODEL_COMM,							//通讯选配
	ID_DEVICEMODEL_MODEL_P,						//电能脉冲 有/无
	ID_DEVICEMODEL_DIDOCONFIG,					//开入开出选择
	ID_DEVICEMODEL_BREAKERPOS,					//断路器状态判别方法
	ID_DEVICEMODEL_DIGITALTIME,					//去抖动时间
	ID_DEVICEMODEL_I0MODE,						//零序电流接入方式
	ID_DEVICEMODEL_U0MODE						//零序电压接入方式
};
/*******************************************************************/
//	工程配置的几个值的预定义
/*******************************************************************/
//	通讯预定义
enum{
	COMM_NONE				=0,	//无通讯，通讯口不可用
	COMM_485				=1,	//485口
	COMM_CAN				=2	//CAN
};
//电动机额定电压Ue
enum{
	MOTORUE_100V					=100,	//100V
	MOTORUE_380V					=58  	//58V
};
//电动机额定电流等级
enum{
	MOTORIE_1A						=1,		// 1A
	MOTORIE_5A						=5		//5A
};
//功能选配信息
enum{
	MODEL_S							=0x00,			//S
	MODEL_SP										//脉冲电度功能
};
enum{
	MODEL_HAVENOT						=0x00,								//无
	MODEL_HAVE							=0x01								//有
};
//开入开出配置
enum{
	DM_DIDO_DEFAULT,					//默认
	DM_DIDO_PREDEFINE,					//预定义
	DM_DIDO_CUSTOM						//自定义
};
//定义断路器开合状态判别
enum{
	DM_BRKPOS_NONE,						//不判别断路器状态
	DM_BRKPOS_BYTRIPPOS,				//根据跳位判别
	DM_BRKPOS_BYCLOSEPOS,			//根据合位判别
	DM_BRKPOS_BYBOTHPOS				//合跳都参加判别
};
//定义I0接入方式
enum{
	DM_I0MODE_OUT,						//外加零序
	DM_I0MODE_SELF						//自产零序
};


/* DI 定义 -----------------------------------------------------------------------------------------------------*/
typedef uint32 TDigiIn;          //	开入数据结构
typedef uint32 TDigiOut;         // 开出数据结构

#define DI_MAXCOUNT					16		//DI最大个数，限制于外部接口数
#define DO_MAXCOUNT				5		//DO最大个数，限制于外部接口数
#define DI_REALCOUNT			  15		//外部DI 15个,其中24v正电源占用了开入15，是内部开入
#define DI_MASK							0xFFFF	//配置可定义DI 同时也是外部用户关心的DI

typedef struct{
	uint16 DiConfig[DI_MAXCOUNT];
	uint16 DoConfig[DO_MAXCOUNT];
}TDIDOConfig;//DI.DO可编程配置
typedef struct{
	uint16 Control;				//开入开出模式
	TDIDOConfig Config;			//开入开出定义
}TPreDef_DIDOConfig;		//DI.DO预定义结构

extern const TPreDef_DIDOConfig PreDef_DiDoConfig[];
extern const uint16 NUM_PreDef_DiDoConfig;

/* 注. 需要保证按照TDigiIn里数据的结构顺序排列，为了开入处理时简化处理 ---*/
enum{
	DICONFIG_DI1,					//开入1
	DICONFIG_DI2,					//开入2
	DICONFIG_DI3,					//开入3
	DICONFIG_DI4,					//开入4
	DICONFIG_DI5,					//开入5
	DICONFIG_DI6,					//开入6
	DICONFIG_DI7,					//开入7
	DICONFIG_DI8,					//开入8
	DICONFIG_DI9,					//开入9
	DICONFIG_DI10,				//开入10
	DICONFIG_DI11,				//开入11
	DICONFIG_DI12,				//开入12
	DICONFIG_DI13,				//开入13
	DICONFIG_DI14,				//开入14
      DICONFIG_DI15,				//开入15
      DICONFIG_DI16,               //
	DICONFIG_YF,             	//本地/远方
	DICONFIG_24V,                     //  =0x10,			//+24V开出电源监视
	DICONFIG_CHECK_IN,           //  入口位置检测开入
	DICONFIG_CHECK_OUT,        //   出口位置检测开入
	DICONFIG_CHECK_PRODUCTION,  // 物品检测，用于抓取机械臂控制
	DICONFIG_WORK_PT1,    // 一段PT工作位置
	DICONFIG_WORK_PT2,     // 二段PT工作位置
	DICONFIG_PT_PAIR_ENABLE,   // PT并列允许
	DICONFIG_WORK_MLKGWZ,      //母联开关位置
#ifdef HAVE_DI_I_PROT	
	DICONFIG_DI_I,          //开关量1 0x0b
#endif
#ifdef HAVE_DI_II_PROT
	DICONFIG_DI_II,         //开关量2 0x0c
#endif
#ifdef HAVE_DI_III_PROT
	DICONFIG_DI_III,        //开关量3 0x0d
#endif
#ifdef HAVE_ENERGY_PULSE
	DICONFIG_PULSE1,		//脉冲电镀1
	DICONFIG_PULSE2,		//脉冲电镀2
#endif	
	
	DICONFIG_NONE					=0xFF	//无定义
};

//开入名称定义
extern const TSEnum  Def_DiName;
/*可选配开入子集*/
extern const TSEnum  Def_DiName_SUB;
//定义DI状态
enum{
	DI_ON							=1,		//开入合
	DI_OFF							=0		//开入分
};
//定义开出状态
enum{
	DO_ON							=1,		//开出有信号
	DO_OFF							=0		//开出无信号
};
/*******************************************************************/
//	输出配置的几个值的预定义
/*******************************************************************/
// 注. 需要保证按照TDigiOut里数据的结构顺序排列，为了开出处理时简化处理
enum{	
	DOCONFIG_PROT_WARN_SIGNAL,	//告警
	DOCONFIG_SELFTEST = DOCONFIG_PROT_WARN_SIGNAL ,					//自检输出,方便自检输出
	DOCONFIG_PROT_QD,             			//保护启动

	DOCONFIG_PT_PAIR1, 					// PT 并列1
	DOCONFIG_PT_PAIR2, 					// PT 并列2
	DOCONFIG_PT_PAIR3, 					// PT 并列3
	DOCONFIG_PT_PAIR4, 					// PT 并列4
	DOCONFIG_PT_PAIR5, 					// PT 并列5
	DOCONFIG_PT_PAIR6, 					// PT 并列6
	DOCONFIG_PT_PAIR7, 					// PT 并列7
	DOCONFIG_PT_PAIR8, 					// PT 并列8

	
	//各类保护故障输出
	DOCONFIG_PROT_FIRST,				//保护相关出口1
	DOCONFIG_MLINE_UOVER_I=DOCONFIG_PROT_FIRST,     //一段母线过压
	DOCONFIG_MLINE_ULESS_I,                       //一段母线失压(PT失压)
	DOCONFIG_MLINE_EARTHING_I,							//一段母线接地
	DOCONFIG_MLINE_PTDX_I,								//一段PT断线
#ifdef  HAVE_CTRL_BREAK_I
	DOCONFIG_MLINE_KZHLDX_I,							//一段母线控制回路断线
#endif
#ifdef HAVE_DI_I_PROT
	DOCONFIG_DI_I,										//开关量1保护
#endif
#ifdef HAVE_DI_II_PROT
	DOCONFIG_DI_II,										//开关量2保护
#endif
#ifdef HAVE_DI_III_PROT
	DOCONFIG_DI_III,									//开关量3保护
#endif
	DOCONFIG_MLINE_UOVER_II,                 // 二段母线过压
	DOCONFIG_MLINE_ULESS_II,						    //二段母线失压(PT失压)
	DOCONFIG_MLINE_EARTHING_II,							//二段母线接地
	DOCONFIG_MLINE_PTDX_II,								//二段母线PT断线
#ifdef HAVE_CTRL_BREAK_II
	DOCONFIG_MLINE_KZHLDX_II,							//二段母线控制回路断线
#endif
	DOCONFIG_PROT_PT_PAIR,
	DOCONFIG_PROT_PT_SDPAIR,
	DOCONFIG_PROT_PT_SPLIT,
	DOCONFIG_PROT_LAST=DOCONFIG_PROT_PT_SPLIT,
	DOCONFIG_NONE=0xFF					//无定义
};
//开入名称定义
extern const TSEnum  Def_DoName;

/************************************************************************/
//  定义硬件灯 LED
/************************************************************************/
enum{
	LED_RUN,			//运行：运行时每秒闪烁一次，调试态熄灭
	LED_DO1,			// 	动作：保护跳闸时常亮，信号复归后熄灭
	LED_DO2,	// 	告警：保护告警时常亮，信号复归后熄灭
	LED_DO3,		// 	1DL合位
	LED_DO4,		// 	2DL合位
	LED_DO5,           // 并列
	LED_ABNORMAL,	// 	故障：装置自检到故障时常亮，信号复归后熄灭
	LED_COMM		// 	通信：有通讯灯亮，无通讯灯灭
};
enum{
	LED_OFF	=0,			//灯亮
	LED_ON	=1			//灯灭
};
/*================================================================================
==================================================================================
==	Soft Timer
==	1. 软时钟的处理
==	2. 软件定时器 － 最好不要用在循环中
==	3.
==	4.
==================================================================================
==================================================================================*/
typedef struct{
	int32 count;		//时间计数器
	int32 max;			//触发点
	uint8 flag;			//时钟标志
}TSoftTimer;
enum{
	TIMER_FLAG_DISABLE		=0,		//时钟不可用
	TIMER_FLAG_ENABLE		=1,		//时钟有效
	TIMER_FLAG_TRIGGER		=2		//时钟触发
};
/*================================================================================
==================================================================================
==	EEPROM
==	1. EEPROM中数据存储格式
==	2.
==	3.
==	4.
==================================================================================
==================================================================================*/
/*******************************************************************/
//	设置在EEPROM中的存储
/*******************************************************************/
#define EEPROM_FLAG		0xa55a			//EEPROM数据有效标志
typedef struct{
	/****版本号****/
	char version[MAX_VERSIONCHAR];		//用于标识当前EEPROM中存储的数据是否与当前软件版本兼容
	/***定值区域***/
	uint16 Settings_flag;				//标志定值存储区域是否已初始化，当!=0xa55a时需要重新初始化
	TSettings	Settings;				//定值存储
	uint16 Reserve1[10];				//定值预留
	uint16 Settings_CRC;				//CRC校验
	/***系统设置区域***/
	uint16 SysCfg_flag;
	TSysCfg SysCfg;
	uint16 Reserve7[5];					//系统设置预留
	uint16 SysCfg_CRC;					//CRC校验
	/***工程选配存储***/
	uint16 DeviceModel_flag;
	TDeviceModel DeviceModel;
	uint16 Reserve4[5];
	uint16 DeviceModel_CRC;
	/***DI.DO可编程配置***/
	uint16 DiDoConfig_flag;
	TDIDOConfig DiDoConfig;
	uint16 Reserve5[4];
	uint16 DiDoConfig_CRC;
	/***保护精度系数区域***/
	uint16 Precision_Prot_flag;
	TPrecision Precision_Prot;			//保护精度系数
	uint16 Reserve2[2];					//预留
	uint16 Precision_Prot_CRC;
	/****测量精度系数****/
	uint16 Precision_Meas_flag;
	TPrecision Precision_Meas;			//测量精度系数
	uint16 Reserve3[2];
	uint16 Precision_Meas_CRC;
	/***SOE***/
	uint16 soe_flag;
	TSOESave SOESave;
	uint16 Reserve6[10];
	uint16 soe_CRC;				//预留，当前不做校验用
	/**** SAVE *****/
	uint16 save_flag;
	TSave save;
	uint16 Reserve8[12];
	uint16 save_CRC;			//预留，当前不做校验用
}TEeprom;		//1728 BYTE
//RTC时钟芯片中的数据结构
typedef struct{
	uint8 sec;		//秒
	uint8 min;		//分
	uint8 hour;		//小时
	uint8 week;		//星期
	uint8 date;		//日期
	uint8 mon;		//月
	uint8 year;		//年
}TRtcTime;
typedef struct{
	TRtcTime RtcTime;
}TRtc;
//定义EEPROM数据块划分
enum{
	EEPROM_BLOCK_SETTING,			//定值块
	EEPROM_BLOCK_SYSCFG,			//系统设置
	EEPROM_BLOCK_PRECPROT,		//保护精度系数
	EEPROM_BLOCK_PRECMEAS,		//测量精度系数
	EEPROM_BLOCK_DEVICEMODEL,	//工程选配存储
	EEPROM_BLOCK_DIDOCONFIG,	//DI.DO可编程配置
	EEPROM_BLOCK_SOE,				//SOE
	EEPROM_BLOCK_SAVE				//SAVE
};
//10的倍数
extern const uint32 TenMultiple[];
/*================================================================================
==================================================================================
==	RAM
==	1. RAM中数据存储格式
==	2.
==	3.
==	4.
==================================================================================
==================================================================================*/
#define NUM_SELFCHECK_RAM 8
#define NUM_HOTRAMAREA 4
typedef struct{
	uint16 hotRamArea[NUM_HOTRAMAREA];				//用于上电判断冷热启动的标志区域
	uint16 cpuflag;									//CPU冷热启动标志
	uint16 reset_type;								//复归标志
	uint16 selfcheck_Ram[NUM_SELFCHECK_RAM];		//用于上电内存自检和内存循环自检区域
}TRamCheck;
/************************************************************************/
//状态量
/************************************************************************/
typedef struct{
	unsigned motor_status:3;			//电机当前状态
	unsigned run_status:3;				//装置运行状态 调试态/运行态
}S_Status;
typedef union{
	uint16 i;
	S_Status b;
}TStatus;
//电机状态
enum{
	STATUS_STOP			=0,		//停止态
	STATUS_STARTING		=1,		//启动态
	STATUS_RUN			=2		//运行态
};
//装置运行状态
enum{
	STATUS_NORMAL		=0x01,	//正常运行态
	STATUS_DEBUG		=0x02	//调试态
};
/************************************************************************/
//总信号量
/************************************************************************/
typedef struct{
	unsigned fault : 1;				//事故总信号
	unsigned warning:1;			//告警总信号
	unsigned selfchk:1;			//自检故障总信号
	unsigned wave_prep:1;		//故障录波准备就绪	- 预留
	unsigned wave_ret:1;		//故障录波启动返回	- 预留
}S_TotalSignal;
typedef union{
	uint16 i;
	S_TotalSignal b;
}TTotalSignal;
/************************************************************************/
//  本次装置运行调试相关的一些信息
/************************************************************************/
typedef struct{
	/** NET1统计数据 **/
	uint16 Net1_RcvPackage;		//NET1接受数据包
	uint16 Net1_SentPackage;	//NET1发送数据包
	uint16 Net1_RcvByte;		//NET1发送字节
	uint16 Net1_SendByte;		//NET1接受字节
	/** NET2统计数据 **/
	uint16 Net2_RcvPackage;		//NET2接受数据包
	uint16 Net2_SentPackage;	//NET2发送数据包
	uint16 Net2_RcvByte;		//NET2发送字节
	uint16 Net2_SendByte;		//NET2接受字节
	/** GPS统计数据 **/
	uint16 GPS_UpEdge;			//GPS上升延计数
	/** 电度脉冲 **/
	uint16 Pulse1;
	uint16 Pulse2;
}S_DebugParam;
#define NUM_DEBUGPARAM (sizeof(S_DebugParam)/sizeof(uint16))
typedef union{
	uint16 Arr[NUM_DEBUGPARAM];
	S_DebugParam Stu;
}TDebugParam;
//信息点定义
enum{
	DBGP_NET1_RCVPACKAGE,
	DBGP_NET1_SENTPACKAGE,
	DBGP_NET1_RCVBYTE,
	DBGP_NET1_SENTBYTE,
	DBGP_NET2_RCVPACKAGE,
	DBGP_NET2_SENTPACKAGE,
	DBGP_NET2_RCVBYTE,
	DBGP_NET2_SENTBYTE,
	DBGP_GPS_UPEDGE,
	DBGP_PULSE1,
	DBGP_PULSE2
};
//装置初始化信息
enum{
	INIT_VERSION			=1,				//软件版本信息，加载时间
	INIT_DIDOCONFIG		=2,				//开入开出配置信息
	INIT_SYSCFG			=3,				//系统设置
	INIT_PASSWORD		=4,				//装置密码
	INIT_DEVICEMODEL	=5				//工程选配
};
enum{
	D0	=0x001,
	D1	=0x002,
	D2	=0x004,
	D3	=0x008,
	D4	=0x010,
	D5	=0x020,
	D6	=0x040,
	D7	=0x080,
	D8 = 0x100,
	D9 = 0x200,
	D10 = 0x400,
	D11 = 0x800
};
// __DATE__   __TIME__  编译时间


#endif
/* End of definition DataStruct.h --------------------------*/

