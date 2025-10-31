///////////////////////////////////////////////////////////////
//	文 件 名 : Resource.h
//	文件功能 : 资源文件
//	作    者 : YWS
//	创建时间 : 2025-08-11 10:40:42
//	项目名称 : 
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
//资源文件
#ifndef _RESOURCE_H
#define _RESOURCE_H

#define ID_STRING_NONE                                  	0   	//无

#define ID_STRING_CONVEYOR_CTRL                         	1   	//传送带控制

#define ID_STRING_MLINE_UOVER_I                         	2   	//一段母线过压

#define ID_STRING_MLINE_ULESS_I                         	3   	//一段PT失压

#define ID_STRING_MLINE_EARTHING_I                      	4   	//一段母线接地

#define ID_STRING_MLINE_PTDX_I                          	5   	//一段PT断线

#define ID_STRING_MLINE_KZHLDX_I                        	6   	//控制回路断线1

#define ID_STRING_MLINE_UOVER_II                        	7   	//二段母线过压

#define ID_STRING_MLINE_ULESS_II                        	8   	//二段PT失压

#define ID_STRING_MLINE_EARTHING_II                     	9   	//二段母线接地

#define ID_STRING_MLINE_PTDX_II                         	10  	//二段PT断线

#define ID_STRING_MLINE_KZHLDX_II                       	11  	//控制回路断线2

#define ID_STRING_UOOVERCUT                             	12  	//零序过压保护

#define ID_STRING_DICUT_I                               	13  	//非电量1保护

#define ID_STRING_DICUT_II                              	14  	//非电量2保护

#define ID_STRING_DICUT_III                             	15  	//非电量3保护

#define ID_STRING_DICUT_IV                              	16  	//非电量4保护

#define ID_STRING_KZCUT                                 	17  	//控制回路断线

#define ID_STRING_PT_PAIR                               	18  	//自动并列

#define ID_STRING_PT_SPLIT                              	19  	//手动解列

#define ID_STRING_PT_SDPAIR                             	20  	//手动并列

#define ID_STRING_ELSE                                  	21  	//参数设置

#define ID_STRING_SETVAL_EXIT                           	22  	//退出

#define ID_STRING_SETVAL_WARNING                        	23  	//投信

#define ID_STRING_SETVAL_TRIP                           	24  	//投跳

#define ID_STRING_SETVAL_DEVOTE                         	25  	//投入

#define ID_STRING_SETVAL_AUTO                           	26  	//自动

#define ID_STRING_SETVAL_MANUAL                         	27  	//手动

#define ID_STRING_CONVEYOR_CTRL_MODE                    	28  	//控制方式

#define ID_STRING_CONVEYOR_PRODUCTION_NUM               	29  	//允许物品数量

#define ID_STRING_ACTMODE                               	30  	//动作方式

#define ID_STRING_I_VALUE                               	31  	//电流定值

#define ID_STRING_V0_VALUE                              	32  	//3U0电压定值

#define ID_STRING_V_VALUE                               	33  	//电压定值

#define ID_STRING_TIME_VALUE                            	34  	//整定时间

#define ID_STRING_PTDX_LOCKON                           	35  	//PTDX闭锁方式

#define ID_STRING_SWITCH1_LOCKON                        	36  	//DI1闭锁方式

#define ID_STRING_RATEDI                                	37  	//额定电流

#define ID_STRING_SWITCHOVERTIME                        	38  	//开关合跳超时

#define ID_STRING_DICONFIG_DI1                          	39  	//开入1

#define ID_STRING_DICONFIG_DI2                          	40  	//开入2

#define ID_STRING_DICONFIG_DI3                          	41  	//开入3

#define ID_STRING_DICONFIG_DI4                          	42  	//开入4

#define ID_STRING_DICONFIG_DI5                          	43  	//开入5

#define ID_STRING_DICONFIG_DI6                          	44  	//开入6

#define ID_STRING_DICONFIG_DI7                          	45  	//开入7

#define ID_STRING_DICONFIG_DI8                          	46  	//开入8

#define ID_STRING_DICONFIG_DI9                          	47  	//开入9

#define ID_STRING_DICONFIG_DI10                         	48  	//开入10

#define ID_STRING_DICONFIG_DI11                         	49  	//开入11

#define ID_STRING_DICONFIG_DI12                         	50  	//开入12

#define ID_STRING_DICONFIG_DI13                         	51  	//开入13

#define ID_STRING_DICONFIG_DI14                         	52  	//开入14

#define ID_STRING_DICONFIG_DI15                         	53  	//开入15

#define ID_STRING_DICONFIG_DI16                         	54  	//开入16

#define ID_STRING_DICONFIG_TRIPPOS1                     	55  	//跳位1节点

#define ID_STRING_DICONFIG_CLOSEPOS1                    	56  	//合位1节点

