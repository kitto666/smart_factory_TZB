///////////////////////////////////////////////////////////////
//	文 件 名 : CtrlLogic.h
//	文件功能 : 控制逻辑处理部分
//	作    者 : yws
//	创建时间 : 2015年10月04日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//   2015-10-04: YWS, 将控制开关独立了，1个开关定义1个宏，2个开关定义2个宏
///////////////////////////////////////////////////////////////
#ifndef _CONTROL_LOGIC
#define _CONTROL_LOGIC

#ifdef CONTROL_OBJECT_TWO
//检查控制命令是否允许执行
uint16 CheckControlCommand2(uint8 nCommand);
//通讯控制指令，返回指令是否合法，但是操作成功与否不知道
uint16 ControlProc_ByComm2(uint8 nCommand, uint8 nType);
#endif

#ifdef CONTROL_OBJECT_THREE
uint16 CheckControlCOmmand3(uint8 nCommand);
uint16 ControlProc_ByComm3(uint8 nCommand, uint8 nType);
#endif

#ifdef CONTROL_OBJECT_ONE
uint16 CheckControlCommand1(uint8 nCommand);
uint16 ControlProc_ByComm1(uint8 nCommand, uint8 nType);
#endif

//返回值的定义
enum{
	CTRLCMD_CHECK_OK			=0,		//命令允许
	CTRLCMD_CHECK_CONTROLMODE,			//保护模式下不允许控制命令，直接启动模式下不允许启动B命令
	CTRLCMD_CHECK_ALREADYSTOP,			//已经在停车状态，不再允许该命令
	CTRLCMD_CHECK_ALREADYRUN,			//电机已经在运行状态，不允许启动A或启动B
	CTRLCMD_CHECK_PROT,					//有保护动作了，不能启动电机
	CTRLCMD_CHECK_HAVEOPERA,			//当前正在执行指令
	CTRLCMD_CHECK_NO_CLOSE,             //没有合闸功能
	CTRLCMD_CHECK_NO_TRIP              //没有跳闸功能
};


void Initial_CtrlLogic(void);

void ControlProc_InMainCycle(void);

void Clear_Production_Num(void);


#endif

