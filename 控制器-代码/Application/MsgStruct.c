///////////////////////////////////////////////////////////////
//	文 件 名 : MsgStruct.c
//	文件功能 : 通讯数据结构定义
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////

#include "LmcInc.h"
#include "MsgStruct.h"
#include <string.h>
#include "GY10.h"
#include "Modbus.h"
#include "board.h"


///////////////////////////////////////////////////////////////
//	函 数 名 : ALL_COM_Send
//	函数功能 : 通讯发送数据接口
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : TBuffBase * pBuff
///////////////////////////////////////////////////////////////
void ALL_COM_Send(TBuffBase * pBuff)
{
	
	pBuff->TxTimer=0;
	
	if(pBuff->bSend && pBuff->enable && pBuff->TxCount<pBuff->TxLen)
	{
		if(pBuff->comm==COMM_485)
		{
			//485每次肯定只发一个
			/*yws@2015-10-06: 因为使用DMA发送数据，所以一次就发送全部数据 --------*/
			if(pBuff->port==COMM_PORT_NET1)
			{
				if(pBuff->TxCount==0)
				{
					DebugParamPlus(DBGP_NET1_SENTPACKAGE);
				}
				
				DebugParamAdd(DBGP_NET1_SENTBYTE, pBuff->TxLen);
			}

			pBuff->TxCount+=pBuff->P_CommSend(&pBuff->TxBuff[pBuff->TxCount], pBuff->TxLen-pBuff->TxCount);
            /*yws@2015-10-06: 一次通过DMA发送全部数据 --------------------------*/
//			pBuff->TxCount =pBuff->P_CommSend(pBuff->TxBuff, pBuff->TxLen);  
		}

	}
	else
	{
		pBuff->bSend=FALSE;
		
// 		/*
// 			将关闭发送，开接受放到主循环函数中处理，因为如果在中断中就把发送关闭会造成
// 			485通讯时最后一个字节不能正常传送
// 		*/
// 
// //		pBuff->bAllSent=1;
		//关发送，开接受
		pBuff->P_RxEnable();
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetBaudRate
//	函数功能 : 根据不同的通讯模式，或者各现场总线下的实际波特率选择
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16
//	参数说明 : uint16 nCfgValue,
//				 uint16 nComm
///////////////////////////////////////////////////////////////
static uint32 GetBaudRate(uint16 nCfgValue, uint16 nComm)
{
	switch(nComm) {
	case COMM_485:
		{
			//配置给485的波特率
			if((nCfgValue & 0xF000)==0)
			{
				//计算实际波特率
				return (4800UL*(nCfgValue & 0x0FFF));
			}
			else
			{
				return 9600;		//默认波特率为9600
			}
		}
		break;
	}

	return 0;
}

void comm_Create(TComm * pComm, uint16 port)
{
	TBuffBase * pBuffBase=&pComm->MsgBuff.BuffBase;
//	TBuffGY * pBuffGy=&pComm->MsgBuff.BuffGY;
//	TBuffModbus * pBuffModbus=&pComm->MsgBuff.BuffModbus;
//	uint16 nBaudRate;

	
	memset((uint8*)pComm, 0, sizeof(TComm));

	//根据EEPROM中端口的定义，重新初始化
	switch(port) {
	case COMM_PORT_NET1:
		{
			pBuffBase->port=port;				//通讯端口
			pBuffBase->comm=GetDeviceModelValue(ID_DEVICEMODEL_COMM);
			pBuffBase->protocol=GetSysCfgValue(ID_SYS_COMM1_PROTOCOL);
			pBuffBase->address=GetSysCfgValue(ID_SYS_COMM1_ADDRESS);
			if(pBuffBase->comm == COMM_NONE || pBuffBase->protocol==PROTOCOL_NONE)
			{
				pBuffBase->enable=FALSE;
			}
			else
			{
				pBuffBase->enable=TRUE;
			}
			
			pBuffBase->canRcvAddr=0;	//主机地址始终为0

			//通讯硬件接口设置
			switch(pBuffBase->comm) {
			case COMM_485:
				pBuffBase->P_RxEnable=NET485A_RxEnable;
				pBuffBase->P_TxEnable=NET485A_TxEnable;
				pBuffBase->P_IsTxEnable=NET485A_IsTx;
				pBuffBase->P_PortReset=NULL; //NET485A_Reset;
				pBuffBase->P_CommSend=NET485A_Send;
				
				/*485关发送延时判断*/
//				nBaudRate=GetSysCfgValue(ID_SYS_COMM1_BAUDRATE);	
				break;
			}

		}
		break;
	default:
		L_ASSERT(FALSE);
	}
	
	//如果通讯口可用
	if(pBuffBase->enable)
	{
		/**** 初始化函数指针 以及规约相关数据 ****/
		switch(pBuffBase->protocol) {
		case PROTOCOL_GY:
			//数据
			pComm->MsgBuff.BuffGY.gyRxpData=&pComm->MsgBuff.BuffGY.RxBuff[10];	//GY规约第10字节为数据区
			pComm->MsgBuff.BuffGY.gyTxpData=&pComm->MsgBuff.BuffGY.TxBuff[10];	//GY规约第10字节为数据区
			//函数
			pComm->OnRecieve=(TOnRecieveFunc)GY_OnRecieve;
			pComm->Send=ALL_COM_Send;
			pComm->ProcInMainCycle=(TProcInMainCycle)GY_ProcInMainCycle;
			break;
		case PROTOCOL_MODBUS:
			//函数
			pComm->OnRecieve=(TOnRecieveFunc)Modbus_OnRecieve;
			pComm->Send=ALL_COM_Send;
			pComm->ProcInMainCycle=(TProcInMainCycle)Modbus_ProcInMainCycle;
			pComm->MsgBuff.BuffModbus.modbusBaudRate = GetBaudRate(GetSysCfgValue(ID_SYS_COMM1_BAUDRATE), COMM_485);
			break;
		}
	}
}
//通讯端口1初始化
void comm_net1_Initial(void)
{
	TComm * pComm=&Comm;

	//重新初始化NET1 PORT
	comm_Create(pComm, COMM_PORT_NET1);

	//如果该通道允许
	if(pComm->MsgBuff.BuffBase.enable)
	{
		switch(pComm->MsgBuff.BuffBase.comm) {
		case COMM_485:
			{
				//重新初始化硬件
				if(!hd_NET485A_Init(GetBaudRate(GetSysCfgValue(ID_SYS_COMM1_BAUDRATE), COMM_485)))
				{
					L_TRACE("NETA 485 Init Fail");
					pComm->MsgBuff.BuffBase.enable=FALSE;
					return;
				}
				//允许中断
//				NET485A_IntEnable();
				//使能接受
				NET485A_RxEnable();
			}
			break;
		}
	}
}


//通讯初始化
void comm_Initial(void)
{
	comm_net1_Initial();

	//初始化对时时钟
	InitSoftTimer(ADJUST_TIMER, ADJUST_TIMER_COUNT);
	
}


///////////////////////////////////////////////////////////////
//	函 数 名 : comm_Proc_InMsInt
//	函数功能 : 通讯在毫秒中断中的任务
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void comm_Proc_InMsInt(void)
{
    Comm.MsgBuff.BuffBase.RxTimer++;
    Comm.MsgBuff.BuffBase.TxTimer++;
    Comm.MsgBuff.BuffBase.OpTimer++;
    Comm.MsgBuff.BuffBase.ExTimer++;
}

void comm_Proc_InMainCycle(void)
{
	/*** 现场总线通讯超时判断 ***/
	//A网判别
	if(Comm.MsgBuff.BuffBase.bNew)
	{
		//A网有新报文，通讯正常
		InitSoftTimer(NET_OVERTIME_TIMER_A, NET_BUS_OVERTIME);
		Comm.MsgBuff.BuffBase.bIsOK=TRUE;
	}
	else if(GetSoftTimerStatus(NET_OVERTIME_TIMER_A)==TIMER_FLAG_TRIGGER)
	{
		//通讯超时
		CloseSoftTimer(NET_OVERTIME_TIMER_A);
		Comm.MsgBuff.BuffBase.bIsOK=FALSE;	//置通讯异常标志
	}


    if(Comm.MsgBuff.BuffBase.enable && Comm.ProcInMainCycle!=NULL)
    {
        Comm.ProcInMainCycle(&Comm.MsgBuff.BuffBase);
    }

}

//Net1接受到数据
void NetAPort_OnRecieve(void * pData, uint16 uLen)
{
	TComm * pComm=&Comm;
	if(pComm->MsgBuff.BuffBase.enable)	
	{
		pComm->OnRecieve(&pComm->MsgBuff.BuffBase, pData, uLen);
	}

	DebugParamAdd(DBGP_NET1_RCVBYTE, uLen);
}

//Net1发送数据
void NetAPort_OnSend(void)
{
	TComm * pComm=&Comm;
	if(pComm->MsgBuff.BuffBase.enable)	
	{
		pComm->Send(&pComm->MsgBuff.BuffBase);
	}
}