#define ID_STRING_DICONFIG_TRIPPOS2                     	57  	//跳位2节点

#define ID_STRING_DICONFIG_CLOSEPOS2                    	58  	//合位3节点

#define ID_STRING_DICONFIG_RESET                        	59  	//复归

#define ID_STRING_DICONFIG_YF                           	60  	//远方

#define ID_STRING_DICONFIG_CHECK_IN                     	61  	//入口检测

#define ID_STRING_DICONFIG_CHECK_OUT                    	62  	//出口检测

#define ID_STRING_DICONFIG_CHECK_PRODUTION              	63  	//物品检测

#define ID_STRING_DICONFIG_SCWZ                         	64  	//手车位置

#define ID_STRING_DICONFIG_SC_WORK_POS_I                	65  	//手车工作位置1

#define ID_STRING_DICONFIG_SC_WORK_POS_II               	66  	//手车工作位置2

#define ID_STRING_DICONFIG_SWITCH1                      	67  	//非电量1

#define ID_STRING_DICONFIG_SWITCH2                      	68  	//非电量2

#define ID_STRING_DICONFIG_SWITCH3                      	69  	//非电量3

#define ID_STRING_DICONFIG_SWITCH4                      	70  	//非电量4

#define ID_STRING_DICONFIG_WORK_PT1                     	71  	//1#PT工作位置

#define ID_STRING_DICONFIG_WORK_PT2                     	72  	//2#PT工作位置

#define ID_STRING_DICONFIG_PT_CAN_PAIR                  	73  	//并列允许

#define ID_STRING_DICONFIG_WORK_MLKGWZ                  	74  	//母联开关位置

#define ID_STRING_DICONFIG_BAK                          	75  	//备用开入

#define ID_STRING_DICONFIG_PULSE2                       	76  	//电度脉冲2

#define ID_STRING_DICONFIG_PULSE1                       	77  	//电度脉冲1

#define ID_STRING_DICONFIG_FD_SWITCH_POS                	78  	//分段开关位置

#define ID_STRING_DICONFIG_24V                          	79  	//24V电源监视

#define ID_STRING_UNDEFINED                             	80  	//未定义

#define ID_STRING_DEFAULT                               	81  	//缺省定义

#define ID_STRING_DOCONFIG_PROT_TRIP                    	82  	//保护跳闸

#define ID_STRING_DOCONFIG_REMOTE_TRIP                  	83  	//遥控跳闸

#define ID_STRING_DOCONFIG_REMOTE_CLOSE                 	84  	//遥控合闸

#define ID_STRING_DO_PROT_WARN_SIGNAL                   	85  	//告警信号

#define ID_STRING_DO_FAULT                              	86  	//故障输出

#define ID_STRING_DO_SELFTEST                           	87  	//装置故障

#define ID_STRING_DO_SIGNALTRIP                         	88  	//故障跳闸

#define ID_STRING_DO_SIGNALWARNING                      	89  	//故障告警

#define ID_STRING_DOCONFIG_PROT_ACT_SIGNAL              	90  	//保护动作信号

#define ID_STRING_DOCONFIG_PROT_QD                      	91  	//保护启动

#define ID_STRING_DOCONFIG_BAK                          	92  	//备用开出

#define ID_STRING_DOCONFIG_PT_PAIR1                     	93  	//传送带开关

#define ID_STRING_DOCONFIG_PT_PAIR2                     	94  	//机械臂开关

#define ID_STRING_DOCONFIG_PT_PAIR3                     	95  	//开出3

#define ID_STRING_DOCONFIG_PT_PAIR4                     	96  	//开出4

#define ID_STRING_DOCONFIG_PT_PAIR5                     	97  	//开出5

#define ID_STRING_DOCONFIG_PT_PAIR6                     	98  	//并列口6J

#define ID_STRING_DOCONFIG_PT_PAIR7                     	99  	//并列口7J

#define ID_STRING_DOCONFIG_PT_PAIR8                     	100 	//并列口8J

#define ID_STRING_DOCONFIG_MLINE_I_ULESS                	101 	//一母线失压

#define ID_STRING_DOCONFIG_MLINE_I_EARTHING             	102 	//一母线接地

#define ID_STRING_DOCONFIG_MLINE_I_PTDX                 	103 	//一母线断线

#define ID_STRING_DOCONFIG_MLINE_II_ULESS               	104 	//二母线失压

#define ID_STRING_DOCONFIG_MLINE_II_EARTHING            	105 	//二母线接地

#define ID_STRING_DOCONFIG_MLINE_II_PTDX                	106 	//二母线断线

#define ID_STRING_DOCONFIG_PT_PAIR                      	107 	//PT并列出口

#define ID_STRING_DOCONFIG_MLINE_PROT_TRIP_I            	108 	//一母线跳闸

#define ID_STRING_DOCONFIG_MLINE_PROT_TRIP_II           	109 	//二母线跳闸

