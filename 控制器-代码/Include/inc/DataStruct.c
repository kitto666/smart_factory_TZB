/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : DataStruct.c
*@Brief    : 项目数据结构定义源文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     : STM32F207项目
*
*=======================================================================*/
#include "DataStruct.h"
#include "LpcRes.h"

/*******************************************************************/
//	软件版本
/*******************************************************************/
// 软件编译加载日期和时间
const unsigned char  main_soft_data[]=__DATE__;
const unsigned char  main_soft_time[]=__TIME__;

//装置型号
//const char device_model[MAX_DEVICEMODELCHAR]= "GY-810A";
//主CPU软件版本
const char main_soft_ver[MAX_VERSIONCHAR]="COM-V400";
const char soft_info[]="@goyatech.com";

/*******************************************************************/
//	详细配置，定值属性，定义范围等的预定义
/*******************************************************************/
/****  一些常用的      ******/
//动作方式
const TSValue sValue_Mode[]={
	{ID_STRING_SETVAL_EXIT,		SETVAL_EXIT		},			//退出
	{ID_STRING_SETVAL_WARNING,	SETVAL_WARNING},			//报警
	{ID_STRING_SETVAL_TRIP,		SETVAL_TRIP		}			//停车
};

const TSEnum  SEnum_Mode_TRIP={
	sizeof(sValue_Mode)/sizeof(TSValue),
	sValue_Mode,
	SETVAL_TRIP											//默认动作方式为停车
};

const TSEnum  SEnum_Mode_WARNING={
	sizeof(sValue_Mode)/sizeof(TSValue),
	sValue_Mode,
	SETVAL_WARNING										//默认动作方式为报警
};

const TSEnum  SEnum_Mode_EXIT={
	sizeof(sValue_Mode)/sizeof(TSValue),
	sValue_Mode,
	SETVAL_EXIT											//默认动作方式为退出
};
//动作方式
const TSValue sValue_Mode1[]={
	{ID_STRING_SETVAL_EXIT,		SETVAL_EXIT		},			//退出
	{ID_STRING_SETVAL_TRIP,		SETVAL_TRIP		}			//停车
};

const TSEnum  SEnum_Mode1_TRIP={
	sizeof(sValue_Mode1)/sizeof(TSValue),
	sValue_Mode1,
	SETVAL_TRIP											//默认动作方式为停车
};

const TSEnum  SEnum_Mode1_EXIT={
	sizeof(sValue_Mode1)/sizeof(TSValue),
	sValue_Mode1,
	SETVAL_EXIT											//默认动作方式为退出
};

//投入/退出 动作方式
const TSValue sValue_Mode2[]={
	{ID_STRING_SETVAL_EXIT,		SETVAL_EXIT		},			//退出
	{ID_STRING_SETVAL_DEVOTE,	SETVAL_DEVOTE	}			//投入
};

const TSEnum  SEnum_Mode2_EXIT={
	sizeof(sValue_Mode2)/sizeof(TSValue),
	sValue_Mode2,
	SETVAL_EXIT											//默认动作方式为退出
};

//退出/报警 动作方式
const TSValue sValue_Mode3[]={
	{ID_STRING_SETVAL_EXIT,		SETVAL_EXIT		},			//退出
	{ID_STRING_SETVAL_WARNING,	SETVAL_WARNING	}			//告警
};

const TSEnum  SEnum_Mode3_EXIT={
	sizeof(sValue_Mode3)/sizeof(TSValue),
	sValue_Mode3,
	SETVAL_EXIT											//默认动作方式为退出
};

//退出/报警 动作方式
const TSValue sValue_Mode4[]={
	{ID_STRING_SETVAL_AUTO,		SETVAL_AUTO		},			//自动
	{ID_STRING_SETVAL_MANUAL,	SETVAL_MANUAL	}			//手动
};

const TSEnum  SEnum_Mode4_Auto={
	sizeof(sValue_Mode4)/sizeof(TSValue),
	sValue_Mode4,
	SETVAL_AUTO               //默认控制方式为自动
};


/************************************************************************/
//	更改者   : yws
//	更改时间 : 2016年3月11日
/************************************************************************/
/*******PTDX保护***********/
//保护电压定值	0.0 ~ 1.00 V
const TSNumber SNumber_MLine_PTDX_V={
//	max,	min,		step,	point,	width,	def
	60000,	0,		1,		2,		5,		10000
};

//动作时间  0.0~60.0s  10.00
const TSNumber SNumber_MLine_PTDX_Time={
//	max,	min,		step,	point,	width,	def
    	6000,   	0,    		1,      	2,      	4,      	1000
};

/*****  母线过压  *******/
//保护电压定值	0.01 ~ 600.00V
const TSNumber SNumber_MLine_UOver_V={
//	max,	  min,		step,	point,	width,	def
	60000,	0,		    1,		   2,		    5,		11000
};
	
//动作时间	0.0 ~ 60.0S 	0.6
const TSNumber SNumber_MLine_UOver_Time={
//	max,	min,		step,	point,	width,	def
	6000,	0,		1,		2,		4,		60
};

/*****  母线失压  *******/
//保护电压定值	0.01 ~ 600.00V
const TSNumber SNumber_MLine_ULess_V={
//	max,	min,		step,	point,	width,	def
	60000,	0,		1,		2,		5,		7000
};
	
//动作时间	0.0 ~ 60.0S 	0.6
const TSNumber SNumber_MLine_ULess_Time={
//	max,	min,		step,	point,	width,	def
	6000,	0,		1,		2,		4,		60
};

/*****  母线接地  *******/
//保护电压	0.10 ~ 600.00v
const TSNumber SNumber_MLine_Earthing_V={
//	max,	min,		step,	point,	width,	def
	60000,	10,		1,		2,		5,		4000
};
//保护零序电压定值	0.0 ~ 600.00v
const TSNumber SNumber_MLine_Earthing_U0_V={
//	max,	min,		step,	point,	width,	def
	60000,	0,		1,		2,		5,		2000
};
//动作时间	2.0 ~ 60.00S  0.6
const TSNumber SNumber_MLine_Earthing_Time={
//	max,	min,		step,	point,	width,	def
	6000,	0,		1,		2,		4,		60
};

/*****  PT并列  *******/
//保护电压定值	0.01 ~ 600.00V
const TSNumber SNumber_PT_Pair_V={
//	max,	min,		step,	point,	width,	def
	60000,	0,		1,		2,		5,		7000
};
	
//动作时间	0.0 ~ 60.0S 	0.6
const TSNumber SNumber_PT_Pair_Time={
//	max,	min,		step,	point,	width,	def
	6000,	0,		1,		2,		4,		60
};


/*****  PT解列  *******/
	
//动作时间	0.0 ~ 60.0S 	0.6
const TSNumber SNumber_PT_Split_Time={
//	max,	min,		step,	point,	width,	def
	  6000,	0,		   1,		 2,		   4,		  60
};



/***** 开关量保护  *******/
//保护时间	0.10 ~ 99.99s  1.0
const TSNumber SNumber_DI_Prot_Time={
//	max,		min,		step,	point,	width,	def
	9999,		10,		1,		2,		5,		100
};

//控制回路断线时间 0.1 ~ 60 S		5S
const TSNumber SNumber_KZCutTime={
//	max,		min,		step,	point,	width,	def
	6000,	10,		1,		2,		4,		500
};

/****  其他配置  ******/
//额定电流 0.20~6.00A
const TSNumber SNumber_RatedI={
//	max,	min,	step,	point,	width,	def
	600,	20,	    1,		2,		4,		100
};

//开关合跳超时时间 0.1 ~ 99.9 S		1S
const TSNumber SNumber_SwitchOverTime={
//	max,		min,		step,	point,	width,	def
	9990,	10,		1,		2,		5,		100
};

//传送带上允许的最大物品数量  0 ~ 20 		3
const TSNumber SNumber_Conveyor_Production_Num={
//	max,		min,		step,	point,	width,	def
	20 ,      	0,		      1,		0,		2,		3
};



