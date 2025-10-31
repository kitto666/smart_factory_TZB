///////////////////////////////////////////////////////////////
//	文 件 名 : MsgStruct.h
//	文件功能 : 通讯数据结构定义
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _MSG_STRUCT_H
#define _MSG_STRUCT_H

#include "GYDefine.h"
#include "ModbusDefine.h"

//GY通讯标志
enum{
	GY_FLAG_MODIFYSETTING		=1,			//修改定制标志
	GY_FLAG_MODIFYSYSCFG		=2,			//修改系统设置标识
	GY_FLAG_MODIFYDI			=3,			//修改DI标志
	GY_FLAG_MODIFYDO			=4,			//修改DO标志
	GY_FLAG_MODIFYDBGCFG		=5,			//修改工程配置
	GY_FLAG_CONTROL				=6,			//遥控
	GY_FLAG_SOE					=7,			//传送SOE
	GY_FLAG_BOLB				=8,			//正在传送大数据
	GY_FLAG_HARDCONFIG			=9			//正在传送硬件配置信息
};

#define NUM_TX_BUFF	256			//定义发送缓冲区大小
#define NUM_RX_BUFF	256			//定义接受缓冲区大小
#define NUM_BOLB_PER_LEN (NUM_TX_BUFF-32)	//定义大数据传送时一次能发送的最大数据字节数

#define RX_OVERTIME	1000			//1000		接受1S超时
#define TX_OVERTIME 1000			//1000      发送1S超时
#define RX_RESETTIME	20000			//		接受复位20S超时


#define OPERATOR_OVERTIME 60000		//60S 定义操作超时
#define NET_BUS_OVERTIME (1*60*1000)	//检测通讯总线是否成功的超时时间, 1分钟
// #define ENERGY_OVERTIME	60000		//电能传送时间间隔  1分钟

#define ENERGY_OVERTIME	300000		//电能传送时间间隔  1分钟


/*定义是否在NET1和NET2的GY规约上与调试口保持一致*/
//#define NET_GY		//定义NET_GY表示与调试口规约一致

/**  在TBuff中定义 **/
//允许发送中断
typedef void (*TRxEnableFunc)(void);

//允许接受中断
typedef void (*TTxEnableFunc)(void);

//当前是发送还是接受中断 返回TRUE - 发送态
typedef uint8 (*TIsTxEnableFunc)(void);

// 通讯端口复位
typedef void (*TPortResetFunc)(void);

//发送数据的函数
// uint8 * pData 要发送的数据 
// uint16 nLen 要发送数据的长度
// 返回，实际发送出去的数据长度
typedef uint16 (*TCommSend)(uint8 * pData, uint16 nLen);


///////////////////////////////////////////////////////////////
//	结构体名 : TBinarySend
//	描    述 : 用于存储当前正在传送的大数据结构
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	备    注 : 
///////////////////////////////////////////////////////////////
typedef struct{
	uint8 * pFirst;			//指向要传送数据的头指针
	uint16 nDataLen;		//需要传送的数据总长度
	uint16 nPackageCount;	//总包数
	uint16 nCurrentIndex;	//当前是第几包(1,2,3...)
}TBolb;

//定义BOLB报文传送时返回确认代码 C70报文
enum{
	BOLB_FLAG_CODE_OK			=1,					//传送成功，请求下一包
	BOLB_FLAG_CODE_RESEND		=2,					//要求重发数据包
	BOLB_FLAG_CODE_CANCEL		=3					//取消传送
};