#define ID_STRING_DM_MOTORUE                            	110 	//额定电压等级

#define ID_STRING_DM_MOTORUE_100V                       	111 	//100V

#define ID_STRING_DM_MOTORUE_380V                       	112 	//57.7V

#define ID_STRING_DM_MOTORIE                            	113 	//额定电流等级

#define ID_STRING_DM_MOTORIE_1A                         	114 	//1A

#define ID_STRING_DM_MOTORIE_5A                         	115 	//5A

#define ID_STRING_HAVE                                  	116 	//有

#define ID_STRING_HAVENOT                               	117 	//无

#define ID_STRING_DM_MODEL                              	118 	//功能选配

#define ID_STRING_DM_MODEL_P                            	119 	//电能脉冲

#define ID_STRING_DM_MODEL_A                            	120 	//4~20ma输出

#define ID_STRING_DM_DIDOCONFIG                         	121 	//开入开出定义

#define ID_STRING_DM_DIDOCONFIG_DEFAULT                 	122 	//缺省定义

#define ID_STRING_DM_DIDOCONFIG_PREDEFINE               	123 	//预定义

#define ID_STRING_DM_DIDOCONFIG_CUSTOM                  	124 	//自定义

#define ID_STRING_DM_BREAKERPOS                         	125 	//开关位置判断

#define ID_STRING_DM_BREAKERPOS_NONE                    	126 	//不判

#define ID_STRING_DM_BREAKERPOS_BYTRIPPOS               	127 	//跳位判

#define ID_STRING_DM_BREAKERPOS_BYCLOSEPOS              	128 	//合位判

#define ID_STRING_DM_BREAKERPOS_BYBOTHPOS               	129 	//合跳都判

#define ID_STRING_DM_U0MODE                             	130 	//零序电压方式选择

#define ID_STRING_DM_I0MODE                             	131 	//零序电流方式选择

#define ID_STRING_DM_I0MODE_SELF                        	132 	//自产零序

#define ID_STRING_DM_I0MODE_OUT                         	133 	//外接零序

#define ID_STRING_ENABLE                                	134 	//允许

#define ID_STRING_DISABLE                               	135 	//禁止

#define ID_STRING_PASSWORD                              	136 	//用户密码

#define ID_STRING_SC_CT                                 	137 	//CT变比

#define ID_STRING_SC_PT                                 	138 	//PT变比

#define ID_STRING_SC_CT0                                	139 	//零序CT变比

#define ID_STRING_SC_PT0                                	140 	//零序PT变比

#define ID_STRING_SC_CT_ONE                             	141 	//一次侧额定电流

#define ID_STRING_SC_CT_TWO                             	142 	//二次侧额定电流

#define ID_STRING_SC_CT0_ONE                            	143 	//一次侧额定电流

#define ID_STRING_SC_CT0_TWO                            	144 	//二次侧额定电流

#define ID_STRING_SC_PT_ONE                             	145 	//一次侧额定电压

#define ID_STRING_SC_PT_TWO                             	146 	//二次侧额定电压

#define ID_STRING_SC_DIGITALTIME                        	147 	//去抖时间

#define ID_STRING_SC_COMM                               	148 	//通信选择

#define ID_STRING_SC_OUTPUTI1                           	149 	//4~20mA输出

#define ID_STRING_SC_OUTPUTI_MUL1                       	150 	//输出倍数

#define ID_STRING_SC_COMM_485                           	151 	//485

#define ID_STRING_SC_COMM_CAN                           	152 	//CAN

#define ID_STRING_SC_COMMPORT                           	153 	//通讯%d配置

#define ID_STRING_SC_COMM_PROTOCOL                      	154 	//通讯协议

#define ID_STRING_SC_COMM_ADDRESS                       	155 	//通讯地址

#define ID_STRING_SC_COMM_BAUDRATE                      	156 	//波特率

#define ID_STRING_SC_COMM_RCVADDR                       	157 	//目的地址(CAN)

#define ID_STRING_SC_LANGUAGE                           	158 	//语言选择

#define ID_STRING_SC_LANGUAGE_CN                        	159 	//中文

#define ID_STRING_SC_LANGUAGE_EN                        	160 	//English

#define ID_STRING_SC_COMM_PROTOCOL_GY                   	161 	//GY 1.0

#define ID_STRING_SC_COMM_PROTOCOL_MODBUS               	162 	//MODBUS

#define ID_STRING_SC_COMM_BAUDRATE_4800                 	163 	//485 - 4800

#define ID_STRING_SC_COMM_BAUDRATE_9600                 	164 	//485 - 9600

#define ID_STRING_SC_COMM_BAUDRATE_19200                	165 	//485 - 19200

#define ID_STRING_SC_COMM_BAUDRATE_38400                	166 	//485 - 38400

#define ID_STRING_SC_COMM_BAUDRATE_57600                	167 	//485 - 57600