const TSettingDefine SettingDefine[NUM_SETTINGS]={
	//	定值字符串ID						定值ID						 			定值类型				单位	指向定值定义的结构			定值特性				保护类型
	{ID_STRING_CONVEYOR_CTRL_MODE, ID_SET_CONVEYOR_CTRL_MODE, SET_TYPE_ENUM,  "",   &SEnum_Mode4_Auto, SET_CHARACTER_ELSE, ID_SET_CONVEYOR_CTRL},
	{ID_STRING_CONVEYOR_PRODUCTION_NUM, ID_SET_CONVEYOR_PRODUCTION_NUM, SET_TYPE_NUMBER,  "",	&SNumber_Conveyor_Production_Num, SET_CHARACTER_ELSE, ID_SET_CONVEYOR_CTRL},

	//一段母线过压保护
	{ID_STRING_V_VALUE,					ID_SET_MLINE_UOVER_I_U,				SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_UOver_V		,		SET_CHARACTER_U2,		ID_SET_MLINE_UOVER_I_CUT},		//电压整定值
	{ID_STRING_TIME_VALUE,			ID_SET_MLINE_UOVER_I_T,				SET_TYPE_NUMBER,			"S",	&SNumber_MLine_UOver_Time	,		SET_CHARACTER_TS,		ID_SET_MLINE_UOVER_I_CUT},		//动作时间
	{ID_STRING_ACTMODE,				ID_SET_MLINE_UOVER_I_MODE,		SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_UOVER_I_CUT},		//动作方式
	//一段母线失压保护(PT失压)
	{ID_STRING_V_VALUE,					ID_SET_MLINE_ULESS_I_U,				SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_ULess_V		,		SET_CHARACTER_U2,		ID_SET_MLINE_ULESS_I_CUT},		//电压整定值
	{ID_STRING_TIME_VALUE,			ID_SET_MLINE_ULESS_I_T,				SET_TYPE_NUMBER,			"S",	&SNumber_MLine_ULess_Time	,		SET_CHARACTER_TS,		ID_SET_MLINE_ULESS_I_CUT},		//动作时间
	{ID_STRING_ACTMODE,				ID_SET_MLINE_ULESS_I_MODE,			SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_ULESS_I_CUT},		//动作方式
	//一段母线接地
	{ID_STRING_V0_VALUE,				ID_SET_MLINE_EARTHING_I_U0,			SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_Earthing_U0_V,		SET_CHARACTER_U2,		ID_SET_MLINE_EARTHING_I_CUT},		//电压整定值
	{ID_STRING_TIME_VALUE,			ID_SET_MLINE_EARTHING_I_T,			SET_TYPE_NUMBER,			"S",	&SNumber_MLine_Earthing_Time,		SET_CHARACTER_TS,		ID_SET_MLINE_EARTHING_I_CUT},		//动作时间
	{ID_STRING_ACTMODE,				ID_SET_MLINE_EARTHING_I_MODE,		SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_EARTHING_I_CUT},		//动作方式
	//一度母线PTDX
	{ID_STRING_V_VALUE,					ID_SET_MLINE_PTDX_I_U,				SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_PTDX_V	,			SET_CHARACTER_U2,		ID_SET_MLINE_PTDX_I_CUT},		//低电压整定值
	{ID_STRING_TIME_VALUE,				ID_SET_MLINE_PTDX_I_T,				SET_TYPE_NUMBER,			"S",	&SNumber_MLine_PTDX_Time	,		SET_CHARACTER_TS,		ID_SET_MLINE_PTDX_I_CUT},		//动作时间
	{ID_STRING_ACTMODE,					ID_SET_MLINE_PTDX_I_MODE,			SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_PTDX_I_CUT},		//动作方式
	//一段母线控制回路断线
#ifdef  HAVE_CTRL_BREAK_I
	{ID_STRING_TIME_VALUE,				ID_SET_MLINE_KZHLCUT_I_T,			SET_TYPE_NUMBER,			"S",	&SNumber_KZCutTime	,	    		SET_CHARACTER_TS,		ID_SET_MLINE_KZHL_I_CUT},		//整定时间
	{ID_STRING_ACTMODE,					ID_SET_MLINE_KZHLCUT_I_MODE,		SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_KZHL_I_CUT},		//动作方式
#endif
	//二段母线过压保护
	{ID_STRING_V_VALUE,					ID_SET_MLINE_UOVER_II_U,				SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_UOver_V		,		SET_CHARACTER_U2,		ID_SET_MLINE_UOVER_II_CUT},		//电压整定值
	{ID_STRING_TIME_VALUE,			ID_SET_MLINE_UOVER_II_T,				SET_TYPE_NUMBER,			"S",	&SNumber_MLine_UOver_Time	,		SET_CHARACTER_TS,		ID_SET_MLINE_UOVER_II_CUT},		//动作时间
	{ID_STRING_ACTMODE,				ID_SET_MLINE_UOVER_II_MODE,		SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_UOVER_II_CUT},		//动作方式
	//二段母线失压保护
	{ID_STRING_V_VALUE,					ID_SET_MLINE_ULESS_II_U,			SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_ULess_V		,		SET_CHARACTER_U2,		ID_SET_MLINE_ULESS_II_CUT},		//电压整定值
	{ID_STRING_TIME_VALUE,				ID_SET_MLINE_ULESS_II_T,			SET_TYPE_NUMBER,			"S",	&SNumber_MLine_ULess_Time	,		SET_CHARACTER_TS,		ID_SET_MLINE_ULESS_II_CUT},		//动作时间
	{ID_STRING_ACTMODE,					ID_SET_MLINE_ULESS_II_MODE,			SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_ULESS_II_CUT},		//动作方式
	//二段母线接地
	{ID_STRING_V0_VALUE,				ID_SET_MLINE_EARTHING_II_U0,			SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_Earthing_U0_V,		SET_CHARACTER_U2,		ID_SET_MLINE_EARTHING_II_CUT},		//电压整定值
	{ID_STRING_TIME_VALUE,				ID_SET_MLINE_EARTHING_II_T,			SET_TYPE_NUMBER,			"S",	&SNumber_MLine_Earthing_Time,		SET_CHARACTER_TS,		ID_SET_MLINE_EARTHING_II_CUT},		//动作时间
	{ID_STRING_ACTMODE,					ID_SET_MLINE_EARTHING_II_MODE,		SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_EARTHING_II_CUT},		//动作方式
	//二段母线PTDX
	{ID_STRING_V_VALUE,					ID_SET_MLINE_PTDX_II_U,				SET_TYPE_NUMBER	,			"V",	&SNumber_MLine_PTDX_V	,			SET_CHARACTER_U2,		ID_SET_MLINE_PTDX_II_CUT},		//低电压整定值
	{ID_STRING_TIME_VALUE,				ID_SET_MLINE_PTDX_II_T,				SET_TYPE_NUMBER,			"S",	&SNumber_MLine_PTDX_Time	,		SET_CHARACTER_TS,		ID_SET_MLINE_PTDX_II_CUT},		//动作时间
	{ID_STRING_ACTMODE,					ID_SET_MLINE_PTDX_II_MODE,			SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_PTDX_II_CUT},		//动作方式
	//二段母线控制回路断线
#ifdef  HAVE_CTRL_BREAK_II
	{ID_STRING_TIME_VALUE,				ID_SET_MLINE_KZHLCUT_II_T,			SET_TYPE_NUMBER,			"S",	&SNumber_KZCutTime	,	    		SET_CHARACTER_TS,		ID_SET_MLINE_KZHL_II_CUT},		//整定时间
	{ID_STRING_ACTMODE,					ID_SET_MLINE_KZHLCUT_II_MODE,		SET_TYPE_ENUM	,			"",		&SEnum_Mode3_EXIT			,		SET_CHARACTER_ELSE,		ID_SET_MLINE_KZHL_II_CUT},		//动作方式
#endif
#ifdef HAVE_DI_I_PROT
	//开关量1保护
	{ID_STRING_TIME_VALUE,              ID_SET_DI_PROT_I_T,                 SET_TYPE_NUMBER,            "S",    &SNumber_DI_Prot_Time,              SET_CHARACTER_TS,       ID_SET_DI_PROT_I   },       //动作时间
	{ID_STRING_ACTMODE,                 ID_SET_DI_PROT_I_MODE,              SET_TYPE_ENUM,              "",     &SEnum_Mode_EXIT,                   SET_CHARACTER_ELSE,     ID_SET_DI_PROT_I   },       //动作方式
#endif
#ifdef HAVE_DI_II_PROT
	//开关量2保护
	{ID_STRING_TIME_VALUE,              ID_SET_DI_PROT_II_T,                SET_TYPE_NUMBER,            "S",    &SNumber_DI_Prot_Time,              SET_CHARACTER_TS,       ID_SET_DI_PROT_II  },       //动作时间
	{ID_STRING_ACTMODE,                 ID_SET_DI_PROT_II_MODE,             SET_TYPE_ENUM,              "",     &SEnum_Mode_EXIT,                   SET_CHARACTER_ELSE,     ID_SET_DI_PROT_II  },       //动作方式
#endif 
#ifdef HAVE_DI_III_PROT
	//开关量3保护
	{ID_STRING_TIME_VALUE,              ID_SET_DI_PROT_III_T,               SET_TYPE_NUMBER,            "S",    &SNumber_DI_Prot_Time,              SET_CHARACTER_TS,       ID_SET_DI_PROT_III  },       //动作时间
	{ID_STRING_ACTMODE,                 ID_SET_DI_PROT_III_MODE,            SET_TYPE_ENUM,              "",     &SEnum_Mode_EXIT,                   SET_CHARACTER_ELSE,     ID_SET_DI_PROT_III  },       //动作方式
#endif
	//PT并列
	{ID_STRING_V_VALUE,					          ID_SET_PT_PAIR_U,			             SET_TYPE_NUMBER	,		     	"V",	   &SNumber_PT_Pair_V		,	            	SET_CHARACTER_U2,		    ID_SET_PT_PAIR},		     //电压整定值
	{ID_STRING_TIME_VALUE,              	ID_SET_PT_PAIR_T,                  SET_TYPE_NUMBER,            "S",    &SNumber_PT_Pair_Time,               SET_CHARACTER_TS,       ID_SET_PT_PAIR  },       //动作时间
	{ID_STRING_ACTMODE,                 	ID_SET_PT_PAIR_MODE,            SET_TYPE_ENUM,                 "",     &SEnum_Mode2_EXIT,                   SET_CHARACTER_ELSE,     ID_SET_PT_PAIR  },       //动作方式

	//手动并列
//	{ID_STRING_TIME_VALUE,              	ID_SET_PT_SPLIT_T,              SET_TYPE_NUMBER,            "S",     &SNumber_PT_Split_Time,               SET_CHARACTER_TS,       ID_SET_PT_SPLIT  },       //动作时间
	{ID_STRING_ACTMODE,                 	ID_SET_PT_SDPAIR_MODE,            SET_TYPE_ENUM,              "",     &SEnum_Mode2_EXIT,                   SET_CHARACTER_ELSE,     ID_SET_PT_SDPAIR  },       //动作方式
	
	
	//手动解列
//	{ID_STRING_TIME_VALUE,              	ID_SET_PT_SPLIT_T,              SET_TYPE_NUMBER,            "S",     &SNumber_PT_Split_Time,               SET_CHARACTER_TS,       ID_SET_PT_SPLIT  },       //动作时间
//	{ID_STRING_ACTMODE,                 	ID_SET_PT_SPLIT_MODE,            SET_TYPE_ENUM,              "",     &SEnum_Mode2_EXIT,                   SET_CHARACTER_ELSE,     ID_SET_PT_SPLIT  },       //动作方式


	//其他配置
#ifdef HAVE_ENERGY
	{ID_STRING_RATEDI,					ID_SET_RATEDI,						SET_TYPE_NUMBER,			"A",	&SNumber_RatedI				,		SET_CHARACTER_ELSE,		ID_SET_ELSE},				//额定电流
#endif
	{ID_STRING_SWITCHOVERTIME,			ID_SET_SWITCHOVERTIME,					SET_TYPE_NUMBER,			"S",			&SNumber_SwitchOverTime		,			SET_CHARACTER_TS,			ID_SET_ELSE}				//开关合跳超时
};

