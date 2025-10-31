///////////////////////////////////////////////////////////////
//	文 件 名 : Resource.c
//	文件功能 : 资源文件
//	作    者 : YWS
//	创建时间 : 2025-08-11 10:40:42
//	项目名称 : 
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "LPCRes.h"
//字符串资源

#ifdef _DISP_CPU

#ifdef _ZILIB
	#define _PER_SIZE sizeof(uint16)
#else
	#define _PER_SIZE sizeof(char)
#endif


//------ ID_STRING_NONE --------
//无
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_NONE[]={10169};
#else
const char str_cn_ID_STRING_NONE[]="无";
#endif
//None
const char str_en_ID_STRING_NONE[]="None";

//------ ID_STRING_CONVEYOR_CTRL --------
//传送带控制
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONVEYOR_CTRL[]={10032,10123,10237,10155,10106};
#else
const char str_cn_ID_STRING_CONVEYOR_CTRL[]="传送带控制";
#endif
//Conveyor Ctrl
const char str_en_ID_STRING_CONVEYOR_CTRL[]="Conveyor Ctrl";

//------ ID_STRING_MLINE_UOVER_I --------
//一段母线过压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_UOVER_I[]={10079,10126,10071,10172,10251,10072};
#else
const char str_cn_ID_STRING_MLINE_UOVER_I[]="一段母线过压";
#endif
//MLine UOver I
const char str_en_ID_STRING_MLINE_UOVER_I[]="MLine UOver I";

//------ ID_STRING_MLINE_ULESS_I --------
//一段PT失压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_ULESS_I[]={10079,10126,80,84,10020,10072};
#else
const char str_cn_ID_STRING_MLINE_ULESS_I[]="一段PT失压";
#endif
//PT ULess I
const char str_en_ID_STRING_MLINE_ULESS_I[]="PT ULess I";

//------ ID_STRING_MLINE_EARTHING_I --------
//一段母线接地
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_EARTHING_I[]={10079,10126,10071,10172,10137,10152};
#else
const char str_cn_ID_STRING_MLINE_EARTHING_I[]="一段母线接地";
#endif
//MLine Earthing I
const char str_en_ID_STRING_MLINE_EARTHING_I[]="MLine Earthing I";

//------ ID_STRING_MLINE_PTDX_I --------
//一段PT断线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_PTDX_I[]={10079,10126,80,84,10127,10172};
#else
const char str_cn_ID_STRING_MLINE_PTDX_I[]="一段PT断线";
#endif
//PT Break I
const char str_en_ID_STRING_MLINE_PTDX_I[]="PT Break I";

//------ ID_STRING_MLINE_KZHLDX_I --------
//控制回路断线1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_KZHLDX_I[]={10155,10106,10154,10065,10127,10172,49};
#else
const char str_cn_ID_STRING_MLINE_KZHLDX_I[]="控制回路断线1";
#endif
//Ctrl.Cirut.Break I
const char str_en_ID_STRING_MLINE_KZHLDX_I[]="Ctrl.Cirut.Break I";

//------ ID_STRING_MLINE_UOVER_II --------
//二段母线过压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_UOVER_II[]={10254,10126,10071,10172,10251,10072};
#else
const char str_cn_ID_STRING_MLINE_UOVER_II[]="二段母线过压";
#endif
//MLine UOver II
const char str_en_ID_STRING_MLINE_UOVER_II[]="MLine UOver II";

//------ ID_STRING_MLINE_ULESS_II --------
//二段PT失压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_ULESS_II[]={10254,10126,80,84,10020,10072};
#else
const char str_cn_ID_STRING_MLINE_ULESS_II[]="二段PT失压";
#endif
//PT ULess II
const char str_en_ID_STRING_MLINE_ULESS_II[]="PT ULess II";

//------ ID_STRING_MLINE_EARTHING_II --------
//二段母线接地
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_EARTHING_II[]={10254,10126,10071,10172,10137,10152};
#else
const char str_cn_ID_STRING_MLINE_EARTHING_II[]="二段母线接地";
#endif
//MLine Earthing II
const char str_en_ID_STRING_MLINE_EARTHING_II[]="MLine Earthing II";

//------ ID_STRING_MLINE_PTDX_II --------
//二段PT断线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_PTDX_II[]={10254,10126,80,84,10127,10172};
#else
const char str_cn_ID_STRING_MLINE_PTDX_II[]="二段PT断线";
#endif
//PT Break II
const char str_en_ID_STRING_MLINE_PTDX_II[]="PT Break II";

//------ ID_STRING_MLINE_KZHLDX_II --------
//控制回路断线2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MLINE_KZHLDX_II[]={10155,10106,10154,10065,10127,10172,50};
#else
const char str_cn_ID_STRING_MLINE_KZHLDX_II[]="控制回路断线2";
#endif
//Ctrl.Cirut.Break II
const char str_en_ID_STRING_MLINE_KZHLDX_II[]="Ctrl.Cirut.Break II";

//------ ID_STRING_UOOVERCUT --------
//零序过压保护
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UOOVERCUT[]={10183,10226,10251,10072,10007,10013};
#else
const char str_cn_ID_STRING_UOOVERCUT[]="零序过压保护";
#endif
//Over 3U0
const char str_en_ID_STRING_UOOVERCUT[]="Over 3U0";

//------ ID_STRING_DICUT_I --------
//非电量1保护
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICUT_I[]={10107,10198,10090,49,10007,10013};
#else
const char str_cn_ID_STRING_DICUT_I[]="非电量1保护";
#endif
//Un-power1 Prot.
const char str_en_ID_STRING_DICUT_I[]="Un-power1 Prot.";

//------ ID_STRING_DICUT_II --------
//非电量2保护
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICUT_II[]={10107,10198,10090,50,10007,10013};
#else
const char str_cn_ID_STRING_DICUT_II[]="非电量2保护";
#endif
//Un-power2 Prot.
const char str_en_ID_STRING_DICUT_II[]="Un-power2 Prot.";

//------ ID_STRING_DICUT_III --------
//非电量3保护
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICUT_III[]={10107,10198,10090,51,10007,10013};
#else
const char str_cn_ID_STRING_DICUT_III[]="非电量3保护";
#endif
//Un-power3 Prot.
const char str_en_ID_STRING_DICUT_III[]="Un-power3 Prot.";

//------ ID_STRING_DICUT_IV --------
//非电量4保护
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICUT_IV[]={10107,10198,10090,52,10007,10013};
#else
const char str_cn_ID_STRING_DICUT_IV[]="非电量4保护";
#endif
//Un-power4 Prot.
const char str_en_ID_STRING_DICUT_IV[]="Un-power4 Prot.";

//------ ID_STRING_KZCUT --------
//控制回路断线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_KZCUT[]={10155,10106,10154,10065,10127,10172};
#else
const char str_cn_ID_STRING_KZCUT[]="控制回路断线";
#endif
//CTRL Circuit Breaken
const char str_en_ID_STRING_KZCUT[]="CTRL Circuit Breaken";

//------ ID_STRING_PT_PAIR --------
//自动并列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PT_PAIR[]={10144,10040,10004,10131};
#else
const char str_cn_ID_STRING_PT_PAIR[]="自动并列";
#endif
//PT Pair.
const char str_en_ID_STRING_PT_PAIR[]="PT Pair.";

//------ ID_STRING_PT_SPLIT --------
//手动解列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PT_SPLIT[]={10150,10040,10179,10131};
#else
const char str_cn_ID_STRING_PT_SPLIT[]="手动解列";
#endif
//PT Split.
const char str_en_ID_STRING_PT_SPLIT[]="PT Split.";

//------ ID_STRING_PT_SDPAIR --------
//手动并列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PT_SDPAIR[]={10150,10040,10004,10131};
#else
const char str_cn_ID_STRING_PT_SDPAIR[]="手动并列";
#endif
//SDPT Pair.
const char str_en_ID_STRING_PT_SDPAIR[]="SDPT Pair.";

//------ ID_STRING_ELSE --------
//参数设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ELSE[]={10124,10253,10200,10097};
#else
const char str_cn_ID_STRING_ELSE[]="参数设置";
#endif
//Others
const char str_en_ID_STRING_ELSE[]="Others";

//------ ID_STRING_SETVAL_EXIT --------
//退出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_EXIT[]={10119,10231};
#else
const char str_cn_ID_STRING_SETVAL_EXIT[]="退出";
#endif
//Exit
const char str_en_ID_STRING_SETVAL_EXIT[]="Exit";

//------ ID_STRING_SETVAL_WARNING --------
//投信
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_WARNING[]={10061,10102};
#else
const char str_cn_ID_STRING_SETVAL_WARNING[]="投信";
#endif
//Alarm  Enable
const char str_en_ID_STRING_SETVAL_WARNING[]="Alarm  Enable";

//------ ID_STRING_SETVAL_TRIP --------
//投跳
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_TRIP[]={10061,10240};
#else
const char str_cn_ID_STRING_SETVAL_TRIP[]="投跳";
#endif
//Trip  Enable
const char str_en_ID_STRING_SETVAL_TRIP[]="Trip  Enable";

//------ ID_STRING_SETVAL_DEVOTE --------
//投入
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_DEVOTE[]={10061,10209};
#else
const char str_cn_ID_STRING_SETVAL_DEVOTE[]="投入";
#endif
//Enable
const char str_en_ID_STRING_SETVAL_DEVOTE[]="Enable";

//------ ID_STRING_SETVAL_AUTO --------
//自动
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_AUTO[]={10144,10040};
#else
const char str_cn_ID_STRING_SETVAL_AUTO[]="自动";
#endif
//Auto
const char str_en_ID_STRING_SETVAL_AUTO[]="Auto";

//------ ID_STRING_SETVAL_MANUAL --------
//手动
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_MANUAL[]={10150,10040};
#else
const char str_cn_ID_STRING_SETVAL_MANUAL[]="手动";
#endif
//Manual
const char str_en_ID_STRING_SETVAL_MANUAL[]="Manual";

//------ ID_STRING_CONVEYOR_CTRL_MODE --------
//控制方式
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONVEYOR_CTRL_MODE[]={10155,10106,10082,10084};
#else
const char str_cn_ID_STRING_CONVEYOR_CTRL_MODE[]="控制方式";
#endif
//Ctrl. Mode
const char str_en_ID_STRING_CONVEYOR_CTRL_MODE[]="Ctrl. Mode";

//------ ID_STRING_CONVEYOR_PRODUCTION_NUM --------
//允许物品数量
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONVEYOR_PRODUCTION_NUM[]={10117,10218,10222,10066,10253,10090};
#else
const char str_cn_ID_STRING_CONVEYOR_PRODUCTION_NUM[]="允许物品数量";
#endif
//Prod. Num.
const char str_en_ID_STRING_CONVEYOR_PRODUCTION_NUM[]="Prod. Num.";

//------ ID_STRING_ACTMODE --------
//动作方式
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACTMODE[]={10040,10236,10082,10084};
#else
const char str_cn_ID_STRING_ACTMODE[]="动作方式";
#endif
//Action Type
const char str_en_ID_STRING_ACTMODE[]="Action Type";

//------ ID_STRING_I_VALUE --------
//电流定值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_I_VALUE[]={10198,10234,10024,10057};
#else
const char str_cn_ID_STRING_I_VALUE[]="电流定值";
#endif
//I Setting 
const char str_en_ID_STRING_I_VALUE[]="I Setting ";

//------ ID_STRING_V0_VALUE --------
//3U0电压定值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_V0_VALUE[]={51,85,48,10198,10072,10024,10057};
#else
const char str_cn_ID_STRING_V0_VALUE[]="3U0电压定值";
#endif
//3U0 Setting
const char str_en_ID_STRING_V0_VALUE[]="3U0 Setting";

//------ ID_STRING_V_VALUE --------
//电压定值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_V_VALUE[]={10198,10072,10024,10057};
#else
const char str_cn_ID_STRING_V_VALUE[]="电压定值";
#endif
//U Setting 
const char str_en_ID_STRING_V_VALUE[]="U Setting ";

//------ ID_STRING_TIME_VALUE --------
//整定时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_TIME_VALUE[]={10249,10024,10047,10186};
#else
const char str_cn_ID_STRING_TIME_VALUE[]="整定时间";
#endif
//T Setting 
const char str_en_ID_STRING_TIME_VALUE[]="T Setting ";

//------ ID_STRING_PTDX_LOCKON --------
//PTDX闭锁方式
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PTDX_LOCKON[]={80,84,68,88,10145,10239,10082,10084};
#else
const char str_cn_ID_STRING_PTDX_LOCKON[]="PTDX闭锁方式";
#endif
//PTDX  Latched 
const char str_en_ID_STRING_PTDX_LOCKON[]="PTDX  Latched ";

//------ ID_STRING_SWITCH1_LOCKON --------
//DI1闭锁方式
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SWITCH1_LOCKON[]={68,73,49,10145,10239,10082,10084};
#else
const char str_cn_ID_STRING_SWITCH1_LOCKON[]="DI1闭锁方式";
#endif
//Switch1 Latched
const char str_en_ID_STRING_SWITCH1_LOCKON[]="Switch1 Latched";

//------ ID_STRING_RATEDI --------
//额定电流
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RATEDI[]={10219,10024,10198,10234};
#else
const char str_cn_ID_STRING_RATEDI[]="额定电流";
#endif
//Rated Current 
const char str_en_ID_STRING_RATEDI[]="Rated Current ";

//------ ID_STRING_SWITCHOVERTIME --------
//开关合跳超时
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SWITCHOVERTIME[]={10029,10153,10128,10240,10034,10047};
#else
const char str_cn_ID_STRING_SWITCHOVERTIME[]="开关合跳超时";
#endif
//Switch Overtime
const char str_en_ID_STRING_SWITCHOVERTIME[]="Switch Overtime";

//------ ID_STRING_DICONFIG_DI1 --------
//开入1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI1[]={10029,10209,49};
#else
const char str_cn_ID_STRING_DICONFIG_DI1[]="开入1";
#endif
//KI1
const char str_en_ID_STRING_DICONFIG_DI1[]="KI1";

//------ ID_STRING_DICONFIG_DI2 --------
//开入2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI2[]={10029,10209,50};
#else
const char str_cn_ID_STRING_DICONFIG_DI2[]="开入2";
#endif
//KI2
const char str_en_ID_STRING_DICONFIG_DI2[]="KI2";

//------ ID_STRING_DICONFIG_DI3 --------
//开入3
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI3[]={10029,10209,51};
#else
const char str_cn_ID_STRING_DICONFIG_DI3[]="开入3";
#endif
//KI3
const char str_en_ID_STRING_DICONFIG_DI3[]="KI3";

//------ ID_STRING_DICONFIG_DI4 --------
//开入4
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI4[]={10029,10209,52};
#else
const char str_cn_ID_STRING_DICONFIG_DI4[]="开入4";
#endif
//KI4
const char str_en_ID_STRING_DICONFIG_DI4[]="KI4";

//------ ID_STRING_DICONFIG_DI5 --------
//开入5
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI5[]={10029,10209,53};
#else
const char str_cn_ID_STRING_DICONFIG_DI5[]="开入5";
#endif
//KI5
const char str_en_ID_STRING_DICONFIG_DI5[]="KI5";

//------ ID_STRING_DICONFIG_DI6 --------
//开入6
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI6[]={10029,10209,54};
#else
const char str_cn_ID_STRING_DICONFIG_DI6[]="开入6";
#endif
//KI6
const char str_en_ID_STRING_DICONFIG_DI6[]="KI6";

//------ ID_STRING_DICONFIG_DI7 --------
//开入7
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI7[]={10029,10209,55};
#else
const char str_cn_ID_STRING_DICONFIG_DI7[]="开入7";
#endif
//KI7
const char str_en_ID_STRING_DICONFIG_DI7[]="KI7";

//------ ID_STRING_DICONFIG_DI8 --------
//开入8
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI8[]={10029,10209,56};
#else
const char str_cn_ID_STRING_DICONFIG_DI8[]="开入8";
#endif
//KI8
const char str_en_ID_STRING_DICONFIG_DI8[]="KI8";

//------ ID_STRING_DICONFIG_DI9 --------
//开入9
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI9[]={10029,10209,57};
#else
const char str_cn_ID_STRING_DICONFIG_DI9[]="开入9";
#endif
//DI9
const char str_en_ID_STRING_DICONFIG_DI9[]="DI9";

//------ ID_STRING_DICONFIG_DI10 --------
//开入10
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI10[]={10029,10209,49,48};
#else
const char str_cn_ID_STRING_DICONFIG_DI10[]="开入10";
#endif
//DI10
const char str_en_ID_STRING_DICONFIG_DI10[]="DI10";

//------ ID_STRING_DICONFIG_DI11 --------
//开入11
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI11[]={10029,10209,49,49};
#else
const char str_cn_ID_STRING_DICONFIG_DI11[]="开入11";
#endif
//DI11
const char str_en_ID_STRING_DICONFIG_DI11[]="DI11";

//------ ID_STRING_DICONFIG_DI12 --------
//开入12
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI12[]={10029,10209,49,50};
#else
const char str_cn_ID_STRING_DICONFIG_DI12[]="开入12";
#endif
//DI12
const char str_en_ID_STRING_DICONFIG_DI12[]="DI12";

//------ ID_STRING_DICONFIG_DI13 --------
//开入13
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI13[]={10029,10209,49,51};
#else
const char str_cn_ID_STRING_DICONFIG_DI13[]="开入13";
#endif
//DI13
const char str_en_ID_STRING_DICONFIG_DI13[]="DI13";

//------ ID_STRING_DICONFIG_DI14 --------
//开入14
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI14[]={10029,10209,49,52};
#else
const char str_cn_ID_STRING_DICONFIG_DI14[]="开入14";
#endif
//DI14
const char str_en_ID_STRING_DICONFIG_DI14[]="DI14";

//------ ID_STRING_DICONFIG_DI15 --------
//开入15
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI15[]={10029,10209,49,53};
#else
const char str_cn_ID_STRING_DICONFIG_DI15[]="开入15";
#endif
//DI15
const char str_en_ID_STRING_DICONFIG_DI15[]="DI15";

//------ ID_STRING_DICONFIG_DI16 --------
//开入16
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_DI16[]={10029,10209,49,54};
#else
const char str_cn_ID_STRING_DICONFIG_DI16[]="开入16";
#endif
//DI16
const char str_en_ID_STRING_DICONFIG_DI16[]="DI16";

//------ ID_STRING_DICONFIG_TRIPPOS1 --------
//跳位1节点
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_TRIPPOS1[]={10240,10078,49,10160,10182};
#else
const char str_cn_ID_STRING_DICONFIG_TRIPPOS1[]="跳位1节点";
#endif
//Tirp1 Status
const char str_en_ID_STRING_DICONFIG_TRIPPOS1[]="Tirp1 Status";

//------ ID_STRING_DICONFIG_CLOSEPOS1 --------
//合位1节点
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_CLOSEPOS1[]={10128,10078,49,10160,10182};
#else
const char str_cn_ID_STRING_DICONFIG_CLOSEPOS1[]="合位1节点";
#endif
//Close1 Status
const char str_en_ID_STRING_DICONFIG_CLOSEPOS1[]="Close1 Status";

//------ ID_STRING_DICONFIG_TRIPPOS2 --------
//跳位2节点
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_TRIPPOS2[]={10240,10078,50,10160,10182};
#else
const char str_cn_ID_STRING_DICONFIG_TRIPPOS2[]="跳位2节点";
#endif
//Tirp2 Status
const char str_en_ID_STRING_DICONFIG_TRIPPOS2[]="Tirp2 Status";

//------ ID_STRING_DICONFIG_CLOSEPOS2 --------
//合位3节点
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_CLOSEPOS2[]={10128,10078,51,10160,10182};
#else
const char str_cn_ID_STRING_DICONFIG_CLOSEPOS2[]="合位3节点";
#endif
//Close2 Status
const char str_en_ID_STRING_DICONFIG_CLOSEPOS2[]="Close2 Status";

//------ ID_STRING_DICONFIG_RESET --------
//复归
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_RESET[]={10049,10202};
#else
const char str_cn_ID_STRING_DICONFIG_RESET[]="复归";
#endif
//Revert
const char str_en_ID_STRING_DICONFIG_RESET[]="Revert";

//------ ID_STRING_DICONFIG_YF --------
//远方
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_YF[]={10063,10082};
#else
const char str_cn_ID_STRING_DICONFIG_YF[]="远方";
#endif
//Remote
const char str_en_ID_STRING_DICONFIG_YF[]="Remote";

//------ ID_STRING_DICONFIG_CHECK_IN --------
//入口检测
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_CHECK_IN[]={10209,10161,10211,10178};
#else
const char str_cn_ID_STRING_DICONFIG_CHECK_IN[]="入口检测";
#endif
//Check In
const char str_en_ID_STRING_DICONFIG_CHECK_IN[]="Check In";

//------ ID_STRING_DICONFIG_CHECK_OUT --------
//出口检测
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_CHECK_OUT[]={10231,10161,10211,10178};
#else
const char str_cn_ID_STRING_DICONFIG_CHECK_OUT[]="出口检测";
#endif
//Check Out
const char str_en_ID_STRING_DICONFIG_CHECK_OUT[]="Check Out";

//------ ID_STRING_DICONFIG_CHECK_PRODUTION --------
//物品检测
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_CHECK_PRODUTION[]={10222,10066,10211,10178};
#else
const char str_cn_ID_STRING_DICONFIG_CHECK_PRODUTION[]="物品检测";
#endif
//Check Production
const char str_en_ID_STRING_DICONFIG_CHECK_PRODUTION[]="Check Production";

//------ ID_STRING_DICONFIG_SCWZ --------
//手车位置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_SCWZ[]={10150,10054,10078,10097};
#else
const char str_cn_ID_STRING_DICONFIG_SCWZ[]="手车位置";
#endif
//S.C.Location
const char str_en_ID_STRING_DICONFIG_SCWZ[]="S.C.Location";

//------ ID_STRING_DICONFIG_SC_WORK_POS_I --------
//手车工作位置1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_SC_WORK_POS_I[]={10150,10054,10012,10236,10078,10097,49};
#else
const char str_cn_ID_STRING_DICONFIG_SC_WORK_POS_I[]="手车工作位置1";
#endif
//S.C.Pos.1
const char str_en_ID_STRING_DICONFIG_SC_WORK_POS_I[]="S.C.Pos.1";

//------ ID_STRING_DICONFIG_SC_WORK_POS_II --------
//手车工作位置2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_SC_WORK_POS_II[]={10150,10054,10012,10236,10078,10097,50};
#else
const char str_cn_ID_STRING_DICONFIG_SC_WORK_POS_II[]="手车工作位置2";
#endif
//S.C.Pos.2
const char str_en_ID_STRING_DICONFIG_SC_WORK_POS_II[]="S.C.Pos.2";

//------ ID_STRING_DICONFIG_SWITCH1 --------
//非电量1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_SWITCH1[]={10107,10198,10090,49};
#else
const char str_cn_ID_STRING_DICONFIG_SWITCH1[]="非电量1";
#endif
//UnPower 1
const char str_en_ID_STRING_DICONFIG_SWITCH1[]="UnPower 1";

//------ ID_STRING_DICONFIG_SWITCH2 --------
//非电量2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_SWITCH2[]={10107,10198,10090,50};
#else
const char str_cn_ID_STRING_DICONFIG_SWITCH2[]="非电量2";
#endif
//UnPower 2
const char str_en_ID_STRING_DICONFIG_SWITCH2[]="UnPower 2";

//------ ID_STRING_DICONFIG_SWITCH3 --------
//非电量3
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_SWITCH3[]={10107,10198,10090,51};
#else
const char str_cn_ID_STRING_DICONFIG_SWITCH3[]="非电量3";
#endif
//UnPower 3
const char str_en_ID_STRING_DICONFIG_SWITCH3[]="UnPower 3";

//------ ID_STRING_DICONFIG_SWITCH4 --------
//非电量4
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_SWITCH4[]={10107,10198,10090,52};
#else
const char str_cn_ID_STRING_DICONFIG_SWITCH4[]="非电量4";
#endif
//UnPower 4
const char str_en_ID_STRING_DICONFIG_SWITCH4[]="UnPower 4";

//------ ID_STRING_DICONFIG_WORK_PT1 --------
//1#PT工作位置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_WORK_PT1[]={49,35,80,84,10012,10236,10078,10097};
#else
const char str_cn_ID_STRING_DICONFIG_WORK_PT1[]="1#PT工作位置";
#endif
//1#PT Work
const char str_en_ID_STRING_DICONFIG_WORK_PT1[]="1#PT Work";

//------ ID_STRING_DICONFIG_WORK_PT2 --------
//2#PT工作位置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_WORK_PT2[]={50,35,80,84,10012,10236,10078,10097};
#else
const char str_cn_ID_STRING_DICONFIG_WORK_PT2[]="2#PT工作位置";
#endif
//2#PT Work
const char str_en_ID_STRING_DICONFIG_WORK_PT2[]="2#PT Work";

//------ ID_STRING_DICONFIG_PT_CAN_PAIR --------
//并列允许
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_PT_CAN_PAIR[]={10004,10131,10117,10218};
#else
const char str_cn_ID_STRING_DICONFIG_PT_CAN_PAIR[]="并列允许";
#endif
//Enable Pair
const char str_en_ID_STRING_DICONFIG_PT_CAN_PAIR[]="Enable Pair";

//------ ID_STRING_DICONFIG_WORK_MLKGWZ --------
//母联开关位置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_WORK_MLKGWZ[]={10071,10030,10029,10153,10078,10097};
#else
const char str_cn_ID_STRING_DICONFIG_WORK_MLKGWZ[]="母联开关位置";
#endif
//MLKGWZ
const char str_en_ID_STRING_DICONFIG_WORK_MLKGWZ[]="MLKGWZ";

//------ ID_STRING_DICONFIG_BAK --------
//备用开入
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_BAK[]={10070,10096,10029,10209};
#else
const char str_cn_ID_STRING_DICONFIG_BAK[]="备用开入";
#endif
//DI BAK
const char str_en_ID_STRING_DICONFIG_BAK[]="DI BAK";

//------ ID_STRING_DICONFIG_PULSE2 --------
//电度脉冲2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_PULSE2[]={10198,10111,10232,10192,50};
#else
const char str_cn_ID_STRING_DICONFIG_PULSE2[]="电度脉冲2";
#endif
//Impulse 2
const char str_en_ID_STRING_DICONFIG_PULSE2[]="Impulse 2";

//------ ID_STRING_DICONFIG_PULSE1 --------
//电度脉冲1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_PULSE1[]={10198,10111,10232,10192,49};
#else
const char str_cn_ID_STRING_DICONFIG_PULSE1[]="电度脉冲1";
#endif
//Impulse 1
const char str_en_ID_STRING_DICONFIG_PULSE1[]="Impulse 1";

//------ ID_STRING_DICONFIG_FD_SWITCH_POS --------
//分段开关位置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_FD_SWITCH_POS[]={10148,10126,10029,10153,10078,10097};
#else
const char str_cn_ID_STRING_DICONFIG_FD_SWITCH_POS[]="分段开关位置";
#endif
//FD.Switch
const char str_en_ID_STRING_DICONFIG_FD_SWITCH_POS[]="FD.Switch";

//------ ID_STRING_DICONFIG_24V --------
//24V电源监视
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DICONFIG_24V[]={50,52,86,10198,10051,10175,10138};
#else
const char str_cn_ID_STRING_DICONFIG_24V[]="24V电源监视";
#endif
//24 Power Monitor
const char str_en_ID_STRING_DICONFIG_24V[]="24 Power Monitor";

//------ ID_STRING_UNDEFINED --------
//未定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UNDEFINED[]={10050,10024,10194};
#else
const char str_cn_ID_STRING_UNDEFINED[]="未定义";
#endif
//Undefine
const char str_en_ID_STRING_UNDEFINED[]="Undefine";

//------ ID_STRING_DEFAULT --------
//缺省定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEFAULT[]={10046,10001,10024,10194};
#else
const char str_cn_ID_STRING_DEFAULT[]="缺省定义";
#endif
//Default
const char str_en_ID_STRING_DEFAULT[]="Default";

//------ ID_STRING_DOCONFIG_PROT_TRIP --------
//保护跳闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PROT_TRIP[]={10007,10013,10240,10006};
#else
const char str_cn_ID_STRING_DOCONFIG_PROT_TRIP[]="保护跳闸";
#endif
//Prot. Trip
const char str_en_ID_STRING_DOCONFIG_PROT_TRIP[]="Prot. Trip";

//------ ID_STRING_DOCONFIG_REMOTE_TRIP --------
//遥控跳闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_REMOTE_TRIP[]={10011,10155,10240,10006};
#else
const char str_cn_ID_STRING_DOCONFIG_REMOTE_TRIP[]="遥控跳闸";
#endif
//Remote Trip
const char str_en_ID_STRING_DOCONFIG_REMOTE_TRIP[]="Remote Trip";

//------ ID_STRING_DOCONFIG_REMOTE_CLOSE --------
//遥控合闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_REMOTE_CLOSE[]={10011,10155,10128,10006};
#else
const char str_cn_ID_STRING_DOCONFIG_REMOTE_CLOSE[]="遥控合闸";
#endif
//Remote Close
const char str_en_ID_STRING_DOCONFIG_REMOTE_CLOSE[]="Remote Close";

//------ ID_STRING_DO_PROT_WARN_SIGNAL --------
//告警信号
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_PROT_WARN_SIGNAL[]={10196,10042,10102,10101};
#else
const char str_cn_ID_STRING_DO_PROT_WARN_SIGNAL[]="告警信号";
#endif
//Warn.Signal
const char str_en_ID_STRING_DO_PROT_WARN_SIGNAL[]="Warn.Signal";

//------ ID_STRING_DO_FAULT --------
//故障输出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_FAULT[]={10115,10130,10190,10231};
#else
const char str_cn_ID_STRING_DO_FAULT[]="故障输出";
#endif
//Fault Signal
const char str_en_ID_STRING_DO_FAULT[]="Fault Signal";

//------ ID_STRING_DO_SELFTEST --------
//装置故障
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_SELFTEST[]={10044,10097,10115,10130};
#else
const char str_cn_ID_STRING_DO_SELFTEST[]="装置故障";
#endif
//Device Fault 
const char str_en_ID_STRING_DO_SELFTEST[]="Device Fault ";

//------ ID_STRING_DO_SIGNALTRIP --------
//故障跳闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_SIGNALTRIP[]={10115,10130,10240,10006};
#else
const char str_cn_ID_STRING_DO_SIGNALTRIP[]="故障跳闸";
#endif
//Fault Trip
const char str_en_ID_STRING_DO_SIGNALTRIP[]="Fault Trip";

//------ ID_STRING_DO_SIGNALWARNING --------
//故障告警
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_SIGNALWARNING[]={10115,10130,10196,10042};
#else
const char str_cn_ID_STRING_DO_SIGNALWARNING[]="故障告警";
#endif
//Fault Alarm
const char str_en_ID_STRING_DO_SIGNALWARNING[]="Fault Alarm";

//------ ID_STRING_DOCONFIG_PROT_ACT_SIGNAL --------
//保护动作信号
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PROT_ACT_SIGNAL[]={10007,10013,10040,10236,10102,10101};
#else
const char str_cn_ID_STRING_DOCONFIG_PROT_ACT_SIGNAL[]="保护动作信号";
#endif
//Prot.Act.Signal
const char str_en_ID_STRING_DOCONFIG_PROT_ACT_SIGNAL[]="Prot.Act.Signal";

//------ ID_STRING_DOCONFIG_PROT_QD --------
//保护启动
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PROT_QD[]={10007,10013,10229,10040};
#else
const char str_cn_ID_STRING_DOCONFIG_PROT_QD[]="保护启动";
#endif
//Prot.Start
const char str_en_ID_STRING_DOCONFIG_PROT_QD[]="Prot.Start";

//------ ID_STRING_DOCONFIG_BAK --------
//备用开出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_BAK[]={10070,10096,10029,10231};
#else
const char str_cn_ID_STRING_DOCONFIG_BAK[]="备用开出";
#endif
//DO BAK
const char str_en_ID_STRING_DOCONFIG_BAK[]="DO BAK";

//------ ID_STRING_DOCONFIG_PT_PAIR1 --------
//传送带开关
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR1[]={10032,10123,10237,10029,10153};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR1[]="传送带开关";
#endif
//Conveyer Ctrl.
const char str_en_ID_STRING_DOCONFIG_PT_PAIR1[]="Conveyer Ctrl.";

//------ ID_STRING_DOCONFIG_PT_PAIR2 --------
//机械臂开关
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR2[]={10245,10056,10162,10029,10153};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR2[]="机械臂开关";
#endif
//M.Arm Ctrl.
const char str_en_ID_STRING_DOCONFIG_PT_PAIR2[]="M.Arm Ctrl.";

//------ ID_STRING_DOCONFIG_PT_PAIR3 --------
//开出3
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR3[]={10029,10231,51};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR3[]="开出3";
#endif
//DO3
const char str_en_ID_STRING_DOCONFIG_PT_PAIR3[]="DO3";