#define ID_STRING_SC_COMM_BAUDRATE_115200               	168 	//485 - 115200

#define ID_STRING_SC_COMM_BAUDRATE_10K                  	169 	//CAN - 10K

#define ID_STRING_SC_COMM_BAUDRATE_20K                  	170 	//CAN - 20K

#define ID_STRING_SC_COMM_BAUDRATE_50K                  	171 	//CAN - 50K

#define ID_STRING_SC_COMM_BAUDRATE_80K                  	172 	//CAN - 80K

#define ID_STRING_SC_COMM_BAUDRATE_100K                 	173 	//CAN - 100K

#define ID_STRING_SC_COMM_BAUDRATE_125K                 	174 	//CAN - 125K

#define ID_STRING_SC_COMM_BAUDRATE_250K                 	175 	//CAN - 250K

#define ID_STRING_SC_COMM_BAUDRATE_500K                 	176 	//CAN - 500K

#define ID_STRING_SC_PULSE1_PERWORD                     	177 	//脉冲1每字脉冲数

#define ID_STRING_SC_PULSE2_PERWORD                     	178 	//脉冲2每字脉冲数

#define ID_STRING_SC_POWER_CAL_METHOD                   	179 	//功率计算方法

#define ID_STRING_SC_POWER_CAL_TWO                      	180 	//两表法

#define ID_STRING_SC_POWER_CAL_THREE                    	181 	//三表法

#define ID_STRING_SC_MAX_ENGEY                          	182 	//电能最大值

#define ID_STRING_UA1                                   	183 	//Ua1

#define ID_STRING_UB1                                   	184 	//Ub1

#define ID_STRING_UC1                                   	185 	//Uc1

#define ID_STRING_U01                                   	186 	//3U01

#define ID_STRING_U02                                   	187 	//3U02

#define ID_STRING_K1                                    	188 	//4~20ma K

#define ID_STRING_B1                                    	189 	//4~20ma B

#define ID_STRING_UAB1                                  	190 	//Uab1

#define ID_STRING_UBC1                                  	191 	//Ubc1

#define ID_STRING_UCA1                                  	192 	//Uca1

#define ID_STRING_UAV1                                  	193 	//Uav1

#define ID_STRING_UAV2                                  	194 	//Uav2

#define ID_STRING_UA2                                   	195 	//Ua2

#define ID_STRING_UB2                                   	196 	//Ub2

#define ID_STRING_UC2                                   	197 	//Uc2

#define ID_STRING_UAB2                                  	198 	//Uab2

#define ID_STRING_UBC2                                  	199 	//Ubc2

#define ID_STRING_UCA2                                  	200 	//Uca2

#define ID_STRING_F                                     	201 	//f

#define ID_STRING_ANGLE                                 	202 	//angle

#define ID_STRING_ABNORMAL_EEPROM                       	203 	//EEPROM

#define ID_STRING_ABNORMAL_RAM                          	204 	//RAM

#define ID_STRING_ABNORMAL_CLOCK                        	205 	//时钟

#define ID_STRING_ABNORMAL_SETTING                      	206 	//定值

#define ID_STRING_ABNORMAL_PROT_PRECISION               	207 	//保护精度系数

#define ID_STRING_ABNORMAL_MEAS_PRECISION               	208 	//测量精度系数

#define ID_STRING_ABNORMAL_SYSCFG                       	209 	//系统设置

#define ID_STRING_ABNORMAL_DBGCFG                       	210 	//工程配置

#define ID_STRING_ABNORMAL_DIDOCONFIG                   	211 	//开入开出定义

#define ID_STRING_ABNORMAL_DO_POWER                     	212 	//24V电源

#define ID_STRING_ABNORMAL_CONNECTION1                  	213 	//控制回路断线1

#define ID_STRING_ABNORMAL_CONNECTION2                  	214 	//控制回路断线2

#define ID_STRING_ABNORMAL_EXECODE                      	215 	//可执行代码

#define ID_STRING_RUN_COOL_STARTUP                      	216 	//冷启动

#define ID_STRING_RUN_RESET_LOCAL                       	217 	//面板复归

#define ID_STRING_RUN_RESET_DI                          	218 	//开入信号复归

#define ID_STRING_RUN_RESET_COMM                        	219 	//通讯复归

#define ID_STRING_RUN_SETTING                           	220 	//修改定值

#define ID_STRING_RUN_EEPROM_INIT                       	221 	//EEPROM1初始化

#define ID_STRING_RUN_INTO_DEBUG                        	222 	//进入调试状态

#define ID_STRING_RUN_OUTOF_DEBUG                       	223 	//退出调试状态

#define ID_STRING_CONTROL_CLOSE_REMOTE                  	224 	//通讯合闸

#define ID_STRING_CONTROL_TRIP_REMOTE                   	225 	//通讯跳闸