///////////////////////////////////////////////////////////////
//	结构体名 : TBuffBase
//	描    述 : 通讯数据结构组织的基类，其他通讯结构都是派生之他的
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	备    注 : 
///////////////////////////////////////////////////////////////
typedef struct  {
	uint16 enable;
	uint16 port;		//通讯端口	dbg/net1/net2
	uint16 comm;		//现场总线	485/CAN
	uint16 protocol;	//通讯协议	gy/modbus
	uint16 address;		//通讯地址	0~255
	
	/*通讯正常*/
	uint8  bIsOK;		//TRUE:通讯正常/通讯异常

	/**接受**/
	uint8 RxBuff[NUM_RX_BUFF];		//接受缓冲区
	uint16 RxLen;					//接受长度
	uint16 RxCount;					//接受计数
	
	/**发送**/
	uint8 TxBuff[NUM_TX_BUFF];		//发送缓冲区
	uint16 TxLen;					//发送长度
	uint16 TxCount;					//发送计数
	
	/**是否有新报文未处理标志**/
	uint8 bNew;						//TRUE: 有新的一包数据需要处理
	/**是否有数据正在发送标志**/
	uint8 bSend;					//TRUE: 发送数据
	
	/* 延时关发送开接受 */
//	uint8 bAllSent;					// TRUE : 全部发送完成
//	uint8 nRxEnableDelay;			// 延时计数（几个循环后关闭）

	volatile uint32 RxTimer;					//接受时间计数器
	volatile uint32 TxTimer;					//发送超时计数器
	volatile uint32 OpTimer;					//操作超时计时器
	volatile uint32 ExTimer ;					//扩展计时器，用于某些特殊功能
	
	/** CAN通讯需要用到的一些量 **/
	uint16 canRcvAddr;					//CAN报文发送目的地址（主机地址）
	uint16 canSerial;					//报文序列号
	uint16 canFrameTotal;				//一包数据的帧数

	/** 通讯硬件接口函数 **/
	TRxEnableFunc P_RxEnable;
	TTxEnableFunc P_TxEnable;
	TIsTxEnableFunc P_IsTxEnable;
	TPortResetFunc  P_PortReset;
	TCommSend P_CommSend;
	

}TBuffBase;//通讯缓冲区数据结构基类

typedef struct{
/***************派生之TBuffBase部分，不可修改之************/
	uint16 enable;
	uint16 port;		//通讯端口	dbg/net1/net2
	uint16 comm;		//现场总线	485/CAN
	uint16 protocol;	//通讯协议	gy/modbus
	uint16 address;		//通讯地址	0~255
	
	/*通讯正常*/
	uint8  bIsOK;		//TRUE:通讯正常/通讯异常
	
	/**接受**/
	uint8 RxBuff[NUM_RX_BUFF];		//接受缓冲区
	uint16 RxLen;					//接受长度
	uint16 RxCount;					//接受计数
	
	/**发送**/
	uint8 TxBuff[NUM_TX_BUFF];		//发送缓冲区
	uint16 TxLen;					//发送长度
	uint16 TxCount;					//发送计数
	
	/**是否有新报文未处理标志**/
	uint8 bNew;						//TRUE: 有新的一包数据需要处理
	/**是否有数据正在发送标志**/
	uint8 bSend;					//TRUE: 发送数据

	/* 延时关发送开接受 */
//	uint8 bAllSent;					// TRUE : 全部发送完成
//	uint8 nRxEnableDelay;			// 延时计数（几个循环后关闭）

	volatile uint32 RxTimer;					//接受时间计数器
	volatile uint32 TxTimer;					//发送超时计数器
	volatile uint32 OpTimer;					//操作超时计时器
	volatile uint32 ExTimer;					//扩展计时器，用于某些特殊功能
	
	/** CAN通讯需要用到的一些量 **/
	uint16 canRcvAddr;					//CAN报文发送目的地址（主机地址）
	uint16 canSerial;					//报文序列号
	uint16 canFrameTotal;				//一包数据的帧数

	/** 通讯硬件接口函数 **/
	TRxEnableFunc P_RxEnable;
	TTxEnableFunc P_TxEnable;
	TIsTxEnableFunc P_IsTxEnable;
	TPortResetFunc  P_PortReset;
	TCommSend P_CommSend;

/*********************************************************/
	/****GY规约私有变量****/
	//接受
	uint16 gyRxSum;					//GY 校验和
	uint8  gyRxCode;					//下行特征码
	uint16 gyRxDataLen;				//接受报文数据区长度
	uint8 * gyRxpData;					//指向接受报文数据区的第一个字节
	//发送
	uint8 gyTxCode;					//上行特征码
	uint16 gyTxDataLen;				//发送报文数据区长度
	uint8 * gyTxpData;					//指向发送数据区的第一个字节
	uint8 gyFlag;						//当前状态标志 （修改定值、修改设置...）
	//大数据传送 BOLB
	TBolb gyBolb;
}TBuffGY;