//------ ID_STRING_DOCONFIG_PT_PAIR4 --------
//开出4
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR4[]={10029,10231,52};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR4[]="开出4";
#endif
//DO4
const char str_en_ID_STRING_DOCONFIG_PT_PAIR4[]="DO4";

//------ ID_STRING_DOCONFIG_PT_PAIR5 --------
//开出5
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR5[]={10029,10231,53};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR5[]="开出5";
#endif
//DO5
const char str_en_ID_STRING_DOCONFIG_PT_PAIR5[]="DO5";

//------ ID_STRING_DOCONFIG_PT_PAIR6 --------
//并列口6J
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR6[]={10004,10131,10161,54,74};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR6[]="并列口6J";
#endif
//PT Pair6
const char str_en_ID_STRING_DOCONFIG_PT_PAIR6[]="PT Pair6";

//------ ID_STRING_DOCONFIG_PT_PAIR7 --------
//并列口7J
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR7[]={10004,10131,10161,55,74};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR7[]="并列口7J";
#endif
//PT Pair7
const char str_en_ID_STRING_DOCONFIG_PT_PAIR7[]="PT Pair7";

//------ ID_STRING_DOCONFIG_PT_PAIR8 --------
//并列口8J
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR8[]={10004,10131,10161,56,74};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR8[]="并列口8J";
#endif
//PT Pair8
const char str_en_ID_STRING_DOCONFIG_PT_PAIR8[]="PT Pair8";

//------ ID_STRING_DOCONFIG_MLINE_I_ULESS --------
//一母线失压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_I_ULESS[]={10079,10071,10172,10020,10072};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_I_ULESS[]="一母线失压";
#endif
//MLine I ULess
const char str_en_ID_STRING_DOCONFIG_MLINE_I_ULESS[]="MLine I ULess";

//------ ID_STRING_DOCONFIG_MLINE_I_EARTHING --------
//一母线接地
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_I_EARTHING[]={10079,10071,10172,10137,10152};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_I_EARTHING[]="一母线接地";
#endif
//MLine I Earthing
const char str_en_ID_STRING_DOCONFIG_MLINE_I_EARTHING[]="MLine I Earthing";

//------ ID_STRING_DOCONFIG_MLINE_I_PTDX --------
//一母线断线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_I_PTDX[]={10079,10071,10172,10127,10172};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_I_PTDX[]="一母线断线";
#endif
//MLine I PTDX
const char str_en_ID_STRING_DOCONFIG_MLINE_I_PTDX[]="MLine I PTDX";

//------ ID_STRING_DOCONFIG_MLINE_II_ULESS --------
//二母线失压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_II_ULESS[]={10254,10071,10172,10020,10072};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_II_ULESS[]="二母线失压";
#endif
//MLine II ULess
const char str_en_ID_STRING_DOCONFIG_MLINE_II_ULESS[]="MLine II ULess";

//------ ID_STRING_DOCONFIG_MLINE_II_EARTHING --------
//二母线接地
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_II_EARTHING[]={10254,10071,10172,10137,10152};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_II_EARTHING[]="二母线接地";
#endif
//MLine II Earthing
const char str_en_ID_STRING_DOCONFIG_MLINE_II_EARTHING[]="MLine II Earthing";

//------ ID_STRING_DOCONFIG_MLINE_II_PTDX --------
//二母线断线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_II_PTDX[]={10254,10071,10172,10127,10172};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_II_PTDX[]="二母线断线";
#endif
//MLine II PTDX
const char str_en_ID_STRING_DOCONFIG_MLINE_II_PTDX[]="MLine II PTDX";

//------ ID_STRING_DOCONFIG_PT_PAIR --------
//PT并列出口
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_PT_PAIR[]={80,84,10004,10131,10231,10161};
#else
const char str_cn_ID_STRING_DOCONFIG_PT_PAIR[]="PT并列出口";
#endif
//PT Pair.
const char str_en_ID_STRING_DOCONFIG_PT_PAIR[]="PT Pair.";

//------ ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I --------
//一母线跳闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I[]={10079,10071,10172,10240,10006};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I[]="一母线跳闸";
#endif
//MLine I Trip
const char str_en_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I[]="MLine I Trip";

//------ ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II --------
//二母线跳闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II[]={10254,10071,10172,10240,10006};
#else
const char str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II[]="二母线跳闸";
#endif
//MLine II Trip
const char str_en_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II[]="MLine II Trip";

//------ ID_STRING_DM_MOTORUE --------
//额定电压等级
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MOTORUE[]={10219,10024,10198,10072,10110,10060};
#else
const char str_cn_ID_STRING_DM_MOTORUE[]="额定电压等级";
#endif
//Rated Voltige \nLevel
const char str_en_ID_STRING_DM_MOTORUE[]="Rated Voltige \nLevel";

//------ ID_STRING_DM_MOTORUE_100V --------
//100V
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MOTORUE_100V[]={49,48,48,86};
#else
const char str_cn_ID_STRING_DM_MOTORUE_100V[]="100V";
#endif
//100V
const char str_en_ID_STRING_DM_MOTORUE_100V[]="100V";

//------ ID_STRING_DM_MOTORUE_380V --------
//57.7V
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MOTORUE_380V[]={53,55,46,55,86};
#else
const char str_cn_ID_STRING_DM_MOTORUE_380V[]="57.7V";
#endif
//57.7V
const char str_en_ID_STRING_DM_MOTORUE_380V[]="57.7V";

//------ ID_STRING_DM_MOTORIE --------
//额定电流等级
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MOTORIE[]={10219,10024,10198,10234,10110,10060};
#else
const char str_cn_ID_STRING_DM_MOTORIE[]="额定电流等级";
#endif
//Rated Current \nLever
const char str_en_ID_STRING_DM_MOTORIE[]="Rated Current \nLever";

//------ ID_STRING_DM_MOTORIE_1A --------
//1A
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MOTORIE_1A[]={49,65};
#else
const char str_cn_ID_STRING_DM_MOTORIE_1A[]="1A";
#endif
//1A
const char str_en_ID_STRING_DM_MOTORIE_1A[]="1A";

//------ ID_STRING_DM_MOTORIE_5A --------
//5A
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MOTORIE_5A[]={53,65};
#else
const char str_cn_ID_STRING_DM_MOTORIE_5A[]="5A";
#endif
//5A
const char str_en_ID_STRING_DM_MOTORIE_5A[]="5A";

//------ ID_STRING_HAVE --------
//有
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_HAVE[]={10134};
#else
const char str_cn_ID_STRING_HAVE[]="有";
#endif
//Have
const char str_en_ID_STRING_HAVE[]="Have";

//------ ID_STRING_HAVENOT --------
//无
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_HAVENOT[]={10169};
#else
const char str_cn_ID_STRING_HAVENOT[]="无";
#endif
//Non
const char str_en_ID_STRING_HAVENOT[]="Non";

//------ ID_STRING_DM_MODEL --------
//功能选配
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MODEL[]={10016,10166,10003,10188};
#else
const char str_cn_ID_STRING_DM_MODEL[]="功能选配";
#endif
//Fuction Cfg.
const char str_en_ID_STRING_DM_MODEL[]="Fuction Cfg.";

//------ ID_STRING_DM_MODEL_P --------
//电能脉冲
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MODEL_P[]={10198,10166,10232,10192};
#else
const char str_cn_ID_STRING_DM_MODEL_P[]="电能脉冲";
#endif
//Energy Impulse 
const char str_en_ID_STRING_DM_MODEL_P[]="Energy Impulse ";

//------ ID_STRING_DM_MODEL_A --------
//4~20ma输出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_MODEL_A[]={52,126,50,48,109,97,10190,10231};
#else
const char str_cn_ID_STRING_DM_MODEL_A[]="4~20ma输出";
#endif
//4-20mA Output
const char str_en_ID_STRING_DM_MODEL_A[]="4-20mA Output";

//------ ID_STRING_DM_DIDOCONFIG --------
//开入开出定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_DIDOCONFIG[]={10029,10209,10029,10231,10024,10194};
#else
const char str_cn_ID_STRING_DM_DIDOCONFIG[]="开入开出定义";
#endif
//DI/DO Cfg.
const char str_en_ID_STRING_DM_DIDOCONFIG[]="DI/DO Cfg.";

//------ ID_STRING_DM_DIDOCONFIG_DEFAULT --------
//缺省定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_DIDOCONFIG_DEFAULT[]={10046,10001,10024,10194};
#else
const char str_cn_ID_STRING_DM_DIDOCONFIG_DEFAULT[]="缺省定义";
#endif
//Define
const char str_en_ID_STRING_DM_DIDOCONFIG_DEFAULT[]="Define";

//------ ID_STRING_DM_DIDOCONFIG_PREDEFINE --------
//预定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_DIDOCONFIG_PREDEFINE[]={10014,10024,10194};
#else
const char str_cn_ID_STRING_DM_DIDOCONFIG_PREDEFINE[]="预定义";
#endif
//Predefine
const char str_en_ID_STRING_DM_DIDOCONFIG_PREDEFINE[]="Predefine";

//------ ID_STRING_DM_DIDOCONFIG_CUSTOM --------
//自定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_DIDOCONFIG_CUSTOM[]={10144,10024,10194};
#else
const char str_cn_ID_STRING_DM_DIDOCONFIG_CUSTOM[]="自定义";
#endif
//Selfdefine
const char str_en_ID_STRING_DM_DIDOCONFIG_CUSTOM[]="Selfdefine";

//------ ID_STRING_DM_BREAKERPOS --------
//开关位置判断
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_BREAKERPOS[]={10029,10153,10078,10097,10132,10127};
#else
const char str_cn_ID_STRING_DM_BREAKERPOS[]="开关位置判断";
#endif
//Judge  switch STA.
const char str_en_ID_STRING_DM_BREAKERPOS[]="Judge  switch STA.";

//------ ID_STRING_DM_BREAKERPOS_NONE --------
//不判
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_BREAKERPOS_NONE[]={10076,10132};
#else
const char str_cn_ID_STRING_DM_BREAKERPOS_NONE[]="不判";
#endif
//Non
const char str_en_ID_STRING_DM_BREAKERPOS_NONE[]="Non";

//------ ID_STRING_DM_BREAKERPOS_BYTRIPPOS --------
//跳位判
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_BREAKERPOS_BYTRIPPOS[]={10240,10078,10132};
#else
const char str_cn_ID_STRING_DM_BREAKERPOS_BYTRIPPOS[]="跳位判";
#endif
//By Trip STA.
const char str_en_ID_STRING_DM_BREAKERPOS_BYTRIPPOS[]="By Trip STA.";

//------ ID_STRING_DM_BREAKERPOS_BYCLOSEPOS --------
//合位判
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_BREAKERPOS_BYCLOSEPOS[]={10128,10078,10132};
#else
const char str_cn_ID_STRING_DM_BREAKERPOS_BYCLOSEPOS[]="合位判";
#endif
//By Close STA.
const char str_en_ID_STRING_DM_BREAKERPOS_BYCLOSEPOS[]="By Close STA.";

//------ ID_STRING_DM_BREAKERPOS_BYBOTHPOS --------
//合跳都判
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_BREAKERPOS_BYBOTHPOS[]={10128,10240,10080,10132};
#else
const char str_cn_ID_STRING_DM_BREAKERPOS_BYBOTHPOS[]="合跳都判";
#endif
//By Trip&Close
const char str_en_ID_STRING_DM_BREAKERPOS_BYBOTHPOS[]="By Trip&Close";

//------ ID_STRING_DM_U0MODE --------
//零序电压方式选择
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_U0MODE[]={10183,10226,10198,10072,10082,10084,10003,10225};
#else
const char str_cn_ID_STRING_DM_U0MODE[]="零序电压方式选择";
#endif
//Zero U SEQ.
const char str_en_ID_STRING_DM_U0MODE[]="Zero U SEQ.";

//------ ID_STRING_DM_I0MODE --------
//零序电流方式选择
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_I0MODE[]={10183,10226,10198,10234,10082,10084,10003,10225};
#else
const char str_cn_ID_STRING_DM_I0MODE[]="零序电流方式选择";
#endif
//Zero I SEQ.
const char str_en_ID_STRING_DM_I0MODE[]="Zero I SEQ.";

//------ ID_STRING_DM_I0MODE_SELF --------
//自产零序
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_I0MODE_SELF[]={10144,10243,10183,10226};
#else
const char str_cn_ID_STRING_DM_I0MODE_SELF[]="自产零序";
#endif
//Calc Zero
const char str_en_ID_STRING_DM_I0MODE_SELF[]="Calc Zero";

//------ ID_STRING_DM_I0MODE_OUT --------
//外接零序
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DM_I0MODE_OUT[]={10180,10137,10183,10226};
#else
const char str_cn_ID_STRING_DM_I0MODE_OUT[]="外接零序";
#endif
//Out Zero
const char str_en_ID_STRING_DM_I0MODE_OUT[]="Out Zero";

//------ ID_STRING_ENABLE --------
//允许
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ENABLE[]={10117,10218};
#else
const char str_cn_ID_STRING_ENABLE[]="允许";
#endif
//Enable
const char str_en_ID_STRING_ENABLE[]="Enable";

//------ ID_STRING_DISABLE --------
//禁止
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DISABLE[]={10247,10074};
#else
const char str_cn_ID_STRING_DISABLE[]="禁止";
#endif
//Disable
const char str_en_ID_STRING_DISABLE[]="Disable";

//------ ID_STRING_PASSWORD --------
//用户密码
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PASSWORD[]={10096,10019,10165,10207};
#else
const char str_cn_ID_STRING_PASSWORD[]="用户密码";
#endif
//Passward
const char str_en_ID_STRING_PASSWORD[]="Passward";

//------ ID_STRING_SC_CT --------
//CT变比
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_CT[]={67,84,10185,10109};
#else
const char str_cn_ID_STRING_SC_CT[]="CT变比";
#endif
//Factor Ie
const char str_en_ID_STRING_SC_CT[]="Factor Ie";

//------ ID_STRING_SC_PT --------
//PT变比
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_PT[]={80,84,10185,10109};
#else
const char str_cn_ID_STRING_SC_PT[]="PT变比";
#endif
//Factorr Ue
const char str_en_ID_STRING_SC_PT[]="Factorr Ue";

//------ ID_STRING_SC_CT0 --------
//零序CT变比
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_CT0[]={10183,10226,67,84,10185,10109};
#else
const char str_cn_ID_STRING_SC_CT0[]="零序CT变比";
#endif
//Factor Zero SEQ. IE
const char str_en_ID_STRING_SC_CT0[]="Factor Zero SEQ. IE";

//------ ID_STRING_SC_PT0 --------
//零序PT变比
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_PT0[]={10183,10226,80,84,10185,10109};
#else
const char str_cn_ID_STRING_SC_PT0[]="零序PT变比";
#endif
//Factor Zero SEQ.UE
const char str_en_ID_STRING_SC_PT0[]="Factor Zero SEQ.UE";

//------ ID_STRING_SC_CT_ONE --------
//一次侧额定电流
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_CT_ONE[]={10079,10125,10174,10219,10024,10198,10234};
#else
const char str_cn_ID_STRING_SC_CT_ONE[]="一次侧额定电流";
#endif
//Ie1
const char str_en_ID_STRING_SC_CT_ONE[]="Ie1";

//------ ID_STRING_SC_CT_TWO --------
//二次侧额定电流
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_CT_TWO[]={10254,10125,10174,10219,10024,10198,10234};
#else
const char str_cn_ID_STRING_SC_CT_TWO[]="二次侧额定电流";
#endif
//Ie2
const char str_en_ID_STRING_SC_CT_TWO[]="Ie2";

//------ ID_STRING_SC_CT0_ONE --------
//一次侧额定电流
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_CT0_ONE[]={10079,10125,10174,10219,10024,10198,10234};
#else
const char str_cn_ID_STRING_SC_CT0_ONE[]="一次侧额定电流";
#endif
//I0e1
const char str_en_ID_STRING_SC_CT0_ONE[]="I0e1";

//------ ID_STRING_SC_CT0_TWO --------
//二次侧额定电流
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_CT0_TWO[]={10254,10125,10174,10219,10024,10198,10234};
#else
const char str_cn_ID_STRING_SC_CT0_TWO[]="二次侧额定电流";
#endif
//I0e2
const char str_en_ID_STRING_SC_CT0_TWO[]="I0e2";

//------ ID_STRING_SC_PT_ONE --------
//一次侧额定电压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_PT_ONE[]={10079,10125,10174,10219,10024,10198,10072};
#else
const char str_cn_ID_STRING_SC_PT_ONE[]="一次侧额定电压";
#endif
//Ue1
const char str_en_ID_STRING_SC_PT_ONE[]="Ue1";

//------ ID_STRING_SC_PT_TWO --------
//二次侧额定电压
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_PT_TWO[]={10254,10125,10174,10219,10024,10198,10072};
#else
const char str_cn_ID_STRING_SC_PT_TWO[]="二次侧额定电压";
#endif
//Ue2
const char str_en_ID_STRING_SC_PT_TWO[]="Ue2";

//------ ID_STRING_SC_DIGITALTIME --------
//去抖时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_DIGITALTIME[]={10015,10059,10047,10186};
#else
const char str_cn_ID_STRING_SC_DIGITALTIME[]="去抖时间";
#endif
//DI Filter Time
const char str_en_ID_STRING_SC_DIGITALTIME[]="DI Filter Time";

//------ ID_STRING_SC_COMM --------
//通信选择
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM[]={10026,10102,10003,10225};
#else
const char str_cn_ID_STRING_SC_COMM[]="通信选择";
#endif
//Field Bus Type
const char str_en_ID_STRING_SC_COMM[]="Field Bus Type";

//------ ID_STRING_SC_OUTPUTI1 --------
//4~20mA输出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_OUTPUTI1[]={52,126,50,48,109,65,10190,10231};
#else
const char str_cn_ID_STRING_SC_OUTPUTI1[]="4~20mA输出";
#endif
//4-20mA Output
const char str_en_ID_STRING_SC_OUTPUTI1[]="4-20mA Output";

//------ ID_STRING_SC_OUTPUTI_MUL1 --------
//输出倍数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_OUTPUTI_MUL1[]={10190,10231,10058,10253};
#else
const char str_cn_ID_STRING_SC_OUTPUTI_MUL1[]="输出倍数";
#endif
//AO Ratio
const char str_en_ID_STRING_SC_OUTPUTI_MUL1[]="AO Ratio";

//------ ID_STRING_SC_COMM_485 --------
//485
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_485[]={52,56,53};
#else
const char str_cn_ID_STRING_SC_COMM_485[]="485";
#endif
//RS485
const char str_en_ID_STRING_SC_COMM_485[]="RS485";

//------ ID_STRING_SC_COMM_CAN --------
//CAN
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_CAN[]={67,65,78};
#else
const char str_cn_ID_STRING_SC_COMM_CAN[]="CAN";
#endif
//CAN
const char str_en_ID_STRING_SC_COMM_CAN[]="CAN";

//------ ID_STRING_SC_COMMPORT --------
//通讯%d配置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMMPORT[]={10026,10062,37,100,10188,10097};
#else
const char str_cn_ID_STRING_SC_COMMPORT[]="通讯%d配置";
#endif
//COM%d Cfg.
const char str_en_ID_STRING_SC_COMMPORT[]="COM%d Cfg.";

//------ ID_STRING_SC_COMM_PROTOCOL --------
//通讯协议
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_PROTOCOL[]={10026,10062,10038,10205};
#else
const char str_cn_ID_STRING_SC_COMM_PROTOCOL[]="通讯协议";
#endif
//COM Protocol
const char str_en_ID_STRING_SC_COMM_PROTOCOL[]="COM Protocol";

//------ ID_STRING_SC_COMM_ADDRESS --------
//通讯地址
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_ADDRESS[]={10026,10062,10152,10068};
#else
const char str_cn_ID_STRING_SC_COMM_ADDRESS[]="通讯地址";
#endif
//COM Address
const char str_en_ID_STRING_SC_COMM_ADDRESS[]="COM Address";

//------ ID_STRING_SC_COMM_BAUDRATE --------
//波特率
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE[]={10023,10156,10116};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE[]="波特率";
#endif
//Baud Rate 
const char str_en_ID_STRING_SC_COMM_BAUDRATE[]="Baud Rate ";

//------ ID_STRING_SC_COMM_RCVADDR --------
//目的地址(CAN)
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_RCVADDR[]={10092,10098,10152,10068,40,67,65,78,41};
#else
const char str_cn_ID_STRING_SC_COMM_RCVADDR[]="目的地址(CAN)";
#endif
// 
const char str_en_ID_STRING_SC_COMM_RCVADDR[]=" ";

//------ ID_STRING_SC_LANGUAGE --------
//语言选择
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_LANGUAGE[]={10223,10143,10003,10225};
#else
const char str_cn_ID_STRING_SC_LANGUAGE[]="语言选择";
#endif
//Language
const char str_en_ID_STRING_SC_LANGUAGE[]="Language";

//------ ID_STRING_SC_LANGUAGE_CN --------
//中文
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_LANGUAGE_CN[]={10135,10100};
#else
const char str_cn_ID_STRING_SC_LANGUAGE_CN[]="中文";
#endif
//Chinese
const char str_en_ID_STRING_SC_LANGUAGE_CN[]="Chinese";

//------ ID_STRING_SC_LANGUAGE_EN --------
//English
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_LANGUAGE_EN[]={69,110,103,108,105,115,104};
#else
const char str_cn_ID_STRING_SC_LANGUAGE_EN[]="English";
#endif
//English
const char str_en_ID_STRING_SC_LANGUAGE_EN[]="English";

//------ ID_STRING_SC_COMM_PROTOCOL_GY --------
//GY 1.0
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_PROTOCOL_GY[]={71,89,32,49,46,48};
#else
const char str_cn_ID_STRING_SC_COMM_PROTOCOL_GY[]="GY 1.0";
#endif
//GY 1.0
const char str_en_ID_STRING_SC_COMM_PROTOCOL_GY[]="GY 1.0";

//------ ID_STRING_SC_COMM_PROTOCOL_MODBUS --------
//MODBUS
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_PROTOCOL_MODBUS[]={77,79,68,66,85,83};
#else
const char str_cn_ID_STRING_SC_COMM_PROTOCOL_MODBUS[]="MODBUS";
#endif
//MODBUS
const char str_en_ID_STRING_SC_COMM_PROTOCOL_MODBUS[]="MODBUS";

//------ ID_STRING_SC_COMM_BAUDRATE_4800 --------
//485 - 4800
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_4800[]={52,56,53,32,45,32,52,56,48,48};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_4800[]="485 - 4800";
#endif
//485 - 4800
const char str_en_ID_STRING_SC_COMM_BAUDRATE_4800[]="485 - 4800";

//------ ID_STRING_SC_COMM_BAUDRATE_9600 --------
//485 - 9600
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_9600[]={52,56,53,32,45,32,57,54,48,48};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_9600[]="485 - 9600";
#endif
//485 - 9600
const char str_en_ID_STRING_SC_COMM_BAUDRATE_9600[]="485 - 9600";

//------ ID_STRING_SC_COMM_BAUDRATE_19200 --------
//485 - 19200
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_19200[]={52,56,53,32,45,32,49,57,50,48,48};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_19200[]="485 - 19200";
#endif
//485 - 19200
const char str_en_ID_STRING_SC_COMM_BAUDRATE_19200[]="485 - 19200";

//------ ID_STRING_SC_COMM_BAUDRATE_38400 --------
//485 - 38400
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_38400[]={52,56,53,32,45,32,51,56,52,48,48};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_38400[]="485 - 38400";
#endif
//485 - 38400
const char str_en_ID_STRING_SC_COMM_BAUDRATE_38400[]="485 - 38400";

//------ ID_STRING_SC_COMM_BAUDRATE_57600 --------
//485 - 57600
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_57600[]={52,56,53,32,45,32,53,55,54,48,48};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_57600[]="485 - 57600";
#endif
//485 - 57600
const char str_en_ID_STRING_SC_COMM_BAUDRATE_57600[]="485 - 57600";

//------ ID_STRING_SC_COMM_BAUDRATE_115200 --------
//485 - 115200
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_115200[]={52,56,53,32,45,32,49,49,53,50,48,48};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_115200[]="485 - 115200";
#endif
//485 - 115200
const char str_en_ID_STRING_SC_COMM_BAUDRATE_115200[]="485 - 115200";

//------ ID_STRING_SC_COMM_BAUDRATE_10K --------
//CAN - 10K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_10K[]={67,65,78,32,45,32,49,48,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_10K[]="CAN - 10K";
#endif
//CAN - 10K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_10K[]="CAN - 10K";

//------ ID_STRING_SC_COMM_BAUDRATE_20K --------
//CAN - 20K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_20K[]={67,65,78,32,45,32,50,48,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_20K[]="CAN - 20K";
#endif
//CAN - 20K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_20K[]="CAN - 20K";

//------ ID_STRING_SC_COMM_BAUDRATE_50K --------
//CAN - 50K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_50K[]={67,65,78,32,45,32,53,48,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_50K[]="CAN - 50K";
#endif
//CAN - 50K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_50K[]="CAN - 50K";

//------ ID_STRING_SC_COMM_BAUDRATE_80K --------
//CAN - 80K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_80K[]={67,65,78,32,45,32,56,48,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_80K[]="CAN - 80K";
#endif
//CAN - 80K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_80K[]="CAN - 80K";

//------ ID_STRING_SC_COMM_BAUDRATE_100K --------
//CAN - 100K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_100K[]={67,65,78,32,45,32,49,48,48,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_100K[]="CAN - 100K";
#endif
//CAN - 100K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_100K[]="CAN - 100K";

//------ ID_STRING_SC_COMM_BAUDRATE_125K --------
//CAN - 125K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_125K[]={67,65,78,32,45,32,49,50,53,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_125K[]="CAN - 125K";
#endif
//CAN - 125K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_125K[]="CAN - 125K";

//------ ID_STRING_SC_COMM_BAUDRATE_250K --------
//CAN - 250K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_250K[]={67,65,78,32,45,32,50,53,48,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_250K[]="CAN - 250K";
#endif
//CAN - 250K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_250K[]="CAN - 250K";

//------ ID_STRING_SC_COMM_BAUDRATE_500K --------
//CAN - 500K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_COMM_BAUDRATE_500K[]={67,65,78,32,45,32,53,48,48,75};
#else
const char str_cn_ID_STRING_SC_COMM_BAUDRATE_500K[]="CAN - 500K";
#endif
//CAN - 500K
const char str_en_ID_STRING_SC_COMM_BAUDRATE_500K[]="CAN - 500K";

//------ ID_STRING_SC_PULSE1_PERWORD --------
//脉冲1每字脉冲数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_PULSE1_PERWORD[]={10232,10192,49,10091,10151,10232,10192,10253};
#else
const char str_cn_ID_STRING_SC_PULSE1_PERWORD[]="脉冲1每字脉冲数";
#endif
//Pulse1 Per KWH
const char str_en_ID_STRING_SC_PULSE1_PERWORD[]="Pulse1 Per KWH";

//------ ID_STRING_SC_PULSE2_PERWORD --------
//脉冲2每字脉冲数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_PULSE2_PERWORD[]={10232,10192,50,10091,10151,10232,10192,10253};
#else
const char str_cn_ID_STRING_SC_PULSE2_PERWORD[]="脉冲2每字脉冲数";
#endif
//Pulse2 Per KWH
const char str_en_ID_STRING_SC_PULSE2_PERWORD[]="Pulse2 Per KWH";

//------ ID_STRING_SC_POWER_CAL_METHOD --------
//功率计算方法
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_POWER_CAL_METHOD[]={10016,10116,10104,10184,10082,10025};
#else
const char str_cn_ID_STRING_SC_POWER_CAL_METHOD[]="功率计算方法";
#endif
//Power Method
const char str_en_ID_STRING_SC_POWER_CAL_METHOD[]="Power Method";

//------ ID_STRING_SC_POWER_CAL_TWO --------
//两表法
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_POWER_CAL_TWO[]={10083,10214,10025};
#else
const char str_cn_ID_STRING_SC_POWER_CAL_TWO[]="两表法";
#endif
//Two CT
const char str_en_ID_STRING_SC_POWER_CAL_TWO[]="Two CT";

//------ ID_STRING_SC_POWER_CAL_THREE --------
//三表法
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_POWER_CAL_THREE[]={10252,10214,10025};
#else
const char str_cn_ID_STRING_SC_POWER_CAL_THREE[]="三表法";
#endif
//Three CT
const char str_en_ID_STRING_SC_POWER_CAL_THREE[]="Three CT";

//------ ID_STRING_SC_MAX_ENGEY --------
//电能最大值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SC_MAX_ENGEY[]={10198,10166,10220,10227,10057};
#else
const char str_cn_ID_STRING_SC_MAX_ENGEY[]="电能最大值";
#endif
//Max Power Value
const char str_en_ID_STRING_SC_MAX_ENGEY[]="Max Power Value";

//------ ID_STRING_UA1 --------
//Ua1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UA1[]={85,97,49};
#else
const char str_cn_ID_STRING_UA1[]="Ua1";
#endif
//Ua1
const char str_en_ID_STRING_UA1[]="Ua1";

//------ ID_STRING_UB1 --------
//Ub1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UB1[]={85,98,49};
#else
const char str_cn_ID_STRING_UB1[]="Ub1";
#endif
//Ub1
const char str_en_ID_STRING_UB1[]="Ub1";

//------ ID_STRING_UC1 --------
//Uc1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UC1[]={85,99,49};
#else
const char str_cn_ID_STRING_UC1[]="Uc1";
#endif
//Uc1
const char str_en_ID_STRING_UC1[]="Uc1";

//------ ID_STRING_U01 --------
//3U01
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_U01[]={51,85,48,49};
#else
const char str_cn_ID_STRING_U01[]="3U01";
#endif
//3U01
const char str_en_ID_STRING_U01[]="3U01";

//------ ID_STRING_U02 --------
//3U02
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_U02[]={51,85,48,50};
#else
const char str_cn_ID_STRING_U02[]="3U02";
#endif
//3U02
const char str_en_ID_STRING_U02[]="3U02";

//------ ID_STRING_K1 --------
//4~20ma K
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_K1[]={52,126,50,48,109,97,32,75};
#else
const char str_cn_ID_STRING_K1[]="4~20ma K";
#endif
//4~20ma K
const char str_en_ID_STRING_K1[]="4~20ma K";

//------ ID_STRING_B1 --------
//4~20ma B
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_B1[]={52,126,50,48,109,97,32,66};
#else
const char str_cn_ID_STRING_B1[]="4~20ma B";
#endif
//4~20ma B
const char str_en_ID_STRING_B1[]="4~20ma B";

//------ ID_STRING_UAB1 --------
//Uab1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UAB1[]={85,97,98,49};
#else
const char str_cn_ID_STRING_UAB1[]="Uab1";
#endif
//Uab1
const char str_en_ID_STRING_UAB1[]="Uab1";

//------ ID_STRING_UBC1 --------
//Ubc1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UBC1[]={85,98,99,49};
#else
const char str_cn_ID_STRING_UBC1[]="Ubc1";
#endif
//Ubc1
const char str_en_ID_STRING_UBC1[]="Ubc1";

//------ ID_STRING_UCA1 --------
//Uca1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UCA1[]={85,99,97,49};
#else
const char str_cn_ID_STRING_UCA1[]="Uca1";
#endif
//Uca1
const char str_en_ID_STRING_UCA1[]="Uca1";

//------ ID_STRING_UAV1 --------
//Uav1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UAV1[]={85,97,118,49};
#else
const char str_cn_ID_STRING_UAV1[]="Uav1";
#endif
//Uav1
const char str_en_ID_STRING_UAV1[]="Uav1";

//------ ID_STRING_UAV2 --------
//Uav2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UAV2[]={85,97,118,50};
#else
const char str_cn_ID_STRING_UAV2[]="Uav2";
#endif
//Uav2
const char str_en_ID_STRING_UAV2[]="Uav2";

//------ ID_STRING_UA2 --------
//Ua2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UA2[]={85,97,50};
#else
const char str_cn_ID_STRING_UA2[]="Ua2";
#endif
//Ua2
const char str_en_ID_STRING_UA2[]="Ua2";

//------ ID_STRING_UB2 --------
//Ub2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UB2[]={85,98,50};
#else
const char str_cn_ID_STRING_UB2[]="Ub2";
#endif
//Ub2
const char str_en_ID_STRING_UB2[]="Ub2";

//------ ID_STRING_UC2 --------
//Uc2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UC2[]={85,99,50};
#else
const char str_cn_ID_STRING_UC2[]="Uc2";
#endif
//Uc2
const char str_en_ID_STRING_UC2[]="Uc2";

//------ ID_STRING_UAB2 --------
//Uab2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UAB2[]={85,97,98,50};
#else
const char str_cn_ID_STRING_UAB2[]="Uab2";
#endif
//Uab2
const char str_en_ID_STRING_UAB2[]="Uab2";

//------ ID_STRING_UBC2 --------
//Ubc2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UBC2[]={85,98,99,50};
#else
const char str_cn_ID_STRING_UBC2[]="Ubc2";
#endif
//Ubc2
const char str_en_ID_STRING_UBC2[]="Ubc2";