#define ID_STRING_CONTROL_TRIPFAIL                      	226 	//跳闸失败

#define ID_STRING_CONTROL_CLOSEFAIL                     	227 	//合闸失败

#define ID_STRING_MOTOR_STARTUP_SUCCESS                 	228 	//电机启动成功

#define ID_STRING_MOTOR_STARTUP_FAILURE                 	229 	//电机启动失败

#define ID_STRING_MOTOR_STOP                            	230 	//电机停机

#define ID_STRING_MEASTYPE_ALL                          	231 	//所有量显示

#define ID_STRING_MEASTYPE_PROT                         	232 	//二次侧值

#define ID_STRING_MEASTYPE_MEAS                         	233 	//一次侧值

#define ID_STRING_MEASTYPE_POWER                        	234 	//电能量

#define ID_STRING_MEASTYPE_PHASE                        	235 	//相角

#define ID_STRING_MEASTYPE_STATUS                       	236 	//状态显示

#define ID_STRING_MEASTYPE_PULSE                        	237 	//电能脉冲

#define ID_STRING_MEASTYPE_SIGNAL                       	238 	//信号量

#define ID_STRING_MEASTYPE_ELSE                         	239 	//其他

#define ID_STRING_MEAS_ELSE_DIEX                        	240 	//信号-扩展开入

#define ID_STRING_MEAS_ELSE_PROT                        	241 	//信号-保护动作

#define ID_STRING_MEAS_ELSE_PROTEX                      	242 	//信号-扩展保护动作

#define ID_STRING_MEAS_ELSE_SELFCHKEX                   	243 	//信号-扩展自检

#define ID_STRING_MEAS_ELSE_TOTAL                       	244 	//信号-总信号

#define ID_STRING_MEAS_PROT_UAB1                        	245 	//Uab1

#define ID_STRING_MEAS_PROT_UBC1                        	246 	//Ubc1

#define ID_STRING_MEAS_PROT_UCA1                        	247 	//Uca1

#define ID_STRING_MEAS_PROT_UA1                         	248 	//Ua1

#define ID_STRING_MEAS_PROT_UB1                         	249 	//Ub1

#define ID_STRING_MEAS_PROT_UC1                         	250 	//Uc1

#define ID_STRING_MEAS_PROT_UAB2                        	251 	//Uab2

#define ID_STRING_MEAS_PROT_UBC2                        	252 	//Ubc2

#define ID_STRING_MEAS_PROT_UCA2                        	253 	//Uca2

#define ID_STRING_MEAS_PROT_UA2                         	254 	//Ua2

#define ID_STRING_MEAS_PROT_UB2                         	255 	//Ub2

#define ID_STRING_MEAS_PROT_UC2                         	256 	//Uc2

#define ID_STRING_MEAS_PROT_U02                         	257 	//3U02

#define ID_STRING_MEAS_PROT_U12                         	258 	//U12

#define ID_STRING_MEAS_PROT_U22                         	259 	//U22

#define ID_STRING_MEAS_PROT_U01                         	260 	//3U01

#define ID_STRING_MEAS_PROT_U11                         	261 	//U11

#define ID_STRING_MEAS_PROT_U21                         	262 	//U21

#define ID_STRING_MEAS_MEAS_UA1                         	263 	//Ua1

#define ID_STRING_MEAS_MEAS_UB1                         	264 	//Ub1

#define ID_STRING_MEAS_MEAS_UC1                         	265 	//Uc1

#define ID_STRING_MEAS_MEAS_UA2                         	266 	//Ua2

#define ID_STRING_MEAS_MEAS_UB2                         	267 	//Ub2

#define ID_STRING_MEAS_MEAS_UC2                         	268 	//Uc2

#define ID_STRING_MEAS_MEAS_UAB1                        	269 	//Uab1

#define ID_STRING_MEAS_MEAS_UBC1                        	270 	//Ubc1

#define ID_STRING_MEAS_MEAS_UCA1                        	271 	//Uca1

#define ID_STRING_MEAS_MEAS_UAB2                        	272 	//Uab2

#define ID_STRING_MEAS_MEAS_UBC2                        	273 	//Ubc2

#define ID_STRING_MEAS_MEAS_UCA2                        	274 	//Uca2

#define ID_STRING_MEAS_MEAS_U01                         	275 	//3U01

#define ID_STRING_MEAS_MEAS_U02                         	276 	//3U02

#define ID_STRING_MEAS_MEAS_U1                          	277 	//U1

#define ID_STRING_MEAS_MEAS_U2                          	278 	//U2

#define ID_STRING_MEAS_PE                               	279 	//有功电能

#define ID_STRING_MEAS_QE                               	280 	//无功电能

#define ID_STRING_MEAS_PE_L                             	281 	//电能-有功电能

#define ID_STRING_MEAS_PE_H                             	282 	//电能-有功电能高位