typedef struct{
/***************派生之TBuffBase部分，不可修改之************/
	uint16 enable;
	uint16 port;		//通讯端口	dbg/net1/net2
	uint16 comm;		//现场总线	485/CAN
	uint16 protocol;	//通讯协议	gy/modbus
	uint16 address;		//通讯地址	0~255
	
	/*通讯正常*/
	uint8  bIsOK;		//TRUE:通讯正常/通讯异常
	
	/**接受**/
	uint8 RxBuff[NUM_RX_BUFF];		//接受缓冲区
	uint16 RxLen;					//接受长度
	uint16 RxCount;					//接受计数
	
	/**发送**/
	uint8 TxBuff[NUM_TX_BUFF];		//发送缓冲区
	uint16 TxLen;					//发送长度
	uint16 TxCount;					//发送计数
	
	/**是否有新报文未处理标志**/
	uint8 bNew;						//TRUE: 有新的一包数据需要处理
	/**是否有数据正在发送标志**/
	uint8 bSend;					//TRUE: 发送数据
	
	/* 延时关发送开接受 */
//	uint8 bAllSent;					// TRUE : 全部发送完成
//	uint8 nRxEnableDelay;			// 延时计数（几个循环后关闭）

	volatile uint32 RxTimer;					//接受时间计数器
	volatile uint32 TxTimer;					//发送超时计数器
	volatile uint32 OpTimer;					//操作超时计时器
	volatile uint32 ExTimer;					//扩展计时器，用于某些特殊功能

	/** CAN通讯需要用到的一些量 **/
	uint16 canRcvAddr;					//CAN报文发送目的地址（主机地址）
	uint16 canSerial;					//报文序列号
	uint16 canFrameTotal;				//一包数据的帧数

	/** 通讯硬件接口函数 **/
	TRxEnableFunc P_RxEnable;
	TTxEnableFunc P_TxEnable;
	TIsTxEnableFunc P_IsTxEnable;
	TPortResetFunc  P_PortReset;
	TCommSend P_CommSend;
	
/*********************************************************/
	/****Modbus规约私有变量****/
	//接受 
	uint16 modbusRxCRC;					//ModbusCRC校验
	uint8  modbusCode;					//报文特征码	
	uint16 modbusRegAddr;                     // 寄存器地址
	uint16 modbusRegNumOrValue;         // 读操作为：寄存器数量，写操作为寄存器值
	uint8  modbusExpCode;                     // Modbus错误码
	uint16 modbusFileID;                        // 文件号
	uint16 modbusRecordID;                   // 记录号
	uint16 modbusRecordLen;                  //  记录长度
	uint32 modbusBaudRate;                  //  modbus通信链路层的串口波特率
	
	volatile uint32 modbusBetweenBytesTime;   // Modbus两个字节数据之间的时间间隔
	volatile uint32 modbusBetweenFrameTime;   // Modbus两帧数据之间的时间间隔
}TBuffModbus;

typedef union{
	TBuffBase BuffBase;
	TBuffGY BuffGY;			//GY通讯缓冲区
	TBuffModbus BuffModbus;		//Modbus通讯缓冲区
}TDealBuff;	//定义通讯缓冲区数据结构

/**  在TComm中定义 **/
//定义接受报文处理接口函数
typedef void (*TOnRecieveFunc)(TBuffBase * pBuffBase, void * pData, uint16 uLen);

//定义发送报文处理接口函数
typedef void (*TSendFunc)(TBuffBase * pBuffBase);

//主循环中处理接口函数
typedef void (*TProcInMainCycle)(TBuffBase * pBuffBase);

///////////////////////////////////////////////////////////////
//	结构体名 : TMessage
//	描    述 : 处理通讯报文的数据结构
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	备    注 : 
///////////////////////////////////////////////////////////////
typedef struct tagComm{
	TDealBuff			MsgBuff;	//公共的报文处理缓冲区
	/****接受报文接口****/
	TOnRecieveFunc		OnRecieve;
	TSendFunc			Send;
	TProcInMainCycle	ProcInMainCycle;
}TComm;

void comm_Proc_InMainCycle(void);
void comm_Proc_InMsInt(void);
void comm_Initial(void);

//NET A
void NetAPort_OnRecieve(void * pData, uint16 uLen);
void NetAPort_OnSend(void);

void comm_net1_Initial(void);

#endif