//------ ID_STRING_UCA2 --------
//Uca2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UCA2[]={85,99,97,50};
#else
const char str_cn_ID_STRING_UCA2[]="Uca2";
#endif
//Uca2
const char str_en_ID_STRING_UCA2[]="Uca2";

//------ ID_STRING_F --------
//f
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_F[]={102};
#else
const char str_cn_ID_STRING_F[]="f";
#endif
//f
const char str_en_ID_STRING_F[]="f";

//------ ID_STRING_ANGLE --------
//angle
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ANGLE[]={97,110,103,108,101};
#else
const char str_cn_ID_STRING_ANGLE[]="angle";
#endif
//Angle
const char str_en_ID_STRING_ANGLE[]="Angle";

//------ ID_STRING_ABNORMAL_EEPROM --------
//EEPROM
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_EEPROM[]={69,69,80,82,79,77};
#else
const char str_cn_ID_STRING_ABNORMAL_EEPROM[]="EEPROM";
#endif
//Eeprom
const char str_en_ID_STRING_ABNORMAL_EEPROM[]="Eeprom";

//------ ID_STRING_ABNORMAL_RAM --------
//RAM
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_RAM[]={82,65,77};
#else
const char str_cn_ID_STRING_ABNORMAL_RAM[]="RAM";
#endif
//Ram
const char str_en_ID_STRING_ABNORMAL_RAM[]="Ram";

//------ ID_STRING_ABNORMAL_CLOCK --------
//时钟
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_CLOCK[]={10047,10139};
#else
const char str_cn_ID_STRING_ABNORMAL_CLOCK[]="时钟";
#endif
//Clock
const char str_en_ID_STRING_ABNORMAL_CLOCK[]="Clock";

//------ ID_STRING_ABNORMAL_SETTING --------
//定值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_SETTING[]={10024,10057};
#else
const char str_cn_ID_STRING_ABNORMAL_SETTING[]="定值";
#endif
//Settings
const char str_en_ID_STRING_ABNORMAL_SETTING[]="Settings";

//------ ID_STRING_ABNORMAL_PROT_PRECISION --------
//保护精度系数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_PROT_PRECISION[]={10007,10013,10033,10111,10055,10253};
#else
const char str_cn_ID_STRING_ABNORMAL_PROT_PRECISION[]="保护精度系数";
#endif
//Prot. Gains
const char str_en_ID_STRING_ABNORMAL_PROT_PRECISION[]="Prot. Gains";

//------ ID_STRING_ABNORMAL_MEAS_PRECISION --------
//测量精度系数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_MEAS_PRECISION[]={10178,10090,10033,10111,10055,10253};
#else
const char str_cn_ID_STRING_ABNORMAL_MEAS_PRECISION[]="测量精度系数";
#endif
//Meas. Gains
const char str_en_ID_STRING_ABNORMAL_MEAS_PRECISION[]="Meas. Gains";

//------ ID_STRING_ABNORMAL_SYSCFG --------
//系统设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_SYSCFG[]={10055,10048,10200,10097};
#else
const char str_cn_ID_STRING_ABNORMAL_SYSCFG[]="系统设置";
#endif
//System Cfg.
const char str_en_ID_STRING_ABNORMAL_SYSCFG[]="System Cfg.";

//------ ID_STRING_ABNORMAL_DBGCFG --------
//工程配置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_DBGCFG[]={10012,10121,10188,10097};
#else
const char str_cn_ID_STRING_ABNORMAL_DBGCFG[]="工程配置";
#endif
//Field Cfg.
const char str_en_ID_STRING_ABNORMAL_DBGCFG[]="Field Cfg.";

//------ ID_STRING_ABNORMAL_DIDOCONFIG --------
//开入开出定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_DIDOCONFIG[]={10029,10209,10029,10231,10024,10194};
#else
const char str_cn_ID_STRING_ABNORMAL_DIDOCONFIG[]="开入开出定义";
#endif
//DI/DO Cfg.
const char str_en_ID_STRING_ABNORMAL_DIDOCONFIG[]="DI/DO Cfg.";

//------ ID_STRING_ABNORMAL_DO_POWER --------
//24V电源
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_DO_POWER[]={50,52,86,10198,10051};
#else
const char str_cn_ID_STRING_ABNORMAL_DO_POWER[]="24V电源";
#endif
//24V Monitor
const char str_en_ID_STRING_ABNORMAL_DO_POWER[]="24V Monitor";

//------ ID_STRING_ABNORMAL_CONNECTION1 --------
//控制回路断线1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_CONNECTION1[]={10155,10106,10154,10065,10127,10172,49};
#else
const char str_cn_ID_STRING_ABNORMAL_CONNECTION1[]="控制回路断线1";
#endif
//CTRL Circuit \nBroken
const char str_en_ID_STRING_ABNORMAL_CONNECTION1[]="CTRL Circuit \nBroken";

//------ ID_STRING_ABNORMAL_CONNECTION2 --------
//控制回路断线2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_CONNECTION2[]={10155,10106,10154,10065,10127,10172,50};
#else
const char str_cn_ID_STRING_ABNORMAL_CONNECTION2[]="控制回路断线2";
#endif
//CTRL2 Circuit
const char str_en_ID_STRING_ABNORMAL_CONNECTION2[]="CTRL2 Circuit";

//------ ID_STRING_ABNORMAL_EXECODE --------
//可执行代码
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ABNORMAL_EXECODE[]={10114,10052,10133,10244,10207};
#else
const char str_cn_ID_STRING_ABNORMAL_EXECODE[]="可执行代码";
#endif
//Broken
const char str_en_ID_STRING_ABNORMAL_EXECODE[]="Broken";

//------ ID_STRING_RUN_COOL_STARTUP --------
//冷启动
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_COOL_STARTUP[]={10187,10229,10040};
#else
const char str_cn_ID_STRING_RUN_COOL_STARTUP[]="冷启动";
#endif
//Cool Start
const char str_en_ID_STRING_RUN_COOL_STARTUP[]="Cool Start";

//------ ID_STRING_RUN_RESET_LOCAL --------
//面板复归
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_RESET_LOCAL[]={10197,10191,10049,10202};
#else
const char str_cn_ID_STRING_RUN_RESET_LOCAL[]="面板复归";
#endif
//Revert By Panel
const char str_en_ID_STRING_RUN_RESET_LOCAL[]="Revert By Panel";

//------ ID_STRING_RUN_RESET_DI --------
//开入信号复归
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_RESET_DI[]={10029,10209,10102,10101,10049,10202};
#else
const char str_cn_ID_STRING_RUN_RESET_DI[]="开入信号复归";
#endif
//Revert By DI.
const char str_en_ID_STRING_RUN_RESET_DI[]="Revert By DI.";

//------ ID_STRING_RUN_RESET_COMM --------
//通讯复归
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_RESET_COMM[]={10026,10062,10049,10202};
#else
const char str_cn_ID_STRING_RUN_RESET_COMM[]="通讯复归";
#endif
//Revert By COM.
const char str_en_ID_STRING_RUN_RESET_COMM[]="Revert By COM.";

//------ ID_STRING_RUN_SETTING --------
//修改定值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_SETTING[]={10170,10099,10024,10057};
#else
const char str_cn_ID_STRING_RUN_SETTING[]="修改定值";
#endif
//Modify Settings 
const char str_en_ID_STRING_RUN_SETTING[]="Modify Settings ";

//------ ID_STRING_RUN_EEPROM_INIT --------
//EEPROM1初始化
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_EEPROM_INIT[]={69,69,80,82,79,77,49,10230,10081,10041};
#else
const char str_cn_ID_STRING_RUN_EEPROM_INIT[]="EEPROM1初始化";
#endif
//Init. EEPROM
const char str_en_ID_STRING_RUN_EEPROM_INIT[]="Init. EEPROM";

//------ ID_STRING_RUN_INTO_DEBUG --------
//进入调试状态
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_INTO_DEBUG[]={10238,10209,10233,10141,10053,10036};
#else
const char str_cn_ID_STRING_RUN_INTO_DEBUG[]="进入调试状态";
#endif
//Enter Debug
const char str_en_ID_STRING_RUN_INTO_DEBUG[]="Enter Debug";

//------ ID_STRING_RUN_OUTOF_DEBUG --------
//退出调试状态
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RUN_OUTOF_DEBUG[]={10119,10231,10233,10141,10053,10036};
#else
const char str_cn_ID_STRING_RUN_OUTOF_DEBUG[]="退出调试状态";
#endif
//Exit Debug
const char str_en_ID_STRING_RUN_OUTOF_DEBUG[]="Exit Debug";

//------ ID_STRING_CONTROL_CLOSE_REMOTE --------
//通讯合闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONTROL_CLOSE_REMOTE[]={10026,10062,10128,10006};
#else
const char str_cn_ID_STRING_CONTROL_CLOSE_REMOTE[]="通讯合闸";
#endif
//Close By COM.
const char str_en_ID_STRING_CONTROL_CLOSE_REMOTE[]="Close By COM.";

//------ ID_STRING_CONTROL_TRIP_REMOTE --------
//通讯跳闸
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONTROL_TRIP_REMOTE[]={10026,10062,10240,10006};
#else
const char str_cn_ID_STRING_CONTROL_TRIP_REMOTE[]="通讯跳闸";
#endif
//Trip  By COM.
const char str_en_ID_STRING_CONTROL_TRIP_REMOTE[]="Trip  By COM.";

//------ ID_STRING_CONTROL_TRIPFAIL --------
//跳闸失败
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONTROL_TRIPFAIL[]={10240,10006,10020,10163};
#else
const char str_cn_ID_STRING_CONTROL_TRIPFAIL[]="跳闸失败";
#endif
//Trip Failure
const char str_en_ID_STRING_CONTROL_TRIPFAIL[]="Trip Failure";

//------ ID_STRING_CONTROL_CLOSEFAIL --------
//合闸失败
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONTROL_CLOSEFAIL[]={10128,10006,10020,10163};
#else
const char str_cn_ID_STRING_CONTROL_CLOSEFAIL[]="合闸失败";
#endif
//Close  Failure
const char str_en_ID_STRING_CONTROL_CLOSEFAIL[]="Close  Failure";

//------ ID_STRING_MOTOR_STARTUP_SUCCESS --------
//电机启动成功
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MOTOR_STARTUP_SUCCESS[]={10198,10245,10229,10040,10113,10016};
#else
const char str_cn_ID_STRING_MOTOR_STARTUP_SUCCESS[]="电机启动成功";
#endif
//Motor Start \nSuccess
const char str_en_ID_STRING_MOTOR_STARTUP_SUCCESS[]="Motor Start \nSuccess";

//------ ID_STRING_MOTOR_STARTUP_FAILURE --------
//电机启动失败
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MOTOR_STARTUP_FAILURE[]={10198,10245,10229,10040,10020,10163};
#else
const char str_cn_ID_STRING_MOTOR_STARTUP_FAILURE[]="电机启动失败";
#endif
//Motor Start \nFailure
const char str_en_ID_STRING_MOTOR_STARTUP_FAILURE[]="Motor Start \nFailure";

//------ ID_STRING_MOTOR_STOP --------
//电机停机
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MOTOR_STOP[]={10198,10245,10010,10245};
#else
const char str_cn_ID_STRING_MOTOR_STOP[]="电机停机";
#endif
//Motor Stop
const char str_en_ID_STRING_MOTOR_STOP[]="Motor Stop";

//------ ID_STRING_MEASTYPE_ALL --------
//所有量显示
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_ALL[]={10241,10134,10090,10142,10087};
#else
const char str_cn_ID_STRING_MEASTYPE_ALL[]="所有量显示";
#endif
//All Data
const char str_en_ID_STRING_MEASTYPE_ALL[]="All Data";

//------ ID_STRING_MEASTYPE_PROT --------
//二次侧值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_PROT[]={10254,10125,10174,10057};
#else
const char str_cn_ID_STRING_MEASTYPE_PROT[]="二次侧值";
#endif
//Prot. Data
const char str_en_ID_STRING_MEASTYPE_PROT[]="Prot. Data";

//------ ID_STRING_MEASTYPE_MEAS --------
//一次侧值
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_MEAS[]={10079,10125,10174,10057};
#else
const char str_cn_ID_STRING_MEASTYPE_MEAS[]="一次侧值";
#endif
//Meas. Data
const char str_en_ID_STRING_MEASTYPE_MEAS[]="Meas. Data";

//------ ID_STRING_MEASTYPE_POWER --------
//电能量
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_POWER[]={10198,10166,10090};
#else
const char str_cn_ID_STRING_MEASTYPE_POWER[]="电能量";
#endif
//Energy Data
const char str_en_ID_STRING_MEASTYPE_POWER[]="Energy Data";

//------ ID_STRING_MEASTYPE_PHASE --------
//相角
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_PHASE[]={10177,10108};
#else
const char str_cn_ID_STRING_MEASTYPE_PHASE[]="相角";
#endif
//Phase Angle
const char str_en_ID_STRING_MEASTYPE_PHASE[]="Phase Angle";

//------ ID_STRING_MEASTYPE_STATUS --------
//状态显示
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_STATUS[]={10053,10036,10142,10087};
#else
const char str_cn_ID_STRING_MEASTYPE_STATUS[]="状态显示";
#endif
//Status Data
const char str_en_ID_STRING_MEASTYPE_STATUS[]="Status Data";

//------ ID_STRING_MEASTYPE_PULSE --------
//电能脉冲
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_PULSE[]={10198,10166,10232,10192};
#else
const char str_cn_ID_STRING_MEASTYPE_PULSE[]="电能脉冲";
#endif
//Energy  Impulse 
const char str_en_ID_STRING_MEASTYPE_PULSE[]="Energy  Impulse ";

//------ ID_STRING_MEASTYPE_SIGNAL --------
//信号量
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_SIGNAL[]={10102,10101,10090};
#else
const char str_cn_ID_STRING_MEASTYPE_SIGNAL[]="信号量";
#endif
//Signal Data
const char str_en_ID_STRING_MEASTYPE_SIGNAL[]="Signal Data";

//------ ID_STRING_MEASTYPE_ELSE --------
//其他
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEASTYPE_ELSE[]={10189,10248};
#else
const char str_cn_ID_STRING_MEASTYPE_ELSE[]="其他";
#endif
//Other Data
const char str_en_ID_STRING_MEASTYPE_ELSE[]="Other Data";

//------ ID_STRING_MEAS_ELSE_DIEX --------
//信号-扩展开入
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_DIEX[]={10102,10101,45,10028,10073,10029,10209};
#else
const char str_cn_ID_STRING_MEAS_ELSE_DIEX[]="信号-扩展开入";
#endif
//Spare DI
const char str_en_ID_STRING_MEAS_ELSE_DIEX[]="Spare DI";

//------ ID_STRING_MEAS_ELSE_PROT --------
//信号-保护动作
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_PROT[]={10102,10101,45,10007,10013,10040,10236};
#else
const char str_cn_ID_STRING_MEAS_ELSE_PROT[]="信号-保护动作";
#endif
//Prot. Action
const char str_en_ID_STRING_MEAS_ELSE_PROT[]="Prot. Action";

//------ ID_STRING_MEAS_ELSE_PROTEX --------
//信号-扩展保护动作
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_PROTEX[]={10102,10101,45,10028,10073,10007,10013,10040,10236};
#else
const char str_cn_ID_STRING_MEAS_ELSE_PROTEX[]="信号-扩展保护动作";
#endif
//Spare Prot. Action
const char str_en_ID_STRING_MEAS_ELSE_PROTEX[]="Spare Prot. Action";

//------ ID_STRING_MEAS_ELSE_SELFCHKEX --------
//信号-扩展自检
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_SELFCHKEX[]={10102,10101,45,10028,10073,10144,10211};
#else
const char str_cn_ID_STRING_MEAS_ELSE_SELFCHKEX[]="信号-扩展自检";
#endif
//Spare Self-check
const char str_en_ID_STRING_MEAS_ELSE_SELFCHKEX[]="Spare Self-check";

//------ ID_STRING_MEAS_ELSE_TOTAL --------
//信号-总信号
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_TOTAL[]={10102,10101,45,10167,10102,10101};
#else
const char str_cn_ID_STRING_MEAS_ELSE_TOTAL[]="信号-总信号";
#endif
//Total  Signal 
const char str_en_ID_STRING_MEAS_ELSE_TOTAL[]="Total  Signal ";

//------ ID_STRING_MEAS_PROT_UAB1 --------
//Uab1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UAB1[]={85,97,98,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_UAB1[]="Uab1";
#endif
//Uab1
const char str_en_ID_STRING_MEAS_PROT_UAB1[]="Uab1";

//------ ID_STRING_MEAS_PROT_UBC1 --------
//Ubc1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UBC1[]={85,98,99,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_UBC1[]="Ubc1";
#endif
//Ubc1
const char str_en_ID_STRING_MEAS_PROT_UBC1[]="Ubc1";

//------ ID_STRING_MEAS_PROT_UCA1 --------
//Uca1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UCA1[]={85,99,97,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_UCA1[]="Uca1";
#endif
//Uca1
const char str_en_ID_STRING_MEAS_PROT_UCA1[]="Uca1";

//------ ID_STRING_MEAS_PROT_UA1 --------
//Ua1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UA1[]={85,97,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_UA1[]="Ua1";
#endif
//Ua1
const char str_en_ID_STRING_MEAS_PROT_UA1[]="Ua1";

//------ ID_STRING_MEAS_PROT_UB1 --------
//Ub1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UB1[]={85,98,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_UB1[]="Ub1";
#endif
//Ub1
const char str_en_ID_STRING_MEAS_PROT_UB1[]="Ub1";

//------ ID_STRING_MEAS_PROT_UC1 --------
//Uc1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UC1[]={85,99,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_UC1[]="Uc1";
#endif
//Uc1
const char str_en_ID_STRING_MEAS_PROT_UC1[]="Uc1";

//------ ID_STRING_MEAS_PROT_UAB2 --------
//Uab2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UAB2[]={85,97,98,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_UAB2[]="Uab2";
#endif
//Uab2
const char str_en_ID_STRING_MEAS_PROT_UAB2[]="Uab2";

//------ ID_STRING_MEAS_PROT_UBC2 --------
//Ubc2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UBC2[]={85,98,99,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_UBC2[]="Ubc2";
#endif
//Ubc2
const char str_en_ID_STRING_MEAS_PROT_UBC2[]="Ubc2";

//------ ID_STRING_MEAS_PROT_UCA2 --------
//Uca2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UCA2[]={85,99,97,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_UCA2[]="Uca2";
#endif
//Uca2
const char str_en_ID_STRING_MEAS_PROT_UCA2[]="Uca2";

//------ ID_STRING_MEAS_PROT_UA2 --------
//Ua2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UA2[]={85,97,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_UA2[]="Ua2";
#endif
//Ua2
const char str_en_ID_STRING_MEAS_PROT_UA2[]="Ua2";

//------ ID_STRING_MEAS_PROT_UB2 --------
//Ub2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UB2[]={85,98,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_UB2[]="Ub2";
#endif
//Ub2
const char str_en_ID_STRING_MEAS_PROT_UB2[]="Ub2";

//------ ID_STRING_MEAS_PROT_UC2 --------
//Uc2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_UC2[]={85,99,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_UC2[]="Uc2";
#endif
//Uc2
const char str_en_ID_STRING_MEAS_PROT_UC2[]="Uc2";