#define ID_STRING_MEAS_QE_L                             	283 	//电能-无功电能

#define ID_STRING_MEAS_QE_H                             	284 	//电能-无功电能高位

#define ID_STRING_MEAS_PULSE1                           	285 	//脉冲电度1

#define ID_STRING_MEAS_PULSE2                           	286 	//脉冲电度2

#define ID_STRING_MEAS_PULSE1_L                         	287 	//脉冲-脉冲电度1

#define ID_STRING_MEAS_PULSE1_H                         	288 	//脉冲-脉冲电度1高位

#define ID_STRING_MEAS_PULSE2_L                         	289 	//脉冲-脉冲电度2

#define ID_STRING_MEAS_PULSE2_H                         	290 	//脉冲-脉冲电度2高位

#define ID_STRING_MEAS_MEAS_UAV1                        	291 	//Uav1

#define ID_STRING_MEAS_MEAS_UAV2                        	292 	//Uav2

#define ID_STRING_MEAS_PHS_UA1                          	293 	//P_Ua1

#define ID_STRING_MEAS_PHS_UB1                          	294 	//P_Ub1

#define ID_STRING_MEAS_PHS_UC1                          	295 	//P_Uc1

#define ID_STRING_MEAS_PHS_UA2                          	296 	//P_Ua2

#define ID_STRING_MEAS_PHS_UB2                          	297 	//P_Ub2

#define ID_STRING_MEAS_PHS_UC2                          	298 	//P_Uc2

#define ID_STRING_MEAS_F                                	299 	//f

#define ID_STRING_MEAS_ELSE_DI                          	300 	//信号-开入

#define ID_STRING_MEAS_ELSE_DO                          	301 	//信号-开出

#define ID_STRING_MEAS_ELSE_SELFCHK                     	302 	//状态-自检

#define ID_STRING_MEAS_ELSE_LED                         	303 	//状态-灯

#define ID_STRING_MEAS_ELSE_STATUS                      	304 	//状态-运行状态

#define ID_STRING_STATISTIC                             	305 	//统计信息

#define ID_STRING_STATIS_MOTORRUNDAY                    	306 	//运行时间（天）

#define ID_STRING_STATIS_MOTORRUNHOUR                   	307 	//运行时间（小时）

#define ID_STRING_STATIS_TRIPTIMES                      	308 	//跳闸次数

#define ID_STRING_STATIS_CLOSETIMES                     	309 	//合闸次数

#define ID_STRING_STATIS_MOTORSTARTUPTIMES              	310 	//电机起机次数

#define ID_STRING_STATIS_PROTACTTIMES                   	311 	//保护动作次数

#define ID_STRING_CONTROL                               	312 	//控制显示

#define ID_STRING_STATUS                                	313 	//采样值显示

#define ID_STRING_REPORT                                	314 	//报告显示

#define ID_STRING_PRTSET                                	315 	//定值设置

#define ID_STRING_REPORTCLR                             	316 	//清除报告

#define ID_STRING_SYSINFO                               	317 	//装置信息

#define ID_STRING_SYSSET                                	318 	//装置设置

#define ID_STRING_DEVICEMODEL                           	319 	//工程选配

#define ID_STRING_DEBUG                                 	320 	//装置调试

#define ID_STRING_OTHER                                 	321 	//其他设置

#define ID_STRING_STA_MEAS                              	322 	//采样值显示

#define ID_STRING_STA_LOOP                              	323 	//循环显示

#define ID_STRING_REPORT_CURRENT_ABL                    	324 	//当前异常

#define ID_STRING_REPORT_ACT                            	325 	//动作报告

#define ID_STRING_REPORT_ABNORMAL                       	326 	//异常报告

#define ID_STRING_REPORT_DISOE                          	327 	//开入报告

#define ID_STRING_REPORT_RUN                            	328 	//运行报告

#define ID_STRING_REPORT_CTRLSOE                        	329 	//控制报告

#define ID_STRING_REPORT_STAT                           	330 	//统计报告

#define ID_STRING_REPORT_STARTUP                        	331 	//启动报告

#define ID_STRING_REPCLR_ALL                            	332 	//清除所有报告

#define ID_STRING_REPCLR_ACT                            	333 	//清除动作报告

#define ID_STRING_REPCLR_DISOE                          	334 	//清除开入报告

#define ID_STRING_REPCLR_ABNORMAL                       	335 	//清除异常报告

#define ID_STRING_REPCLR_RUN                            	336 	//清除运行报告

#define ID_STRING_REPCLR_CTRLSOE                        	337 	//清除控制报告

#define ID_STRING1_REPCLR_STARTUP                       	338 	//清除启动报告

#define ID_STRING_REPCLR_TRIP                           	339 	//清分合闸次数

#define ID_STRING_REPCLR_RUNTIME                        	340 	//清运行时间