/*******************************************************************/
//	详细配置，定值属性
//	定值查询以及显示模块定值修改时，能够根据对增选的保护功能投入各定值设置
/*******************************************************************/
//必须保证顺序与前定义ID一致
const TProtTypes ProtTypes[]={
//		保护类型ID					模式选择(预留)	字符串名称
     {ID_SET_CONVEYOR_CTRL,       MODEL_S,     ID_STRING_CONVEYOR_CTRL},
	{ID_SET_MLINE_UOVER_I_CUT,       MODEL_S,     ID_STRING_MLINE_UOVER_I  },
	{ID_SET_MLINE_ULESS_I_CUT,			MODEL_S,		ID_STRING_MLINE_ULESS_I			},
	{ID_SET_MLINE_EARTHING_I_CUT,		MODEL_S,		ID_STRING_MLINE_EARTHING_I		},
	{ID_SET_MLINE_PTDX_I_CUT,			MODEL_S,		ID_STRING_MLINE_PTDX_I			},
#ifdef  HAVE_CTRL_BREAK_I
	{ID_SET_MLINE_KZHL_I_CUT,			MODEL_S,		ID_STRING_MLINE_KZHLDX_I		},
#endif
	{ID_SET_MLINE_UOVER_II_CUT,       MODEL_S,     ID_STRING_MLINE_UOVER_II  },
	{ID_SET_MLINE_ULESS_II_CUT,			MODEL_S,		ID_STRING_MLINE_ULESS_II		},
	{ID_SET_MLINE_EARTHING_II_CUT,		MODEL_S,		ID_STRING_MLINE_EARTHING_II		},
	{ID_SET_MLINE_PTDX_II_CUT,			MODEL_S,		ID_STRING_MLINE_PTDX_II			},
#ifdef  HAVE_CTRL_BREAK_II
	{ID_SET_MLINE_KZHL_II_CUT,			MODEL_S,		ID_STRING_MLINE_KZHLDX_II		},
#endif
#ifdef HAVE_DI_I_PROT
	{ID_SET_DI_PROT_I,				MODEL_S,		ID_STRING_DICUT_I				},
#endif
#ifdef HAVE_DI_II_PROT
	{ID_SET_DI_PROT_II,             			MODEL_S,        ID_STRING_DICUT_II            	},
#endif
#ifdef HAVE_DI_III_PROT
	{ID_SET_DI_PROT_III,            			MODEL_S,        ID_STRING_DICUT_III          	},
#endif
	{ID_SET_PT_PAIR,		            		MODEL_S,        ID_STRING_PT_PAIR},
	{ID_SET_PT_SDPAIR,		            		MODEL_S,        ID_STRING_PT_SDPAIR},	
//  {ID_SET_PT_SPLIT,		            		MODEL_S,        ID_STRING_PT_SPLIT},	
	{ID_SET_ELSE,					MODEL_S,					ID_STRING_ELSE				}
};

//保护类型数目
const uint16 NUM_SETTINGTYPES=sizeof(ProtTypes)/sizeof(TProtTypes);
const uint16 NUM_PROTTYPES=sizeof(ProtTypes)/sizeof(TProtTypes)-1;

/*******************************************************************/
//	列出每个保护动作后测量置保存的内容定义
/*******************************************************************/
//一段母线
//const uint8 MeasInSOE_MLINE_I[]		={MEAS_PROT_Ua1, MEAS_PROT_Ub1, MEAS_PROT_Uc1, MEAS_PROT_Uab1, MEAS_PROT_Ubc1, MEAS_PROT_Uca1,MEAS_PROT_U01,MEAS_PROT_U11,MEAS_PROT_U21};
//二段母线
//const uint8 MeasInSOE_MLINE_II[]		={MEAS_PROT_Ua2, MEAS_PROT_Ub2, MEAS_PROT_Uc2, MEAS_PROT_Uab2, MEAS_PROT_Ubc2, MEAS_PROT_Uca2,MEAS_PROT_U02,MEAS_PROT_U12,MEAS_PROT_U22};

const uint8 MeasInSOE_MLINE[] = {MEAS_PROT_Ua1, MEAS_PROT_Ub1, MEAS_PROT_Uc1, 
	                                                  MEAS_PROT_Uab1, MEAS_PROT_Ubc1, MEAS_PROT_Uca1,
	                                                  MEAS_PROT_U01,MEAS_PROT_U11,MEAS_PROT_U21,
	                                                  MEAS_PROT_Ua2, MEAS_PROT_Ub2, MEAS_PROT_Uc2, 
	                                                  MEAS_PROT_Uab2, MEAS_PROT_Ubc2, MEAS_PROT_Uca2,
	                                                  MEAS_PROT_U02,MEAS_PROT_U12,MEAS_PROT_U22  };