//------ ID_STRING_MEAS_PROT_U02 --------
//3U02
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_U02[]={51,85,48,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_U02[]="3U02";
#endif
//3U02
const char str_en_ID_STRING_MEAS_PROT_U02[]="3U02";

//------ ID_STRING_MEAS_PROT_U12 --------
//U12
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_U12[]={85,49,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_U12[]="U12";
#endif
//U12
const char str_en_ID_STRING_MEAS_PROT_U12[]="U12";

//------ ID_STRING_MEAS_PROT_U22 --------
//U22
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_U22[]={85,50,50};
#else
const char str_cn_ID_STRING_MEAS_PROT_U22[]="U22";
#endif
//U22
const char str_en_ID_STRING_MEAS_PROT_U22[]="U22";

//------ ID_STRING_MEAS_PROT_U01 --------
//3U01
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_U01[]={51,85,48,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_U01[]="3U01";
#endif
//3U01
const char str_en_ID_STRING_MEAS_PROT_U01[]="3U01";

//------ ID_STRING_MEAS_PROT_U11 --------
//U11
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_U11[]={85,49,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_U11[]="U11";
#endif
//U11
const char str_en_ID_STRING_MEAS_PROT_U11[]="U11";

//------ ID_STRING_MEAS_PROT_U21 --------
//U21
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PROT_U21[]={85,50,49};
#else
const char str_cn_ID_STRING_MEAS_PROT_U21[]="U21";
#endif
//U21
const char str_en_ID_STRING_MEAS_PROT_U21[]="U21";

//------ ID_STRING_MEAS_MEAS_UA1 --------
//Ua1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UA1[]={85,97,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UA1[]="Ua1";
#endif
//Ua1
const char str_en_ID_STRING_MEAS_MEAS_UA1[]="Ua1";

//------ ID_STRING_MEAS_MEAS_UB1 --------
//Ub1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UB1[]={85,98,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UB1[]="Ub1";
#endif
//Ub1
const char str_en_ID_STRING_MEAS_MEAS_UB1[]="Ub1";

//------ ID_STRING_MEAS_MEAS_UC1 --------
//Uc1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UC1[]={85,99,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UC1[]="Uc1";
#endif
//Uc1
const char str_en_ID_STRING_MEAS_MEAS_UC1[]="Uc1";

//------ ID_STRING_MEAS_MEAS_UA2 --------
//Ua2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UA2[]={85,97,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UA2[]="Ua2";
#endif
//UA2
const char str_en_ID_STRING_MEAS_MEAS_UA2[]="UA2";

//------ ID_STRING_MEAS_MEAS_UB2 --------
//Ub2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UB2[]={85,98,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UB2[]="Ub2";
#endif
//UB2
const char str_en_ID_STRING_MEAS_MEAS_UB2[]="UB2";

//------ ID_STRING_MEAS_MEAS_UC2 --------
//Uc2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UC2[]={85,99,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UC2[]="Uc2";
#endif
//UC2
const char str_en_ID_STRING_MEAS_MEAS_UC2[]="UC2";

//------ ID_STRING_MEAS_MEAS_UAB1 --------
//Uab1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UAB1[]={85,97,98,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UAB1[]="Uab1";
#endif
//Uab1
const char str_en_ID_STRING_MEAS_MEAS_UAB1[]="Uab1";

//------ ID_STRING_MEAS_MEAS_UBC1 --------
//Ubc1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UBC1[]={85,98,99,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UBC1[]="Ubc1";
#endif
//Ubc1
const char str_en_ID_STRING_MEAS_MEAS_UBC1[]="Ubc1";

//------ ID_STRING_MEAS_MEAS_UCA1 --------
//Uca1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UCA1[]={85,99,97,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UCA1[]="Uca1";
#endif
//Uca1
const char str_en_ID_STRING_MEAS_MEAS_UCA1[]="Uca1";

//------ ID_STRING_MEAS_MEAS_UAB2 --------
//Uab2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UAB2[]={85,97,98,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UAB2[]="Uab2";
#endif
//Uab2
const char str_en_ID_STRING_MEAS_MEAS_UAB2[]="Uab2";

//------ ID_STRING_MEAS_MEAS_UBC2 --------
//Ubc2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UBC2[]={85,98,99,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UBC2[]="Ubc2";
#endif
//Ubc2
const char str_en_ID_STRING_MEAS_MEAS_UBC2[]="Ubc2";

//------ ID_STRING_MEAS_MEAS_UCA2 --------
//Uca2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UCA2[]={85,99,97,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UCA2[]="Uca2";
#endif
//Uca2
const char str_en_ID_STRING_MEAS_MEAS_UCA2[]="Uca2";

//------ ID_STRING_MEAS_MEAS_U01 --------
//3U01
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_U01[]={51,85,48,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_U01[]="3U01";
#endif
//3U01
const char str_en_ID_STRING_MEAS_MEAS_U01[]="3U01";

//------ ID_STRING_MEAS_MEAS_U02 --------
//3U02
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_U02[]={51,85,48,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_U02[]="3U02";
#endif
//3U02
const char str_en_ID_STRING_MEAS_MEAS_U02[]="3U02";

//------ ID_STRING_MEAS_MEAS_U1 --------
//U1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_U1[]={85,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_U1[]="U1";
#endif
//U1
const char str_en_ID_STRING_MEAS_MEAS_U1[]="U1";

//------ ID_STRING_MEAS_MEAS_U2 --------
//U2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_U2[]={85,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_U2[]="U2";
#endif
//U2
const char str_en_ID_STRING_MEAS_MEAS_U2[]="U2";

//------ ID_STRING_MEAS_PE --------
//有功电能
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PE[]={10134,10016,10198,10166};
#else
const char str_cn_ID_STRING_MEAS_PE[]="有功电能";
#endif
//PEH
const char str_en_ID_STRING_MEAS_PE[]="PEH";

//------ ID_STRING_MEAS_QE --------
//无功电能
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_QE[]={10169,10016,10198,10166};
#else
const char str_cn_ID_STRING_MEAS_QE[]="无功电能";
#endif
//QEH
const char str_en_ID_STRING_MEAS_QE[]="QEH";

//------ ID_STRING_MEAS_PE_L --------
//电能-有功电能
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PE_L[]={10198,10166,45,10134,10016,10198,10166};
#else
const char str_cn_ID_STRING_MEAS_PE_L[]="电能-有功电能";
#endif
//LW(PEH)
const char str_en_ID_STRING_MEAS_PE_L[]="LW(PEH)";

//------ ID_STRING_MEAS_PE_H --------
//电能-有功电能高位
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PE_H[]={10198,10166,45,10134,10016,10198,10166,10171,10078};
#else
const char str_cn_ID_STRING_MEAS_PE_H[]="电能-有功电能高位";
#endif
//HW(PEH)
const char str_en_ID_STRING_MEAS_PE_H[]="HW(PEH)";

//------ ID_STRING_MEAS_QE_L --------
//电能-无功电能
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_QE_L[]={10198,10166,45,10169,10016,10198,10166};
#else
const char str_cn_ID_STRING_MEAS_QE_L[]="电能-无功电能";
#endif
//LW(QEH)
const char str_en_ID_STRING_MEAS_QE_L[]="LW(QEH)";

//------ ID_STRING_MEAS_QE_H --------
//电能-无功电能高位
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_QE_H[]={10198,10166,45,10169,10016,10198,10166,10171,10078};
#else
const char str_cn_ID_STRING_MEAS_QE_H[]="电能-无功电能高位";
#endif
//HW(QEH)
const char str_en_ID_STRING_MEAS_QE_H[]="HW(QEH)";

//------ ID_STRING_MEAS_PULSE1 --------
//脉冲电度1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PULSE1[]={10232,10192,10198,10111,49};
#else
const char str_cn_ID_STRING_MEAS_PULSE1[]="脉冲电度1";
#endif
//Energy of Pulse1 
const char str_en_ID_STRING_MEAS_PULSE1[]="Energy of Pulse1 ";

//------ ID_STRING_MEAS_PULSE2 --------
//脉冲电度2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PULSE2[]={10232,10192,10198,10111,50};
#else
const char str_cn_ID_STRING_MEAS_PULSE2[]="脉冲电度2";
#endif
//Energy of Pulse2
const char str_en_ID_STRING_MEAS_PULSE2[]="Energy of Pulse2";

//------ ID_STRING_MEAS_PULSE1_L --------
//脉冲-脉冲电度1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PULSE1_L[]={10232,10192,45,10232,10192,10198,10111,49};
#else
const char str_cn_ID_STRING_MEAS_PULSE1_L[]="脉冲-脉冲电度1";
#endif
//LW(Kwh of  Pulse1 )
const char str_en_ID_STRING_MEAS_PULSE1_L[]="LW(Kwh of  Pulse1 )";

//------ ID_STRING_MEAS_PULSE1_H --------
//脉冲-脉冲电度1高位
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PULSE1_H[]={10232,10192,45,10232,10192,10198,10111,49,10171,10078};
#else
const char str_cn_ID_STRING_MEAS_PULSE1_H[]="脉冲-脉冲电度1高位";
#endif
//HW(Kwh of  Pulse1)
const char str_en_ID_STRING_MEAS_PULSE1_H[]="HW(Kwh of  Pulse1)";

//------ ID_STRING_MEAS_PULSE2_L --------
//脉冲-脉冲电度2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PULSE2_L[]={10232,10192,45,10232,10192,10198,10111,50};
#else
const char str_cn_ID_STRING_MEAS_PULSE2_L[]="脉冲-脉冲电度2";
#endif
//LW(Kwh of  Pulse2)
const char str_en_ID_STRING_MEAS_PULSE2_L[]="LW(Kwh of  Pulse2)";

//------ ID_STRING_MEAS_PULSE2_H --------
//脉冲-脉冲电度2高位
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PULSE2_H[]={10232,10192,45,10232,10192,10198,10111,50,10171,10078};
#else
const char str_cn_ID_STRING_MEAS_PULSE2_H[]="脉冲-脉冲电度2高位";
#endif
//HW(Kwh of  Pulse2)
const char str_en_ID_STRING_MEAS_PULSE2_H[]="HW(Kwh of  Pulse2)";

//------ ID_STRING_MEAS_MEAS_UAV1 --------
//Uav1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UAV1[]={85,97,118,49};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UAV1[]="Uav1";
#endif
//Uav1
const char str_en_ID_STRING_MEAS_MEAS_UAV1[]="Uav1";

//------ ID_STRING_MEAS_MEAS_UAV2 --------
//Uav2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_MEAS_UAV2[]={85,97,118,50};
#else
const char str_cn_ID_STRING_MEAS_MEAS_UAV2[]="Uav2";
#endif
//Uav2
const char str_en_ID_STRING_MEAS_MEAS_UAV2[]="Uav2";

//------ ID_STRING_MEAS_PHS_UA1 --------
//P_Ua1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PHS_UA1[]={80,95,85,97,49};
#else
const char str_cn_ID_STRING_MEAS_PHS_UA1[]="P_Ua1";
#endif
//Angle-Ua1
const char str_en_ID_STRING_MEAS_PHS_UA1[]="Angle-Ua1";

//------ ID_STRING_MEAS_PHS_UB1 --------
//P_Ub1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PHS_UB1[]={80,95,85,98,49};
#else
const char str_cn_ID_STRING_MEAS_PHS_UB1[]="P_Ub1";
#endif
//Angle-Ub1
const char str_en_ID_STRING_MEAS_PHS_UB1[]="Angle-Ub1";

//------ ID_STRING_MEAS_PHS_UC1 --------
//P_Uc1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PHS_UC1[]={80,95,85,99,49};
#else
const char str_cn_ID_STRING_MEAS_PHS_UC1[]="P_Uc1";
#endif
//Angle-Uc1
const char str_en_ID_STRING_MEAS_PHS_UC1[]="Angle-Uc1";

//------ ID_STRING_MEAS_PHS_UA2 --------
//P_Ua2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PHS_UA2[]={80,95,85,97,50};
#else
const char str_cn_ID_STRING_MEAS_PHS_UA2[]="P_Ua2";
#endif
//Angle-Ua2
const char str_en_ID_STRING_MEAS_PHS_UA2[]="Angle-Ua2";

//------ ID_STRING_MEAS_PHS_UB2 --------
//P_Ub2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PHS_UB2[]={80,95,85,98,50};
#else
const char str_cn_ID_STRING_MEAS_PHS_UB2[]="P_Ub2";
#endif
//Angle-Ub2
const char str_en_ID_STRING_MEAS_PHS_UB2[]="Angle-Ub2";

//------ ID_STRING_MEAS_PHS_UC2 --------
//P_Uc2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_PHS_UC2[]={80,95,85,99,50};
#else
const char str_cn_ID_STRING_MEAS_PHS_UC2[]="P_Uc2";
#endif
//Angle-Uc2
const char str_en_ID_STRING_MEAS_PHS_UC2[]="Angle-Uc2";

//------ ID_STRING_MEAS_F --------
//f
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_F[]={102};
#else
const char str_cn_ID_STRING_MEAS_F[]="f";
#endif
//Frequency
const char str_en_ID_STRING_MEAS_F[]="Frequency";

//------ ID_STRING_MEAS_ELSE_DI --------
//信号-开入
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_DI[]={10102,10101,45,10029,10209};
#else
const char str_cn_ID_STRING_MEAS_ELSE_DI[]="信号-开入";
#endif
//DI Status
const char str_en_ID_STRING_MEAS_ELSE_DI[]="DI Status";

//------ ID_STRING_MEAS_ELSE_DO --------
//信号-开出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_DO[]={10102,10101,45,10029,10231};
#else
const char str_cn_ID_STRING_MEAS_ELSE_DO[]="信号-开出";
#endif
//DO Status
const char str_en_ID_STRING_MEAS_ELSE_DO[]="DO Status";

//------ ID_STRING_MEAS_ELSE_SELFCHK --------
//状态-自检
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_SELFCHK[]={10053,10036,45,10144,10211};
#else
const char str_cn_ID_STRING_MEAS_ELSE_SELFCHK[]="状态-自检";
#endif
//Self-check Status
const char str_en_ID_STRING_MEAS_ELSE_SELFCHK[]="Self-check Status";

//------ ID_STRING_MEAS_ELSE_LED --------
//状态-灯
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_LED[]={10053,10036,45,10103};
#else
const char str_cn_ID_STRING_MEAS_ELSE_LED[]="状态-灯";
#endif
//Led Status
const char str_en_ID_STRING_MEAS_ELSE_LED[]="Led Status";

//------ ID_STRING_MEAS_ELSE_STATUS --------
//状态-运行状态
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MEAS_ELSE_STATUS[]={10053,10036,45,10120,10133,10053,10036};
#else
const char str_cn_ID_STRING_MEAS_ELSE_STATUS[]="状态-运行状态";
#endif
//Run Status
const char str_en_ID_STRING_MEAS_ELSE_STATUS[]="Run Status";

//------ ID_STRING_STATISTIC --------
//统计信息
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATISTIC[]={10048,10104,10102,10005};
#else
const char str_cn_ID_STRING_STATISTIC[]="统计信息";
#endif
//Statistic Data
const char str_en_ID_STRING_STATISTIC[]="Statistic Data";

//------ ID_STRING_STATIS_MOTORRUNDAY --------
//运行时间（天）
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATIS_MOTORRUNDAY[]={10120,10133,10047,10186,10021,10212,10027};
#else
const char str_cn_ID_STRING_STATIS_MOTORRUNDAY[]="运行时间（天）";
#endif
//Run time(day)
const char str_en_ID_STRING_STATIS_MOTORRUNDAY[]="Run time(day)";

//------ ID_STRING_STATIS_MOTORRUNHOUR --------
//运行时间（小时）
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATIS_MOTORRUNHOUR[]={10120,10133,10047,10186,10021,10002,10047,10027};
#else
const char str_cn_ID_STRING_STATIS_MOTORRUNHOUR[]="运行时间（小时）";
#endif
//Run time(hour)
const char str_en_ID_STRING_STATIS_MOTORRUNHOUR[]="Run time(hour)";

//------ ID_STRING_STATIS_TRIPTIMES --------
//跳闸次数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATIS_TRIPTIMES[]={10240,10006,10125,10253};
#else
const char str_cn_ID_STRING_STATIS_TRIPTIMES[]="跳闸次数";
#endif
//Trip Count.
const char str_en_ID_STRING_STATIS_TRIPTIMES[]="Trip Count.";

//------ ID_STRING_STATIS_CLOSETIMES --------
//合闸次数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATIS_CLOSETIMES[]={10128,10006,10125,10253};
#else
const char str_cn_ID_STRING_STATIS_CLOSETIMES[]="合闸次数";
#endif
//Close Count.
const char str_en_ID_STRING_STATIS_CLOSETIMES[]="Close Count.";

//------ ID_STRING_STATIS_MOTORSTARTUPTIMES --------
//电机起机次数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATIS_MOTORSTARTUPTIMES[]={10198,10245,10224,10245,10125,10253};
#else
const char str_cn_ID_STRING_STATIS_MOTORSTARTUPTIMES[]="电机起机次数";
#endif
//StartUp Count.
const char str_en_ID_STRING_STATIS_MOTORSTARTUPTIMES[]="StartUp Count.";

//------ ID_STRING_STATIS_PROTACTTIMES --------
//保护动作次数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATIS_PROTACTTIMES[]={10007,10013,10040,10236,10125,10253};
#else
const char str_cn_ID_STRING_STATIS_PROTACTTIMES[]="保护动作次数";
#endif
//P. Act. Count.
const char str_en_ID_STRING_STATIS_PROTACTTIMES[]="P. Act. Count.";

//------ ID_STRING_CONTROL --------
//控制显示
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONTROL[]={10155,10106,10142,10087};
#else
const char str_cn_ID_STRING_CONTROL[]="控制显示";
#endif
//Control Disply
const char str_en_ID_STRING_CONTROL[]="Control Disply";

//------ ID_STRING_STATUS --------
//采样值显示
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATUS[]={10112,10242,10057,10142,10087};
#else
const char str_cn_ID_STRING_STATUS[]="采样值显示";
#endif
//Meas.
const char str_en_ID_STRING_STATUS[]="Meas.";

//------ ID_STRING_REPORT --------
//报告显示
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT[]={10022,10196,10142,10087};
#else
const char str_cn_ID_STRING_REPORT[]="报告显示";
#endif
//Reports
const char str_en_ID_STRING_REPORT[]="Reports";

//------ ID_STRING_PRTSET --------
//定值设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PRTSET[]={10024,10057,10200,10097};
#else
const char str_cn_ID_STRING_PRTSET[]="定值设置";
#endif
//Settings
const char str_en_ID_STRING_PRTSET[]="Settings";

//------ ID_STRING_REPORTCLR --------
//清除报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORTCLR[]={10193,10250,10022,10196};
#else
const char str_cn_ID_STRING_REPORTCLR[]="清除报告";
#endif
//Clear Reports
const char str_en_ID_STRING_REPORTCLR[]="Clear Reports";

//------ ID_STRING_SYSINFO --------
//装置信息
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSINFO[]={10044,10097,10102,10005};
#else
const char str_cn_ID_STRING_SYSINFO[]="装置信息";
#endif
//System Info.
const char str_en_ID_STRING_SYSINFO[]="System Info.";

//------ ID_STRING_SYSSET --------
//装置设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET[]={10044,10097,10200,10097};
#else
const char str_cn_ID_STRING_SYSSET[]="装置设置";
#endif
//System Cfg.
const char str_en_ID_STRING_SYSSET[]="System Cfg.";

//------ ID_STRING_DEVICEMODEL --------
//工程选配
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEMODEL[]={10012,10121,10003,10188};
#else
const char str_cn_ID_STRING_DEVICEMODEL[]="工程选配";
#endif
//Field Cfg.
const char str_en_ID_STRING_DEVICEMODEL[]="Field Cfg.";

//------ ID_STRING_DEBUG --------
//装置调试
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEBUG[]={10044,10097,10233,10141};
#else
const char str_cn_ID_STRING_DEBUG[]="装置调试";
#endif
//Device Debug
const char str_en_ID_STRING_DEBUG[]="Device Debug";

//------ ID_STRING_OTHER --------
//其他设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_OTHER[]={10189,10248,10200,10097};
#else
const char str_cn_ID_STRING_OTHER[]="其他设置";
#endif
//Other
const char str_en_ID_STRING_OTHER[]="Other";

//------ ID_STRING_STA_MEAS --------
//采样值显示
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STA_MEAS[]={10112,10242,10057,10142,10087};
#else
const char str_cn_ID_STRING_STA_MEAS[]="采样值显示";
#endif
//Meas. Value
const char str_en_ID_STRING_STA_MEAS[]="Meas. Value";

//------ ID_STRING_STA_LOOP --------
//循环显示
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STA_LOOP[]={10039,10064,10142,10087};
#else
const char str_cn_ID_STRING_STA_LOOP[]="循环显示";
#endif
//Loop Display
const char str_en_ID_STRING_STA_LOOP[]="Loop Display";

//------ ID_STRING_REPORT_CURRENT_ABL --------
//当前异常
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_CURRENT_ABL[]={10045,10043,10213,10008};
#else
const char str_cn_ID_STRING_REPORT_CURRENT_ABL[]="当前异常";
#endif
//Present Abnor.
const char str_en_ID_STRING_REPORT_CURRENT_ABL[]="Present Abnor.";

//------ ID_STRING_REPORT_ACT --------
//动作报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_ACT[]={10040,10236,10022,10196};
#else
const char str_cn_ID_STRING_REPORT_ACT[]="动作报告";
#endif
//Act. Reprot
const char str_en_ID_STRING_REPORT_ACT[]="Act. Reprot";

//------ ID_STRING_REPORT_ABNORMAL --------
//异常报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_ABNORMAL[]={10213,10008,10022,10196};
#else
const char str_cn_ID_STRING_REPORT_ABNORMAL[]="异常报告";
#endif
//Abnor.Report
const char str_en_ID_STRING_REPORT_ABNORMAL[]="Abnor.Report";

//------ ID_STRING_REPORT_DISOE --------
//开入报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_DISOE[]={10029,10209,10022,10196};
#else
const char str_cn_ID_STRING_REPORT_DISOE[]="开入报告";
#endif
//DI  Report
const char str_en_ID_STRING_REPORT_DISOE[]="DI  Report";

//------ ID_STRING_REPORT_RUN --------
//运行报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_RUN[]={10120,10133,10022,10196};
#else
const char str_cn_ID_STRING_REPORT_RUN[]="运行报告";
#endif
//Run Report
const char str_en_ID_STRING_REPORT_RUN[]="Run Report";

//------ ID_STRING_REPORT_CTRLSOE --------
//控制报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_CTRLSOE[]={10155,10106,10022,10196};
#else
const char str_cn_ID_STRING_REPORT_CTRLSOE[]="控制报告";
#endif
//Ctrl. Report
const char str_en_ID_STRING_REPORT_CTRLSOE[]="Ctrl. Report";

//------ ID_STRING_REPORT_STAT --------
//统计报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_STAT[]={10048,10104,10022,10196};
#else
const char str_cn_ID_STRING_REPORT_STAT[]="统计报告";
#endif
//Stat. Report
const char str_en_ID_STRING_REPORT_STAT[]="Stat. Report";

//------ ID_STRING_REPORT_STARTUP --------
//启动报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_STARTUP[]={10229,10040,10022,10196};
#else
const char str_cn_ID_STRING_REPORT_STARTUP[]="启动报告";
#endif
//Startup Rep.
const char str_en_ID_STRING_REPORT_STARTUP[]="Startup Rep.";

//------ ID_STRING_REPCLR_ALL --------
//清除所有报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_ALL[]={10193,10250,10241,10134,10022,10196};
#else
const char str_cn_ID_STRING_REPCLR_ALL[]="清除所有报告";
#endif
//CLR All Reports
const char str_en_ID_STRING_REPCLR_ALL[]="CLR All Reports";

//------ ID_STRING_REPCLR_ACT --------
//清除动作报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_ACT[]={10193,10250,10040,10236,10022,10196};
#else
const char str_cn_ID_STRING_REPCLR_ACT[]="清除动作报告";
#endif
//CLR Action Rep.
const char str_en_ID_STRING_REPCLR_ACT[]="CLR Action Rep.";

//------ ID_STRING_REPCLR_DISOE --------
//清除开入报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_DISOE[]={10193,10250,10029,10209,10022,10196};
#else
const char str_cn_ID_STRING_REPCLR_DISOE[]="清除开入报告";
#endif
//CLR DI Reports
const char str_en_ID_STRING_REPCLR_DISOE[]="CLR DI Reports";

//------ ID_STRING_REPCLR_ABNORMAL --------
//清除异常报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_ABNORMAL[]={10193,10250,10213,10008,10022,10196};
#else
const char str_cn_ID_STRING_REPCLR_ABNORMAL[]="清除异常报告";
#endif
//CLR Abnor. Rep.
const char str_en_ID_STRING_REPCLR_ABNORMAL[]="CLR Abnor. Rep.";

//------ ID_STRING_REPCLR_RUN --------
//清除运行报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_RUN[]={10193,10250,10120,10133,10022,10196};
#else
const char str_cn_ID_STRING_REPCLR_RUN[]="清除运行报告";
#endif
//CLR Run Rep.
const char str_en_ID_STRING_REPCLR_RUN[]="CLR Run Rep.";

//------ ID_STRING_REPCLR_CTRLSOE --------
//清除控制报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_CTRLSOE[]={10193,10250,10155,10106,10022,10196};
#else
const char str_cn_ID_STRING_REPCLR_CTRLSOE[]="清除控制报告";
#endif
//CLR Ctrl. Rep.
const char str_en_ID_STRING_REPCLR_CTRLSOE[]="CLR Ctrl. Rep.";

//------ ID_STRING1_REPCLR_STARTUP --------
//清除启动报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING1_REPCLR_STARTUP[]={10193,10250,10229,10040,10022,10196};
#else
const char str_cn_ID_STRING1_REPCLR_STARTUP[]="清除启动报告";
#endif
//CLR Startup 
const char str_en_ID_STRING1_REPCLR_STARTUP[]="CLR Startup ";

//------ ID_STRING_REPCLR_TRIP --------
//清分合闸次数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_TRIP[]={10193,10148,10128,10006,10125,10253};
#else
const char str_cn_ID_STRING_REPCLR_TRIP[]="清分合闸次数";
#endif
//CLR Trips
const char str_en_ID_STRING_REPCLR_TRIP[]="CLR Trips";

//------ ID_STRING_REPCLR_RUNTIME --------
//清运行时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPCLR_RUNTIME[]={10193,10120,10133,10047,10186};
#else
const char str_cn_ID_STRING_REPCLR_RUNTIME[]="清运行时间";
#endif
//CLR Run Time
const char str_en_ID_STRING_REPCLR_RUNTIME[]="CLR Run Time";

//------ ID_STRING_SYSSET_PWVALUE --------
//用户密码
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_PWVALUE[]={10096,10019,10165,10207};
#else
const char str_cn_ID_STRING_SYSSET_PWVALUE[]="用户密码";
#endif
//User Password
const char str_en_ID_STRING_SYSSET_PWVALUE[]="User Password";

//------ ID_STRING_SYSSET_DITIMER --------
//去抖时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_DITIMER[]={10015,10059,10047,10186};
#else
const char str_cn_ID_STRING_SYSSET_DITIMER[]="去抖时间";
#endif
//Di Filter Time
const char str_en_ID_STRING_SYSSET_DITIMER[]="Di Filter Time";

//------ ID_STRING_SYSSET_AO --------
//4～20mA输出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_AO[]={52,10031,50,48,109,65,10190,10231};
#else
const char str_cn_ID_STRING_SYSSET_AO[]="4～20mA输出";
#endif
//4～20mA
const char str_en_ID_STRING_SYSSET_AO[]="4～20mA";

//------ ID_STRING_SYSSET_DBG --------
//调试口设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_DBG[]={10233,10141,10161,10200,10097};
#else
const char str_cn_ID_STRING_SYSSET_DBG[]="调试口设置";
#endif
//Dbg Port Cfg.
const char str_en_ID_STRING_SYSSET_DBG[]="Dbg Port Cfg.";

//------ ID_STRING_SYSSET_NET1 --------
//通讯1设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_NET1[]={10026,10062,49,10200,10097};
#else
const char str_cn_ID_STRING_SYSSET_NET1[]="通讯1设置";
#endif
//Net1 Settings
const char str_en_ID_STRING_SYSSET_NET1[]="Net1 Settings";

//------ ID_STRING_SYSSET_NET2 --------
//通讯2设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_NET2[]={10026,10062,50,10200,10097};
#else
const char str_cn_ID_STRING_SYSSET_NET2[]="通讯2设置";
#endif
//Net2 Settings
const char str_en_ID_STRING_SYSSET_NET2[]="Net2 Settings";

//------ ID_STRING_AO_1 --------
//4～20mA输出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_AO_1[]={52,10031,50,48,109,65,10190,10231};
#else
const char str_cn_ID_STRING_AO_1[]="4～20mA输出";
#endif
//4～20mA A
const char str_en_ID_STRING_AO_1[]="4～20mA A";

//------ ID_STRING_AO_K1 --------
//4～20mA输出倍数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_AO_K1[]={52,10031,50,48,109,65,10190,10231,10058,10253};
#else
const char str_cn_ID_STRING_AO_K1[]="4～20mA输出倍数";
#endif
//4～20mA K
const char str_en_ID_STRING_AO_K1[]="4～20mA K";

//------ ID_STRING_SYSSET_EXTERN_PULSE --------
//外部脉冲设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_EXTERN_PULSE[]={10180,10089,10232,10192,10200,10097};
#else
const char str_cn_ID_STRING_SYSSET_EXTERN_PULSE[]="外部脉冲设置";
#endif
//Pusle-in Setting
const char str_en_ID_STRING_SYSSET_EXTERN_PULSE[]="Pusle-in Setting";

//------ ID_STRING_SYSSET_LED --------
//LED对应开入
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_LED[]={76,69,68,10140,10017,10029,10209};
#else
const char str_cn_ID_STRING_SYSSET_LED[]="LED对应开入";
#endif
//DI LED Cfg. 
const char str_en_ID_STRING_SYSSET_LED[]="DI LED Cfg. ";

//------ ID_STRING_SYSSET_SCREENSAVE --------
//屏保时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_SCREENSAVE[]={10093,10007,10047,10186};
#else
const char str_cn_ID_STRING_SYSSET_SCREENSAVE[]="屏保时间";
#endif
//Screen Saver
const char str_en_ID_STRING_SYSSET_SCREENSAVE[]="Screen Saver";

//------ ID_STRING_CLOCK --------
//时钟设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CLOCK[]={10047,10139,10200,10097};
#else
const char str_cn_ID_STRING_CLOCK[]="时钟设置";
#endif
//Clock
const char str_en_ID_STRING_CLOCK[]="Clock";

//------ ID_STRING_SYSSET_LANG --------
//语言选择
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSSET_LANG[]={10223,10143,10003,10225};
#else
const char str_cn_ID_STRING_SYSSET_LANG[]="语言选择";
#endif
//Language
const char str_en_ID_STRING_SYSSET_LANG[]="Language";

//------ ID_STRING_DEVICEMODEL_PROTPRECIS --------
//保护精度系数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEMODEL_PROTPRECIS[]={10007,10013,10033,10111,10055,10253};
#else
const char str_cn_ID_STRING_DEVICEMODEL_PROTPRECIS[]="保护精度系数";
#endif
//Prot. Gains
const char str_en_ID_STRING_DEVICEMODEL_PROTPRECIS[]="Prot. Gains";

//------ ID_STRING_DEVICEMODEL_MEASPRECIS --------
//测量精度系数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEMODEL_MEASPRECIS[]={10178,10090,10033,10111,10055,10253};
#else
const char str_cn_ID_STRING_DEVICEMODEL_MEASPRECIS[]="测量精度系数";
#endif
//Meas. Gains
const char str_en_ID_STRING_DEVICEMODEL_MEASPRECIS[]="Meas. Gains";

//------ ID_STRING_DEVICEMODEL_MODEL --------
//工程配置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEMODEL_MODEL[]={10012,10121,10188,10097};
#else
const char str_cn_ID_STRING_DEVICEMODEL_MODEL[]="工程配置";
#endif
//Field Config
const char str_en_ID_STRING_DEVICEMODEL_MODEL[]="Field Config";

//------ ID_STRING_DEVICEMODEL_DI --------
//开入预定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEMODEL_DI[]={10029,10209,10014,10024,10194};
#else
const char str_cn_ID_STRING_DEVICEMODEL_DI[]="开入预定义";
#endif
//DI Predefine
const char str_en_ID_STRING_DEVICEMODEL_DI[]="DI Predefine";

//------ ID_STRING_DEVICEMODEL_DO --------
//开出预定义
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEMODEL_DO[]={10029,10231,10014,10024,10194};
#else
const char str_cn_ID_STRING_DEVICEMODEL_DO[]="开出预定义";
#endif
//DO Predefine
const char str_en_ID_STRING_DEVICEMODEL_DO[]="DO Predefine";

//------ ID_STRING_INIT_EEPROM --------
//恢复出厂设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_INIT_EEPROM[]={10149,10049,10231,10018,10200,10097};
#else
const char str_cn_ID_STRING_INIT_EEPROM[]="恢复出厂设置";
#endif
//Restore Default\nSettings
const char str_en_ID_STRING_INIT_EEPROM[]="Restore Default\nSettings";

//------ ID_STRING_REPORT_TRACE --------
//调试信息
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_REPORT_TRACE[]={10233,10141,10102,10005};
#else
const char str_cn_ID_STRING_REPORT_TRACE[]="调试信息";
#endif
//Debug Info.
const char str_en_ID_STRING_REPORT_TRACE[]="Debug Info.";

//------ ID_STRING_ENERGY --------
//电能设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ENERGY[]={10198,10166,10200,10097};
#else
const char str_cn_ID_STRING_ENERGY[]="电能设置";
#endif
//Energy Cfg.
const char str_en_ID_STRING_ENERGY[]="Energy Cfg.";

//------ ID_STRING_STAT --------
//统计信息设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STAT[]={10048,10104,10102,10005,10200,10097};
#else
const char str_cn_ID_STRING_STAT[]="统计信息设置";
#endif
//STAT. Cfg.
const char str_en_ID_STRING_STAT[]="STAT. Cfg.";

//------ ID_STRING_SCREEN --------
//界面设置
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SCREEN[]={10199,10197,10200,10097};
#else
const char str_cn_ID_STRING_SCREEN[]="界面设置";
#endif
//Screen Cfg.
const char str_en_ID_STRING_SCREEN[]="Screen Cfg.";

//------ ID_STRING_GENSOE --------
//生成SOE
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_GENSOE[]={10246,10113,83,79,69};
#else
const char str_cn_ID_STRING_GENSOE[]="生成SOE";
#endif
//Generate SOE
const char str_en_ID_STRING_GENSOE[]="Generate SOE";

//------ ID_STRING_DO_CHECK --------
//开出检验
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_CHECK[]={10029,10231,10211,10204};
#else
const char str_cn_ID_STRING_DO_CHECK[]="开出检验";
#endif
//Do Check
const char str_en_ID_STRING_DO_CHECK[]="Do Check";

//------ ID_STRING_DI_CHECK --------
//开入检验
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DI_CHECK[]={10029,10209,10211,10204};
#else
const char str_cn_ID_STRING_DI_CHECK[]="开入检验";
#endif
//Di Check
const char str_en_ID_STRING_DI_CHECK[]="Di Check";

//------ ID_STRING_AO_CHECK --------
//4～20mA输出
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_AO_CHECK[]={52,10031,50,48,109,65,10190,10231};
#else
const char str_cn_ID_STRING_AO_CHECK[]="4～20mA输出";
#endif
//4-20mA Output
const char str_en_ID_STRING_AO_CHECK[]="4-20mA Output";

//------ ID_STRING_MAIN_VERSION --------
//马达控制器版本
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MAIN_VERSION[]={10216,10221,10155,10106,10235,10195,10086};
#else
const char str_cn_ID_STRING_MAIN_VERSION[]="马达控制器版本";
#endif
//Controller Ver.
const char str_en_ID_STRING_MAIN_VERSION[]="Controller Ver.";

//------ ID_STRING_DISP_VERSION --------
//显示操作模块版本
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DISP_VERSION[]={10142,10087,10159,10236,10009,10203,10195,10086};
#else
const char str_cn_ID_STRING_DISP_VERSION[]="显示操作模块版本";
#endif
//Display Version
const char str_en_ID_STRING_DISP_VERSION[]="Display Version";

//------ ID_STRING_YEAR --------
//年
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_YEAR[]={10206};
#else
const char str_cn_ID_STRING_YEAR[]="年";
#endif
//Year
const char str_en_ID_STRING_YEAR[]="Year";

//------ ID_STRING_MONTH --------
//月
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MONTH[]={10095};
#else
const char str_cn_ID_STRING_MONTH[]="月";
#endif
//Month
const char str_en_ID_STRING_MONTH[]="Month";

//------ ID_STRING_DAY --------
//日
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DAY[]={10146};
#else
const char str_cn_ID_STRING_DAY[]="日";
#endif
//Day
const char str_en_ID_STRING_DAY[]="Day";

//------ ID_STRING_HOUR --------
//时
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_HOUR[]={10047};
#else
const char str_cn_ID_STRING_HOUR[]="时";
#endif
//Hour
const char str_en_ID_STRING_HOUR[]="Hour";

//------ ID_STRING_MIN --------
//分
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_MIN[]={10148};
#else
const char str_cn_ID_STRING_MIN[]="分";
#endif
//Minute
const char str_en_ID_STRING_MIN[]="Minute";

//------ ID_STRING_SEC --------
//秒
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SEC[]={10208};
#else
const char str_cn_ID_STRING_SEC[]="秒";
#endif
//Second
const char str_en_ID_STRING_SEC[]="Second";

//------ ID_STRING_COMMFLT --------
//通讯故障
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_COMMFLT[]={10026,10062,10115,10130};
#else
const char str_cn_ID_STRING_COMMFLT[]="通讯故障";
#endif
//Comm Fault
const char str_en_ID_STRING_COMMFLT[]="Comm Fault";

//------ ID_STRING_CHECK_LINE --------
//检查连线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CHECK_LINE[]={10211,10201,10035,10172};
#else
const char str_cn_ID_STRING_CHECK_LINE[]="检查连线";
#endif
//Check the line!
const char str_en_ID_STRING_CHECK_LINE[]="Check the line!";

//------ ID_STRING_STATUS_STOP --------
//停车
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATUS_STOP[]={10010,10054};
#else
const char str_cn_ID_STRING_STATUS_STOP[]="停车";
#endif
//Stopping
const char str_en_ID_STRING_STATUS_STOP[]="Stopping";

//------ ID_STRING_STATUS_START --------
//启动
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATUS_START[]={10229,10040};
#else
const char str_cn_ID_STRING_STATUS_START[]="启动";
#endif
//Running
const char str_en_ID_STRING_STATUS_START[]="Running";

//------ ID_STRING_STATUS_RUN --------
//运行
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATUS_RUN[]={10120,10133};
#else
const char str_cn_ID_STRING_STATUS_RUN[]="运行";
#endif
//Starting
const char str_en_ID_STRING_STATUS_RUN[]="Starting";

//------ ID_STRING_DEVICE_TYPE_GY --------
//GY-862B
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_GY[]={71,89,45,56,54,50,66};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_GY[]="GY-862B";
#endif
//GY-862B
const char str_en_ID_STRING_DEVICE_TYPE_GY[]="GY-862B";

//------ ID_STRING_DEVICE_TYPE_RT900V2Y90 --------
//RT900V2-Y90
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_RT900V2Y90[]={82,84,57,48,48,86,50,45,89,57,48};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_RT900V2Y90[]="RT900V2-Y90";
#endif
//TRT900V2Y90
const char str_en_ID_STRING_DEVICE_TYPE_RT900V2Y90[]="TRT900V2Y90";

//------ ID_STRING_DEVICE_TYPE_ACX6300K04 --------
//ACX6300K04
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_ACX6300K04[]={65,67,88,54,51,48,48,75,48,52};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_ACX6300K04[]="ACX6300K04";
#endif
//ACX6300K04
const char str_en_ID_STRING_DEVICE_TYPE_ACX6300K04[]="ACX6300K04";

//------ ID_STRING_DEVICE_TYPE_PCK383  --------
//PCK-383 
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_PCK383 []={80,67,75,45,51,56,51,32};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_PCK383 []="PCK-383 ";
#endif
//PCK-383 
const char str_en_ID_STRING_DEVICE_TYPE_PCK383 []="PCK-383 ";

//------ ID_STRING_DEVICE_TYPE_EXY1000 --------
//EXY-1000
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_EXY1000[]={69,88,89,45,49,48,48,48};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_EXY1000[]="EXY-1000";
#endif
//EXT-1000
const char str_en_ID_STRING_DEVICE_TYPE_EXY1000[]="EXT-1000";

//------ ID_STRING_DEVICE_TYPE_SAFE9361A --------
//SAFE9361A
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_SAFE9361A[]={83,65,70,69,57,51,54,49,65};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_SAFE9361A[]="SAFE9361A";
#endif
//SAFE9361A
const char str_en_ID_STRING_DEVICE_TYPE_SAFE9361A[]="SAFE9361A";

//------ ID_STRING_DEVICE_TYPE_MCDB7WB862B --------
//WB-862B
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_MCDB7WB862B[]={87,66,45,56,54,50,66};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_MCDB7WB862B[]="WB-862B";
#endif
//MCDB7WB862B
const char str_en_ID_STRING_DEVICE_TYPE_MCDB7WB862B[]="MCDB7WB862B";

//------ ID_STRING_DEVICE_TYPE_RT900V2H60  --------
//RT900V2-H60 
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_TYPE_RT900V2H60 []={82,84,57,48,48,86,50,45,72,54,48,32};
#else
const char str_cn_ID_STRING_DEVICE_TYPE_RT900V2H60 []="RT900V2-H60 ";
#endif
//RT900V2-H60 
const char str_en_ID_STRING_DEVICE_TYPE_RT900V2H60 []="RT900V2-H60 ";

//------ ID_STRING_SYSTEM_NAME_RT900V2H60  --------
//RT900V2-H60 
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_RT900V2H60 []={82,84,57,48,48,86,50,45,72,54,48,32};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_RT900V2H60 []="RT900V2-H60 ";
#endif
//RT900V2-H60 
const char str_en_ID_STRING_SYSTEM_NAME_RT900V2H60 []="RT900V2-H60 ";

//------ ID_STRING_SYSTEM_NAME_MCDB7WB862B --------
//WB-862B PT并列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_MCDB7WB862B[]={87,66,45,56,54,50,66,32,80,84,10004,10131};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_MCDB7WB862B[]="WB-862B PT并列";
#endif
//MCDB7WB862B
const char str_en_ID_STRING_SYSTEM_NAME_MCDB7WB862B[]="MCDB7WB862B";

//------ ID_STRING_SYSTEM_NAME_SAFE9361A --------
//SAFE9361A PT并列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_SAFE9361A[]={83,65,70,69,57,51,54,49,65,32,80,84,10004,10131};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_SAFE9361A[]="SAFE9361A PT并列";
#endif
//SAFE9361A
const char str_en_ID_STRING_SYSTEM_NAME_SAFE9361A[]="SAFE9361A";

//------ ID_STRING_SYSTEM_NAME_PCK383  --------
//PCK-383 PT并列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_PCK383 []={80,67,75,45,51,56,51,32,80,84,10004,10131};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_PCK383 []="PCK-383 PT并列";
#endif
//PCK-383 
const char str_en_ID_STRING_SYSTEM_NAME_PCK383 []="PCK-383 ";

//------ ID_STRING_SYSTEM_NAME_GY --------
//=苏工云枢=
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_GY[]={61,10147,10012,10105,10176,61};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_GY[]="=苏工云枢=";
#endif
//GY-862B PT Pair.
const char str_en_ID_STRING_SYSTEM_NAME_GY[]="GY-862B PT Pair.";

//------ ID_STRING_SYSTEM_NAME_RT900V2Y90 --------
//RT900V2-Y90 
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_RT900V2Y90[]={82,84,57,48,48,86,50,45,89,57,48,32};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_RT900V2Y90[]="RT900V2-Y90 ";
#endif
//RT900V2-Y90
const char str_en_ID_STRING_SYSTEM_NAME_RT900V2Y90[]="RT900V2-Y90";

//------ ID_STRING_SYSTEM_NAME_EXY1000 --------
//EXY-1000PT并列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_EXY1000[]={69,88,89,45,49,48,48,48,80,84,10004,10131};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_EXY1000[]="EXY-1000PT并列";
#endif
//EXY1000
const char str_en_ID_STRING_SYSTEM_NAME_EXY1000[]="EXY1000";

//------ ID_STRING_SYSTEM_NAME_ACX6300K04 --------
//ACX6300K04
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SYSTEM_NAME_ACX6300K04[]={65,67,88,54,51,48,48,75,48,52};
#else
const char str_cn_ID_STRING_SYSTEM_NAME_ACX6300K04[]="ACX6300K04";
#endif
//ACX6300K04 PT Pair.
const char str_en_ID_STRING_SYSTEM_NAME_ACX6300K04[]="ACX6300K04 PT Pair.";

//------ ID_STRING_DEVICE_NAME --------
//软件版本：
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICE_NAME[]={10217,10255,10195,10086,10075};
#else
const char str_cn_ID_STRING_DEVICE_NAME[]="软件版本：";
#endif
//Soft No：
const char str_en_ID_STRING_DEVICE_NAME[]="Soft No：";

//------ ID_STRING_NOREPORT --------
//无报告
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_NOREPORT[]={10169,10022,10196};
#else
const char str_cn_ID_STRING_NOREPORT[]="无报告";
#endif
//No Reports
const char str_en_ID_STRING_NOREPORT[]="No Reports";

//------ ID_STRING_ACT_RESULT_SUCCESS --------
//跳闸成功
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACT_RESULT_SUCCESS[]={10240,10006,10113,10016};
#else
const char str_cn_ID_STRING_ACT_RESULT_SUCCESS[]="跳闸成功";
#endif
//Act  Success
const char str_en_ID_STRING_ACT_RESULT_SUCCESS[]="Act  Success";

//------ ID_STRING_ACT_RESULT_CLOSE_SUCCESS --------
//重合闸成功
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACT_RESULT_CLOSE_SUCCESS[]={10158,10128,10006,10113,10016};
#else
const char str_cn_ID_STRING_ACT_RESULT_CLOSE_SUCCESS[]="重合闸成功";
#endif
//Close Success
const char str_en_ID_STRING_ACT_RESULT_CLOSE_SUCCESS[]="Close Success";

//------ ID_STRING_ACT_RESULT_TRIPFAIL --------
//继电器拒跳
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACT_RESULT_TRIPFAIL[]={10122,10198,10235,10164,10240};
#else
const char str_cn_ID_STRING_ACT_RESULT_TRIPFAIL[]="继电器拒跳";
#endif
//Trip Failure
const char str_en_ID_STRING_ACT_RESULT_TRIPFAIL[]="Trip Failure";

//------ ID_STRING_ACT_RESULT_CLOSEFAIL --------
//继电器拒合
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACT_RESULT_CLOSEFAIL[]={10122,10198,10235,10164,10128};
#else
const char str_cn_ID_STRING_ACT_RESULT_CLOSEFAIL[]="继电器拒合";
#endif
//Close Failure
const char str_en_ID_STRING_ACT_RESULT_CLOSEFAIL[]="Close Failure";

//------ ID_STRING_ACT_RESULT_WARNING --------
//告警
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACT_RESULT_WARNING[]={10196,10042};
#else
const char str_cn_ID_STRING_ACT_RESULT_WARNING[]="告警";
#endif
//Warning
const char str_en_ID_STRING_ACT_RESULT_WARNING[]="Warning";

//------ ID_STRING_ACT_RESULT_FAIL --------
//失败
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACT_RESULT_FAIL[]={10020,10163};
#else
const char str_cn_ID_STRING_ACT_RESULT_FAIL[]="失败";
#endif
//Fail
const char str_en_ID_STRING_ACT_RESULT_FAIL[]="Fail";

//------ ID_STRING_ACT_RESULT_PT_PAIR --------
//PT并列
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ACT_RESULT_PT_PAIR[]={80,84,10004,10131};
#else
const char str_cn_ID_STRING_ACT_RESULT_PT_PAIR[]="PT并列";
#endif
//PT Pair
const char str_en_ID_STRING_ACT_RESULT_PT_PAIR[]="PT Pair";

//------ ID_STRING_UNITS --------
//Ω°
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_UNITS[]={10069,10181};
#else
const char str_cn_ID_STRING_UNITS[]="Ω°";
#endif
//Ω°
const char str_en_ID_STRING_UNITS[]="Ω°";

//------ ID_STRING_COMPILETIME --------
//编译时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_COMPILETIME[]={10173,10210,10047,10186};
#else
const char str_cn_ID_STRING_COMPILETIME[]="编译时间";
#endif
//Compile Time
const char str_en_ID_STRING_COMPILETIME[]="Compile Time";

//------ ID_STRING_LOADTIME --------
//加载时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_LOADTIME[]={10136,10157,10047,10186};
#else
const char str_cn_ID_STRING_LOADTIME[]="加载时间";
#endif
//Load Time
const char str_en_ID_STRING_LOADTIME[]="Load Time";

//------ ID_STRING_STARTING_TIME --------
//启动用时
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STARTING_TIME[]={10229,10040,10096,10047};
#else
const char str_cn_ID_STRING_STARTING_TIME[]="启动用时";
#endif
//StartUp\nUse Time
const char str_en_ID_STRING_STARTING_TIME[]="StartUp\nUse Time";

//------ ID_STRING_STARTING_MAXI --------
//启动最大电流
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STARTING_MAXI[]={10229,10040,10220,10227,10198,10234};
#else
const char str_cn_ID_STRING_STARTING_MAXI[]="启动最大电流";
#endif
//StartUp\nMax Current 
const char str_en_ID_STRING_STARTING_MAXI[]="StartUp\nMax Current ";

//------ ID_STRING_STARTING_TIMES --------
//启动次数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STARTING_TIMES[]={10229,10040,10125,10253};
#else
const char str_cn_ID_STRING_STARTING_TIMES[]="启动次数";
#endif
//Times
const char str_en_ID_STRING_STARTING_TIMES[]="Times";

//------ ID_STRING_STATIS_MOTORRUNTIME --------
//运行时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_STATIS_MOTORRUNTIME[]={10120,10133,10047,10186};
#else
const char str_cn_ID_STRING_STATIS_MOTORRUNTIME[]="运行时间";
#endif
//Run Time
const char str_en_ID_STRING_STATIS_MOTORRUNTIME[]="Run Time";

//------ ID_STRING_COMM_MONITOR --------
//通讯端口监视
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_COMM_MONITOR[]={10026,10062,10118,10161,10175,10138};
#else
const char str_cn_ID_STRING_COMM_MONITOR[]="通讯端口监视";
#endif
//Com. Monitor
const char str_en_ID_STRING_COMM_MONITOR[]="Com. Monitor";

//------ ID_STRING_COMM_NET1 --------
//NET1统计数据
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_COMM_NET1[]={78,69,84,49,10048,10104,10253,10168};
#else
const char str_cn_ID_STRING_COMM_NET1[]="NET1统计数据";
#endif
//Net1 Stat.
const char str_en_ID_STRING_COMM_NET1[]="Net1 Stat.";

//------ ID_STRING_COMM_NET2 --------
//NET2统计数据
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_COMM_NET2[]={78,69,84,50,10048,10104,10253,10168};
#else
const char str_cn_ID_STRING_COMM_NET2[]="NET2统计数据";
#endif
//Net2 Stat.
const char str_en_ID_STRING_COMM_NET2[]="Net2 Stat.";

//------ ID_STRING_COMM_PULSE --------
//脉冲统计数据
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_COMM_PULSE[]={10232,10192,10048,10104,10253,10168};
#else
const char str_cn_ID_STRING_COMM_PULSE[]="脉冲统计数据";
#endif
//GPS Stat.
const char str_en_ID_STRING_COMM_PULSE[]="GPS Stat.";

//------ ID_STRING_DEVICEDEBUG_PRECISION_AUTO --------
//精度系数自动
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEDEBUG_PRECISION_AUTO[]={10033,10111,10055,10253,10144,10040};
#else
const char str_cn_ID_STRING_DEVICEDEBUG_PRECISION_AUTO[]="精度系数自动";
#endif
//Gains Auto 
const char str_en_ID_STRING_DEVICEDEBUG_PRECISION_AUTO[]="Gains Auto ";

//------ ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO --------
//测量精度系数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO[]={10178,10090,10033,10111,10055,10253};
#else
const char str_cn_ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO[]="测量精度系数";
#endif
//Meas. Gains
const char str_en_ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO[]="Meas. Gains";

//------ ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO --------
//保护精度系数
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO[]={10007,10013,10033,10111,10055,10253};
#else
const char str_cn_ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO[]="保护精度系数";
#endif
//Prot. Gains
const char str_en_ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO[]="Prot. Gains";

//------ ID_STRING_DEVICEDEBUG_COMMMONITOR --------
//通讯端口监视
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DEVICEDEBUG_COMMMONITOR[]={10026,10062,10118,10161,10175,10138};
#else
const char str_cn_ID_STRING_DEVICEDEBUG_COMMMONITOR[]="通讯端口监视";
#endif
//Comm Montior
const char str_en_ID_STRING_DEVICEDEBUG_COMMMONITOR[]="Comm Montior";

//------ ID_STRING_DO1 --------
//开出1
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO1[]={10029,10231,49};
#else
const char str_cn_ID_STRING_DO1[]="开出1";
#endif
//DO1
const char str_en_ID_STRING_DO1[]="DO1";

//------ ID_STRING_DO2 --------
//开出2
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO2[]={10029,10231,50};
#else
const char str_cn_ID_STRING_DO2[]="开出2";
#endif
//DO2
const char str_en_ID_STRING_DO2[]="DO2";

//------ ID_STRING_DO3 --------
//开出3
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO3[]={10029,10231,51};
#else
const char str_cn_ID_STRING_DO3[]="开出3";
#endif
//DO3
const char str_en_ID_STRING_DO3[]="DO3";

//------ ID_STRING_DO4 --------
//开出4
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO4[]={10029,10231,52};
#else
const char str_cn_ID_STRING_DO4[]="开出4";
#endif
//DO4
const char str_en_ID_STRING_DO4[]="DO4";

//------ ID_STRING_OPEN --------
//分
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_OPEN[]={10148};
#else
const char str_cn_ID_STRING_OPEN[]="分";
#endif
//OFF
const char str_en_ID_STRING_OPEN[]="OFF";

//------ ID_STRING_CLOSE --------
//合
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CLOSE[]={10128};
#else
const char str_cn_ID_STRING_CLOSE[]="合";
#endif
//ON
const char str_en_ID_STRING_CLOSE[]="ON";

//------ ID_STRING_OPERATING --------
//操作中...
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_OPERATING[]={10159,10236,10135,46,46,46};
#else
const char str_cn_ID_STRING_OPERATING[]="操作中...";
#endif
//Operating...
const char str_en_ID_STRING_OPERATING[]="Operating...";

//------ ID_STRING_OPERATION_SUCCESS --------
//操作成功
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_OPERATION_SUCCESS[]={10159,10236,10113,10016};
#else
const char str_cn_ID_STRING_OPERATION_SUCCESS[]="操作成功";
#endif
//Operate Success
const char str_en_ID_STRING_OPERATION_SUCCESS[]="Operate Success";

//------ ID_STRING_OPERATION_FAILURE --------
//操作失败
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_OPERATION_FAILURE[]={10159,10236,10020,10163};
#else
const char str_cn_ID_STRING_OPERATION_FAILURE[]="操作失败";
#endif
//Operate Failure
const char str_en_ID_STRING_OPERATION_FAILURE[]="Operate Failure";

//------ ID_STRING_OPERATION_CONFIRM --------
//操作确认
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_OPERATION_CONFIRM[]={10159,10236,10067,10129};
#else
const char str_cn_ID_STRING_OPERATION_CONFIRM[]="操作确认";
#endif
//Operate Confirm
const char str_en_ID_STRING_OPERATION_CONFIRM[]="Operate Confirm";

//------ ID_STRING_RESET_CONFIRM --------
//确认复归？
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RESET_CONFIRM[]={10067,10129,10049,10202,10088};
#else
const char str_cn_ID_STRING_RESET_CONFIRM[]="确认复归？";
#endif
//Signal Reset\nConfirm?
const char str_en_ID_STRING_RESET_CONFIRM[]="Signal Reset\nConfirm?";

//------ ID_STRING_RESTART_CONFIRM --------
//确认重启动？
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_RESTART_CONFIRM[]={10067,10129,10158,10229,10040,10088};
#else
const char str_cn_ID_STRING_RESTART_CONFIRM[]="确认重启动？";
#endif
//Restart Confirm?
const char str_en_ID_STRING_RESTART_CONFIRM[]="Restart Confirm?";

//------ ID_STRING_NOMEAS --------
//无测量显示！
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_NOMEAS[]={10169,10178,10090,10142,10087,10000};
#else
const char str_cn_ID_STRING_NOMEAS[]="无测量显示！";
#endif
//No Meas. Data!
const char str_en_ID_STRING_NOMEAS[]="No Meas. Data!";

//------ ID_STRING_TRACE_ERROR --------
//ERR
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_TRACE_ERROR[]={69,82,82};
#else
const char str_cn_ID_STRING_TRACE_ERROR[]="ERR";
#endif
//ERR
const char str_en_ID_STRING_TRACE_ERROR[]="ERR";

//------ ID_STRING_TRACE_WARNING --------
//WAN
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_TRACE_WARNING[]={87,65,78};
#else
const char str_cn_ID_STRING_TRACE_WARNING[]="WAN";
#endif
//WAN
const char str_en_ID_STRING_TRACE_WARNING[]="WAN";

//------ ID_STRING_TRACE_INFO --------
//INF
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_TRACE_INFO[]={73,78,70};
#else
const char str_cn_ID_STRING_TRACE_INFO[]="INF";
#endif
//INF
const char str_en_ID_STRING_TRACE_INFO[]="INF";

//------ ID_STRING_TRACE_NONE --------
// 
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_TRACE_NONE[]={32};
#else
const char str_cn_ID_STRING_TRACE_NONE[]=" ";
#endif
// 
const char str_en_ID_STRING_TRACE_NONE[]=" ";

//------ ID_STRING_NEW_PW --------
//新密码
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_NEW_PW[]={10094,10165,10207};
#else
const char str_cn_ID_STRING_NEW_PW[]="新密码";
#endif
//New Password
const char str_en_ID_STRING_NEW_PW[]="New Password";

//------ ID_STRING_ERR_OVERRANGE --------
//数值越界
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ERR_OVERRANGE[]={10253,10057,10085,10199};
#else
const char str_cn_ID_STRING_ERR_OVERRANGE[]="数值越界";
#endif
//Data\nOverrange 
const char str_en_ID_STRING_ERR_OVERRANGE[]="Data\nOverrange ";

//------ ID_STRING_CONFIRM --------
//确认修改？
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CONFIRM[]={10067,10129,10170,10099,10088};
#else
const char str_cn_ID_STRING_CONFIRM[]="确认修改？";
#endif
//Confirm Modify
const char str_en_ID_STRING_CONFIRM[]="Confirm Modify";

//------ ID_STRING_ERR_TIME --------
//时钟信息错误
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ERR_TIME[]={10047,10139,10102,10005,10215,10228};
#else
const char str_cn_ID_STRING_ERR_TIME[]="时钟信息错误";
#endif
//Clock Time ERR
const char str_en_ID_STRING_ERR_TIME[]="Clock Time ERR";

//------ ID_STRING_ERR_PASSWORD --------
//密码错误！
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_ERR_PASSWORD[]={10165,10207,10215,10228,10000};
#else
const char str_cn_ID_STRING_ERR_PASSWORD[]="密码错误！";
#endif
//Password ERR!
const char str_en_ID_STRING_ERR_PASSWORD[]="Password ERR!";

//------ ID_STRING_DO_ON2OFF --------
//合 -> 分
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_ON2OFF[]={10128,32,45,62,32,10148};
#else
const char str_cn_ID_STRING_DO_ON2OFF[]="合 -> 分";
#endif
//1-> 0
const char str_en_ID_STRING_DO_ON2OFF[]="1-> 0";

//------ ID_STRING_DO_OFF2ON --------
//分 -> 合
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_DO_OFF2ON[]={10148,32,45,62,32,10128};
#else
const char str_cn_ID_STRING_DO_OFF2ON[]="分 -> 合";
#endif
//0 -> 1
const char str_en_ID_STRING_DO_OFF2ON[]="0 -> 1";

//------ ID_STRING_NO_ABNORMAL --------
//没有异常
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_NO_ABNORMAL[]={10077,10134,10213,10008};
#else
const char str_cn_ID_STRING_NO_ABNORMAL[]="没有异常";
#endif
//No Abnormal
const char str_en_ID_STRING_NO_ABNORMAL[]="No Abnormal";

//------ ID_STRING_CLOCKTIME --------
//当前时间
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CLOCKTIME[]={10045,10043,10047,10186};
#else
const char str_cn_ID_STRING_CLOCKTIME[]="当前时间";
#endif
//Now Clocktime
const char str_en_ID_STRING_CLOCKTIME[]="Now Clocktime";

//------ ID_STRING_PTDX --------
//PT断线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PTDX[]={80,84,10127,10172};
#else
const char str_cn_ID_STRING_PTDX[]="PT断线";
#endif
//PTDX
const char str_en_ID_STRING_PTDX[]="PTDX";

//------ ID_STRING_SETVAL_CLOSE --------
//投合
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_CLOSE[]={10061,10128};
#else
const char str_cn_ID_STRING_SETVAL_CLOSE[]="投合";
#endif
//Close Enable
const char str_en_ID_STRING_SETVAL_CLOSE[]="Close Enable";

//------ ID_STRING_SETVAL_BH2 --------
//两表法
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_BH2[]={10083,10214,10025};
#else
const char str_cn_ID_STRING_SETVAL_BH2[]="两表法";
#endif
//Two Way
const char str_en_ID_STRING_SETVAL_BH2[]="Two Way";

//------ ID_STRING_SETVAL_BH3 --------
//三表法
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_SETVAL_BH3[]={10252,10214,10025};
#else
const char str_cn_ID_STRING_SETVAL_BH3[]="三表法";
#endif
//Three Way
const char str_en_ID_STRING_SETVAL_BH3[]="Three Way";

//------ ID_STRING_CT_MODE --------
//CT接线方式选择
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_CT_MODE[]={67,84,10137,10172,10082,10084,10003,10225};
#else
const char str_cn_ID_STRING_CT_MODE[]="CT接线方式选择";
#endif
//CT Line Mode
const char str_en_ID_STRING_CT_MODE[]="CT Line Mode";

//------ ID_STRING_PT_YY --------
//PT－YY接线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PT_YY[]={80,84,10037,89,89,10137,10172};
#else
const char str_cn_ID_STRING_PT_YY[]="PT－YY接线";
#endif
//PT－YY
const char str_en_ID_STRING_PT_YY[]="PT－YY";

//------ ID_STRING_PT_VV --------
//PT－VV接线
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PT_VV[]={80,84,10037,86,86,10137,10172};
#else
const char str_cn_ID_STRING_PT_VV[]="PT－VV接线";
#endif
//PT－VV
const char str_en_ID_STRING_PT_VV[]="PT－VV";

//------ ID_STRING_PT_MODE --------
//PT接线方式选择
#ifdef _ZILIB
const uint16 str_cn_ID_STRING_PT_MODE[]={80,84,10137,10172,10082,10084,10003,10225};
#else
const char str_cn_ID_STRING_PT_MODE[]="PT接线方式选择";
#endif
//PT Line Mode
const char str_en_ID_STRING_PT_MODE[]="PT Line Mode";


const TStringResource StringRes[]=
{
	{str_cn_ID_STRING_NONE,sizeof(str_cn_ID_STRING_NONE)/_PER_SIZE,str_en_ID_STRING_NONE,sizeof(str_en_ID_STRING_NONE)},
	{str_cn_ID_STRING_CONVEYOR_CTRL,sizeof(str_cn_ID_STRING_CONVEYOR_CTRL)/_PER_SIZE,str_en_ID_STRING_CONVEYOR_CTRL,sizeof(str_en_ID_STRING_CONVEYOR_CTRL)},
	{str_cn_ID_STRING_MLINE_UOVER_I,sizeof(str_cn_ID_STRING_MLINE_UOVER_I)/_PER_SIZE,str_en_ID_STRING_MLINE_UOVER_I,sizeof(str_en_ID_STRING_MLINE_UOVER_I)},
	{str_cn_ID_STRING_MLINE_ULESS_I,sizeof(str_cn_ID_STRING_MLINE_ULESS_I)/_PER_SIZE,str_en_ID_STRING_MLINE_ULESS_I,sizeof(str_en_ID_STRING_MLINE_ULESS_I)},
	{str_cn_ID_STRING_MLINE_EARTHING_I,sizeof(str_cn_ID_STRING_MLINE_EARTHING_I)/_PER_SIZE,str_en_ID_STRING_MLINE_EARTHING_I,sizeof(str_en_ID_STRING_MLINE_EARTHING_I)},
	{str_cn_ID_STRING_MLINE_PTDX_I,sizeof(str_cn_ID_STRING_MLINE_PTDX_I)/_PER_SIZE,str_en_ID_STRING_MLINE_PTDX_I,sizeof(str_en_ID_STRING_MLINE_PTDX_I)},
	{str_cn_ID_STRING_MLINE_KZHLDX_I,sizeof(str_cn_ID_STRING_MLINE_KZHLDX_I)/_PER_SIZE,str_en_ID_STRING_MLINE_KZHLDX_I,sizeof(str_en_ID_STRING_MLINE_KZHLDX_I)},
	{str_cn_ID_STRING_MLINE_UOVER_II,sizeof(str_cn_ID_STRING_MLINE_UOVER_II)/_PER_SIZE,str_en_ID_STRING_MLINE_UOVER_II,sizeof(str_en_ID_STRING_MLINE_UOVER_II)},
	{str_cn_ID_STRING_MLINE_ULESS_II,sizeof(str_cn_ID_STRING_MLINE_ULESS_II)/_PER_SIZE,str_en_ID_STRING_MLINE_ULESS_II,sizeof(str_en_ID_STRING_MLINE_ULESS_II)},
	{str_cn_ID_STRING_MLINE_EARTHING_II,sizeof(str_cn_ID_STRING_MLINE_EARTHING_II)/_PER_SIZE,str_en_ID_STRING_MLINE_EARTHING_II,sizeof(str_en_ID_STRING_MLINE_EARTHING_II)},
	{str_cn_ID_STRING_MLINE_PTDX_II,sizeof(str_cn_ID_STRING_MLINE_PTDX_II)/_PER_SIZE,str_en_ID_STRING_MLINE_PTDX_II,sizeof(str_en_ID_STRING_MLINE_PTDX_II)},
	{str_cn_ID_STRING_MLINE_KZHLDX_II,sizeof(str_cn_ID_STRING_MLINE_KZHLDX_II)/_PER_SIZE,str_en_ID_STRING_MLINE_KZHLDX_II,sizeof(str_en_ID_STRING_MLINE_KZHLDX_II)},
	{str_cn_ID_STRING_UOOVERCUT,sizeof(str_cn_ID_STRING_UOOVERCUT)/_PER_SIZE,str_en_ID_STRING_UOOVERCUT,sizeof(str_en_ID_STRING_UOOVERCUT)},
	{str_cn_ID_STRING_DICUT_I,sizeof(str_cn_ID_STRING_DICUT_I)/_PER_SIZE,str_en_ID_STRING_DICUT_I,sizeof(str_en_ID_STRING_DICUT_I)},
	{str_cn_ID_STRING_DICUT_II,sizeof(str_cn_ID_STRING_DICUT_II)/_PER_SIZE,str_en_ID_STRING_DICUT_II,sizeof(str_en_ID_STRING_DICUT_II)},
	{str_cn_ID_STRING_DICUT_III,sizeof(str_cn_ID_STRING_DICUT_III)/_PER_SIZE,str_en_ID_STRING_DICUT_III,sizeof(str_en_ID_STRING_DICUT_III)},
	{str_cn_ID_STRING_DICUT_IV,sizeof(str_cn_ID_STRING_DICUT_IV)/_PER_SIZE,str_en_ID_STRING_DICUT_IV,sizeof(str_en_ID_STRING_DICUT_IV)},
	{str_cn_ID_STRING_KZCUT,sizeof(str_cn_ID_STRING_KZCUT)/_PER_SIZE,str_en_ID_STRING_KZCUT,sizeof(str_en_ID_STRING_KZCUT)},
	{str_cn_ID_STRING_PT_PAIR,sizeof(str_cn_ID_STRING_PT_PAIR)/_PER_SIZE,str_en_ID_STRING_PT_PAIR,sizeof(str_en_ID_STRING_PT_PAIR)},
	{str_cn_ID_STRING_PT_SPLIT,sizeof(str_cn_ID_STRING_PT_SPLIT)/_PER_SIZE,str_en_ID_STRING_PT_SPLIT,sizeof(str_en_ID_STRING_PT_SPLIT)},
	{str_cn_ID_STRING_PT_SDPAIR,sizeof(str_cn_ID_STRING_PT_SDPAIR)/_PER_SIZE,str_en_ID_STRING_PT_SDPAIR,sizeof(str_en_ID_STRING_PT_SDPAIR)},
	{str_cn_ID_STRING_ELSE,sizeof(str_cn_ID_STRING_ELSE)/_PER_SIZE,str_en_ID_STRING_ELSE,sizeof(str_en_ID_STRING_ELSE)},
	{str_cn_ID_STRING_SETVAL_EXIT,sizeof(str_cn_ID_STRING_SETVAL_EXIT)/_PER_SIZE,str_en_ID_STRING_SETVAL_EXIT,sizeof(str_en_ID_STRING_SETVAL_EXIT)},
	{str_cn_ID_STRING_SETVAL_WARNING,sizeof(str_cn_ID_STRING_SETVAL_WARNING)/_PER_SIZE,str_en_ID_STRING_SETVAL_WARNING,sizeof(str_en_ID_STRING_SETVAL_WARNING)},
	{str_cn_ID_STRING_SETVAL_TRIP,sizeof(str_cn_ID_STRING_SETVAL_TRIP)/_PER_SIZE,str_en_ID_STRING_SETVAL_TRIP,sizeof(str_en_ID_STRING_SETVAL_TRIP)},
	{str_cn_ID_STRING_SETVAL_DEVOTE,sizeof(str_cn_ID_STRING_SETVAL_DEVOTE)/_PER_SIZE,str_en_ID_STRING_SETVAL_DEVOTE,sizeof(str_en_ID_STRING_SETVAL_DEVOTE)},
	{str_cn_ID_STRING_SETVAL_AUTO,sizeof(str_cn_ID_STRING_SETVAL_AUTO)/_PER_SIZE,str_en_ID_STRING_SETVAL_AUTO,sizeof(str_en_ID_STRING_SETVAL_AUTO)},
	{str_cn_ID_STRING_SETVAL_MANUAL,sizeof(str_cn_ID_STRING_SETVAL_MANUAL)/_PER_SIZE,str_en_ID_STRING_SETVAL_MANUAL,sizeof(str_en_ID_STRING_SETVAL_MANUAL)},
	{str_cn_ID_STRING_CONVEYOR_CTRL_MODE,sizeof(str_cn_ID_STRING_CONVEYOR_CTRL_MODE)/_PER_SIZE,str_en_ID_STRING_CONVEYOR_CTRL_MODE,sizeof(str_en_ID_STRING_CONVEYOR_CTRL_MODE)},
	{str_cn_ID_STRING_CONVEYOR_PRODUCTION_NUM,sizeof(str_cn_ID_STRING_CONVEYOR_PRODUCTION_NUM)/_PER_SIZE,str_en_ID_STRING_CONVEYOR_PRODUCTION_NUM,sizeof(str_en_ID_STRING_CONVEYOR_PRODUCTION_NUM)},
	{str_cn_ID_STRING_ACTMODE,sizeof(str_cn_ID_STRING_ACTMODE)/_PER_SIZE,str_en_ID_STRING_ACTMODE,sizeof(str_en_ID_STRING_ACTMODE)},
	{str_cn_ID_STRING_I_VALUE,sizeof(str_cn_ID_STRING_I_VALUE)/_PER_SIZE,str_en_ID_STRING_I_VALUE,sizeof(str_en_ID_STRING_I_VALUE)},
	{str_cn_ID_STRING_V0_VALUE,sizeof(str_cn_ID_STRING_V0_VALUE)/_PER_SIZE,str_en_ID_STRING_V0_VALUE,sizeof(str_en_ID_STRING_V0_VALUE)},
	{str_cn_ID_STRING_V_VALUE,sizeof(str_cn_ID_STRING_V_VALUE)/_PER_SIZE,str_en_ID_STRING_V_VALUE,sizeof(str_en_ID_STRING_V_VALUE)},
	{str_cn_ID_STRING_TIME_VALUE,sizeof(str_cn_ID_STRING_TIME_VALUE)/_PER_SIZE,str_en_ID_STRING_TIME_VALUE,sizeof(str_en_ID_STRING_TIME_VALUE)},
	{str_cn_ID_STRING_PTDX_LOCKON,sizeof(str_cn_ID_STRING_PTDX_LOCKON)/_PER_SIZE,str_en_ID_STRING_PTDX_LOCKON,sizeof(str_en_ID_STRING_PTDX_LOCKON)},
	{str_cn_ID_STRING_SWITCH1_LOCKON,sizeof(str_cn_ID_STRING_SWITCH1_LOCKON)/_PER_SIZE,str_en_ID_STRING_SWITCH1_LOCKON,sizeof(str_en_ID_STRING_SWITCH1_LOCKON)},
	{str_cn_ID_STRING_RATEDI,sizeof(str_cn_ID_STRING_RATEDI)/_PER_SIZE,str_en_ID_STRING_RATEDI,sizeof(str_en_ID_STRING_RATEDI)},
	{str_cn_ID_STRING_SWITCHOVERTIME,sizeof(str_cn_ID_STRING_SWITCHOVERTIME)/_PER_SIZE,str_en_ID_STRING_SWITCHOVERTIME,sizeof(str_en_ID_STRING_SWITCHOVERTIME)},
	{str_cn_ID_STRING_DICONFIG_DI1,sizeof(str_cn_ID_STRING_DICONFIG_DI1)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI1,sizeof(str_en_ID_STRING_DICONFIG_DI1)},
	{str_cn_ID_STRING_DICONFIG_DI2,sizeof(str_cn_ID_STRING_DICONFIG_DI2)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI2,sizeof(str_en_ID_STRING_DICONFIG_DI2)},
	{str_cn_ID_STRING_DICONFIG_DI3,sizeof(str_cn_ID_STRING_DICONFIG_DI3)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI3,sizeof(str_en_ID_STRING_DICONFIG_DI3)},
	{str_cn_ID_STRING_DICONFIG_DI4,sizeof(str_cn_ID_STRING_DICONFIG_DI4)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI4,sizeof(str_en_ID_STRING_DICONFIG_DI4)},
	{str_cn_ID_STRING_DICONFIG_DI5,sizeof(str_cn_ID_STRING_DICONFIG_DI5)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI5,sizeof(str_en_ID_STRING_DICONFIG_DI5)},
	{str_cn_ID_STRING_DICONFIG_DI6,sizeof(str_cn_ID_STRING_DICONFIG_DI6)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI6,sizeof(str_en_ID_STRING_DICONFIG_DI6)},
	{str_cn_ID_STRING_DICONFIG_DI7,sizeof(str_cn_ID_STRING_DICONFIG_DI7)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI7,sizeof(str_en_ID_STRING_DICONFIG_DI7)},
	{str_cn_ID_STRING_DICONFIG_DI8,sizeof(str_cn_ID_STRING_DICONFIG_DI8)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI8,sizeof(str_en_ID_STRING_DICONFIG_DI8)},
	{str_cn_ID_STRING_DICONFIG_DI9,sizeof(str_cn_ID_STRING_DICONFIG_DI9)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI9,sizeof(str_en_ID_STRING_DICONFIG_DI9)},
	{str_cn_ID_STRING_DICONFIG_DI10,sizeof(str_cn_ID_STRING_DICONFIG_DI10)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI10,sizeof(str_en_ID_STRING_DICONFIG_DI10)},
	{str_cn_ID_STRING_DICONFIG_DI11,sizeof(str_cn_ID_STRING_DICONFIG_DI11)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI11,sizeof(str_en_ID_STRING_DICONFIG_DI11)},
	{str_cn_ID_STRING_DICONFIG_DI12,sizeof(str_cn_ID_STRING_DICONFIG_DI12)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI12,sizeof(str_en_ID_STRING_DICONFIG_DI12)},
	{str_cn_ID_STRING_DICONFIG_DI13,sizeof(str_cn_ID_STRING_DICONFIG_DI13)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI13,sizeof(str_en_ID_STRING_DICONFIG_DI13)},
	{str_cn_ID_STRING_DICONFIG_DI14,sizeof(str_cn_ID_STRING_DICONFIG_DI14)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI14,sizeof(str_en_ID_STRING_DICONFIG_DI14)},
	{str_cn_ID_STRING_DICONFIG_DI15,sizeof(str_cn_ID_STRING_DICONFIG_DI15)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI15,sizeof(str_en_ID_STRING_DICONFIG_DI15)},
	{str_cn_ID_STRING_DICONFIG_DI16,sizeof(str_cn_ID_STRING_DICONFIG_DI16)/_PER_SIZE,str_en_ID_STRING_DICONFIG_DI16,sizeof(str_en_ID_STRING_DICONFIG_DI16)},
	{str_cn_ID_STRING_DICONFIG_TRIPPOS1,sizeof(str_cn_ID_STRING_DICONFIG_TRIPPOS1)/_PER_SIZE,str_en_ID_STRING_DICONFIG_TRIPPOS1,sizeof(str_en_ID_STRING_DICONFIG_TRIPPOS1)},
	{str_cn_ID_STRING_DICONFIG_CLOSEPOS1,sizeof(str_cn_ID_STRING_DICONFIG_CLOSEPOS1)/_PER_SIZE,str_en_ID_STRING_DICONFIG_CLOSEPOS1,sizeof(str_en_ID_STRING_DICONFIG_CLOSEPOS1)},
	{str_cn_ID_STRING_DICONFIG_TRIPPOS2,sizeof(str_cn_ID_STRING_DICONFIG_TRIPPOS2)/_PER_SIZE,str_en_ID_STRING_DICONFIG_TRIPPOS2,sizeof(str_en_ID_STRING_DICONFIG_TRIPPOS2)},
	{str_cn_ID_STRING_DICONFIG_CLOSEPOS2,sizeof(str_cn_ID_STRING_DICONFIG_CLOSEPOS2)/_PER_SIZE,str_en_ID_STRING_DICONFIG_CLOSEPOS2,sizeof(str_en_ID_STRING_DICONFIG_CLOSEPOS2)},
	{str_cn_ID_STRING_DICONFIG_RESET,sizeof(str_cn_ID_STRING_DICONFIG_RESET)/_PER_SIZE,str_en_ID_STRING_DICONFIG_RESET,sizeof(str_en_ID_STRING_DICONFIG_RESET)},
	{str_cn_ID_STRING_DICONFIG_YF,sizeof(str_cn_ID_STRING_DICONFIG_YF)/_PER_SIZE,str_en_ID_STRING_DICONFIG_YF,sizeof(str_en_ID_STRING_DICONFIG_YF)},
	{str_cn_ID_STRING_DICONFIG_CHECK_IN,sizeof(str_cn_ID_STRING_DICONFIG_CHECK_IN)/_PER_SIZE,str_en_ID_STRING_DICONFIG_CHECK_IN,sizeof(str_en_ID_STRING_DICONFIG_CHECK_IN)},
	{str_cn_ID_STRING_DICONFIG_CHECK_OUT,sizeof(str_cn_ID_STRING_DICONFIG_CHECK_OUT)/_PER_SIZE,str_en_ID_STRING_DICONFIG_CHECK_OUT,sizeof(str_en_ID_STRING_DICONFIG_CHECK_OUT)},
	{str_cn_ID_STRING_DICONFIG_CHECK_PRODUTION,sizeof(str_cn_ID_STRING_DICONFIG_CHECK_PRODUTION)/_PER_SIZE,str_en_ID_STRING_DICONFIG_CHECK_PRODUTION,sizeof(str_en_ID_STRING_DICONFIG_CHECK_PRODUTION)},
	{str_cn_ID_STRING_DICONFIG_SCWZ,sizeof(str_cn_ID_STRING_DICONFIG_SCWZ)/_PER_SIZE,str_en_ID_STRING_DICONFIG_SCWZ,sizeof(str_en_ID_STRING_DICONFIG_SCWZ)},
	{str_cn_ID_STRING_DICONFIG_SC_WORK_POS_I,sizeof(str_cn_ID_STRING_DICONFIG_SC_WORK_POS_I)/_PER_SIZE,str_en_ID_STRING_DICONFIG_SC_WORK_POS_I,sizeof(str_en_ID_STRING_DICONFIG_SC_WORK_POS_I)},
	{str_cn_ID_STRING_DICONFIG_SC_WORK_POS_II,sizeof(str_cn_ID_STRING_DICONFIG_SC_WORK_POS_II)/_PER_SIZE,str_en_ID_STRING_DICONFIG_SC_WORK_POS_II,sizeof(str_en_ID_STRING_DICONFIG_SC_WORK_POS_II)},
	{str_cn_ID_STRING_DICONFIG_SWITCH1,sizeof(str_cn_ID_STRING_DICONFIG_SWITCH1)/_PER_SIZE,str_en_ID_STRING_DICONFIG_SWITCH1,sizeof(str_en_ID_STRING_DICONFIG_SWITCH1)},
	{str_cn_ID_STRING_DICONFIG_SWITCH2,sizeof(str_cn_ID_STRING_DICONFIG_SWITCH2)/_PER_SIZE,str_en_ID_STRING_DICONFIG_SWITCH2,sizeof(str_en_ID_STRING_DICONFIG_SWITCH2)},
	{str_cn_ID_STRING_DICONFIG_SWITCH3,sizeof(str_cn_ID_STRING_DICONFIG_SWITCH3)/_PER_SIZE,str_en_ID_STRING_DICONFIG_SWITCH3,sizeof(str_en_ID_STRING_DICONFIG_SWITCH3)},
	{str_cn_ID_STRING_DICONFIG_SWITCH4,sizeof(str_cn_ID_STRING_DICONFIG_SWITCH4)/_PER_SIZE,str_en_ID_STRING_DICONFIG_SWITCH4,sizeof(str_en_ID_STRING_DICONFIG_SWITCH4)},
	{str_cn_ID_STRING_DICONFIG_WORK_PT1,sizeof(str_cn_ID_STRING_DICONFIG_WORK_PT1)/_PER_SIZE,str_en_ID_STRING_DICONFIG_WORK_PT1,sizeof(str_en_ID_STRING_DICONFIG_WORK_PT1)},
	{str_cn_ID_STRING_DICONFIG_WORK_PT2,sizeof(str_cn_ID_STRING_DICONFIG_WORK_PT2)/_PER_SIZE,str_en_ID_STRING_DICONFIG_WORK_PT2,sizeof(str_en_ID_STRING_DICONFIG_WORK_PT2)},
	{str_cn_ID_STRING_DICONFIG_PT_CAN_PAIR,sizeof(str_cn_ID_STRING_DICONFIG_PT_CAN_PAIR)/_PER_SIZE,str_en_ID_STRING_DICONFIG_PT_CAN_PAIR,sizeof(str_en_ID_STRING_DICONFIG_PT_CAN_PAIR)},
	{str_cn_ID_STRING_DICONFIG_WORK_MLKGWZ,sizeof(str_cn_ID_STRING_DICONFIG_WORK_MLKGWZ)/_PER_SIZE,str_en_ID_STRING_DICONFIG_WORK_MLKGWZ,sizeof(str_en_ID_STRING_DICONFIG_WORK_MLKGWZ)},
	{str_cn_ID_STRING_DICONFIG_BAK,sizeof(str_cn_ID_STRING_DICONFIG_BAK)/_PER_SIZE,str_en_ID_STRING_DICONFIG_BAK,sizeof(str_en_ID_STRING_DICONFIG_BAK)},
	{str_cn_ID_STRING_DICONFIG_PULSE2,sizeof(str_cn_ID_STRING_DICONFIG_PULSE2)/_PER_SIZE,str_en_ID_STRING_DICONFIG_PULSE2,sizeof(str_en_ID_STRING_DICONFIG_PULSE2)},
	{str_cn_ID_STRING_DICONFIG_PULSE1,sizeof(str_cn_ID_STRING_DICONFIG_PULSE1)/_PER_SIZE,str_en_ID_STRING_DICONFIG_PULSE1,sizeof(str_en_ID_STRING_DICONFIG_PULSE1)},
	{str_cn_ID_STRING_DICONFIG_FD_SWITCH_POS,sizeof(str_cn_ID_STRING_DICONFIG_FD_SWITCH_POS)/_PER_SIZE,str_en_ID_STRING_DICONFIG_FD_SWITCH_POS,sizeof(str_en_ID_STRING_DICONFIG_FD_SWITCH_POS)},
	{str_cn_ID_STRING_DICONFIG_24V,sizeof(str_cn_ID_STRING_DICONFIG_24V)/_PER_SIZE,str_en_ID_STRING_DICONFIG_24V,sizeof(str_en_ID_STRING_DICONFIG_24V)},
	{str_cn_ID_STRING_UNDEFINED,sizeof(str_cn_ID_STRING_UNDEFINED)/_PER_SIZE,str_en_ID_STRING_UNDEFINED,sizeof(str_en_ID_STRING_UNDEFINED)},
	{str_cn_ID_STRING_DEFAULT,sizeof(str_cn_ID_STRING_DEFAULT)/_PER_SIZE,str_en_ID_STRING_DEFAULT,sizeof(str_en_ID_STRING_DEFAULT)},
	{str_cn_ID_STRING_DOCONFIG_PROT_TRIP,sizeof(str_cn_ID_STRING_DOCONFIG_PROT_TRIP)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PROT_TRIP,sizeof(str_en_ID_STRING_DOCONFIG_PROT_TRIP)},
	{str_cn_ID_STRING_DOCONFIG_REMOTE_TRIP,sizeof(str_cn_ID_STRING_DOCONFIG_REMOTE_TRIP)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_REMOTE_TRIP,sizeof(str_en_ID_STRING_DOCONFIG_REMOTE_TRIP)},
	{str_cn_ID_STRING_DOCONFIG_REMOTE_CLOSE,sizeof(str_cn_ID_STRING_DOCONFIG_REMOTE_CLOSE)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_REMOTE_CLOSE,sizeof(str_en_ID_STRING_DOCONFIG_REMOTE_CLOSE)},
	{str_cn_ID_STRING_DO_PROT_WARN_SIGNAL,sizeof(str_cn_ID_STRING_DO_PROT_WARN_SIGNAL)/_PER_SIZE,str_en_ID_STRING_DO_PROT_WARN_SIGNAL,sizeof(str_en_ID_STRING_DO_PROT_WARN_SIGNAL)},
	{str_cn_ID_STRING_DO_FAULT,sizeof(str_cn_ID_STRING_DO_FAULT)/_PER_SIZE,str_en_ID_STRING_DO_FAULT,sizeof(str_en_ID_STRING_DO_FAULT)},
	{str_cn_ID_STRING_DO_SELFTEST,sizeof(str_cn_ID_STRING_DO_SELFTEST)/_PER_SIZE,str_en_ID_STRING_DO_SELFTEST,sizeof(str_en_ID_STRING_DO_SELFTEST)},
	{str_cn_ID_STRING_DO_SIGNALTRIP,sizeof(str_cn_ID_STRING_DO_SIGNALTRIP)/_PER_SIZE,str_en_ID_STRING_DO_SIGNALTRIP,sizeof(str_en_ID_STRING_DO_SIGNALTRIP)},
	{str_cn_ID_STRING_DO_SIGNALWARNING,sizeof(str_cn_ID_STRING_DO_SIGNALWARNING)/_PER_SIZE,str_en_ID_STRING_DO_SIGNALWARNING,sizeof(str_en_ID_STRING_DO_SIGNALWARNING)},
	{str_cn_ID_STRING_DOCONFIG_PROT_ACT_SIGNAL,sizeof(str_cn_ID_STRING_DOCONFIG_PROT_ACT_SIGNAL)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PROT_ACT_SIGNAL,sizeof(str_en_ID_STRING_DOCONFIG_PROT_ACT_SIGNAL)},
	{str_cn_ID_STRING_DOCONFIG_PROT_QD,sizeof(str_cn_ID_STRING_DOCONFIG_PROT_QD)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PROT_QD,sizeof(str_en_ID_STRING_DOCONFIG_PROT_QD)},
	{str_cn_ID_STRING_DOCONFIG_BAK,sizeof(str_cn_ID_STRING_DOCONFIG_BAK)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_BAK,sizeof(str_en_ID_STRING_DOCONFIG_BAK)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR1,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR1)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR1,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR1)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR2,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR2)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR2,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR2)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR3,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR3)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR3,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR3)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR4,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR4)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR4,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR4)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR5,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR5)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR5,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR5)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR6,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR6)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR6,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR6)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR7,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR7)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR7,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR7)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR8,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR8)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR8,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR8)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_I_ULESS,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_I_ULESS)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_I_ULESS,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_I_ULESS)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_I_EARTHING,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_I_EARTHING)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_I_EARTHING,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_I_EARTHING)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_I_PTDX,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_I_PTDX)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_I_PTDX,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_I_PTDX)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_II_ULESS,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_II_ULESS)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_II_ULESS,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_II_ULESS)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_II_EARTHING,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_II_EARTHING)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_II_EARTHING,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_II_EARTHING)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_II_PTDX,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_II_PTDX)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_II_PTDX,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_II_PTDX)},
	{str_cn_ID_STRING_DOCONFIG_PT_PAIR,sizeof(str_cn_ID_STRING_DOCONFIG_PT_PAIR)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_PT_PAIR,sizeof(str_en_ID_STRING_DOCONFIG_PT_PAIR)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I)},
	{str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II,sizeof(str_cn_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II)/_PER_SIZE,str_en_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II,sizeof(str_en_ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II)},
	{str_cn_ID_STRING_DM_MOTORUE,sizeof(str_cn_ID_STRING_DM_MOTORUE)/_PER_SIZE,str_en_ID_STRING_DM_MOTORUE,sizeof(str_en_ID_STRING_DM_MOTORUE)},
	{str_cn_ID_STRING_DM_MOTORUE_100V,sizeof(str_cn_ID_STRING_DM_MOTORUE_100V)/_PER_SIZE,str_en_ID_STRING_DM_MOTORUE_100V,sizeof(str_en_ID_STRING_DM_MOTORUE_100V)},
	{str_cn_ID_STRING_DM_MOTORUE_380V,sizeof(str_cn_ID_STRING_DM_MOTORUE_380V)/_PER_SIZE,str_en_ID_STRING_DM_MOTORUE_380V,sizeof(str_en_ID_STRING_DM_MOTORUE_380V)},
	{str_cn_ID_STRING_DM_MOTORIE,sizeof(str_cn_ID_STRING_DM_MOTORIE)/_PER_SIZE,str_en_ID_STRING_DM_MOTORIE,sizeof(str_en_ID_STRING_DM_MOTORIE)},
	{str_cn_ID_STRING_DM_MOTORIE_1A,sizeof(str_cn_ID_STRING_DM_MOTORIE_1A)/_PER_SIZE,str_en_ID_STRING_DM_MOTORIE_1A,sizeof(str_en_ID_STRING_DM_MOTORIE_1A)},
	{str_cn_ID_STRING_DM_MOTORIE_5A,sizeof(str_cn_ID_STRING_DM_MOTORIE_5A)/_PER_SIZE,str_en_ID_STRING_DM_MOTORIE_5A,sizeof(str_en_ID_STRING_DM_MOTORIE_5A)},
	{str_cn_ID_STRING_HAVE,sizeof(str_cn_ID_STRING_HAVE)/_PER_SIZE,str_en_ID_STRING_HAVE,sizeof(str_en_ID_STRING_HAVE)},
	{str_cn_ID_STRING_HAVENOT,sizeof(str_cn_ID_STRING_HAVENOT)/_PER_SIZE,str_en_ID_STRING_HAVENOT,sizeof(str_en_ID_STRING_HAVENOT)},
	{str_cn_ID_STRING_DM_MODEL,sizeof(str_cn_ID_STRING_DM_MODEL)/_PER_SIZE,str_en_ID_STRING_DM_MODEL,sizeof(str_en_ID_STRING_DM_MODEL)},
	{str_cn_ID_STRING_DM_MODEL_P,sizeof(str_cn_ID_STRING_DM_MODEL_P)/_PER_SIZE,str_en_ID_STRING_DM_MODEL_P,sizeof(str_en_ID_STRING_DM_MODEL_P)},
	{str_cn_ID_STRING_DM_MODEL_A,sizeof(str_cn_ID_STRING_DM_MODEL_A)/_PER_SIZE,str_en_ID_STRING_DM_MODEL_A,sizeof(str_en_ID_STRING_DM_MODEL_A)},
	{str_cn_ID_STRING_DM_DIDOCONFIG,sizeof(str_cn_ID_STRING_DM_DIDOCONFIG)/_PER_SIZE,str_en_ID_STRING_DM_DIDOCONFIG,sizeof(str_en_ID_STRING_DM_DIDOCONFIG)},
	{str_cn_ID_STRING_DM_DIDOCONFIG_DEFAULT,sizeof(str_cn_ID_STRING_DM_DIDOCONFIG_DEFAULT)/_PER_SIZE,str_en_ID_STRING_DM_DIDOCONFIG_DEFAULT,sizeof(str_en_ID_STRING_DM_DIDOCONFIG_DEFAULT)},
	{str_cn_ID_STRING_DM_DIDOCONFIG_PREDEFINE,sizeof(str_cn_ID_STRING_DM_DIDOCONFIG_PREDEFINE)/_PER_SIZE,str_en_ID_STRING_DM_DIDOCONFIG_PREDEFINE,sizeof(str_en_ID_STRING_DM_DIDOCONFIG_PREDEFINE)},
	{str_cn_ID_STRING_DM_DIDOCONFIG_CUSTOM,sizeof(str_cn_ID_STRING_DM_DIDOCONFIG_CUSTOM)/_PER_SIZE,str_en_ID_STRING_DM_DIDOCONFIG_CUSTOM,sizeof(str_en_ID_STRING_DM_DIDOCONFIG_CUSTOM)},
	{str_cn_ID_STRING_DM_BREAKERPOS,sizeof(str_cn_ID_STRING_DM_BREAKERPOS)/_PER_SIZE,str_en_ID_STRING_DM_BREAKERPOS,sizeof(str_en_ID_STRING_DM_BREAKERPOS)},
	{str_cn_ID_STRING_DM_BREAKERPOS_NONE,sizeof(str_cn_ID_STRING_DM_BREAKERPOS_NONE)/_PER_SIZE,str_en_ID_STRING_DM_BREAKERPOS_NONE,sizeof(str_en_ID_STRING_DM_BREAKERPOS_NONE)},
	{str_cn_ID_STRING_DM_BREAKERPOS_BYTRIPPOS,sizeof(str_cn_ID_STRING_DM_BREAKERPOS_BYTRIPPOS)/_PER_SIZE,str_en_ID_STRING_DM_BREAKERPOS_BYTRIPPOS,sizeof(str_en_ID_STRING_DM_BREAKERPOS_BYTRIPPOS)},
	{str_cn_ID_STRING_DM_BREAKERPOS_BYCLOSEPOS,sizeof(str_cn_ID_STRING_DM_BREAKERPOS_BYCLOSEPOS)/_PER_SIZE,str_en_ID_STRING_DM_BREAKERPOS_BYCLOSEPOS,sizeof(str_en_ID_STRING_DM_BREAKERPOS_BYCLOSEPOS)},
	{str_cn_ID_STRING_DM_BREAKERPOS_BYBOTHPOS,sizeof(str_cn_ID_STRING_DM_BREAKERPOS_BYBOTHPOS)/_PER_SIZE,str_en_ID_STRING_DM_BREAKERPOS_BYBOTHPOS,sizeof(str_en_ID_STRING_DM_BREAKERPOS_BYBOTHPOS)},
	{str_cn_ID_STRING_DM_U0MODE,sizeof(str_cn_ID_STRING_DM_U0MODE)/_PER_SIZE,str_en_ID_STRING_DM_U0MODE,sizeof(str_en_ID_STRING_DM_U0MODE)},
	{str_cn_ID_STRING_DM_I0MODE,sizeof(str_cn_ID_STRING_DM_I0MODE)/_PER_SIZE,str_en_ID_STRING_DM_I0MODE,sizeof(str_en_ID_STRING_DM_I0MODE)},
	{str_cn_ID_STRING_DM_I0MODE_SELF,sizeof(str_cn_ID_STRING_DM_I0MODE_SELF)/_PER_SIZE,str_en_ID_STRING_DM_I0MODE_SELF,sizeof(str_en_ID_STRING_DM_I0MODE_SELF)},
	{str_cn_ID_STRING_DM_I0MODE_OUT,sizeof(str_cn_ID_STRING_DM_I0MODE_OUT)/_PER_SIZE,str_en_ID_STRING_DM_I0MODE_OUT,sizeof(str_en_ID_STRING_DM_I0MODE_OUT)},
	{str_cn_ID_STRING_ENABLE,sizeof(str_cn_ID_STRING_ENABLE)/_PER_SIZE,str_en_ID_STRING_ENABLE,sizeof(str_en_ID_STRING_ENABLE)},
	{str_cn_ID_STRING_DISABLE,sizeof(str_cn_ID_STRING_DISABLE)/_PER_SIZE,str_en_ID_STRING_DISABLE,sizeof(str_en_ID_STRING_DISABLE)},
	{str_cn_ID_STRING_PASSWORD,sizeof(str_cn_ID_STRING_PASSWORD)/_PER_SIZE,str_en_ID_STRING_PASSWORD,sizeof(str_en_ID_STRING_PASSWORD)},
	{str_cn_ID_STRING_SC_CT,sizeof(str_cn_ID_STRING_SC_CT)/_PER_SIZE,str_en_ID_STRING_SC_CT,sizeof(str_en_ID_STRING_SC_CT)},
	{str_cn_ID_STRING_SC_PT,sizeof(str_cn_ID_STRING_SC_PT)/_PER_SIZE,str_en_ID_STRING_SC_PT,sizeof(str_en_ID_STRING_SC_PT)},
	{str_cn_ID_STRING_SC_CT0,sizeof(str_cn_ID_STRING_SC_CT0)/_PER_SIZE,str_en_ID_STRING_SC_CT0,sizeof(str_en_ID_STRING_SC_CT0)},
	{str_cn_ID_STRING_SC_PT0,sizeof(str_cn_ID_STRING_SC_PT0)/_PER_SIZE,str_en_ID_STRING_SC_PT0,sizeof(str_en_ID_STRING_SC_PT0)},
	{str_cn_ID_STRING_SC_CT_ONE,sizeof(str_cn_ID_STRING_SC_CT_ONE)/_PER_SIZE,str_en_ID_STRING_SC_CT_ONE,sizeof(str_en_ID_STRING_SC_CT_ONE)},
	{str_cn_ID_STRING_SC_CT_TWO,sizeof(str_cn_ID_STRING_SC_CT_TWO)/_PER_SIZE,str_en_ID_STRING_SC_CT_TWO,sizeof(str_en_ID_STRING_SC_CT_TWO)},
	{str_cn_ID_STRING_SC_CT0_ONE,sizeof(str_cn_ID_STRING_SC_CT0_ONE)/_PER_SIZE,str_en_ID_STRING_SC_CT0_ONE,sizeof(str_en_ID_STRING_SC_CT0_ONE)},
	{str_cn_ID_STRING_SC_CT0_TWO,sizeof(str_cn_ID_STRING_SC_CT0_TWO)/_PER_SIZE,str_en_ID_STRING_SC_CT0_TWO,sizeof(str_en_ID_STRING_SC_CT0_TWO)},
	{str_cn_ID_STRING_SC_PT_ONE,sizeof(str_cn_ID_STRING_SC_PT_ONE)/_PER_SIZE,str_en_ID_STRING_SC_PT_ONE,sizeof(str_en_ID_STRING_SC_PT_ONE)},
	{str_cn_ID_STRING_SC_PT_TWO,sizeof(str_cn_ID_STRING_SC_PT_TWO)/_PER_SIZE,str_en_ID_STRING_SC_PT_TWO,sizeof(str_en_ID_STRING_SC_PT_TWO)},
	{str_cn_ID_STRING_SC_DIGITALTIME,sizeof(str_cn_ID_STRING_SC_DIGITALTIME)/_PER_SIZE,str_en_ID_STRING_SC_DIGITALTIME,sizeof(str_en_ID_STRING_SC_DIGITALTIME)},
	{str_cn_ID_STRING_SC_COMM,sizeof(str_cn_ID_STRING_SC_COMM)/_PER_SIZE,str_en_ID_STRING_SC_COMM,sizeof(str_en_ID_STRING_SC_COMM)},
	{str_cn_ID_STRING_SC_OUTPUTI1,sizeof(str_cn_ID_STRING_SC_OUTPUTI1)/_PER_SIZE,str_en_ID_STRING_SC_OUTPUTI1,sizeof(str_en_ID_STRING_SC_OUTPUTI1)},
	{str_cn_ID_STRING_SC_OUTPUTI_MUL1,sizeof(str_cn_ID_STRING_SC_OUTPUTI_MUL1)/_PER_SIZE,str_en_ID_STRING_SC_OUTPUTI_MUL1,sizeof(str_en_ID_STRING_SC_OUTPUTI_MUL1)},
	{str_cn_ID_STRING_SC_COMM_485,sizeof(str_cn_ID_STRING_SC_COMM_485)/_PER_SIZE,str_en_ID_STRING_SC_COMM_485,sizeof(str_en_ID_STRING_SC_COMM_485)},
	{str_cn_ID_STRING_SC_COMM_CAN,sizeof(str_cn_ID_STRING_SC_COMM_CAN)/_PER_SIZE,str_en_ID_STRING_SC_COMM_CAN,sizeof(str_en_ID_STRING_SC_COMM_CAN)},
	{str_cn_ID_STRING_SC_COMMPORT,sizeof(str_cn_ID_STRING_SC_COMMPORT)/_PER_SIZE,str_en_ID_STRING_SC_COMMPORT,sizeof(str_en_ID_STRING_SC_COMMPORT)},
	{str_cn_ID_STRING_SC_COMM_PROTOCOL,sizeof(str_cn_ID_STRING_SC_COMM_PROTOCOL)/_PER_SIZE,str_en_ID_STRING_SC_COMM_PROTOCOL,sizeof(str_en_ID_STRING_SC_COMM_PROTOCOL)},
	{str_cn_ID_STRING_SC_COMM_ADDRESS,sizeof(str_cn_ID_STRING_SC_COMM_ADDRESS)/_PER_SIZE,str_en_ID_STRING_SC_COMM_ADDRESS,sizeof(str_en_ID_STRING_SC_COMM_ADDRESS)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE)},
	{str_cn_ID_STRING_SC_COMM_RCVADDR,sizeof(str_cn_ID_STRING_SC_COMM_RCVADDR)/_PER_SIZE,str_en_ID_STRING_SC_COMM_RCVADDR,sizeof(str_en_ID_STRING_SC_COMM_RCVADDR)},
	{str_cn_ID_STRING_SC_LANGUAGE,sizeof(str_cn_ID_STRING_SC_LANGUAGE)/_PER_SIZE,str_en_ID_STRING_SC_LANGUAGE,sizeof(str_en_ID_STRING_SC_LANGUAGE)},
	{str_cn_ID_STRING_SC_LANGUAGE_CN,sizeof(str_cn_ID_STRING_SC_LANGUAGE_CN)/_PER_SIZE,str_en_ID_STRING_SC_LANGUAGE_CN,sizeof(str_en_ID_STRING_SC_LANGUAGE_CN)},
	{str_cn_ID_STRING_SC_LANGUAGE_EN,sizeof(str_cn_ID_STRING_SC_LANGUAGE_EN)/_PER_SIZE,str_en_ID_STRING_SC_LANGUAGE_EN,sizeof(str_en_ID_STRING_SC_LANGUAGE_EN)},
	{str_cn_ID_STRING_SC_COMM_PROTOCOL_GY,sizeof(str_cn_ID_STRING_SC_COMM_PROTOCOL_GY)/_PER_SIZE,str_en_ID_STRING_SC_COMM_PROTOCOL_GY,sizeof(str_en_ID_STRING_SC_COMM_PROTOCOL_GY)},
	{str_cn_ID_STRING_SC_COMM_PROTOCOL_MODBUS,sizeof(str_cn_ID_STRING_SC_COMM_PROTOCOL_MODBUS)/_PER_SIZE,str_en_ID_STRING_SC_COMM_PROTOCOL_MODBUS,sizeof(str_en_ID_STRING_SC_COMM_PROTOCOL_MODBUS)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_4800,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_4800)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_4800,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_4800)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_9600,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_9600)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_9600,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_9600)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_19200,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_19200)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_19200,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_19200)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_38400,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_38400)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_38400,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_38400)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_57600,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_57600)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_57600,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_57600)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_115200,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_115200)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_115200,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_115200)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_10K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_10K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_10K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_10K)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_20K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_20K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_20K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_20K)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_50K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_50K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_50K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_50K)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_80K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_80K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_80K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_80K)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_100K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_100K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_100K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_100K)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_125K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_125K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_125K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_125K)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_250K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_250K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_250K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_250K)},
	{str_cn_ID_STRING_SC_COMM_BAUDRATE_500K,sizeof(str_cn_ID_STRING_SC_COMM_BAUDRATE_500K)/_PER_SIZE,str_en_ID_STRING_SC_COMM_BAUDRATE_500K,sizeof(str_en_ID_STRING_SC_COMM_BAUDRATE_500K)},
	{str_cn_ID_STRING_SC_PULSE1_PERWORD,sizeof(str_cn_ID_STRING_SC_PULSE1_PERWORD)/_PER_SIZE,str_en_ID_STRING_SC_PULSE1_PERWORD,sizeof(str_en_ID_STRING_SC_PULSE1_PERWORD)},
	{str_cn_ID_STRING_SC_PULSE2_PERWORD,sizeof(str_cn_ID_STRING_SC_PULSE2_PERWORD)/_PER_SIZE,str_en_ID_STRING_SC_PULSE2_PERWORD,sizeof(str_en_ID_STRING_SC_PULSE2_PERWORD)},
	{str_cn_ID_STRING_SC_POWER_CAL_METHOD,sizeof(str_cn_ID_STRING_SC_POWER_CAL_METHOD)/_PER_SIZE,str_en_ID_STRING_SC_POWER_CAL_METHOD,sizeof(str_en_ID_STRING_SC_POWER_CAL_METHOD)},
	{str_cn_ID_STRING_SC_POWER_CAL_TWO,sizeof(str_cn_ID_STRING_SC_POWER_CAL_TWO)/_PER_SIZE,str_en_ID_STRING_SC_POWER_CAL_TWO,sizeof(str_en_ID_STRING_SC_POWER_CAL_TWO)},
	{str_cn_ID_STRING_SC_POWER_CAL_THREE,sizeof(str_cn_ID_STRING_SC_POWER_CAL_THREE)/_PER_SIZE,str_en_ID_STRING_SC_POWER_CAL_THREE,sizeof(str_en_ID_STRING_SC_POWER_CAL_THREE)},
	{str_cn_ID_STRING_SC_MAX_ENGEY,sizeof(str_cn_ID_STRING_SC_MAX_ENGEY)/_PER_SIZE,str_en_ID_STRING_SC_MAX_ENGEY,sizeof(str_en_ID_STRING_SC_MAX_ENGEY)},
	{str_cn_ID_STRING_UA1,sizeof(str_cn_ID_STRING_UA1)/_PER_SIZE,str_en_ID_STRING_UA1,sizeof(str_en_ID_STRING_UA1)},
	{str_cn_ID_STRING_UB1,sizeof(str_cn_ID_STRING_UB1)/_PER_SIZE,str_en_ID_STRING_UB1,sizeof(str_en_ID_STRING_UB1)},
	{str_cn_ID_STRING_UC1,sizeof(str_cn_ID_STRING_UC1)/_PER_SIZE,str_en_ID_STRING_UC1,sizeof(str_en_ID_STRING_UC1)},
	{str_cn_ID_STRING_U01,sizeof(str_cn_ID_STRING_U01)/_PER_SIZE,str_en_ID_STRING_U01,sizeof(str_en_ID_STRING_U01)},
	{str_cn_ID_STRING_U02,sizeof(str_cn_ID_STRING_U02)/_PER_SIZE,str_en_ID_STRING_U02,sizeof(str_en_ID_STRING_U02)},
	{str_cn_ID_STRING_K1,sizeof(str_cn_ID_STRING_K1)/_PER_SIZE,str_en_ID_STRING_K1,sizeof(str_en_ID_STRING_K1)},
	{str_cn_ID_STRING_B1,sizeof(str_cn_ID_STRING_B1)/_PER_SIZE,str_en_ID_STRING_B1,sizeof(str_en_ID_STRING_B1)},
	{str_cn_ID_STRING_UAB1,sizeof(str_cn_ID_STRING_UAB1)/_PER_SIZE,str_en_ID_STRING_UAB1,sizeof(str_en_ID_STRING_UAB1)},
	{str_cn_ID_STRING_UBC1,sizeof(str_cn_ID_STRING_UBC1)/_PER_SIZE,str_en_ID_STRING_UBC1,sizeof(str_en_ID_STRING_UBC1)},
	{str_cn_ID_STRING_UCA1,sizeof(str_cn_ID_STRING_UCA1)/_PER_SIZE,str_en_ID_STRING_UCA1,sizeof(str_en_ID_STRING_UCA1)},
	{str_cn_ID_STRING_UAV1,sizeof(str_cn_ID_STRING_UAV1)/_PER_SIZE,str_en_ID_STRING_UAV1,sizeof(str_en_ID_STRING_UAV1)},
	{str_cn_ID_STRING_UAV2,sizeof(str_cn_ID_STRING_UAV2)/_PER_SIZE,str_en_ID_STRING_UAV2,sizeof(str_en_ID_STRING_UAV2)},
	{str_cn_ID_STRING_UA2,sizeof(str_cn_ID_STRING_UA2)/_PER_SIZE,str_en_ID_STRING_UA2,sizeof(str_en_ID_STRING_UA2)},
	{str_cn_ID_STRING_UB2,sizeof(str_cn_ID_STRING_UB2)/_PER_SIZE,str_en_ID_STRING_UB2,sizeof(str_en_ID_STRING_UB2)},
	{str_cn_ID_STRING_UC2,sizeof(str_cn_ID_STRING_UC2)/_PER_SIZE,str_en_ID_STRING_UC2,sizeof(str_en_ID_STRING_UC2)},
	{str_cn_ID_STRING_UAB2,sizeof(str_cn_ID_STRING_UAB2)/_PER_SIZE,str_en_ID_STRING_UAB2,sizeof(str_en_ID_STRING_UAB2)},
	{str_cn_ID_STRING_UBC2,sizeof(str_cn_ID_STRING_UBC2)/_PER_SIZE,str_en_ID_STRING_UBC2,sizeof(str_en_ID_STRING_UBC2)},
	{str_cn_ID_STRING_UCA2,sizeof(str_cn_ID_STRING_UCA2)/_PER_SIZE,str_en_ID_STRING_UCA2,sizeof(str_en_ID_STRING_UCA2)},
	{str_cn_ID_STRING_F,sizeof(str_cn_ID_STRING_F)/_PER_SIZE,str_en_ID_STRING_F,sizeof(str_en_ID_STRING_F)},
	{str_cn_ID_STRING_ANGLE,sizeof(str_cn_ID_STRING_ANGLE)/_PER_SIZE,str_en_ID_STRING_ANGLE,sizeof(str_en_ID_STRING_ANGLE)},
	{str_cn_ID_STRING_ABNORMAL_EEPROM,sizeof(str_cn_ID_STRING_ABNORMAL_EEPROM)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_EEPROM,sizeof(str_en_ID_STRING_ABNORMAL_EEPROM)},
	{str_cn_ID_STRING_ABNORMAL_RAM,sizeof(str_cn_ID_STRING_ABNORMAL_RAM)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_RAM,sizeof(str_en_ID_STRING_ABNORMAL_RAM)},
	{str_cn_ID_STRING_ABNORMAL_CLOCK,sizeof(str_cn_ID_STRING_ABNORMAL_CLOCK)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_CLOCK,sizeof(str_en_ID_STRING_ABNORMAL_CLOCK)},
	{str_cn_ID_STRING_ABNORMAL_SETTING,sizeof(str_cn_ID_STRING_ABNORMAL_SETTING)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_SETTING,sizeof(str_en_ID_STRING_ABNORMAL_SETTING)},
	{str_cn_ID_STRING_ABNORMAL_PROT_PRECISION,sizeof(str_cn_ID_STRING_ABNORMAL_PROT_PRECISION)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_PROT_PRECISION,sizeof(str_en_ID_STRING_ABNORMAL_PROT_PRECISION)},
	{str_cn_ID_STRING_ABNORMAL_MEAS_PRECISION,sizeof(str_cn_ID_STRING_ABNORMAL_MEAS_PRECISION)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_MEAS_PRECISION,sizeof(str_en_ID_STRING_ABNORMAL_MEAS_PRECISION)},
	{str_cn_ID_STRING_ABNORMAL_SYSCFG,sizeof(str_cn_ID_STRING_ABNORMAL_SYSCFG)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_SYSCFG,sizeof(str_en_ID_STRING_ABNORMAL_SYSCFG)},
	{str_cn_ID_STRING_ABNORMAL_DBGCFG,sizeof(str_cn_ID_STRING_ABNORMAL_DBGCFG)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_DBGCFG,sizeof(str_en_ID_STRING_ABNORMAL_DBGCFG)},
	{str_cn_ID_STRING_ABNORMAL_DIDOCONFIG,sizeof(str_cn_ID_STRING_ABNORMAL_DIDOCONFIG)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_DIDOCONFIG,sizeof(str_en_ID_STRING_ABNORMAL_DIDOCONFIG)},
	{str_cn_ID_STRING_ABNORMAL_DO_POWER,sizeof(str_cn_ID_STRING_ABNORMAL_DO_POWER)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_DO_POWER,sizeof(str_en_ID_STRING_ABNORMAL_DO_POWER)},
	{str_cn_ID_STRING_ABNORMAL_CONNECTION1,sizeof(str_cn_ID_STRING_ABNORMAL_CONNECTION1)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_CONNECTION1,sizeof(str_en_ID_STRING_ABNORMAL_CONNECTION1)},
	{str_cn_ID_STRING_ABNORMAL_CONNECTION2,sizeof(str_cn_ID_STRING_ABNORMAL_CONNECTION2)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_CONNECTION2,sizeof(str_en_ID_STRING_ABNORMAL_CONNECTION2)},
	{str_cn_ID_STRING_ABNORMAL_EXECODE,sizeof(str_cn_ID_STRING_ABNORMAL_EXECODE)/_PER_SIZE,str_en_ID_STRING_ABNORMAL_EXECODE,sizeof(str_en_ID_STRING_ABNORMAL_EXECODE)},
	{str_cn_ID_STRING_RUN_COOL_STARTUP,sizeof(str_cn_ID_STRING_RUN_COOL_STARTUP)/_PER_SIZE,str_en_ID_STRING_RUN_COOL_STARTUP,sizeof(str_en_ID_STRING_RUN_COOL_STARTUP)},
	{str_cn_ID_STRING_RUN_RESET_LOCAL,sizeof(str_cn_ID_STRING_RUN_RESET_LOCAL)/_PER_SIZE,str_en_ID_STRING_RUN_RESET_LOCAL,sizeof(str_en_ID_STRING_RUN_RESET_LOCAL)},
	{str_cn_ID_STRING_RUN_RESET_DI,sizeof(str_cn_ID_STRING_RUN_RESET_DI)/_PER_SIZE,str_en_ID_STRING_RUN_RESET_DI,sizeof(str_en_ID_STRING_RUN_RESET_DI)},
	{str_cn_ID_STRING_RUN_RESET_COMM,sizeof(str_cn_ID_STRING_RUN_RESET_COMM)/_PER_SIZE,str_en_ID_STRING_RUN_RESET_COMM,sizeof(str_en_ID_STRING_RUN_RESET_COMM)},
	{str_cn_ID_STRING_RUN_SETTING,sizeof(str_cn_ID_STRING_RUN_SETTING)/_PER_SIZE,str_en_ID_STRING_RUN_SETTING,sizeof(str_en_ID_STRING_RUN_SETTING)},
	{str_cn_ID_STRING_RUN_EEPROM_INIT,sizeof(str_cn_ID_STRING_RUN_EEPROM_INIT)/_PER_SIZE,str_en_ID_STRING_RUN_EEPROM_INIT,sizeof(str_en_ID_STRING_RUN_EEPROM_INIT)},
	{str_cn_ID_STRING_RUN_INTO_DEBUG,sizeof(str_cn_ID_STRING_RUN_INTO_DEBUG)/_PER_SIZE,str_en_ID_STRING_RUN_INTO_DEBUG,sizeof(str_en_ID_STRING_RUN_INTO_DEBUG)},
	{str_cn_ID_STRING_RUN_OUTOF_DEBUG,sizeof(str_cn_ID_STRING_RUN_OUTOF_DEBUG)/_PER_SIZE,str_en_ID_STRING_RUN_OUTOF_DEBUG,sizeof(str_en_ID_STRING_RUN_OUTOF_DEBUG)},
	{str_cn_ID_STRING_CONTROL_CLOSE_REMOTE,sizeof(str_cn_ID_STRING_CONTROL_CLOSE_REMOTE)/_PER_SIZE,str_en_ID_STRING_CONTROL_CLOSE_REMOTE,sizeof(str_en_ID_STRING_CONTROL_CLOSE_REMOTE)},
	{str_cn_ID_STRING_CONTROL_TRIP_REMOTE,sizeof(str_cn_ID_STRING_CONTROL_TRIP_REMOTE)/_PER_SIZE,str_en_ID_STRING_CONTROL_TRIP_REMOTE,sizeof(str_en_ID_STRING_CONTROL_TRIP_REMOTE)},
	{str_cn_ID_STRING_CONTROL_TRIPFAIL,sizeof(str_cn_ID_STRING_CONTROL_TRIPFAIL)/_PER_SIZE,str_en_ID_STRING_CONTROL_TRIPFAIL,sizeof(str_en_ID_STRING_CONTROL_TRIPFAIL)},
	{str_cn_ID_STRING_CONTROL_CLOSEFAIL,sizeof(str_cn_ID_STRING_CONTROL_CLOSEFAIL)/_PER_SIZE,str_en_ID_STRING_CONTROL_CLOSEFAIL,sizeof(str_en_ID_STRING_CONTROL_CLOSEFAIL)},
	{str_cn_ID_STRING_MOTOR_STARTUP_SUCCESS,sizeof(str_cn_ID_STRING_MOTOR_STARTUP_SUCCESS)/_PER_SIZE,str_en_ID_STRING_MOTOR_STARTUP_SUCCESS,sizeof(str_en_ID_STRING_MOTOR_STARTUP_SUCCESS)},
	{str_cn_ID_STRING_MOTOR_STARTUP_FAILURE,sizeof(str_cn_ID_STRING_MOTOR_STARTUP_FAILURE)/_PER_SIZE,str_en_ID_STRING_MOTOR_STARTUP_FAILURE,sizeof(str_en_ID_STRING_MOTOR_STARTUP_FAILURE)},
	{str_cn_ID_STRING_MOTOR_STOP,sizeof(str_cn_ID_STRING_MOTOR_STOP)/_PER_SIZE,str_en_ID_STRING_MOTOR_STOP,sizeof(str_en_ID_STRING_MOTOR_STOP)},
	{str_cn_ID_STRING_MEASTYPE_ALL,sizeof(str_cn_ID_STRING_MEASTYPE_ALL)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_ALL,sizeof(str_en_ID_STRING_MEASTYPE_ALL)},
	{str_cn_ID_STRING_MEASTYPE_PROT,sizeof(str_cn_ID_STRING_MEASTYPE_PROT)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_PROT,sizeof(str_en_ID_STRING_MEASTYPE_PROT)},
	{str_cn_ID_STRING_MEASTYPE_MEAS,sizeof(str_cn_ID_STRING_MEASTYPE_MEAS)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_MEAS,sizeof(str_en_ID_STRING_MEASTYPE_MEAS)},
	{str_cn_ID_STRING_MEASTYPE_POWER,sizeof(str_cn_ID_STRING_MEASTYPE_POWER)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_POWER,sizeof(str_en_ID_STRING_MEASTYPE_POWER)},
	{str_cn_ID_STRING_MEASTYPE_PHASE,sizeof(str_cn_ID_STRING_MEASTYPE_PHASE)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_PHASE,sizeof(str_en_ID_STRING_MEASTYPE_PHASE)},
	{str_cn_ID_STRING_MEASTYPE_STATUS,sizeof(str_cn_ID_STRING_MEASTYPE_STATUS)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_STATUS,sizeof(str_en_ID_STRING_MEASTYPE_STATUS)},
	{str_cn_ID_STRING_MEASTYPE_PULSE,sizeof(str_cn_ID_STRING_MEASTYPE_PULSE)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_PULSE,sizeof(str_en_ID_STRING_MEASTYPE_PULSE)},
	{str_cn_ID_STRING_MEASTYPE_SIGNAL,sizeof(str_cn_ID_STRING_MEASTYPE_SIGNAL)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_SIGNAL,sizeof(str_en_ID_STRING_MEASTYPE_SIGNAL)},
	{str_cn_ID_STRING_MEASTYPE_ELSE,sizeof(str_cn_ID_STRING_MEASTYPE_ELSE)/_PER_SIZE,str_en_ID_STRING_MEASTYPE_ELSE,sizeof(str_en_ID_STRING_MEASTYPE_ELSE)},
	{str_cn_ID_STRING_MEAS_ELSE_DIEX,sizeof(str_cn_ID_STRING_MEAS_ELSE_DIEX)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_DIEX,sizeof(str_en_ID_STRING_MEAS_ELSE_DIEX)},
	{str_cn_ID_STRING_MEAS_ELSE_PROT,sizeof(str_cn_ID_STRING_MEAS_ELSE_PROT)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_PROT,sizeof(str_en_ID_STRING_MEAS_ELSE_PROT)},
	{str_cn_ID_STRING_MEAS_ELSE_PROTEX,sizeof(str_cn_ID_STRING_MEAS_ELSE_PROTEX)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_PROTEX,sizeof(str_en_ID_STRING_MEAS_ELSE_PROTEX)},
	{str_cn_ID_STRING_MEAS_ELSE_SELFCHKEX,sizeof(str_cn_ID_STRING_MEAS_ELSE_SELFCHKEX)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_SELFCHKEX,sizeof(str_en_ID_STRING_MEAS_ELSE_SELFCHKEX)},
	{str_cn_ID_STRING_MEAS_ELSE_TOTAL,sizeof(str_cn_ID_STRING_MEAS_ELSE_TOTAL)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_TOTAL,sizeof(str_en_ID_STRING_MEAS_ELSE_TOTAL)},
	{str_cn_ID_STRING_MEAS_PROT_UAB1,sizeof(str_cn_ID_STRING_MEAS_PROT_UAB1)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UAB1,sizeof(str_en_ID_STRING_MEAS_PROT_UAB1)},
	{str_cn_ID_STRING_MEAS_PROT_UBC1,sizeof(str_cn_ID_STRING_MEAS_PROT_UBC1)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UBC1,sizeof(str_en_ID_STRING_MEAS_PROT_UBC1)},
	{str_cn_ID_STRING_MEAS_PROT_UCA1,sizeof(str_cn_ID_STRING_MEAS_PROT_UCA1)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UCA1,sizeof(str_en_ID_STRING_MEAS_PROT_UCA1)},
	{str_cn_ID_STRING_MEAS_PROT_UA1,sizeof(str_cn_ID_STRING_MEAS_PROT_UA1)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UA1,sizeof(str_en_ID_STRING_MEAS_PROT_UA1)},
	{str_cn_ID_STRING_MEAS_PROT_UB1,sizeof(str_cn_ID_STRING_MEAS_PROT_UB1)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UB1,sizeof(str_en_ID_STRING_MEAS_PROT_UB1)},
	{str_cn_ID_STRING_MEAS_PROT_UC1,sizeof(str_cn_ID_STRING_MEAS_PROT_UC1)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UC1,sizeof(str_en_ID_STRING_MEAS_PROT_UC1)},
	{str_cn_ID_STRING_MEAS_PROT_UAB2,sizeof(str_cn_ID_STRING_MEAS_PROT_UAB2)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UAB2,sizeof(str_en_ID_STRING_MEAS_PROT_UAB2)},
	{str_cn_ID_STRING_MEAS_PROT_UBC2,sizeof(str_cn_ID_STRING_MEAS_PROT_UBC2)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UBC2,sizeof(str_en_ID_STRING_MEAS_PROT_UBC2)},
	{str_cn_ID_STRING_MEAS_PROT_UCA2,sizeof(str_cn_ID_STRING_MEAS_PROT_UCA2)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UCA2,sizeof(str_en_ID_STRING_MEAS_PROT_UCA2)},
	{str_cn_ID_STRING_MEAS_PROT_UA2,sizeof(str_cn_ID_STRING_MEAS_PROT_UA2)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UA2,sizeof(str_en_ID_STRING_MEAS_PROT_UA2)},
	{str_cn_ID_STRING_MEAS_PROT_UB2,sizeof(str_cn_ID_STRING_MEAS_PROT_UB2)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UB2,sizeof(str_en_ID_STRING_MEAS_PROT_UB2)},
	{str_cn_ID_STRING_MEAS_PROT_UC2,sizeof(str_cn_ID_STRING_MEAS_PROT_UC2)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_UC2,sizeof(str_en_ID_STRING_MEAS_PROT_UC2)},
	{str_cn_ID_STRING_MEAS_PROT_U02,sizeof(str_cn_ID_STRING_MEAS_PROT_U02)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_U02,sizeof(str_en_ID_STRING_MEAS_PROT_U02)},
	{str_cn_ID_STRING_MEAS_PROT_U12,sizeof(str_cn_ID_STRING_MEAS_PROT_U12)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_U12,sizeof(str_en_ID_STRING_MEAS_PROT_U12)},
	{str_cn_ID_STRING_MEAS_PROT_U22,sizeof(str_cn_ID_STRING_MEAS_PROT_U22)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_U22,sizeof(str_en_ID_STRING_MEAS_PROT_U22)},
	{str_cn_ID_STRING_MEAS_PROT_U01,sizeof(str_cn_ID_STRING_MEAS_PROT_U01)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_U01,sizeof(str_en_ID_STRING_MEAS_PROT_U01)},
	{str_cn_ID_STRING_MEAS_PROT_U11,sizeof(str_cn_ID_STRING_MEAS_PROT_U11)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_U11,sizeof(str_en_ID_STRING_MEAS_PROT_U11)},
	{str_cn_ID_STRING_MEAS_PROT_U21,sizeof(str_cn_ID_STRING_MEAS_PROT_U21)/_PER_SIZE,str_en_ID_STRING_MEAS_PROT_U21,sizeof(str_en_ID_STRING_MEAS_PROT_U21)},
	{str_cn_ID_STRING_MEAS_MEAS_UA1,sizeof(str_cn_ID_STRING_MEAS_MEAS_UA1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UA1,sizeof(str_en_ID_STRING_MEAS_MEAS_UA1)},
	{str_cn_ID_STRING_MEAS_MEAS_UB1,sizeof(str_cn_ID_STRING_MEAS_MEAS_UB1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UB1,sizeof(str_en_ID_STRING_MEAS_MEAS_UB1)},
	{str_cn_ID_STRING_MEAS_MEAS_UC1,sizeof(str_cn_ID_STRING_MEAS_MEAS_UC1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UC1,sizeof(str_en_ID_STRING_MEAS_MEAS_UC1)},
	{str_cn_ID_STRING_MEAS_MEAS_UA2,sizeof(str_cn_ID_STRING_MEAS_MEAS_UA2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UA2,sizeof(str_en_ID_STRING_MEAS_MEAS_UA2)},
	{str_cn_ID_STRING_MEAS_MEAS_UB2,sizeof(str_cn_ID_STRING_MEAS_MEAS_UB2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UB2,sizeof(str_en_ID_STRING_MEAS_MEAS_UB2)},
	{str_cn_ID_STRING_MEAS_MEAS_UC2,sizeof(str_cn_ID_STRING_MEAS_MEAS_UC2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UC2,sizeof(str_en_ID_STRING_MEAS_MEAS_UC2)},
	{str_cn_ID_STRING_MEAS_MEAS_UAB1,sizeof(str_cn_ID_STRING_MEAS_MEAS_UAB1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UAB1,sizeof(str_en_ID_STRING_MEAS_MEAS_UAB1)},
	{str_cn_ID_STRING_MEAS_MEAS_UBC1,sizeof(str_cn_ID_STRING_MEAS_MEAS_UBC1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UBC1,sizeof(str_en_ID_STRING_MEAS_MEAS_UBC1)},
	{str_cn_ID_STRING_MEAS_MEAS_UCA1,sizeof(str_cn_ID_STRING_MEAS_MEAS_UCA1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UCA1,sizeof(str_en_ID_STRING_MEAS_MEAS_UCA1)},
	{str_cn_ID_STRING_MEAS_MEAS_UAB2,sizeof(str_cn_ID_STRING_MEAS_MEAS_UAB2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UAB2,sizeof(str_en_ID_STRING_MEAS_MEAS_UAB2)},
	{str_cn_ID_STRING_MEAS_MEAS_UBC2,sizeof(str_cn_ID_STRING_MEAS_MEAS_UBC2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UBC2,sizeof(str_en_ID_STRING_MEAS_MEAS_UBC2)},
	{str_cn_ID_STRING_MEAS_MEAS_UCA2,sizeof(str_cn_ID_STRING_MEAS_MEAS_UCA2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UCA2,sizeof(str_en_ID_STRING_MEAS_MEAS_UCA2)},
	{str_cn_ID_STRING_MEAS_MEAS_U01,sizeof(str_cn_ID_STRING_MEAS_MEAS_U01)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_U01,sizeof(str_en_ID_STRING_MEAS_MEAS_U01)},
	{str_cn_ID_STRING_MEAS_MEAS_U02,sizeof(str_cn_ID_STRING_MEAS_MEAS_U02)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_U02,sizeof(str_en_ID_STRING_MEAS_MEAS_U02)},
	{str_cn_ID_STRING_MEAS_MEAS_U1,sizeof(str_cn_ID_STRING_MEAS_MEAS_U1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_U1,sizeof(str_en_ID_STRING_MEAS_MEAS_U1)},
	{str_cn_ID_STRING_MEAS_MEAS_U2,sizeof(str_cn_ID_STRING_MEAS_MEAS_U2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_U2,sizeof(str_en_ID_STRING_MEAS_MEAS_U2)},
	{str_cn_ID_STRING_MEAS_PE,sizeof(str_cn_ID_STRING_MEAS_PE)/_PER_SIZE,str_en_ID_STRING_MEAS_PE,sizeof(str_en_ID_STRING_MEAS_PE)},
	{str_cn_ID_STRING_MEAS_QE,sizeof(str_cn_ID_STRING_MEAS_QE)/_PER_SIZE,str_en_ID_STRING_MEAS_QE,sizeof(str_en_ID_STRING_MEAS_QE)},
	{str_cn_ID_STRING_MEAS_PE_L,sizeof(str_cn_ID_STRING_MEAS_PE_L)/_PER_SIZE,str_en_ID_STRING_MEAS_PE_L,sizeof(str_en_ID_STRING_MEAS_PE_L)},
	{str_cn_ID_STRING_MEAS_PE_H,sizeof(str_cn_ID_STRING_MEAS_PE_H)/_PER_SIZE,str_en_ID_STRING_MEAS_PE_H,sizeof(str_en_ID_STRING_MEAS_PE_H)},
	{str_cn_ID_STRING_MEAS_QE_L,sizeof(str_cn_ID_STRING_MEAS_QE_L)/_PER_SIZE,str_en_ID_STRING_MEAS_QE_L,sizeof(str_en_ID_STRING_MEAS_QE_L)},
	{str_cn_ID_STRING_MEAS_QE_H,sizeof(str_cn_ID_STRING_MEAS_QE_H)/_PER_SIZE,str_en_ID_STRING_MEAS_QE_H,sizeof(str_en_ID_STRING_MEAS_QE_H)},
	{str_cn_ID_STRING_MEAS_PULSE1,sizeof(str_cn_ID_STRING_MEAS_PULSE1)/_PER_SIZE,str_en_ID_STRING_MEAS_PULSE1,sizeof(str_en_ID_STRING_MEAS_PULSE1)},
	{str_cn_ID_STRING_MEAS_PULSE2,sizeof(str_cn_ID_STRING_MEAS_PULSE2)/_PER_SIZE,str_en_ID_STRING_MEAS_PULSE2,sizeof(str_en_ID_STRING_MEAS_PULSE2)},
	{str_cn_ID_STRING_MEAS_PULSE1_L,sizeof(str_cn_ID_STRING_MEAS_PULSE1_L)/_PER_SIZE,str_en_ID_STRING_MEAS_PULSE1_L,sizeof(str_en_ID_STRING_MEAS_PULSE1_L)},
	{str_cn_ID_STRING_MEAS_PULSE1_H,sizeof(str_cn_ID_STRING_MEAS_PULSE1_H)/_PER_SIZE,str_en_ID_STRING_MEAS_PULSE1_H,sizeof(str_en_ID_STRING_MEAS_PULSE1_H)},
	{str_cn_ID_STRING_MEAS_PULSE2_L,sizeof(str_cn_ID_STRING_MEAS_PULSE2_L)/_PER_SIZE,str_en_ID_STRING_MEAS_PULSE2_L,sizeof(str_en_ID_STRING_MEAS_PULSE2_L)},
	{str_cn_ID_STRING_MEAS_PULSE2_H,sizeof(str_cn_ID_STRING_MEAS_PULSE2_H)/_PER_SIZE,str_en_ID_STRING_MEAS_PULSE2_H,sizeof(str_en_ID_STRING_MEAS_PULSE2_H)},
	{str_cn_ID_STRING_MEAS_MEAS_UAV1,sizeof(str_cn_ID_STRING_MEAS_MEAS_UAV1)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UAV1,sizeof(str_en_ID_STRING_MEAS_MEAS_UAV1)},
	{str_cn_ID_STRING_MEAS_MEAS_UAV2,sizeof(str_cn_ID_STRING_MEAS_MEAS_UAV2)/_PER_SIZE,str_en_ID_STRING_MEAS_MEAS_UAV2,sizeof(str_en_ID_STRING_MEAS_MEAS_UAV2)},
	{str_cn_ID_STRING_MEAS_PHS_UA1,sizeof(str_cn_ID_STRING_MEAS_PHS_UA1)/_PER_SIZE,str_en_ID_STRING_MEAS_PHS_UA1,sizeof(str_en_ID_STRING_MEAS_PHS_UA1)},
	{str_cn_ID_STRING_MEAS_PHS_UB1,sizeof(str_cn_ID_STRING_MEAS_PHS_UB1)/_PER_SIZE,str_en_ID_STRING_MEAS_PHS_UB1,sizeof(str_en_ID_STRING_MEAS_PHS_UB1)},
	{str_cn_ID_STRING_MEAS_PHS_UC1,sizeof(str_cn_ID_STRING_MEAS_PHS_UC1)/_PER_SIZE,str_en_ID_STRING_MEAS_PHS_UC1,sizeof(str_en_ID_STRING_MEAS_PHS_UC1)},
	{str_cn_ID_STRING_MEAS_PHS_UA2,sizeof(str_cn_ID_STRING_MEAS_PHS_UA2)/_PER_SIZE,str_en_ID_STRING_MEAS_PHS_UA2,sizeof(str_en_ID_STRING_MEAS_PHS_UA2)},
	{str_cn_ID_STRING_MEAS_PHS_UB2,sizeof(str_cn_ID_STRING_MEAS_PHS_UB2)/_PER_SIZE,str_en_ID_STRING_MEAS_PHS_UB2,sizeof(str_en_ID_STRING_MEAS_PHS_UB2)},
	{str_cn_ID_STRING_MEAS_PHS_UC2,sizeof(str_cn_ID_STRING_MEAS_PHS_UC2)/_PER_SIZE,str_en_ID_STRING_MEAS_PHS_UC2,sizeof(str_en_ID_STRING_MEAS_PHS_UC2)},
	{str_cn_ID_STRING_MEAS_F,sizeof(str_cn_ID_STRING_MEAS_F)/_PER_SIZE,str_en_ID_STRING_MEAS_F,sizeof(str_en_ID_STRING_MEAS_F)},
	{str_cn_ID_STRING_MEAS_ELSE_DI,sizeof(str_cn_ID_STRING_MEAS_ELSE_DI)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_DI,sizeof(str_en_ID_STRING_MEAS_ELSE_DI)},
	{str_cn_ID_STRING_MEAS_ELSE_DO,sizeof(str_cn_ID_STRING_MEAS_ELSE_DO)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_DO,sizeof(str_en_ID_STRING_MEAS_ELSE_DO)},
	{str_cn_ID_STRING_MEAS_ELSE_SELFCHK,sizeof(str_cn_ID_STRING_MEAS_ELSE_SELFCHK)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_SELFCHK,sizeof(str_en_ID_STRING_MEAS_ELSE_SELFCHK)},
	{str_cn_ID_STRING_MEAS_ELSE_LED,sizeof(str_cn_ID_STRING_MEAS_ELSE_LED)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_LED,sizeof(str_en_ID_STRING_MEAS_ELSE_LED)},
	{str_cn_ID_STRING_MEAS_ELSE_STATUS,sizeof(str_cn_ID_STRING_MEAS_ELSE_STATUS)/_PER_SIZE,str_en_ID_STRING_MEAS_ELSE_STATUS,sizeof(str_en_ID_STRING_MEAS_ELSE_STATUS)},
	{str_cn_ID_STRING_STATISTIC,sizeof(str_cn_ID_STRING_STATISTIC)/_PER_SIZE,str_en_ID_STRING_STATISTIC,sizeof(str_en_ID_STRING_STATISTIC)},
	{str_cn_ID_STRING_STATIS_MOTORRUNDAY,sizeof(str_cn_ID_STRING_STATIS_MOTORRUNDAY)/_PER_SIZE,str_en_ID_STRING_STATIS_MOTORRUNDAY,sizeof(str_en_ID_STRING_STATIS_MOTORRUNDAY)},
	{str_cn_ID_STRING_STATIS_MOTORRUNHOUR,sizeof(str_cn_ID_STRING_STATIS_MOTORRUNHOUR)/_PER_SIZE,str_en_ID_STRING_STATIS_MOTORRUNHOUR,sizeof(str_en_ID_STRING_STATIS_MOTORRUNHOUR)},
	{str_cn_ID_STRING_STATIS_TRIPTIMES,sizeof(str_cn_ID_STRING_STATIS_TRIPTIMES)/_PER_SIZE,str_en_ID_STRING_STATIS_TRIPTIMES,sizeof(str_en_ID_STRING_STATIS_TRIPTIMES)},
	{str_cn_ID_STRING_STATIS_CLOSETIMES,sizeof(str_cn_ID_STRING_STATIS_CLOSETIMES)/_PER_SIZE,str_en_ID_STRING_STATIS_CLOSETIMES,sizeof(str_en_ID_STRING_STATIS_CLOSETIMES)},
	{str_cn_ID_STRING_STATIS_MOTORSTARTUPTIMES,sizeof(str_cn_ID_STRING_STATIS_MOTORSTARTUPTIMES)/_PER_SIZE,str_en_ID_STRING_STATIS_MOTORSTARTUPTIMES,sizeof(str_en_ID_STRING_STATIS_MOTORSTARTUPTIMES)},
	{str_cn_ID_STRING_STATIS_PROTACTTIMES,sizeof(str_cn_ID_STRING_STATIS_PROTACTTIMES)/_PER_SIZE,str_en_ID_STRING_STATIS_PROTACTTIMES,sizeof(str_en_ID_STRING_STATIS_PROTACTTIMES)},
	{str_cn_ID_STRING_CONTROL,sizeof(str_cn_ID_STRING_CONTROL)/_PER_SIZE,str_en_ID_STRING_CONTROL,sizeof(str_en_ID_STRING_CONTROL)},
	{str_cn_ID_STRING_STATUS,sizeof(str_cn_ID_STRING_STATUS)/_PER_SIZE,str_en_ID_STRING_STATUS,sizeof(str_en_ID_STRING_STATUS)},
	{str_cn_ID_STRING_REPORT,sizeof(str_cn_ID_STRING_REPORT)/_PER_SIZE,str_en_ID_STRING_REPORT,sizeof(str_en_ID_STRING_REPORT)},
	{str_cn_ID_STRING_PRTSET,sizeof(str_cn_ID_STRING_PRTSET)/_PER_SIZE,str_en_ID_STRING_PRTSET,sizeof(str_en_ID_STRING_PRTSET)},
	{str_cn_ID_STRING_REPORTCLR,sizeof(str_cn_ID_STRING_REPORTCLR)/_PER_SIZE,str_en_ID_STRING_REPORTCLR,sizeof(str_en_ID_STRING_REPORTCLR)},
	{str_cn_ID_STRING_SYSINFO,sizeof(str_cn_ID_STRING_SYSINFO)/_PER_SIZE,str_en_ID_STRING_SYSINFO,sizeof(str_en_ID_STRING_SYSINFO)},
	{str_cn_ID_STRING_SYSSET,sizeof(str_cn_ID_STRING_SYSSET)/_PER_SIZE,str_en_ID_STRING_SYSSET,sizeof(str_en_ID_STRING_SYSSET)},
	{str_cn_ID_STRING_DEVICEMODEL,sizeof(str_cn_ID_STRING_DEVICEMODEL)/_PER_SIZE,str_en_ID_STRING_DEVICEMODEL,sizeof(str_en_ID_STRING_DEVICEMODEL)},
	{str_cn_ID_STRING_DEBUG,sizeof(str_cn_ID_STRING_DEBUG)/_PER_SIZE,str_en_ID_STRING_DEBUG,sizeof(str_en_ID_STRING_DEBUG)},
	{str_cn_ID_STRING_OTHER,sizeof(str_cn_ID_STRING_OTHER)/_PER_SIZE,str_en_ID_STRING_OTHER,sizeof(str_en_ID_STRING_OTHER)},
	{str_cn_ID_STRING_STA_MEAS,sizeof(str_cn_ID_STRING_STA_MEAS)/_PER_SIZE,str_en_ID_STRING_STA_MEAS,sizeof(str_en_ID_STRING_STA_MEAS)},
	{str_cn_ID_STRING_STA_LOOP,sizeof(str_cn_ID_STRING_STA_LOOP)/_PER_SIZE,str_en_ID_STRING_STA_LOOP,sizeof(str_en_ID_STRING_STA_LOOP)},
	{str_cn_ID_STRING_REPORT_CURRENT_ABL,sizeof(str_cn_ID_STRING_REPORT_CURRENT_ABL)/_PER_SIZE,str_en_ID_STRING_REPORT_CURRENT_ABL,sizeof(str_en_ID_STRING_REPORT_CURRENT_ABL)},
	{str_cn_ID_STRING_REPORT_ACT,sizeof(str_cn_ID_STRING_REPORT_ACT)/_PER_SIZE,str_en_ID_STRING_REPORT_ACT,sizeof(str_en_ID_STRING_REPORT_ACT)},
	{str_cn_ID_STRING_REPORT_ABNORMAL,sizeof(str_cn_ID_STRING_REPORT_ABNORMAL)/_PER_SIZE,str_en_ID_STRING_REPORT_ABNORMAL,sizeof(str_en_ID_STRING_REPORT_ABNORMAL)},
	{str_cn_ID_STRING_REPORT_DISOE,sizeof(str_cn_ID_STRING_REPORT_DISOE)/_PER_SIZE,str_en_ID_STRING_REPORT_DISOE,sizeof(str_en_ID_STRING_REPORT_DISOE)},
	{str_cn_ID_STRING_REPORT_RUN,sizeof(str_cn_ID_STRING_REPORT_RUN)/_PER_SIZE,str_en_ID_STRING_REPORT_RUN,sizeof(str_en_ID_STRING_REPORT_RUN)},
	{str_cn_ID_STRING_REPORT_CTRLSOE,sizeof(str_cn_ID_STRING_REPORT_CTRLSOE)/_PER_SIZE,str_en_ID_STRING_REPORT_CTRLSOE,sizeof(str_en_ID_STRING_REPORT_CTRLSOE)},
	{str_cn_ID_STRING_REPORT_STAT,sizeof(str_cn_ID_STRING_REPORT_STAT)/_PER_SIZE,str_en_ID_STRING_REPORT_STAT,sizeof(str_en_ID_STRING_REPORT_STAT)},
	{str_cn_ID_STRING_REPORT_STARTUP,sizeof(str_cn_ID_STRING_REPORT_STARTUP)/_PER_SIZE,str_en_ID_STRING_REPORT_STARTUP,sizeof(str_en_ID_STRING_REPORT_STARTUP)},
	{str_cn_ID_STRING_REPCLR_ALL,sizeof(str_cn_ID_STRING_REPCLR_ALL)/_PER_SIZE,str_en_ID_STRING_REPCLR_ALL,sizeof(str_en_ID_STRING_REPCLR_ALL)},
	{str_cn_ID_STRING_REPCLR_ACT,sizeof(str_cn_ID_STRING_REPCLR_ACT)/_PER_SIZE,str_en_ID_STRING_REPCLR_ACT,sizeof(str_en_ID_STRING_REPCLR_ACT)},
	{str_cn_ID_STRING_REPCLR_DISOE,sizeof(str_cn_ID_STRING_REPCLR_DISOE)/_PER_SIZE,str_en_ID_STRING_REPCLR_DISOE,sizeof(str_en_ID_STRING_REPCLR_DISOE)},
	{str_cn_ID_STRING_REPCLR_ABNORMAL,sizeof(str_cn_ID_STRING_REPCLR_ABNORMAL)/_PER_SIZE,str_en_ID_STRING_REPCLR_ABNORMAL,sizeof(str_en_ID_STRING_REPCLR_ABNORMAL)},
	{str_cn_ID_STRING_REPCLR_RUN,sizeof(str_cn_ID_STRING_REPCLR_RUN)/_PER_SIZE,str_en_ID_STRING_REPCLR_RUN,sizeof(str_en_ID_STRING_REPCLR_RUN)},
	{str_cn_ID_STRING_REPCLR_CTRLSOE,sizeof(str_cn_ID_STRING_REPCLR_CTRLSOE)/_PER_SIZE,str_en_ID_STRING_REPCLR_CTRLSOE,sizeof(str_en_ID_STRING_REPCLR_CTRLSOE)},
	{str_cn_ID_STRING1_REPCLR_STARTUP,sizeof(str_cn_ID_STRING1_REPCLR_STARTUP)/_PER_SIZE,str_en_ID_STRING1_REPCLR_STARTUP,sizeof(str_en_ID_STRING1_REPCLR_STARTUP)},
	{str_cn_ID_STRING_REPCLR_TRIP,sizeof(str_cn_ID_STRING_REPCLR_TRIP)/_PER_SIZE,str_en_ID_STRING_REPCLR_TRIP,sizeof(str_en_ID_STRING_REPCLR_TRIP)},
	{str_cn_ID_STRING_REPCLR_RUNTIME,sizeof(str_cn_ID_STRING_REPCLR_RUNTIME)/_PER_SIZE,str_en_ID_STRING_REPCLR_RUNTIME,sizeof(str_en_ID_STRING_REPCLR_RUNTIME)},
	{str_cn_ID_STRING_SYSSET_PWVALUE,sizeof(str_cn_ID_STRING_SYSSET_PWVALUE)/_PER_SIZE,str_en_ID_STRING_SYSSET_PWVALUE,sizeof(str_en_ID_STRING_SYSSET_PWVALUE)},
	{str_cn_ID_STRING_SYSSET_DITIMER,sizeof(str_cn_ID_STRING_SYSSET_DITIMER)/_PER_SIZE,str_en_ID_STRING_SYSSET_DITIMER,sizeof(str_en_ID_STRING_SYSSET_DITIMER)},
	{str_cn_ID_STRING_SYSSET_AO,sizeof(str_cn_ID_STRING_SYSSET_AO)/_PER_SIZE,str_en_ID_STRING_SYSSET_AO,sizeof(str_en_ID_STRING_SYSSET_AO)},
	{str_cn_ID_STRING_SYSSET_DBG,sizeof(str_cn_ID_STRING_SYSSET_DBG)/_PER_SIZE,str_en_ID_STRING_SYSSET_DBG,sizeof(str_en_ID_STRING_SYSSET_DBG)},
	{str_cn_ID_STRING_SYSSET_NET1,sizeof(str_cn_ID_STRING_SYSSET_NET1)/_PER_SIZE,str_en_ID_STRING_SYSSET_NET1,sizeof(str_en_ID_STRING_SYSSET_NET1)},
	{str_cn_ID_STRING_SYSSET_NET2,sizeof(str_cn_ID_STRING_SYSSET_NET2)/_PER_SIZE,str_en_ID_STRING_SYSSET_NET2,sizeof(str_en_ID_STRING_SYSSET_NET2)},
	{str_cn_ID_STRING_AO_1,sizeof(str_cn_ID_STRING_AO_1)/_PER_SIZE,str_en_ID_STRING_AO_1,sizeof(str_en_ID_STRING_AO_1)},
	{str_cn_ID_STRING_AO_K1,sizeof(str_cn_ID_STRING_AO_K1)/_PER_SIZE,str_en_ID_STRING_AO_K1,sizeof(str_en_ID_STRING_AO_K1)},
	{str_cn_ID_STRING_SYSSET_EXTERN_PULSE,sizeof(str_cn_ID_STRING_SYSSET_EXTERN_PULSE)/_PER_SIZE,str_en_ID_STRING_SYSSET_EXTERN_PULSE,sizeof(str_en_ID_STRING_SYSSET_EXTERN_PULSE)},
	{str_cn_ID_STRING_SYSSET_LED,sizeof(str_cn_ID_STRING_SYSSET_LED)/_PER_SIZE,str_en_ID_STRING_SYSSET_LED,sizeof(str_en_ID_STRING_SYSSET_LED)},
	{str_cn_ID_STRING_SYSSET_SCREENSAVE,sizeof(str_cn_ID_STRING_SYSSET_SCREENSAVE)/_PER_SIZE,str_en_ID_STRING_SYSSET_SCREENSAVE,sizeof(str_en_ID_STRING_SYSSET_SCREENSAVE)},
	{str_cn_ID_STRING_CLOCK,sizeof(str_cn_ID_STRING_CLOCK)/_PER_SIZE,str_en_ID_STRING_CLOCK,sizeof(str_en_ID_STRING_CLOCK)},
	{str_cn_ID_STRING_SYSSET_LANG,sizeof(str_cn_ID_STRING_SYSSET_LANG)/_PER_SIZE,str_en_ID_STRING_SYSSET_LANG,sizeof(str_en_ID_STRING_SYSSET_LANG)},
	{str_cn_ID_STRING_DEVICEMODEL_PROTPRECIS,sizeof(str_cn_ID_STRING_DEVICEMODEL_PROTPRECIS)/_PER_SIZE,str_en_ID_STRING_DEVICEMODEL_PROTPRECIS,sizeof(str_en_ID_STRING_DEVICEMODEL_PROTPRECIS)},
	{str_cn_ID_STRING_DEVICEMODEL_MEASPRECIS,sizeof(str_cn_ID_STRING_DEVICEMODEL_MEASPRECIS)/_PER_SIZE,str_en_ID_STRING_DEVICEMODEL_MEASPRECIS,sizeof(str_en_ID_STRING_DEVICEMODEL_MEASPRECIS)},
	{str_cn_ID_STRING_DEVICEMODEL_MODEL,sizeof(str_cn_ID_STRING_DEVICEMODEL_MODEL)/_PER_SIZE,str_en_ID_STRING_DEVICEMODEL_MODEL,sizeof(str_en_ID_STRING_DEVICEMODEL_MODEL)},
	{str_cn_ID_STRING_DEVICEMODEL_DI,sizeof(str_cn_ID_STRING_DEVICEMODEL_DI)/_PER_SIZE,str_en_ID_STRING_DEVICEMODEL_DI,sizeof(str_en_ID_STRING_DEVICEMODEL_DI)},
	{str_cn_ID_STRING_DEVICEMODEL_DO,sizeof(str_cn_ID_STRING_DEVICEMODEL_DO)/_PER_SIZE,str_en_ID_STRING_DEVICEMODEL_DO,sizeof(str_en_ID_STRING_DEVICEMODEL_DO)},
	{str_cn_ID_STRING_INIT_EEPROM,sizeof(str_cn_ID_STRING_INIT_EEPROM)/_PER_SIZE,str_en_ID_STRING_INIT_EEPROM,sizeof(str_en_ID_STRING_INIT_EEPROM)},
	{str_cn_ID_STRING_REPORT_TRACE,sizeof(str_cn_ID_STRING_REPORT_TRACE)/_PER_SIZE,str_en_ID_STRING_REPORT_TRACE,sizeof(str_en_ID_STRING_REPORT_TRACE)},
	{str_cn_ID_STRING_ENERGY,sizeof(str_cn_ID_STRING_ENERGY)/_PER_SIZE,str_en_ID_STRING_ENERGY,sizeof(str_en_ID_STRING_ENERGY)},
	{str_cn_ID_STRING_STAT,sizeof(str_cn_ID_STRING_STAT)/_PER_SIZE,str_en_ID_STRING_STAT,sizeof(str_en_ID_STRING_STAT)},
	{str_cn_ID_STRING_SCREEN,sizeof(str_cn_ID_STRING_SCREEN)/_PER_SIZE,str_en_ID_STRING_SCREEN,sizeof(str_en_ID_STRING_SCREEN)},
	{str_cn_ID_STRING_GENSOE,sizeof(str_cn_ID_STRING_GENSOE)/_PER_SIZE,str_en_ID_STRING_GENSOE,sizeof(str_en_ID_STRING_GENSOE)},
	{str_cn_ID_STRING_DO_CHECK,sizeof(str_cn_ID_STRING_DO_CHECK)/_PER_SIZE,str_en_ID_STRING_DO_CHECK,sizeof(str_en_ID_STRING_DO_CHECK)},
	{str_cn_ID_STRING_DI_CHECK,sizeof(str_cn_ID_STRING_DI_CHECK)/_PER_SIZE,str_en_ID_STRING_DI_CHECK,sizeof(str_en_ID_STRING_DI_CHECK)},
	{str_cn_ID_STRING_AO_CHECK,sizeof(str_cn_ID_STRING_AO_CHECK)/_PER_SIZE,str_en_ID_STRING_AO_CHECK,sizeof(str_en_ID_STRING_AO_CHECK)},
	{str_cn_ID_STRING_MAIN_VERSION,sizeof(str_cn_ID_STRING_MAIN_VERSION)/_PER_SIZE,str_en_ID_STRING_MAIN_VERSION,sizeof(str_en_ID_STRING_MAIN_VERSION)},
	{str_cn_ID_STRING_DISP_VERSION,sizeof(str_cn_ID_STRING_DISP_VERSION)/_PER_SIZE,str_en_ID_STRING_DISP_VERSION,sizeof(str_en_ID_STRING_DISP_VERSION)},
	{str_cn_ID_STRING_YEAR,sizeof(str_cn_ID_STRING_YEAR)/_PER_SIZE,str_en_ID_STRING_YEAR,sizeof(str_en_ID_STRING_YEAR)},
	{str_cn_ID_STRING_MONTH,sizeof(str_cn_ID_STRING_MONTH)/_PER_SIZE,str_en_ID_STRING_MONTH,sizeof(str_en_ID_STRING_MONTH)},
	{str_cn_ID_STRING_DAY,sizeof(str_cn_ID_STRING_DAY)/_PER_SIZE,str_en_ID_STRING_DAY,sizeof(str_en_ID_STRING_DAY)},
	{str_cn_ID_STRING_HOUR,sizeof(str_cn_ID_STRING_HOUR)/_PER_SIZE,str_en_ID_STRING_HOUR,sizeof(str_en_ID_STRING_HOUR)},
	{str_cn_ID_STRING_MIN,sizeof(str_cn_ID_STRING_MIN)/_PER_SIZE,str_en_ID_STRING_MIN,sizeof(str_en_ID_STRING_MIN)},
	{str_cn_ID_STRING_SEC,sizeof(str_cn_ID_STRING_SEC)/_PER_SIZE,str_en_ID_STRING_SEC,sizeof(str_en_ID_STRING_SEC)},
	{str_cn_ID_STRING_COMMFLT,sizeof(str_cn_ID_STRING_COMMFLT)/_PER_SIZE,str_en_ID_STRING_COMMFLT,sizeof(str_en_ID_STRING_COMMFLT)},
	{str_cn_ID_STRING_CHECK_LINE,sizeof(str_cn_ID_STRING_CHECK_LINE)/_PER_SIZE,str_en_ID_STRING_CHECK_LINE,sizeof(str_en_ID_STRING_CHECK_LINE)},
	{str_cn_ID_STRING_STATUS_STOP,sizeof(str_cn_ID_STRING_STATUS_STOP)/_PER_SIZE,str_en_ID_STRING_STATUS_STOP,sizeof(str_en_ID_STRING_STATUS_STOP)},
	{str_cn_ID_STRING_STATUS_START,sizeof(str_cn_ID_STRING_STATUS_START)/_PER_SIZE,str_en_ID_STRING_STATUS_START,sizeof(str_en_ID_STRING_STATUS_START)},
	{str_cn_ID_STRING_STATUS_RUN,sizeof(str_cn_ID_STRING_STATUS_RUN)/_PER_SIZE,str_en_ID_STRING_STATUS_RUN,sizeof(str_en_ID_STRING_STATUS_RUN)},
	{str_cn_ID_STRING_DEVICE_TYPE_GY,sizeof(str_cn_ID_STRING_DEVICE_TYPE_GY)/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_GY,sizeof(str_en_ID_STRING_DEVICE_TYPE_GY)},
	{str_cn_ID_STRING_DEVICE_TYPE_RT900V2Y90,sizeof(str_cn_ID_STRING_DEVICE_TYPE_RT900V2Y90)/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_RT900V2Y90,sizeof(str_en_ID_STRING_DEVICE_TYPE_RT900V2Y90)},
	{str_cn_ID_STRING_DEVICE_TYPE_ACX6300K04,sizeof(str_cn_ID_STRING_DEVICE_TYPE_ACX6300K04)/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_ACX6300K04,sizeof(str_en_ID_STRING_DEVICE_TYPE_ACX6300K04)},
	{str_cn_ID_STRING_DEVICE_TYPE_PCK383 ,sizeof(str_cn_ID_STRING_DEVICE_TYPE_PCK383 )/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_PCK383 ,sizeof(str_en_ID_STRING_DEVICE_TYPE_PCK383 )},
	{str_cn_ID_STRING_DEVICE_TYPE_EXY1000,sizeof(str_cn_ID_STRING_DEVICE_TYPE_EXY1000)/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_EXY1000,sizeof(str_en_ID_STRING_DEVICE_TYPE_EXY1000)},
	{str_cn_ID_STRING_DEVICE_TYPE_SAFE9361A,sizeof(str_cn_ID_STRING_DEVICE_TYPE_SAFE9361A)/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_SAFE9361A,sizeof(str_en_ID_STRING_DEVICE_TYPE_SAFE9361A)},
	{str_cn_ID_STRING_DEVICE_TYPE_MCDB7WB862B,sizeof(str_cn_ID_STRING_DEVICE_TYPE_MCDB7WB862B)/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_MCDB7WB862B,sizeof(str_en_ID_STRING_DEVICE_TYPE_MCDB7WB862B)},
	{str_cn_ID_STRING_DEVICE_TYPE_RT900V2H60 ,sizeof(str_cn_ID_STRING_DEVICE_TYPE_RT900V2H60 )/_PER_SIZE,str_en_ID_STRING_DEVICE_TYPE_RT900V2H60 ,sizeof(str_en_ID_STRING_DEVICE_TYPE_RT900V2H60 )},
	{str_cn_ID_STRING_SYSTEM_NAME_RT900V2H60 ,sizeof(str_cn_ID_STRING_SYSTEM_NAME_RT900V2H60 )/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_RT900V2H60 ,sizeof(str_en_ID_STRING_SYSTEM_NAME_RT900V2H60 )},
	{str_cn_ID_STRING_SYSTEM_NAME_MCDB7WB862B,sizeof(str_cn_ID_STRING_SYSTEM_NAME_MCDB7WB862B)/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_MCDB7WB862B,sizeof(str_en_ID_STRING_SYSTEM_NAME_MCDB7WB862B)},
	{str_cn_ID_STRING_SYSTEM_NAME_SAFE9361A,sizeof(str_cn_ID_STRING_SYSTEM_NAME_SAFE9361A)/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_SAFE9361A,sizeof(str_en_ID_STRING_SYSTEM_NAME_SAFE9361A)},
	{str_cn_ID_STRING_SYSTEM_NAME_PCK383 ,sizeof(str_cn_ID_STRING_SYSTEM_NAME_PCK383 )/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_PCK383 ,sizeof(str_en_ID_STRING_SYSTEM_NAME_PCK383 )},
	{str_cn_ID_STRING_SYSTEM_NAME_GY,sizeof(str_cn_ID_STRING_SYSTEM_NAME_GY)/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_GY,sizeof(str_en_ID_STRING_SYSTEM_NAME_GY)},
	{str_cn_ID_STRING_SYSTEM_NAME_RT900V2Y90,sizeof(str_cn_ID_STRING_SYSTEM_NAME_RT900V2Y90)/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_RT900V2Y90,sizeof(str_en_ID_STRING_SYSTEM_NAME_RT900V2Y90)},
	{str_cn_ID_STRING_SYSTEM_NAME_EXY1000,sizeof(str_cn_ID_STRING_SYSTEM_NAME_EXY1000)/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_EXY1000,sizeof(str_en_ID_STRING_SYSTEM_NAME_EXY1000)},
	{str_cn_ID_STRING_SYSTEM_NAME_ACX6300K04,sizeof(str_cn_ID_STRING_SYSTEM_NAME_ACX6300K04)/_PER_SIZE,str_en_ID_STRING_SYSTEM_NAME_ACX6300K04,sizeof(str_en_ID_STRING_SYSTEM_NAME_ACX6300K04)},
	{str_cn_ID_STRING_DEVICE_NAME,sizeof(str_cn_ID_STRING_DEVICE_NAME)/_PER_SIZE,str_en_ID_STRING_DEVICE_NAME,sizeof(str_en_ID_STRING_DEVICE_NAME)},
	{str_cn_ID_STRING_NOREPORT,sizeof(str_cn_ID_STRING_NOREPORT)/_PER_SIZE,str_en_ID_STRING_NOREPORT,sizeof(str_en_ID_STRING_NOREPORT)},
	{str_cn_ID_STRING_ACT_RESULT_SUCCESS,sizeof(str_cn_ID_STRING_ACT_RESULT_SUCCESS)/_PER_SIZE,str_en_ID_STRING_ACT_RESULT_SUCCESS,sizeof(str_en_ID_STRING_ACT_RESULT_SUCCESS)},
	{str_cn_ID_STRING_ACT_RESULT_CLOSE_SUCCESS,sizeof(str_cn_ID_STRING_ACT_RESULT_CLOSE_SUCCESS)/_PER_SIZE,str_en_ID_STRING_ACT_RESULT_CLOSE_SUCCESS,sizeof(str_en_ID_STRING_ACT_RESULT_CLOSE_SUCCESS)},
	{str_cn_ID_STRING_ACT_RESULT_TRIPFAIL,sizeof(str_cn_ID_STRING_ACT_RESULT_TRIPFAIL)/_PER_SIZE,str_en_ID_STRING_ACT_RESULT_TRIPFAIL,sizeof(str_en_ID_STRING_ACT_RESULT_TRIPFAIL)},
	{str_cn_ID_STRING_ACT_RESULT_CLOSEFAIL,sizeof(str_cn_ID_STRING_ACT_RESULT_CLOSEFAIL)/_PER_SIZE,str_en_ID_STRING_ACT_RESULT_CLOSEFAIL,sizeof(str_en_ID_STRING_ACT_RESULT_CLOSEFAIL)},
	{str_cn_ID_STRING_ACT_RESULT_WARNING,sizeof(str_cn_ID_STRING_ACT_RESULT_WARNING)/_PER_SIZE,str_en_ID_STRING_ACT_RESULT_WARNING,sizeof(str_en_ID_STRING_ACT_RESULT_WARNING)},
	{str_cn_ID_STRING_ACT_RESULT_FAIL,sizeof(str_cn_ID_STRING_ACT_RESULT_FAIL)/_PER_SIZE,str_en_ID_STRING_ACT_RESULT_FAIL,sizeof(str_en_ID_STRING_ACT_RESULT_FAIL)},
	{str_cn_ID_STRING_ACT_RESULT_PT_PAIR,sizeof(str_cn_ID_STRING_ACT_RESULT_PT_PAIR)/_PER_SIZE,str_en_ID_STRING_ACT_RESULT_PT_PAIR,sizeof(str_en_ID_STRING_ACT_RESULT_PT_PAIR)},
	{str_cn_ID_STRING_UNITS,sizeof(str_cn_ID_STRING_UNITS)/_PER_SIZE,str_en_ID_STRING_UNITS,sizeof(str_en_ID_STRING_UNITS)},
	{str_cn_ID_STRING_COMPILETIME,sizeof(str_cn_ID_STRING_COMPILETIME)/_PER_SIZE,str_en_ID_STRING_COMPILETIME,sizeof(str_en_ID_STRING_COMPILETIME)},
	{str_cn_ID_STRING_LOADTIME,sizeof(str_cn_ID_STRING_LOADTIME)/_PER_SIZE,str_en_ID_STRING_LOADTIME,sizeof(str_en_ID_STRING_LOADTIME)},
	{str_cn_ID_STRING_STARTING_TIME,sizeof(str_cn_ID_STRING_STARTING_TIME)/_PER_SIZE,str_en_ID_STRING_STARTING_TIME,sizeof(str_en_ID_STRING_STARTING_TIME)},
	{str_cn_ID_STRING_STARTING_MAXI,sizeof(str_cn_ID_STRING_STARTING_MAXI)/_PER_SIZE,str_en_ID_STRING_STARTING_MAXI,sizeof(str_en_ID_STRING_STARTING_MAXI)},
	{str_cn_ID_STRING_STARTING_TIMES,sizeof(str_cn_ID_STRING_STARTING_TIMES)/_PER_SIZE,str_en_ID_STRING_STARTING_TIMES,sizeof(str_en_ID_STRING_STARTING_TIMES)},
	{str_cn_ID_STRING_STATIS_MOTORRUNTIME,sizeof(str_cn_ID_STRING_STATIS_MOTORRUNTIME)/_PER_SIZE,str_en_ID_STRING_STATIS_MOTORRUNTIME,sizeof(str_en_ID_STRING_STATIS_MOTORRUNTIME)},
	{str_cn_ID_STRING_COMM_MONITOR,sizeof(str_cn_ID_STRING_COMM_MONITOR)/_PER_SIZE,str_en_ID_STRING_COMM_MONITOR,sizeof(str_en_ID_STRING_COMM_MONITOR)},
	{str_cn_ID_STRING_COMM_NET1,sizeof(str_cn_ID_STRING_COMM_NET1)/_PER_SIZE,str_en_ID_STRING_COMM_NET1,sizeof(str_en_ID_STRING_COMM_NET1)},
	{str_cn_ID_STRING_COMM_NET2,sizeof(str_cn_ID_STRING_COMM_NET2)/_PER_SIZE,str_en_ID_STRING_COMM_NET2,sizeof(str_en_ID_STRING_COMM_NET2)},
	{str_cn_ID_STRING_COMM_PULSE,sizeof(str_cn_ID_STRING_COMM_PULSE)/_PER_SIZE,str_en_ID_STRING_COMM_PULSE,sizeof(str_en_ID_STRING_COMM_PULSE)},
	{str_cn_ID_STRING_DEVICEDEBUG_PRECISION_AUTO,sizeof(str_cn_ID_STRING_DEVICEDEBUG_PRECISION_AUTO)/_PER_SIZE,str_en_ID_STRING_DEVICEDEBUG_PRECISION_AUTO,sizeof(str_en_ID_STRING_DEVICEDEBUG_PRECISION_AUTO)},
	{str_cn_ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO,sizeof(str_cn_ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO)/_PER_SIZE,str_en_ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO,sizeof(str_en_ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO)},
	{str_cn_ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO,sizeof(str_cn_ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO)/_PER_SIZE,str_en_ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO,sizeof(str_en_ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO)},
	{str_cn_ID_STRING_DEVICEDEBUG_COMMMONITOR,sizeof(str_cn_ID_STRING_DEVICEDEBUG_COMMMONITOR)/_PER_SIZE,str_en_ID_STRING_DEVICEDEBUG_COMMMONITOR,sizeof(str_en_ID_STRING_DEVICEDEBUG_COMMMONITOR)},
	{str_cn_ID_STRING_DO1,sizeof(str_cn_ID_STRING_DO1)/_PER_SIZE,str_en_ID_STRING_DO1,sizeof(str_en_ID_STRING_DO1)},
	{str_cn_ID_STRING_DO2,sizeof(str_cn_ID_STRING_DO2)/_PER_SIZE,str_en_ID_STRING_DO2,sizeof(str_en_ID_STRING_DO2)},
	{str_cn_ID_STRING_DO3,sizeof(str_cn_ID_STRING_DO3)/_PER_SIZE,str_en_ID_STRING_DO3,sizeof(str_en_ID_STRING_DO3)},
	{str_cn_ID_STRING_DO4,sizeof(str_cn_ID_STRING_DO4)/_PER_SIZE,str_en_ID_STRING_DO4,sizeof(str_en_ID_STRING_DO4)},
	{str_cn_ID_STRING_OPEN,sizeof(str_cn_ID_STRING_OPEN)/_PER_SIZE,str_en_ID_STRING_OPEN,sizeof(str_en_ID_STRING_OPEN)},
	{str_cn_ID_STRING_CLOSE,sizeof(str_cn_ID_STRING_CLOSE)/_PER_SIZE,str_en_ID_STRING_CLOSE,sizeof(str_en_ID_STRING_CLOSE)},
	{str_cn_ID_STRING_OPERATING,sizeof(str_cn_ID_STRING_OPERATING)/_PER_SIZE,str_en_ID_STRING_OPERATING,sizeof(str_en_ID_STRING_OPERATING)},
	{str_cn_ID_STRING_OPERATION_SUCCESS,sizeof(str_cn_ID_STRING_OPERATION_SUCCESS)/_PER_SIZE,str_en_ID_STRING_OPERATION_SUCCESS,sizeof(str_en_ID_STRING_OPERATION_SUCCESS)},
	{str_cn_ID_STRING_OPERATION_FAILURE,sizeof(str_cn_ID_STRING_OPERATION_FAILURE)/_PER_SIZE,str_en_ID_STRING_OPERATION_FAILURE,sizeof(str_en_ID_STRING_OPERATION_FAILURE)},
	{str_cn_ID_STRING_OPERATION_CONFIRM,sizeof(str_cn_ID_STRING_OPERATION_CONFIRM)/_PER_SIZE,str_en_ID_STRING_OPERATION_CONFIRM,sizeof(str_en_ID_STRING_OPERATION_CONFIRM)},
	{str_cn_ID_STRING_RESET_CONFIRM,sizeof(str_cn_ID_STRING_RESET_CONFIRM)/_PER_SIZE,str_en_ID_STRING_RESET_CONFIRM,sizeof(str_en_ID_STRING_RESET_CONFIRM)},
	{str_cn_ID_STRING_RESTART_CONFIRM,sizeof(str_cn_ID_STRING_RESTART_CONFIRM)/_PER_SIZE,str_en_ID_STRING_RESTART_CONFIRM,sizeof(str_en_ID_STRING_RESTART_CONFIRM)},
	{str_cn_ID_STRING_NOMEAS,sizeof(str_cn_ID_STRING_NOMEAS)/_PER_SIZE,str_en_ID_STRING_NOMEAS,sizeof(str_en_ID_STRING_NOMEAS)},
	{str_cn_ID_STRING_TRACE_ERROR,sizeof(str_cn_ID_STRING_TRACE_ERROR)/_PER_SIZE,str_en_ID_STRING_TRACE_ERROR,sizeof(str_en_ID_STRING_TRACE_ERROR)},
	{str_cn_ID_STRING_TRACE_WARNING,sizeof(str_cn_ID_STRING_TRACE_WARNING)/_PER_SIZE,str_en_ID_STRING_TRACE_WARNING,sizeof(str_en_ID_STRING_TRACE_WARNING)},
	{str_cn_ID_STRING_TRACE_INFO,sizeof(str_cn_ID_STRING_TRACE_INFO)/_PER_SIZE,str_en_ID_STRING_TRACE_INFO,sizeof(str_en_ID_STRING_TRACE_INFO)},
	{str_cn_ID_STRING_TRACE_NONE,sizeof(str_cn_ID_STRING_TRACE_NONE)/_PER_SIZE,str_en_ID_STRING_TRACE_NONE,sizeof(str_en_ID_STRING_TRACE_NONE)},
	{str_cn_ID_STRING_NEW_PW,sizeof(str_cn_ID_STRING_NEW_PW)/_PER_SIZE,str_en_ID_STRING_NEW_PW,sizeof(str_en_ID_STRING_NEW_PW)},
	{str_cn_ID_STRING_ERR_OVERRANGE,sizeof(str_cn_ID_STRING_ERR_OVERRANGE)/_PER_SIZE,str_en_ID_STRING_ERR_OVERRANGE,sizeof(str_en_ID_STRING_ERR_OVERRANGE)},
	{str_cn_ID_STRING_CONFIRM,sizeof(str_cn_ID_STRING_CONFIRM)/_PER_SIZE,str_en_ID_STRING_CONFIRM,sizeof(str_en_ID_STRING_CONFIRM)},
	{str_cn_ID_STRING_ERR_TIME,sizeof(str_cn_ID_STRING_ERR_TIME)/_PER_SIZE,str_en_ID_STRING_ERR_TIME,sizeof(str_en_ID_STRING_ERR_TIME)},
	{str_cn_ID_STRING_ERR_PASSWORD,sizeof(str_cn_ID_STRING_ERR_PASSWORD)/_PER_SIZE,str_en_ID_STRING_ERR_PASSWORD,sizeof(str_en_ID_STRING_ERR_PASSWORD)},
	{str_cn_ID_STRING_DO_ON2OFF,sizeof(str_cn_ID_STRING_DO_ON2OFF)/_PER_SIZE,str_en_ID_STRING_DO_ON2OFF,sizeof(str_en_ID_STRING_DO_ON2OFF)},
	{str_cn_ID_STRING_DO_OFF2ON,sizeof(str_cn_ID_STRING_DO_OFF2ON)/_PER_SIZE,str_en_ID_STRING_DO_OFF2ON,sizeof(str_en_ID_STRING_DO_OFF2ON)},
	{str_cn_ID_STRING_NO_ABNORMAL,sizeof(str_cn_ID_STRING_NO_ABNORMAL)/_PER_SIZE,str_en_ID_STRING_NO_ABNORMAL,sizeof(str_en_ID_STRING_NO_ABNORMAL)},
	{str_cn_ID_STRING_CLOCKTIME,sizeof(str_cn_ID_STRING_CLOCKTIME)/_PER_SIZE,str_en_ID_STRING_CLOCKTIME,sizeof(str_en_ID_STRING_CLOCKTIME)},
	{str_cn_ID_STRING_PTDX,sizeof(str_cn_ID_STRING_PTDX)/_PER_SIZE,str_en_ID_STRING_PTDX,sizeof(str_en_ID_STRING_PTDX)},
	{str_cn_ID_STRING_SETVAL_CLOSE,sizeof(str_cn_ID_STRING_SETVAL_CLOSE)/_PER_SIZE,str_en_ID_STRING_SETVAL_CLOSE,sizeof(str_en_ID_STRING_SETVAL_CLOSE)},
	{str_cn_ID_STRING_SETVAL_BH2,sizeof(str_cn_ID_STRING_SETVAL_BH2)/_PER_SIZE,str_en_ID_STRING_SETVAL_BH2,sizeof(str_en_ID_STRING_SETVAL_BH2)},
	{str_cn_ID_STRING_SETVAL_BH3,sizeof(str_cn_ID_STRING_SETVAL_BH3)/_PER_SIZE,str_en_ID_STRING_SETVAL_BH3,sizeof(str_en_ID_STRING_SETVAL_BH3)},
	{str_cn_ID_STRING_CT_MODE,sizeof(str_cn_ID_STRING_CT_MODE)/_PER_SIZE,str_en_ID_STRING_CT_MODE,sizeof(str_en_ID_STRING_CT_MODE)},
	{str_cn_ID_STRING_PT_YY,sizeof(str_cn_ID_STRING_PT_YY)/_PER_SIZE,str_en_ID_STRING_PT_YY,sizeof(str_en_ID_STRING_PT_YY)},
	{str_cn_ID_STRING_PT_VV,sizeof(str_cn_ID_STRING_PT_VV)/_PER_SIZE,str_en_ID_STRING_PT_VV,sizeof(str_en_ID_STRING_PT_VV)},
	{str_cn_ID_STRING_PT_MODE,sizeof(str_cn_ID_STRING_PT_MODE)/_PER_SIZE,str_en_ID_STRING_PT_MODE,sizeof(str_en_ID_STRING_PT_MODE)},

};

const uint16 NUM_STRINGRESOURCE = sizeof(StringRes)/sizeof(TStringResource);

#endif //_DISP_CPU