#define ID_STRING_SYSSET_PWVALUE                        	341 	//用户密码

#define ID_STRING_SYSSET_DITIMER                        	342 	//去抖时间

#define ID_STRING_SYSSET_AO                             	343 	//4～20mA输出

#define ID_STRING_SYSSET_DBG                            	344 	//调试口设置

#define ID_STRING_SYSSET_NET1                           	345 	//通讯1设置

#define ID_STRING_SYSSET_NET2                           	346 	//通讯2设置

#define ID_STRING_AO_1                                  	347 	//4～20mA输出

#define ID_STRING_AO_K1                                 	348 	//4～20mA输出倍数

#define ID_STRING_SYSSET_EXTERN_PULSE                   	349 	//外部脉冲设置

#define ID_STRING_SYSSET_LED                            	350 	//LED对应开入

#define ID_STRING_SYSSET_SCREENSAVE                     	351 	//屏保时间

#define ID_STRING_CLOCK                                 	352 	//时钟设置

#define ID_STRING_SYSSET_LANG                           	353 	//语言选择

#define ID_STRING_DEVICEMODEL_PROTPRECIS                	354 	//保护精度系数

#define ID_STRING_DEVICEMODEL_MEASPRECIS                	355 	//测量精度系数

#define ID_STRING_DEVICEMODEL_MODEL                     	356 	//工程配置

#define ID_STRING_DEVICEMODEL_DI                        	357 	//开入预定义

#define ID_STRING_DEVICEMODEL_DO                        	358 	//开出预定义

#define ID_STRING_INIT_EEPROM                           	359 	//恢复出厂设置

#define ID_STRING_REPORT_TRACE                          	360 	//调试信息

#define ID_STRING_ENERGY                                	361 	//电能设置

#define ID_STRING_STAT                                  	362 	//统计信息设置

#define ID_STRING_SCREEN                                	363 	//界面设置

#define ID_STRING_GENSOE                                	364 	//生成SOE

#define ID_STRING_DO_CHECK                              	365 	//开出检验

#define ID_STRING_DI_CHECK                              	366 	//开入检验

#define ID_STRING_AO_CHECK                              	367 	//4～20mA输出

#define ID_STRING_MAIN_VERSION                          	368 	//马达控制器版本

#define ID_STRING_DISP_VERSION                          	369 	//显示操作模块版本

#define ID_STRING_YEAR                                  	370 	//年

#define ID_STRING_MONTH                                 	371 	//月

#define ID_STRING_DAY                                   	372 	//日

#define ID_STRING_HOUR                                  	373 	//时

#define ID_STRING_MIN                                   	374 	//分

#define ID_STRING_SEC                                   	375 	//秒

#define ID_STRING_COMMFLT                               	376 	//通讯故障

#define ID_STRING_CHECK_LINE                            	377 	//检查连线

#define ID_STRING_STATUS_STOP                           	378 	//停车

#define ID_STRING_STATUS_START                          	379 	//启动

#define ID_STRING_STATUS_RUN                            	380 	//运行

#define ID_STRING_DEVICE_TYPE_GY                        	381 	//GY-862B

#define ID_STRING_DEVICE_TYPE_RT900V2Y90                	382 	//RT900V2-Y90

#define ID_STRING_DEVICE_TYPE_ACX6300K04                	383 	//ACX6300K04

#define ID_STRING_DEVICE_TYPE_PCK383                    	384 	//PCK-383 

#define ID_STRING_DEVICE_TYPE_EXY1000                   	385 	//EXY-1000

#define ID_STRING_DEVICE_TYPE_SAFE9361A                 	386 	//SAFE9361A

#define ID_STRING_DEVICE_TYPE_MCDB7WB862B               	387 	//WB-862B

#define ID_STRING_DEVICE_TYPE_RT900V2H60                	388 	//RT900V2-H60 

#define ID_STRING_SYSTEM_NAME_RT900V2H60                	389 	//RT900V2-H60 

#define ID_STRING_SYSTEM_NAME_MCDB7WB862B               	390 	//WB-862B PT并列

#define ID_STRING_SYSTEM_NAME_SAFE9361A                 	391 	//SAFE9361A PT并列

#define ID_STRING_SYSTEM_NAME_PCK383                    	392 	//PCK-383 PT并列

#define ID_STRING_SYSTEM_NAME_GY                        	393 	//=苏工云枢=

#define ID_STRING_SYSTEM_NAME_RT900V2Y90                	394 	//RT900V2-Y90 

#define ID_STRING_SYSTEM_NAME_EXY1000                   	395 	//EXY-1000PT并列

#define ID_STRING_SYSTEM_NAME_ACX6300K04                	396 	//ACX6300K04

#define ID_STRING_DEVICE_NAME                           	397 	//软件版本：

#define ID_STRING_NOREPORT                              	398 	//无报告

#define ID_STRING_ACT_RESULT_SUCCESS                    	399 	//跳闸成功