const TMeasConfig ProtMeasInSOE[]	={
//		保护类型ID				指向存放测值编号的uint8数组			测值数目
	{ID_SET_MLINE_UOVER_I_CUT,   MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},
	{ID_SET_MLINE_ULESS_I_CUT,		MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
	{ID_SET_MLINE_EARTHING_I_CUT,	MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
	{ID_SET_MLINE_PTDX_I_CUT,		MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
#ifdef   HAVE_CTRL_BREAK_I
	{ID_SET_MLINE_KZHL_I_CUT,		MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
#endif
	{ID_SET_MLINE_UOVER_II_CUT,   MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},
	{ID_SET_MLINE_ULESS_II_CUT,		MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
	{ID_SET_MLINE_EARTHING_II_CUT,	MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
	{ID_SET_MLINE_PTDX_II_CUT,		MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
#ifdef  HAVE_CTRL_BREAK_II
	{ID_SET_MLINE_KZHL_II_CUT,		MeasInSOE_MLINE,			sizeof(MeasInSOE_MLINE)		},		//
#endif 
#ifdef HAVE_DI_I_PROT
	{ID_SET_DI_PROT_I,			MeasInSOE_MLINE,				sizeof(MeasInSOE_MLINE)		},		//开关量1保护
#endif
#ifdef HAVE_DI_II_PROT
	{ID_SET_DI_PROT_II,         MeasInSOE_MLINE,             sizeof(MeasInSOE_MLINE)		},       //开关量2保护
#endif 
#ifdef HAVE_DI_III_PROT
	{ID_SET_DI_PROT_III,        MeasInSOE_MLINE,             sizeof(MeasInSOE_MLINE)		},       //开关量3保护
#endif
	{ID_SET_PT_PAIR,         	MeasInSOE_MLINE,             sizeof(MeasInSOE_MLINE)		},       //PT并列
  {ID_SET_PT_SDPAIR,       	MeasInSOE_MLINE,             sizeof(MeasInSOE_MLINE)		}       //SDPT并列	
//	{ID_SET_PT_SPLIT,         MeasInSOE_MLINE,             sizeof(MeasInSOE_MLINE)		}       //SDPT解列
	
};

/*******************************************************************/
//	根据控制模式定义各开入表示的意思
//	
/*******************************************************************/
const TPreDef_DIDOConfig PreDef_DiDoConfig[]={
	//默认开入开出
	{
		DM_DIDO_DEFAULT,
		{
			//DI配置
			{	/*D0*/DICONFIG_NONE,			/*D1*/DICONFIG_NONE,					/*D2*/DICONFIG_NONE, 
				/*D3*/DICONFIG_NONE,			/*D4*/DICONFIG_NONE,					/*D5*/DICONFIG_NONE, 
				/*D6*/DICONFIG_NONE,			/*D7*/DICONFIG_NONE,					/*D8*/DICONFIG_NONE,
				/*D9*/DICONFIG_NONE,			/*D10*/DICONFIG_NONE,					/*D11*/DICONFIG_NONE,
				/*D12*/DICONFIG_NONE,			/*D13*/DICONFIG_NONE,					/*D14*/DICONFIG_NONE,
        /*D15*/DICONFIG_24V
			},
			//DO配置
			{	/*D0*/DOCONFIG_PT_PAIR1, 			/*D1*/DOCONFIG_PT_PAIR2,	/*D2*/DOCONFIG_PT_PAIR3, 
				/*D3*/DOCONFIG_PT_PAIR4,            /*D4*/DOCONFIG_PT_PAIR5
			}
		}
	},
	//预定义开入开出DOCONFIG_PROT_TRIP,	
	{
		DM_DIDO_PREDEFINE,
		{
			//DI配置
			{	/*D0*/DICONFIG_CHECK_IN,	 /*D1*/DICONFIG_CHECK_OUT,  /*D2*/DICONFIG_CHECK_PRODUCTION, 
				/*D3*/DICONFIG_DI4,	       /*D4*/DICONFIG_DI5,		            /*D5*/DICONFIG_DI6, 
				/*D6*/DICONFIG_DI7,	 /*D7*/DICONFIG_DI8,					/*D8*/DICONFIG_DI9,
				/*D9*/DICONFIG_DI10,		/*D10*/DICONFIG_DI11,			        /*D11*/DICONFIG_DI12,
				/*D12*/DICONFIG_DI13,			/*D13*/DICONFIG_DI14,				/*D14*/DICONFIG_DI15,
				 /*D15*/DICONFIG_24V
			},
			//DO配置
			{	/*D0*/DOCONFIG_PT_PAIR1, 			/*D1*/DOCONFIG_PT_PAIR2,	/*D2*/DOCONFIG_PT_PAIR3, 
				/*D3*/DOCONFIG_PT_PAIR4,            /*D4*/DOCONFIG_PT_PAIR5
			}
		}
	}
};
const uint16 NUM_PreDef_DiDoConfig=sizeof(PreDef_DiDoConfig)/sizeof(TPreDef_DIDOConfig);

/*******************************************************************/
//	开入开出名称定义
/*******************************************************************/
//开入名称定义
const TSValue s_Def_DiName[]={
	{ID_STRING_DICONFIG_DI1,			DICONFIG_DI1		},
	{ID_STRING_DICONFIG_DI2,			DICONFIG_DI2		},
	{ID_STRING_DICONFIG_DI3,			DICONFIG_DI3		},
	{ID_STRING_DICONFIG_DI4,			DICONFIG_DI4		},
	{ID_STRING_DICONFIG_DI5,			DICONFIG_DI5		},
	{ID_STRING_DICONFIG_DI6,			DICONFIG_DI6		},
	{ID_STRING_DICONFIG_DI7,			DICONFIG_DI7		},
	{ID_STRING_DICONFIG_DI8,			DICONFIG_DI8		},
	{ID_STRING_DICONFIG_DI9,			DICONFIG_DI9		},
	{ID_STRING_DICONFIG_DI10,			DICONFIG_DI10		},
	{ID_STRING_DICONFIG_DI11,			DICONFIG_DI11		},
	{ID_STRING_DICONFIG_DI12,			DICONFIG_DI12		},
	{ID_STRING_DICONFIG_DI13,			DICONFIG_DI13		},   //手动并列
	{ID_STRING_DICONFIG_DI14,			DICONFIG_DI14		},   //手动解列
	{ID_STRING_DICONFIG_DI15,			DICONFIG_DI15		},
	{ID_STRING_DICONFIG_DI16,			DICONFIG_DI16		},
	{ID_STRING_DICONFIG_YF,				DICONFIG_YF     	},
	{ID_STRING_DICONFIG_CHECK_IN,		DICONFIG_CHECK_IN 	},
	{ID_STRING_DICONFIG_CHECK_OUT,	DICONFIG_CHECK_OUT 	},
	{ID_STRING_DICONFIG_CHECK_PRODUTION, DICONFIG_CHECK_PRODUCTION},  
	{ID_STRING_DICONFIG_WORK_PT1,	DICONFIG_WORK_PT1	},
	{ID_STRING_DICONFIG_WORK_PT2,	DICONFIG_WORK_PT2	},	
	{ID_STRING_DICONFIG_PT_CAN_PAIR,	DICONFIG_PT_PAIR_ENABLE},
	{ID_STRING_DICONFIG_WORK_MLKGWZ  ,DICONFIG_WORK_MLKGWZ},
	
#ifdef HAVE_DI_I_PROT	
	{ID_STRING_DICONFIG_SWITCH1,	DICONFIG_DI_I	    },
#endif 
#ifdef HAVE_DI_II_PROT
	{ID_STRING_DICONFIG_SWITCH2,    DICONFIG_DI_II      },
#endif 
#ifdef HAVE_DI_III_PROT
	{ID_STRING_DICONFIG_SWITCH3,	DICONFIG_DI_III	    },
#endif
#ifdef HAVE_ENERGY
	{ID_STRING_DICONFIG_PULSE1,		DICONFIG_PULSE1		},
	{ID_STRING_DICONFIG_PULSE2,		DICONFIG_PULSE2		},
#endif

	{ID_STRING_DICONFIG_24V,			DICONFIG_24V		},

	{ID_STRING_DEFAULT,					DICONFIG_NONE		}
};
const TSEnum  Def_DiName={
	sizeof(s_Def_DiName)/sizeof(TSValue),		//个数
	s_Def_DiName,
	0										//忽略该处，不可用
};

/** 工程选配中可选的开入定义(子集) **/
const TSValue s_Def_DiName_SUB[]={
	{ID_STRING_DICONFIG_YF,				DICONFIG_YF     	},
	{ID_STRING_DICONFIG_WORK_PT1,	DICONFIG_WORK_PT1	},
	{ID_STRING_DICONFIG_WORK_PT2,	DICONFIG_WORK_PT2	},	
	{ID_STRING_DICONFIG_PT_CAN_PAIR,	DICONFIG_PT_PAIR_ENABLE},
	{ID_STRING_DICONFIG_WORK_MLKGWZ  ,DICONFIG_WORK_MLKGWZ},	
	{ID_STRING_DICONFIG_DI13,			DICONFIG_DI13		},   //PT并列
	{ID_STRING_DICONFIG_DI14,			DICONFIG_DI14		},   //PT解列
	
#ifdef HAVE_DI_I_PROT	
	{ID_STRING_DICONFIG_SWITCH1,	DICONFIG_DI_I	    },
#endif 
#ifdef HAVE_DI_II_PROT
	{ID_STRING_DICONFIG_SWITCH2,    DICONFIG_DI_II      },
#endif 
#ifdef HAVE_DI_III_PROT
	{ID_STRING_DICONFIG_SWITCH3,	DICONFIG_DI_III	    },
#endif
	{ID_STRING_DEFAULT,				DICONFIG_NONE		}
};
const TSEnum  Def_DiName_SUB={
	sizeof(s_Def_DiName_SUB)/sizeof(TSValue),		//个数
	s_Def_DiName_SUB,
	0										//忽略该处，不可用
};

//定义开出名称
const TSValue s_Def_DoName[]={
//	{ID_STRING_DO_SELFTEST,					DOCONFIG_SELFTEST			},
	{ID_STRING_DO_PROT_WARN_SIGNAL,		DOCONFIG_PROT_WARN_SIGNAL},
	{ID_STRING_DOCONFIG_PROT_QD,				DOCONFIG_PROT_QD		},

	{ID_STRING_DOCONFIG_PT_PAIR1,		DOCONFIG_PT_PAIR1},   // 传送带控制
	{ID_STRING_DOCONFIG_PT_PAIR2,		DOCONFIG_PT_PAIR2},   // 机械臂控制
	{ID_STRING_DOCONFIG_PT_PAIR3,		DOCONFIG_PT_PAIR3},   //  视觉检测控制
	{ID_STRING_DOCONFIG_PT_PAIR4,		DOCONFIG_PT_PAIR4},
	{ID_STRING_DOCONFIG_PT_PAIR5,		DOCONFIG_PT_PAIR5},
	{ID_STRING_DOCONFIG_PT_PAIR6,		DOCONFIG_PT_PAIR6},
	{ID_STRING_DOCONFIG_PT_PAIR7,		DOCONFIG_PT_PAIR7},	
	{ID_STRING_DOCONFIG_PT_PAIR8,		DOCONFIG_PT_PAIR8},
	
		
	{ID_STRING_MLINE_UOVER_I,              DOCONFIG_MLINE_UOVER_I},     // 一段母线过压
	{ID_STRING_MLINE_ULESS_I,				DOCONFIG_MLINE_ULESS_I},         //一段母线失压
	{ID_STRING_MLINE_EARTHING_I,			DOCONFIG_MLINE_EARTHING_I},		 //一段母线接地
	{ID_STRING_MLINE_PTDX_I,				    DOCONFIG_MLINE_PTDX_I},			 //一段母线PT断线
#ifdef  HAVE_CTRL_BREAK_I
	{ID_STRING_MLINE_KZHLDX_I,				DOCONFIG_MLINE_KZHLDX_I},		 //一段母线控制回路断线
#endif
#ifdef HAVE_DI_I_PROT
    {ID_STRING_DICUT_I,                    	DOCONFIG_DI_I           },
#endif
#ifdef HAVE_DI_II_PROT
    {ID_STRING_DICUT_II,                   	DOCONFIG_DI_II          },
#endif 
#ifdef HAVE_DI_III_PROT
    {ID_STRING_DICUT_III,                  	DOCONFIG_DI_III         },
#endif
    {ID_STRING_MLINE_UOVER_II,             DOCONFIG_MLINE_UOVER_II},     // 一段母线过压
	{ID_STRING_MLINE_ULESS_II,				DOCONFIG_MLINE_ULESS_II},       //二段母线失压
	{ID_STRING_MLINE_EARTHING_II,		DOCONFIG_MLINE_EARTHING_II},	//二段母线接地
	{ID_STRING_MLINE_PTDX_II,				DOCONFIG_MLINE_PTDX_II},		//二段母线PT断线
#ifdef  HAVE_CTRL_BREAK_II
	{ID_STRING_MLINE_KZHLDX_II,			DOCONFIG_MLINE_KZHLDX_II},		//二段母线控制回路断线
#endif
	{ID_STRING_PT_PAIR,					DOCONFIG_PROT_PT_PAIR	},
	{ID_STRING_PT_SDPAIR,					DOCONFIG_PROT_PT_SDPAIR	},	
//	{ID_STRING_PT_SPLIT,					DOCONFIG_PROT_PT_SPLIT	},
	{ID_STRING_UNDEFINED,					DOCONFIG_NONE				}
};

const TSEnum  Def_DoName={
	sizeof(s_Def_DoName)/sizeof(TSValue),		//个数
	s_Def_DoName,
	0										//忽略该处，不可用
};

/*******************************************************************/
//	详细配置，功能选配定义，定义范围等的预定义
/*******************************************************************/
//电动机额定电压Ue
const TSValue sValue_MotorUe[]={
	{ID_STRING_DM_MOTORUE_100V,		MOTORUE_100V	},			//100V
	{ID_STRING_DM_MOTORUE_380V,		MOTORUE_380V	}			//58V
};

const TSEnum  SEnum_MotorUe={
	sizeof(sValue_MotorUe)/sizeof(TSValue),
	sValue_MotorUe,
	MOTORUE_100V
};

//电动机额定电流等级
const TSValue sValue_MotorIe[]={
	{ID_STRING_DM_MOTORIE_1A,		MOTORIE_1A		},			// 1A
	{ID_STRING_DM_MOTORIE_5A,		MOTORIE_5A		}			//5A
};

const TSEnum  SEnum_MotorIe={
	sizeof(sValue_MotorIe)/sizeof(TSValue),
	sValue_MotorIe,
	MOTORIE_5A
};

//功能选配信息
const TSValue sValue_Model[]={
	{ID_STRING_HAVENOT,				MODEL_HAVENOT		},	//无
	{ID_STRING_HAVE,				MODEL_HAVE			}	//有
};

const TSEnum  SEnum_Model={
	sizeof(sValue_Model)/sizeof(TSValue),
	sValue_Model,
	MODEL_HAVENOT
};

//现场总线选择
const TSValue sValue_SysCfg_Comm[]={
	{ID_STRING_NONE,					COMM_NONE		},	//无通讯
	{ID_STRING_SC_COMM_485,			COMM_485			},	//485
	{ID_STRING_SC_COMM_CAN,			COMM_CAN		},	//CAN
};

const TSEnum  SEnum_SysCfg_Comm={
	sizeof(sValue_SysCfg_Comm)/sizeof(TSValue),
	sValue_SysCfg_Comm,
	COMM_485
};

//开入开出
const TSValue sValue_DiDo[]={
	{ID_STRING_DM_DIDOCONFIG_DEFAULT,			DM_DIDO_DEFAULT			},		//默认
	{ID_STRING_DM_DIDOCONFIG_PREDEFINE,		DM_DIDO_PREDEFINE			},		//预定义
	{ID_STRING_DM_DIDOCONFIG_CUSTOM,			DM_DIDO_CUSTOM			}		//自定义	
};

const TSEnum  SEnum_DiDo={
	sizeof(sValue_DiDo)/sizeof(TSValue),
	sValue_DiDo,
	DM_DIDO_PREDEFINE
};

//断路器位置判别
const TSValue sValue_BreakerPos[]={
	{ID_STRING_DM_BREAKERPOS_NONE,				  DM_BRKPOS_NONE			},
	{ID_STRING_DM_BREAKERPOS_BYTRIPPOS,			DM_BRKPOS_BYTRIPPOS		},
	{ID_STRING_DM_BREAKERPOS_BYCLOSEPOS,		DM_BRKPOS_BYCLOSEPOS	},
	{ID_STRING_DM_BREAKERPOS_BYBOTHPOS,			DM_BRKPOS_BYBOTHPOS		}
};

const TSEnum  SEnum_BreakerPos={
	sizeof(sValue_BreakerPos)/sizeof(TSValue),
	sValue_BreakerPos,
	DM_BRKPOS_BYCLOSEPOS
};

//去抖动时间   2ms~200ms  默认5ms
const TSNumber SNumber_SysCfg_DigitalTime={
//	max,	min,	step,	point,	width,	def
	10000,	2,		1,		0,		3,		20
};
//零序接入方式
const TSValue sValue_I0Mode[]={
	{ID_STRING_DM_I0MODE_OUT,				DM_I0MODE_OUT			},
	{ID_STRING_DM_I0MODE_SELF,				DM_I0MODE_SELF			}
};

const TSEnum  SEnum_I0Mode={
	sizeof(sValue_I0Mode)/sizeof(TSValue),
	sValue_I0Mode,
	DM_I0MODE_OUT
};


const TSettingDefine DeviceModelDefine[NUM_DEVICEMODELS]={
	//			定值字符串ID								定值ID			定值类型		  单位	指向定值定义的结构
	{ID_STRING_DM_MOTORUE,				ID_DEVICEMODEL_MOTORUE,			SET_TYPE_ENUM,			"",		&SEnum_MotorUe			},		//电动机额定电压Ue
	{ID_STRING_DM_MOTORIE,				ID_DEVICEMODEL_MOTORIE,			SET_TYPE_ENUM,			"",		&SEnum_MotorIe			},		//电动机额定电流等级
	{ID_STRING_SC_COMM,				ID_DEVICEMODEL_COMM,				SET_TYPE_ENUM,			"",		&SEnum_SysCfg_Comm	},		//现场总线选择
	{ID_STRING_DM_MODEL_P,				ID_DEVICEMODEL_MODEL_P,			SET_TYPE_ENUM,			"",		&SEnum_Model				},		//功能选配信息 - 电能脉冲
	{ID_STRING_DM_DIDOCONFIG,			ID_DEVICEMODEL_DIDOCONFIG,			SET_TYPE_ENUM,			"",		&SEnum_DiDo				},		//开入开出配置
	{ID_STRING_DM_BREAKERPOS,			ID_DEVICEMODEL_BREAKERPOS,			SET_TYPE_ENUM,			"",		&SEnum_BreakerPos		},		//开关位置判别
	{ID_STRING_SC_DIGITALTIME,			ID_DEVICEMODEL_DIGITALTIME,			SET_TYPE_NUMBER,		"",		&SNumber_SysCfg_DigitalTime},		//去抖动时间
	{ID_STRING_DM_I0MODE,				ID_DEVICEMODEL_I0MODE,				SET_TYPE_ENUM,			"",		&SEnum_I0Mode			},		//零序电流接入方式	
	{ID_STRING_DM_U0MODE,				ID_DEVICEMODEL_U0MODE,				SET_TYPE_ENUM,			"",		&SEnum_I0Mode                }		//零序电压接入方式
};

/*******************************************************************/
//	系统设置，详细配置信息
/*******************************************************************/
//密码 0000-9999		0000
const TSNumber SNumber_SysCfg_Password={
//	max,		min,		step,	point,	width,	def
	9999,		0,			1,		0,		4,		0
};

//通讯协议
const TSValue sValue_SysCfg_Comm_Protocol[]={
	{ID_STRING_NONE,									PROTOCOL_NONE			},	//无
	{ID_STRING_SC_COMM_PROTOCOL_GY,					PROTOCOL_GY				},	//GY
	{ID_STRING_SC_COMM_PROTOCOL_MODBUS,				PROTOCOL_MODBUS		},	//MODBUS
};

const TSEnum  SEnum_SysCfg_Comm_Protocol={
	sizeof(sValue_SysCfg_Comm_Protocol)/sizeof(TSValue),
	sValue_SysCfg_Comm_Protocol,
	PROTOCOL_GY
};

//通讯地址
const TSNumber SNumber_SysCfg_Comm_Address={
//	max,	min,	step,	point,	width,	def
	255,	0,		1,		0,		3,		1
};

//通讯波特率
const TSValue sValue_SysCfg_Comm_Baudrate[]={
	{ID_STRING_SC_COMM_BAUDRATE_4800,			BAUDRATE_4800		},
	{ID_STRING_SC_COMM_BAUDRATE_9600,			BAUDRATE_9600		},
	{ID_STRING_SC_COMM_BAUDRATE_19200,		BAUDRATE_19200		},
	{ID_STRING_SC_COMM_BAUDRATE_38400,		BAUDRATE_38400		},
	{ID_STRING_SC_COMM_BAUDRATE_57600,		BAUDRATE_57600		},
	{ID_STRING_SC_COMM_BAUDRATE_115200,		BAUDRATE_115200	},
	{ID_STRING_SC_COMM_BAUDRATE_10K,			BAUDRATE_10K		},
	{ID_STRING_SC_COMM_BAUDRATE_20K,			BAUDRATE_20K		},
	{ID_STRING_SC_COMM_BAUDRATE_50K,			BAUDRATE_50K		},
	{ID_STRING_SC_COMM_BAUDRATE_80K,			BAUDRATE_80K		},
	{ID_STRING_SC_COMM_BAUDRATE_100K,			BAUDRATE_100K		},
	{ID_STRING_SC_COMM_BAUDRATE_125K,			BAUDRATE_125K		},
	{ID_STRING_SC_COMM_BAUDRATE_250K,			BAUDRATE_250K		},
	{ID_STRING_SC_COMM_BAUDRATE_500K,			BAUDRATE_500K		},
};

const TSEnum  SEnum_SysCfg_Comm_Baudrate={
	sizeof(sValue_SysCfg_Comm_Baudrate)/sizeof(TSValue),
	sValue_SysCfg_Comm_Baudrate,
	BAUDRATE_9600
};

//通讯波特率
const TSValue sValue_SysCfg_CommDbg_Baudrate[]={
	{ID_STRING_SC_COMM_BAUDRATE_4800,			BAUDRATE_4800		},
	{ID_STRING_SC_COMM_BAUDRATE_9600,			BAUDRATE_9600		},
	{ID_STRING_SC_COMM_BAUDRATE_19200,		BAUDRATE_19200		},
	{ID_STRING_SC_COMM_BAUDRATE_38400,		BAUDRATE_38400		},
	{ID_STRING_SC_COMM_BAUDRATE_57600,		BAUDRATE_57600		},
	{ID_STRING_SC_COMM_BAUDRATE_115200,		BAUDRATE_115200	}
};

const TSEnum  SEnum_SysCfg_CommDbg_Baudrate={
	sizeof(sValue_SysCfg_CommDbg_Baudrate)/sizeof(TSValue),
	sValue_SysCfg_CommDbg_Baudrate,
	BAUDRATE_9600
};


//语言选择
const TSValue sValue_SysCfg_Lang[]={
	{ID_STRING_SC_LANGUAGE_CN,			LANG_CN		},
	{ID_STRING_SC_LANGUAGE_EN,			LANG_EN		}
};

const TSEnum SEnum_SysCfg_Lang={
	sizeof(sValue_SysCfg_Lang)/sizeof(TSValue),
	sValue_SysCfg_Lang,
	LANG_CN
};

//脉冲电度每字脉冲数
const TSNumber SNumber_SysCfg_PuslePerWord={
//	max,	min,	step,	point,	width,	def
	65535,	1,		1,		0,		5,		100
};

//面板灯开入对应设置
const TSNumber SNumber_SysCfg_Led={
//	max,			min,		step,	point,	width,	def
	DI_REALCOUNT,	0,		1,		0,		2,		0
};

////CT PT变比  0.1 ~ 999.9 默认 1.0
//const TSNumber SNumber_SysCfg_CTPT={
////	max,		min,	step,	point,	width,	def
//	9999,		1,		1,		1,		5,		10
//};

//CT变比  0 ~ 60000 默认 100
const TSNumber SNumber_SysCfg_CT_One={
//	max,		min,		step,	point,	width,	def
	60000,		1,		1,		0,		6,		5
};

//CT 变比  0 ~ 60000 默认 5
const TSNumber SNumber_SysCfg_CT={
//	max,	min,		step,	point,	width,	def
	100,		1,		1,		0,		5,		5
};

// PT变比  1 ~ 60000 默认100
const TSNumber SNumber_SysCfg_PT_One={
//	max,		min,		step,	point,	width,	def
	60000,		1,		1,		0,		6,		100
};

//PT变比  1 ~ 60000 默认 100
const TSNumber SNumber_SysCfg_PT={
//	max,	min,		step,	point,	width,	def
	400,		1,		1,		0,		5,		100
};

//CT变比  0 ~ 60000 默认 100
const TSNumber SNumber_SysCfg_CT0_One={
//	max,		min,		step,	point,	width,	def
	60000,		1,		1,		0,		6,		5
};

//CT 变比  0 ~ 100 默认 5
const TSNumber SNumber_SysCfg_CT0={
//	max,	min,		step,	point,	width,	def
	100,		1,		1,		0,		5,		5
};

//屏保时间
const TSNumber SNumber_SysCfg_Saver={
//	max,		min,	step,	point,	width,	def
	9999,		0,		1,		0,		4,		30
};



// 功率计算方法
const TSValue sValue_SysCfg_PowerCalMethod[]={
	{ID_STRING_SC_POWER_CAL_TWO,   POWER_CAL_CT_2}, 
	{ID_STRING_SC_POWER_CAL_THREE, POWER_CAL_CT_3}
};

const TSEnum SEnum_SysCfg_PowerCalMethod={
	sizeof(sValue_SysCfg_PowerCalMethod)/sizeof(TSValue),
	sValue_SysCfg_PowerCalMethod,
	POWER_CAL_CT_3,
};

// 电能设定值
const TSNumber SNumber_SysCfg_Engey={
//	max,	min,		step,	point,	width,	def
	900,		1,		1,		0,		6,		100
};


const TSettingDefine SysCfgDefine[NUM_SYSCFGS]={
	//定值字符串ID				 		定值ID							定值类型			单位	指向定值定义的结构			特性(无效)		分组信息
	{ID_STRING_PASSWORD,				ID_SYS_PASSWORD,				SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_Password,				0,						ID_SYSFOLDER_NONE},		//密码
	/**CTPT变比**/
	{ID_STRING_SC_CT_ONE,				ID_SYS_CT_SCALE_ONE,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_CT_One,				0,						ID_SYSFOLDER_CT},		//CT变比
	{ID_STRING_SC_CT_TWO,				ID_SYS_CT_SCALE_TWO,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_CT,					0,						ID_SYSFOLDER_CT},		//CT变比
	{ID_STRING_SC_PT_ONE,				ID_SYS_PT_SCALE_ONE,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_PT_One,				0,						ID_SYSFOLDER_PT},		//pT变比
	{ID_STRING_SC_PT_TWO,				ID_SYS_PT_SCALE_TWO,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_PT,					0,						ID_SYSFOLDER_PT},		//pT变比
	{ID_STRING_SC_CT0_ONE,				ID_SYS_CT0_SCALE_ONE,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_CT0_One,				0,						ID_SYSFOLDER_CT0},		//CT变比
	{ID_STRING_SC_CT0_TWO,				ID_SYS_CT0_SCALE_TWO,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_CT0,					0,						ID_SYSFOLDER_CT0},		//CT变比

	/***调试口配置***/
//	{ID_STRING_SC_COMM_PROTOCOL,		ID_SYS_COMMDBG_PROTOCOL,		SET_TYPE_ENUM,			"",			&SEnum_SysCfg_Comm_Protocol	,			0,						ID_SYSFOLDER_COMMDBG},		//端口通讯协议
//	{ID_STRING_SC_COMM_ADDRESS,		ID_SYS_COMMDBG_ADDRESS,		SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_Comm_Address,			0,						ID_SYSFOLDER_COMMDBG},		//端口通讯地址
//	{ID_STRING_SC_COMM_BAUDRATE,		ID_SYS_COMMDBG_BAUDRATE,		SET_TYPE_ENUM,			"",			&SEnum_SysCfg_CommDbg_Baudrate,			0,						ID_SYSFOLDER_COMMDBG},	//端口波特率
	/***通讯端口1配置***/
	{ID_STRING_SC_COMM_PROTOCOL,		ID_SYS_COMM1_PROTOCOL,		SET_TYPE_ENUM,			"",			&SEnum_SysCfg_Comm_Protocol	,			0,						ID_SYSFOLDER_COMM1},		//端口1通讯协议
	{ID_STRING_SC_COMM_ADDRESS,		ID_SYS_COMM1_ADDRESS,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_Comm_Address,			0,						ID_SYSFOLDER_COMM1},		//端口1通讯地址
	{ID_STRING_SC_COMM_BAUDRATE,		ID_SYS_COMM1_BAUDRATE,		SET_TYPE_ENUM,			"",			&SEnum_SysCfg_Comm_Baudrate,			0,						ID_SYSFOLDER_COMM1},		//端口1波特率
	/***通讯端口2配置***/
//	{ID_STRING_SC_COMM_PROTOCOL,		ID_SYS_COMM2_PROTOCOL,		SET_TYPE_ENUM,			"",			&SEnum_SysCfg_Comm_Protocol	,			0,						ID_SYSFOLDER_COMM2},		//端口2通讯协议
//	{ID_STRING_SC_COMM_ADDRESS,		ID_SYS_COMM2_ADDRESS,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_Comm_Address,			0,						ID_SYSFOLDER_COMM2},		//端口2通讯地址
//	{ID_STRING_SC_COMM_BAUDRATE,		ID_SYS_COMM2_BAUDRATE,		SET_TYPE_ENUM,			"",			&SEnum_SysCfg_Comm_Baudrate,			0,						ID_SYSFOLDER_COMM2},		//端口2波特率
	/*** 脉冲电度配置 ***/
//	{ID_STRING_SC_PULSE1_PERWORD,		ID_SYS_PULSE1_PERWORD,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_PuslePerWord	,		0,						ID_SYSFOLDER_PULSE},		//脉冲1 每字脉冲数
//	{ID_STRING_SC_PULSE2_PERWORD,		ID_SYS_PULSE2_PERWORD,			SET_TYPE_NUMBER,		"",			&SNumber_SysCfg_PuslePerWord	,		0,						ID_SYSFOLDER_PULSE},		//脉冲2 每字脉冲数
	/***其他配置***/
	{ID_STRING_SC_LANGUAGE,			ID_SYS_LANGUAGE,				SET_TYPE_ENUM,			"",			&SEnum_SysCfg_Lang,						0,						ID_SYSFOLDER_NONE},				//语言选择
	{ID_STRING_SYSSET_SCREENSAVE,		IS_SYS_SCREENSAVER,			SET_TYPE_NUMBER,		"S",			&SNumber_SysCfg_Saver,					0,						ID_SYSFOLDER_NONE}	,			//屏保时间
//	{ID_STRING_SC_CTRL_METHOD,              	ID_SYS_CTRLMETHOD,                      	SET_TYPE_ENUM, 			"",                  &SEnum_SysCfg_Ctrl_Sel,					0,						ID_SYSFOLDER_NONE},   // 控制方式选择
	{ID_STRING_SC_POWER_CAL_METHOD,   	ID_SYS_POWERCALMETHOD,             	SET_TYPE_ENUM,              	"",			&SEnum_SysCfg_PowerCalMethod, 			0,						ID_SYSFOLDER_NONE},    // 功率计算方式选择
	{ID_STRING_SC_MAX_ENGEY,   			ID_SYS_MAXENGY,             			SET_TYPE_NUMBER,              	"wKWh",			&SNumber_SysCfg_Engey, 			0,						ID_SYSFOLDER_NONE}   // 功率计算方式选择

};

/*******************************************************************/
//	系统设置分组信息配置
/*******************************************************************/
const TProtTypes SysCfgFolder[]={
//		保护类型ID					模式选择(预留)	字符串名称
//	{ID_SYSFOLDER_COMMDBG,		MODEL_S,		ID_STRING_SYSSET_DBG			},
	{ID_SYSFOLDER_COMM1,			MODEL_S,		ID_STRING_SYSSET_NET1			},
//	{ID_SYSFOLDER_COMM2,			MODEL_S,		ID_STRING_SYSSET_NET2			},
//	{ID_SYSFOLDER_PULSE,			MODEL_SP,		ID_STRING_SYSSET_EXTERN_PULSE	},
	{ID_SYSFOLDER_CT,				MODEL_S,		ID_STRING_SC_CT},
	{ID_SYSFOLDER_PT,				MODEL_S,		ID_STRING_SC_PT},
	{ID_SYSFOLDER_CT0,				MODEL_S,		ID_STRING_SC_CT0},
	{ID_SYSFOLDER_TIME,				MODEL_S,		ID_STRING_CLOCK					}
};

const uint16 NUM_SYSCFGFOLDER=sizeof(SysCfgFolder)/sizeof(TProtTypes);

/*******************************************************************/
//	精度系数范围定义
/*******************************************************************/
//0.500 ~ 2.000 
const TPrecisionDefine PrecisionDefine[NUM_PRECISIONS]={
	//定值字符串ID			定值ID				max,	min,		step,	point,	width,	def,		type
	{ID_STRING_UA1,			ID_PRECISION_UA1,			2000,	500,	1,		3,		5,		1000,	ID_PRECISION_MEAS | ID_PRECISION_PROT},
	{ID_STRING_UB1,			ID_PRECISION_UB1,			2000,	500,	1,		3,		5,		1000,	ID_PRECISION_MEAS | ID_PRECISION_PROT},
	{ID_STRING_UC1,			ID_PRECISION_UC1,			2000,	500,	1,		3,		5,		1000,	ID_PRECISION_MEAS | ID_PRECISION_PROT},
  	{ID_STRING_U01,         ID_PRECISION_U01,            2000,   500,    1,      3,      5,      1000,   ID_PRECISION_MEAS | ID_PRECISION_PROT},  //U0
	{ID_STRING_UA2,         ID_PRECISION_UA2,           2000,   500,    1,      3,      5,      1000,   ID_PRECISION_MEAS | ID_PRECISION_PROT},  //Ua1
  	{ID_STRING_UB2,         ID_PRECISION_UB2,           2000,   500,    1,      3,      5,      1000,   ID_PRECISION_MEAS | ID_PRECISION_PROT},  //Ub1
	{ID_STRING_UC2,         ID_PRECISION_UC2,           2000,   500,    1,      3,      5,      1000,   ID_PRECISION_MEAS | ID_PRECISION_PROT}, //Uc1
  	{ID_STRING_U02,         ID_PRECISION_U02,            2000,   500,    1,      3,      5,      1000,   ID_PRECISION_MEAS | ID_PRECISION_PROT}  //U0
//	{ID_STRING_ANGLE,		ID_PRECISION_ANGLE,		300,		-300,	1,		1,		4,		-12,		ID_PRECISION_MEAS },
};

/*******************************************************************/
//	事件名称定义
/*******************************************************************/
//功能选配信息
const TSValue sValue_Event[]={
	/***异常事件***/
	{ID_STRING_ABNORMAL_EEPROM,			ABNORMAL_EEPROM				},
	{ID_STRING_ABNORMAL_RAM,			ABNORMAL_RAM				},
	{ID_STRING_ABNORMAL_CLOCK,			ABNORMAL_CLOCK				},
	{ID_STRING_ABNORMAL_SETTING,		ABNORMAL_SETTING			},
	{ID_STRING_ABNORMAL_PROT_PRECISION,	ABNORMAL_PROT_PRECISION		},
	{ID_STRING_ABNORMAL_MEAS_PRECISION,	ABNORMAL_MEAS_PRECISION		},
	{ID_STRING_ABNORMAL_SYSCFG,			ABNORMAL_SYSCFG				},
	{ID_STRING_ABNORMAL_DBGCFG,			ABNORMAL_DBGCFG				},
	{ID_STRING_ABNORMAL_DIDOCONFIG,		ABNORMAL_DIDOCONFIG			},
	{ID_STRING_ABNORMAL_DO_POWER,		ABNORMAL_DO_POWER			},
	{ID_STRING_ABNORMAL_CONNECTION1,		ABNORMAL_CONNECTION_1DL			},
	{ID_STRING_ABNORMAL_EXECODE,		ABNORMAL_EXECODE			},
	/***运行事件***/
	{ID_STRING_RUN_COOL_STARTUP,		RUN_COOL_STARTUP			},
	{ID_STRING_RUN_RESET_LOCAL,			RUN_RESET_LOCAL				},
	{ID_STRING_RUN_RESET_DI,			RUN_RESET_DI				},
	{ID_STRING_RUN_RESET_COMM,			RUN_RESET_COMM				},
	{ID_STRING_RUN_SETTING,				RUN_SETTING					},
	{ID_STRING_RUN_EEPROM_INIT,			RUN_EEPROM_INIT				},
	{ID_STRING_RUN_INTO_DEBUG,			RUN_INTO_DEBUG				},
	{ID_STRING_RUN_OUTOF_DEBUG,			RUN_OUTOF_DEBUG				},
	/****控制事件***/
	{ID_STRING_CONTROL_CLOSE_REMOTE,	CONTROL_CLOSE_REMOTE		},
	{ID_STRING_CONTROL_TRIP_REMOTE,		CONTROL_TRIP_REMOTE			},
	{ID_STRING_CONTROL_CLOSEFAIL,		CONTROL_CLOSEFAIL			},
	{ID_STRING_CONTROL_TRIPFAIL,		CONTROL_TRIPFAIL}
	/**电机启动SOE**/
//	{ID_STRING_MOTOR_STARTUP_SUCCESS,	MOTOR_STARTUP_SUCCESS		},
//	{ID_STRING_MOTOR_STARTUP_FAILURE,	MOTOR_STARTUP_FAILURE		},	
//	{ID_STRING_MOTOR_STOP,				MOTOR_STOP		},
};

const TSEnum  SEnum_Event={
	sizeof(sValue_Event)/sizeof(TSValue),
	sValue_Event,
	0
};

const TSOETypeDefine SoeTypeDefine[]={
	//SOE事件类型		开入SOE						最小值	最大值
	{SOE_DIGITAL,		ID_STRING_REPORT_DISOE,		0x01,	0x2F	},
	{SOE_ABNORMAL,		ID_STRING_REPORT_ABNORMAL,	0x30,	0x3F	},
	{SOE_ACTION,		ID_STRING_REPORT_ACT,		0x60,	0x7F	},
	{SOE_RUN,			ID_STRING_REPORT_RUN,		0x80,	0x9F	},
	{SOE_CONTROL,		ID_STRING_REPORT_CTRLSOE,	0xA0,	0xBF	}
//	{SOE_MOTOR,			ID_STRING_REPORT_STARTUP,	0xC0,	0xCF	}
};

const uint16 SoeTypeCount=sizeof(SoeTypeDefine)/sizeof(TSOETypeDefine);

/*******************************************************************/
//	动作结果定义
/*******************************************************************/
//功能选配信息
const TSValue sValue_ActionResult[]={
	/***异常事件***/
	{ID_STRING_ACT_RESULT_SUCCESS,		 ACT_RESULT_SUCCESS			},
	{ID_STRING_ACT_RESULT_TRIPFAIL,		 ACT_RESULT_TRIPFAIL		},
	{ID_STRING_ACT_RESULT_CLOSEFAIL,	 ACT_RESULT_CLOSEFAIL		},
	{ID_STRING_ACT_RESULT_WARNING,	     ACT_RESULT_WARNING			},
	{ID_STRING_ACT_RESULT_FAIL,			     ACT_RESULT_FAIL			},
	{ID_STRING_ACT_RESULT_CLOSE_SUCCESS, ACT_RESULT_CLOSE_SUCCESS	},
	{ID_STRING_ACT_RESULT_PT_PAIR,		ACT_RESULT_PT_PAIR		}
};

const TSEnum  SEnum_ActionResult={
	sizeof(sValue_ActionResult)/sizeof(TSValue),
	sValue_ActionResult,
	0
};

/************************************************************************/
// 测量值定义
/************************************************************************/
const TMeasureDefine MeasDefine[NUM_MEASURES]={
	//定值字符串ID				测值ID									类型ID				|装置型号|小数点|标识|单位	|无效值	|特性
	//======一段母线========
    /***三相电压 - 保护量***/
	{ID_STRING_MEAS_PROT_UA1,	MEAS_PROT_Ua1,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Ua1",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UA
	{ID_STRING_MEAS_PROT_UB1,	MEAS_PROT_Ub1,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Ub1",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UB
	{ID_STRING_MEAS_PROT_UC1,	MEAS_PROT_Uc1,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Uc1",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UC
    /***三线电压 - 保护量***/
	{ID_STRING_MEAS_PROT_UAB1,	MEAS_PROT_Uab1,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Uab1",		"V",		0,			MEAS_CHARACTER_UL,	FALSE},	//UAB
	{ID_STRING_MEAS_PROT_UBC1,	MEAS_PROT_Ubc1,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Ubc1",		"V",		0,			MEAS_CHARACTER_UL,	FALSE},	//UBC
	{ID_STRING_MEAS_PROT_UCA1,	MEAS_PROT_Uca1,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Uca1",		"V",		0,			MEAS_CHARACTER_UL,	FALSE},	//UCA
	/*** 三序电压 - 保护量**/
	{ID_STRING_MEAS_PROT_U01,	MEAS_PROT_U01,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"3U01",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//U0
	{ID_STRING_MEAS_PROT_U11,	MEAS_PROT_U11,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"U11",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//U1
	{ID_STRING_MEAS_PROT_U21,	MEAS_PROT_U21,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"U21",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//U2
	//======二段母线========
    /***三相电压 - 保护量***/
	{ID_STRING_MEAS_PROT_UA2,	MEAS_PROT_Ua2,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Ua2",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UA
	{ID_STRING_MEAS_PROT_UB2,	MEAS_PROT_Ub2,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Ub2",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UB
	{ID_STRING_MEAS_PROT_UC2,	MEAS_PROT_Uc2,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Uc2",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UC
    /***三线电压 - 保护量***/
	{ID_STRING_MEAS_PROT_UAB2,	MEAS_PROT_Uab2,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Uab2",		"V",		0,			MEAS_CHARACTER_UL,	FALSE},	//UAB
	{ID_STRING_MEAS_PROT_UBC2,	MEAS_PROT_Ubc2,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Ubc2",		"V",		0,			MEAS_CHARACTER_UL,	FALSE},	//UBC
	{ID_STRING_MEAS_PROT_UCA2,	MEAS_PROT_Uca2,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"Uca2",		"V",		0,			MEAS_CHARACTER_UL,	FALSE},	//UCA
	/*** 三序电压 - 保护量**/
	{ID_STRING_MEAS_PROT_U02,	MEAS_PROT_U02,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"3U02",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//U0
	{ID_STRING_MEAS_PROT_U12,	MEAS_PROT_U12,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"U12",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//U1
	{ID_STRING_MEAS_PROT_U22,	MEAS_PROT_U22,		ID_STRING_MEASTYPE_PROT,	MODEL_S,		2,			"U22",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//U2

	/***三相电流 - 测量量***/
	//======一段母线=======
	{ID_STRING_MEAS_MEAS_UA1,	MEAS_MEAS_Ua1,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Ua1",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UA
	{ID_STRING_MEAS_MEAS_UB1,	MEAS_MEAS_Ub1,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Ub1",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UB
	{ID_STRING_MEAS_MEAS_UC1,	MEAS_MEAS_Uc1,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Uc1",		"V",		0,			MEAS_CHARACTER_U,	FALSE},	//UC
	//====线电压=====
	{ID_STRING_MEAS_MEAS_UAB1,	MEAS_MEAS_Uab1,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Uab1",		"V",		0,			MEAS_CHARACTER_UL,	TRUE},	//UAB
	{ID_STRING_MEAS_MEAS_UBC1,	MEAS_MEAS_Ubc1,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Ubc1",		"V",		0,			MEAS_CHARACTER_UL,	TRUE},	//UBC
	{ID_STRING_MEAS_MEAS_UCA1,	MEAS_MEAS_Uca1,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Uca1",		"V",		0,			MEAS_CHARACTER_UL,	TRUE},	//UCA

	{ID_STRING_MEAS_MEAS_U01,   MEAS_MEAS_U01,      ID_STRING_MEASTYPE_MEAS,    MODEL_S,        2,          "3U01",       "V",        0,         MEAS_CHARACTER_U,   TRUE}, //U0
	//=====二段母线=========
	{ID_STRING_MEAS_MEAS_UA2,   MEAS_MEAS_Ua2,      ID_STRING_MEASTYPE_MEAS,    MODEL_S,        2,          "Ua2",      "V",        0,          MEAS_CHARACTER_U,   FALSE}, //UA1
	{ID_STRING_MEAS_MEAS_UB2,   MEAS_MEAS_Ub2,      ID_STRING_MEASTYPE_MEAS,    MODEL_S,        2,          "Ub2",      "V",        0,          MEAS_CHARACTER_U,   FALSE}, //UA1
	{ID_STRING_MEAS_MEAS_UC2,   MEAS_MEAS_Uc2,      ID_STRING_MEASTYPE_MEAS,    MODEL_S,        2,          "Uc2",      "V",        0,          MEAS_CHARACTER_U,   FALSE},  //Uc1
	//====线电压=====
	{ID_STRING_MEAS_MEAS_UAB2,	MEAS_MEAS_Uab2,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Uab2",		"V",		0,			MEAS_CHARACTER_UL,	TRUE},	//UAB
	{ID_STRING_MEAS_MEAS_UBC2,	MEAS_MEAS_Ubc2,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Ubc2",		"V",		0,			MEAS_CHARACTER_UL,	TRUE},	//UBC
	{ID_STRING_MEAS_MEAS_UCA2,	MEAS_MEAS_Uca2,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Uca2",		"V",		0,			MEAS_CHARACTER_UL,	TRUE},	//UCA

	{ID_STRING_MEAS_MEAS_U02,   MEAS_MEAS_U02,      ID_STRING_MEASTYPE_MEAS,    MODEL_S,        2,          "3U02",       "V",        0,         MEAS_CHARACTER_U,   TRUE}, //U0
	/***其他电流相关***/
	{ID_STRING_MEAS_MEAS_UAV1,	MEAS_MEAS_Uav1,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Uav1",		"V",		0,			MEAS_CHARACTER_U,	FALSE},		//Uav
	{ID_STRING_MEAS_MEAS_UAV2,	MEAS_MEAS_Uav2,		ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"Uav2",		"V",		0,			MEAS_CHARACTER_U,	FALSE},		//Uav

	/***电能***/
#ifdef HAVE_ENERGY
	/***脉冲电镀****/
	{ID_STRING_MEAS_PULSE1_L,	MEAS_PULSE1_L,		ID_STRING_MEASTYPE_PULSE,	MODEL_SP,		2,			"E1",		"KWH",		0,			MEAS_CHARACTER_ELSE,	FALSE},	//PE_L
	{ID_STRING_MEAS_PULSE1_H,	MEAS_PULSE1_H,		ID_STRING_MEASTYPE_PULSE,	MODEL_SP,		2,			"E1",		"KWH",		0,			MEAS_CHARACTER_ELSE,	FALSE},	//PE_L
	{ID_STRING_MEAS_PULSE2_L,	MEAS_PULSE2_L,		ID_STRING_MEASTYPE_PULSE,	MODEL_SP,		2,			"E2",		"KWH",		0,			MEAS_CHARACTER_ELSE,	FALSE},	//PE_L
	{ID_STRING_MEAS_PULSE2_H,	MEAS_PULSE2_H,		ID_STRING_MEASTYPE_PULSE,	MODEL_SP,		2,			"E2",		"KWH",		0,			MEAS_CHARACTER_ELSE,	FALSE},	//PE_L
#endif
	/***角度***/
	{ID_STRING_MEAS_PHS_UA1,		MEAS_PHS_Ua1,		ID_STRING_MEASTYPE_PHASE,	MODEL_S,		1,			"P_Ua1",		"°",		0,			MEAS_CHARACTER_ELSE,	FALSE},		//Phs Ia
	{ID_STRING_MEAS_PHS_UB1,		MEAS_PHS_Ub1,		ID_STRING_MEASTYPE_PHASE,	MODEL_S,		1,			"P_Ub1",		"°",		0,			MEAS_CHARACTER_ELSE,	FALSE},		//Phs Ia
	{ID_STRING_MEAS_PHS_UC1,		MEAS_PHS_Uc1,		ID_STRING_MEASTYPE_PHASE,	MODEL_S,		1,			"P_Uc1",		"°",		0,			MEAS_CHARACTER_ELSE,	FALSE},		//Phs Ia
	{ID_STRING_MEAS_PHS_UA2,		MEAS_PHS_Ua2,		ID_STRING_MEASTYPE_PHASE,	MODEL_S,		1,			"P_Ua2",		"°",		0,			MEAS_CHARACTER_ELSE,	FALSE},		//Phs Ia
	{ID_STRING_MEAS_PHS_UB2,		MEAS_PHS_Ub2,		ID_STRING_MEASTYPE_PHASE,	MODEL_S,		1,			"P_Ub2",		"°",		0,			MEAS_CHARACTER_ELSE,	FALSE},		//Phs Ia
	{ID_STRING_MEAS_PHS_UC2,		MEAS_PHS_Uc2,		ID_STRING_MEASTYPE_PHASE,	MODEL_S,		1,			"P_Uc2",		"°",		0,			MEAS_CHARACTER_ELSE,	FALSE},		//Phs Ia
	
	/***其他***/
	{ID_STRING_MEAS_F,					MEAS_MEAS_F,				ID_STRING_MEASTYPE_MEAS,	MODEL_S,		2,			"F",			"Hz",		0,			MEAS_CHARACTER_ELSE,	TRUE},		//f
//	{ID_STRING_MEAS_THERMRATE,			MEAS_THERMRATE,				ID_STRING_MEASTYPE_PROT,	MODEL_S,		0,			"Therm",		"%",		0,			MEAS_CHARACTER_ELSE,	FALSE},		//f
	/***状态量****/
	{ID_STRING_MEAS_ELSE_LED,			MEAS_ELSE_LED,				ID_STRING_MEASTYPE_STATUS,	MODEL_S,		0,			"LED",			"",			0,			MEAS_CHARACTER_ELSE,	FALSE},		//LED
//	{ID_STRING_MEAS_ELSE_STATUS,		MEAS_ELSE_STATUS,			ID_STRING_MEASTYPE_STATUS,	MODEL_S,		0,			"STA",			"",			0,			MEAS_CHARACTER_ELSE,	FALSE},		//Status
	/***信号量***/
	{ID_STRING_MEAS_ELSE_DI,			MEAS_SIGNAL_DI,				ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"DI",			"",			0,			MEAS_CHARACTER_ELSE,	TRUE},		//DI
	{ID_STRING_MEAS_ELSE_DIEX,			MEAS_SIGNAL_DIEX,			ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"DI_EX",			"",			0,			MEAS_CHARACTER_ELSE,	FALSE},		//DI
	{ID_STRING_MEAS_ELSE_PROT,			MEAS_SIGNAL_PROT,			ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"PROT",			"",			0,			MEAS_CHARACTER_ELSE,	TRUE},		//DI
	{ID_STRING_MEAS_ELSE_PROTEX,		MEAS_SIGNAL_PROTEX,		ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"PROT_EX",		"",			0,			MEAS_CHARACTER_ELSE,	TRUE},		//DI
	{ID_STRING_MEAS_ELSE_SELFCHK,		MEAS_SIGNAL_SELFCHK,		ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"CHK",			"",			0,			MEAS_CHARACTER_ELSE,	TRUE},		//SELFCHK
	{ID_STRING_MEAS_ELSE_SELFCHKEX,	MEAS_SIGNAL_SELFCHKEX,		ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"CHK_EX",		"",			0,			MEAS_CHARACTER_ELSE,	FALSE},		//SELFCHK
	{ID_STRING_MEAS_ELSE_TOTAL,			MEAS_SIGNAL_TOTAL,			ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"CHK",			"",			0,			MEAS_CHARACTER_ELSE,	FALSE},		//total
	{ID_STRING_MEAS_ELSE_DO,			MEAS_SIGNAL_DO,			ID_STRING_MEASTYPE_SIGNAL,	MODEL_S,		0,			"DO",			"",			0,			MEAS_CHARACTER_ELSE,	TRUE}		//DO
};

/*******************************************************************/
// 统计信息定义
/*******************************************************************/
const TMeasureDefine StatisticDefine[NUM_STATISTICS]={
	//定值字符串ID							统计信息ID					类型ID				装置型号小数点	标识	单位		默认值		特性
	{ID_STRING_STATIS_TRIPTIMES,				STATIS_TRIPTIMES,			ID_STRING_STATISTIC,		MODEL_S,		0,			"T",			"Time",			0,			MEAS_CHARACTER_ELSE},
	{ID_STRING_STATIS_CLOSETIMES,				STATIS_CLOSETIMES,			ID_STRING_STATISTIC,		MODEL_S,		0,			"C",			"Time",			0,			MEAS_CHARACTER_ELSE},
	{ID_STRING_STATIS_PROTACTTIMES,			STATIS_PROTACTTIMES,		ID_STRING_STATISTIC,		MODEL_S,		0,			"P",			"Time",			0,			MEAS_CHARACTER_ELSE}
};

/*******************************************************************/
//	10的倍数计算
/*******************************************************************/
const uint32 TenMultiple[]={
	1,
	10,
	100,
	1000,
	10000,
	100000,
	1000000,
	10000000,
	100000000
};