#define ID_STRING_ACT_RESULT_CLOSE_SUCCESS              	400 	//重合闸成功

#define ID_STRING_ACT_RESULT_TRIPFAIL                   	401 	//继电器拒跳

#define ID_STRING_ACT_RESULT_CLOSEFAIL                  	402 	//继电器拒合

#define ID_STRING_ACT_RESULT_WARNING                    	403 	//告警

#define ID_STRING_ACT_RESULT_FAIL                       	404 	//失败

#define ID_STRING_ACT_RESULT_PT_PAIR                    	405 	//PT并列

#define ID_STRING_UNITS                                 	406 	//Ω°

#define ID_STRING_COMPILETIME                           	407 	//编译时间

#define ID_STRING_LOADTIME                              	408 	//加载时间

#define ID_STRING_STARTING_TIME                         	409 	//启动用时

#define ID_STRING_STARTING_MAXI                         	410 	//启动最大电流

#define ID_STRING_STARTING_TIMES                        	411 	//启动次数

#define ID_STRING_STATIS_MOTORRUNTIME                   	412 	//运行时间

#define ID_STRING_COMM_MONITOR                          	413 	//通讯端口监视

#define ID_STRING_COMM_NET1                             	414 	//NET1统计数据

#define ID_STRING_COMM_NET2                             	415 	//NET2统计数据

#define ID_STRING_COMM_PULSE                            	416 	//脉冲统计数据

#define ID_STRING_DEVICEDEBUG_PRECISION_AUTO            	417 	//精度系数自动

#define ID_STRING_DEVICEDEBUG_MEASPRECIS_AUTO           	418 	//测量精度系数

#define ID_STRING_DEVICEDEBUG_PROTPRECIS_AUTO           	419 	//保护精度系数

#define ID_STRING_DEVICEDEBUG_COMMMONITOR               	420 	//通讯端口监视

#define ID_STRING_DO1                                   	421 	//开出1

#define ID_STRING_DO2                                   	422 	//开出2

#define ID_STRING_DO3                                   	423 	//开出3

#define ID_STRING_DO4                                   	424 	//开出4

#define ID_STRING_OPEN                                  	425 	//分

#define ID_STRING_CLOSE                                 	426 	//合

#define ID_STRING_OPERATING                             	427 	//操作中...

#define ID_STRING_OPERATION_SUCCESS                     	428 	//操作成功

#define ID_STRING_OPERATION_FAILURE                     	429 	//操作失败

#define ID_STRING_OPERATION_CONFIRM                     	430 	//操作确认

#define ID_STRING_RESET_CONFIRM                         	431 	//确认复归？

#define ID_STRING_RESTART_CONFIRM                       	432 	//确认重启动？

#define ID_STRING_NOMEAS                                	433 	//无测量显示！

#define ID_STRING_TRACE_ERROR                           	434 	//ERR

#define ID_STRING_TRACE_WARNING                         	435 	//WAN

#define ID_STRING_TRACE_INFO                            	436 	//INF

#define ID_STRING_TRACE_NONE                            	437 	// 

#define ID_STRING_NEW_PW                                	438 	//新密码

#define ID_STRING_ERR_OVERRANGE                         	439 	//数值越界

#define ID_STRING_CONFIRM                               	440 	//确认修改？

#define ID_STRING_ERR_TIME                              	441 	//时钟信息错误

#define ID_STRING_ERR_PASSWORD                          	442 	//密码错误！

#define ID_STRING_DO_ON2OFF                             	443 	//合 -> 分

#define ID_STRING_DO_OFF2ON                             	444 	//分 -> 合

#define ID_STRING_NO_ABNORMAL                           	445 	//没有异常

#define ID_STRING_CLOCKTIME                             	446 	//当前时间

#define ID_STRING_PTDX                                  	447 	//PT断线

#define ID_STRING_SETVAL_CLOSE                          	448 	//投合

#define ID_STRING_SETVAL_BH2                            	449 	//两表法

#define ID_STRING_SETVAL_BH3                            	450 	//三表法

#define ID_STRING_CT_MODE                               	451 	//CT接线方式选择

#define ID_STRING_PT_YY                                 	452 	//PT－YY接线

#define ID_STRING_PT_VV                                 	453 	//PT－VV接线

#define ID_STRING_PT_MODE                               	454 	//PT接线方式选择


#ifdef _DISP_CPU		//如果是显示操作模块

//字符串资源
typedef struct
{
/**中文**/
#ifdef _ZILIB
	const uint16 * cn;
#else
	const char * cn;
#endif
	uint16 cnlen;
/**英文**/
	const char * en;
	uint16 enlen;
}TStringResource;

extern const TStringResource StringRes[];

extern const uint16 NUM_STRINGRESOURCE ;

#endif	//_DISP_CPU

#endif	//_RESOURCE_H
