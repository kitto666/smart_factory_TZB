///////////////////////////////////////////////////////////////
//	文 件 名 : Modbus.c
//	文件功能 : Modbus通讯
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "LmcInc.h"
#include "dido.h"
#include "EepWri.h"
#include "MsgStruct.h"
#include "Modbus.h"
#include "soe.h"
#include "Public.h"
#include "Operate.h"
#include "board.h"


#define Modbus_Crc16(pBuff, c) crc16_ex(&(c), 1, &(pBuff)->modbusRxCRC)

static void _OnRecieve_OneByte(TBuffModbus * pBuff, uint8 c)
{
	uint16 chkcrc;
	if(pBuff->bSend==FALSE && pBuff->bNew==FALSE && pBuff->RxCount<NUM_RX_BUFF)	//不在发送态，并且当前没有新数据
	{
		//清超时计数
		pBuff->RxTimer=0;
		//----检测Modbus接收两个字符之间的时间间隔，如果超过了两个字符，则认为现在是一个通信的开始。
//		if (pBuff->modbusBaudRate >= 19200){
//			if (pBuff->modbusBetweenBytesTime > 750){    // 如果波特率大于等于19200，则两个字节之间间隔大于750us认为超时
//				pBuff->RxCount = 0;
//			}
//		}
//		else{
//			//--如果波特率小于19200，则两个字符之间间隔不能超过1.5个字符(1start+8data+2stop)，下面时间单位为us。
//			if (pBuff->modbusBetweenBytesTime > 150*100000UL*11/(pBuff->modbusBaudRate)){
//				pBuff->RxCount = 0;
//			}
//		}
		//----End of check time between bytes----------------------------------------------
		
		pBuff->modbusBetweenBytesTime = 0;          // 重新将字节接收间隔时间计时器设置为0
		pBuff->RxBuff[pBuff->RxCount++]=c;
		
		/** 0. 从机地址 **/
		if(pBuff->RxCount==1)
		{
			if(c!=pBuff->address)
			{
				pBuff->RxCount=0;
			}
			//--地址匹配，表示一个报文的开始，所以初始化Modbus报文解析的一些数据-----
			pBuff->modbusExpCode = MODBUS_ERR_MSG_NULL;    // 报文刚开始没有异常			
			pBuff->modbusCode = MODBUS_BYTE_NULL;
			pBuff->modbusRegAddr = MODBUS_WORD_NULL;
			pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			 pBuff->modbusRegAddr = MODBUS_WORD_NULL;
		}
		/** 1. 功能码 **/
		else if(pBuff->RxCount==2)
		{
			//--支持的功能码检查--
			if(c==MODBUS_CODE_01 || c==MODBUS_CODE_02 || c==MODBUS_CODE_03 
				|| c==MODBUS_CODE_04 ||  c==MODBUS_CODE_06 || c == MODBUS_CODE_05)  
			{
				pBuff->modbusCode = c;
				//--根据功能码可以确定接收报文长度: 地址(1byte)+功能码(1byte)+寄存器地址(2byte)+数量or值(2byte)---
				pBuff->RxLen = 6;     // 
			}
//			else if (c==MODBUS_CODE_20){   //yws@20220730: 装置的modbus通信暂时没有使用到该功能码
//				pBuff->modbusCode = c;
				//--报文长度: 地址(1byte)+功能码(1byte)+字节数(1byte)+参考类型(1byte)+文件号(2byte)+记录号(2byte)+记录长度(2byte)---
//				pBuff->RxLen = 10;
//			}
			else if (c==MODBUS_CODE_16)  // 修改多个寄存器
			{
			    pBuff->modbusCode = c;
				//--报文长度长度(固定): 地址(1byte)+功能码(1byte)+寄存器地址(2byte)+寄存器数量(2byte)+字节数(1byte)---
				pBuff->RxLen = MODBUS_CODE_16_HEAD_LEN;      // yws@20220730: 先将接收报文长度设置为报文头的长度，也就是到字节数字节
			}			
			else
			{
				pBuff->modbusExpCode = MODBUS_ERR_MSG_CODE;    // 异常码
			}
		}
		//--2. 数据区: 根据功能码的不同，数据区的含义也不同----
		else if (pBuff->RxCount >=3 && pBuff->RxCount <= pBuff->RxLen)
		{
		      //---因为MODBUS_CODE_16功能报文的具体报文长度需要根据报文内容才能判断，所以需要修改
		      if ((pBuff->modbusCode == MODBUS_CODE_16)&&(pBuff->RxCount == pBuff->RxLen)&&(MODBUS_CODE_16_HEAD_LEN==pBuff->RxLen))
		      {
		      	      pBuff->RxLen = MODBUS_CODE_16_HEAD_LEN+c;     // 根据接收的字节数修改接收报文长度
		      }
		}
		//--3. CRC校验码-----
		else if (pBuff->RxCount == pBuff->RxLen+2)
		{
		    chkcrc=MAKEWORD(pBuff->RxBuff[pBuff->RxCount-2],c);
			pBuff->modbusRxCRC = crc16(pBuff->RxBuff, pBuff->RxLen);
			if (pBuff->modbusRxCRC == chkcrc)
			{
				pBuff->bNew = TRUE;
				if(pBuff->port==COMM_PORT_NET1)
				{
					DebugParamPlus(DBGP_NET1_RCVPACKAGE);
				}
			}
			else{
				pBuff->RxCount = 0;
			}
		}
	}
}

//---------------------------------------------------------------------------------------
// 函数名   :  _ReadSetting(TBuffModbus * pBuff)
// 函数功能: 组装读定值报文
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void  _ReadSetting(TBuffModbus* pBuff)
{
      uint8  startId, i;

      //----填写报文字节数--------------------
      pBuff->TxBuff[pBuff->TxLen++] = 2*(pBuff->modbusRegNumOrValue);   // 
      
	//----构建报文------------------------
	startId = pBuff->modbusRegAddr - MODBUS_REG_SETTING_READ_START_ADDR;   // 计算定值的起始序号
	for (i=0; i<pBuff->modbusRegNumOrValue; i++){
	      pBuff->TxBuff[pBuff->TxLen++] =(GetSettingValue(startId+i)>>8);   // 定值高字节
	      pBuff->TxBuff[pBuff->TxLen++] =(GetSettingValue(startId+i)&0xFF);   // 定值的低字节	      
	}
}

//---------------------------------------------------------------------------------------
// 函数名   :  _ReadSysPara(TBuffModbus * pBuff)
// 函数功能: 组装系统参数报文
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void  _ReadSysPara(TBuffModbus* pBuff)
{
      uint8  startId, i;

      //----填写报文字节数--------------------
      pBuff->TxBuff[pBuff->TxLen++] = 2*(pBuff->modbusRegNumOrValue);   // 
      
	//----构建报文------------------------
	startId = pBuff->modbusRegAddr - MODBUS_REG_PARA_READ_START_ADDR;   // 计算定值的起始序号
	for (i=0; i<pBuff->modbusRegNumOrValue; i++){
	      pBuff->TxBuff[pBuff->TxLen++] =(GetSysCfgValue(startId+i)>>8);   // 定值高字节
	      pBuff->TxBuff[pBuff->TxLen++] =(GetSysCfgValue(startId+i)&0xFF);   // 定值的低字节	      
	}
}

//---------------------------------------------------------------------------------------
// 函数名  :  _ReadDI(TBuffModbus * pBuff)
// 函数功能: 组装读DI状态
// 处理过程:
// 备    注:
// 作    者: yws
// 创建时间: 2021-10-07
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void _ReadDI(TBuffModbus *pBuff)
{
      uint8 startDI;
	int16  diState;
	int i;
	uint16 mask=0;

    //----填写报文字节数--------------------
    pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegNumOrValue)/8+((pBuff->modbusRegNumOrValue)%8==0?0:1);   // 

	//----填写报文数据----------------------
	startDI = pBuff->modbusRegAddr - MODBUS_COIL_DI_STATUS_START_ADDR;
	for(i=0; i<DI_REALCOUNT; i++)
	{
	     mask |= (0x01<<i);
	}
	diState = GetMeasure(MEAS_SIGNAL_DI)&mask;
	diState = diState>>startDI;
	
	if (pBuff->modbusRegNumOrValue  > 8)
	{
	     mask = (diState>>8)&0xFF;     // 高字节DI
	     for (i=7; i>=pBuff->modbusRegNumOrValue - 8; i--)
		 	mask &= ~(0x01<<i); 
		pBuff->TxBuff[pBuff->TxLen++] = mask&0xFF;     // 高字节DI
		
           pBuff->TxBuff[pBuff->TxLen++] = diState&0xFF;    // 低字节DI
	}
	else 
	{
	     mask = diState;     
	     for (i=7; i>=pBuff->modbusRegNumOrValue; i--)
		 	mask &= ~(0x01<<i); 
		pBuff->TxBuff[pBuff->TxLen++] = mask&0xFF;     // 
	}
}

//---------------------------------------------------------------------------------------
// 函数名  :  _ReadDO(TBuffModbus * pBuff)
// 函数功能: 组装DO状态
// 处理过程:
// 备    注:
// 作    者: yws
// 创建时间: 2021-10-07
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
// notes: 
//   
//---------------------------------------------------------------------------------------
void _ReadDO(TBuffModbus *pBuff)
{
    uint8 startDO;
	int16  doState;
	int i;
	uint16 mask=0;

    //----填写报文字节数--------------------
    pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegNumOrValue)/8+((pBuff->modbusRegNumOrValue)%8==0?0:1);   // 

	//----填写报文数据----------------------
	startDO = pBuff->modbusRegAddr - MODBUS_COIL_DO_STATUS_START_ADDR;
	for(i=0; i<DO_MAXCOUNT; i++)
	{
	     mask |= (0x01<<i);
	}
	doState = GetMeasure(MEAS_SIGNAL_DO) & mask;        // 取实际的DO量
	doState = doState>>startDO;
	
	if (pBuff->modbusRegNumOrValue  > 8)
	{
	     mask = (doState>>8)&0xFF;     // 高字节Do
	     for (i=7; i>=pBuff->modbusRegNumOrValue - 8; i--)
		 	mask &= ~(0x01<<i); 
		pBuff->TxBuff[pBuff->TxLen++] = mask&0xFF;     // 高字节Do
           pBuff->TxBuff[pBuff->TxLen++] = doState&0xFF;                 // 低字节Do
	}
	else 
	{
	     mask = doState;     
	     for ( i=7; i>=pBuff->modbusRegNumOrValue; i--)
		 	    mask &= ~(0x01<<i); 
		pBuff->TxBuff[pBuff->TxLen++] = mask&0xFF;     // 
	}
}

//---------------------------------------------------------------------------------------
// 函数名   :  _ReadMeas(TBuffModbus * pBuff)
// 函数功能: 组装测量数据报文
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void _ReadMeas(TBuffModbus * pBuff)
{
    uint8  startId, i;

    //----填写报文字节数--------------------
    pBuff->TxBuff[pBuff->TxLen++] = 2*(pBuff->modbusRegNumOrValue);      // 
      
	//----构建报文------------------------
    startId = pBuff->modbusRegAddr - MODBUS_REG_MEAS_START_ADDR;        // 计算测量值的起始序号
	for (i=0; i<pBuff->modbusRegNumOrValue; i++)
	{
	      pBuff->TxBuff[pBuff->TxLen++] =(GetMeasValue(startId+i)>>8)&0xFF;       // 测量值高字节
	      pBuff->TxBuff[pBuff->TxLen++] =(GetMeasValue(startId+i)&0xFF);            // 测量值低字节	      
	}
}

//---------------------------------------------------------------------------------------
// 函数名  :  _ReadSOEInfo(TBuffModbus * pBuff)
// 函数功能: 组装SOE信息报文
// 处理过程:
// 备    注:
// 作    者: yws
// 创建时间: 2021-05-30
// 返回值  : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
// notes:
//   (1)一次必须而且只能读一种类型SOE的信息，包括SOE事件总数和新SOE事件序号
//---------------------------------------------------------------------------------------
void  _ReadSOEInfo(TBuffModbus* pBuff)
{
	uint16  num;
	uint8 keyId, regNum=0;

	 //----填写报文字节数-------
	 pBuff->TxBuff[pBuff->TxLen++] = 2*pBuff->modbusRegNumOrValue;       // 计算字节数
	 //----初始化SOE事件信息类型-----
	 keyId = pBuff->modbusRegAddr - MODBUS_REG_SOE_STATUS_SUM_ADDR;

	 //----根据操作的事件信息类型完成相应操作----
	 switch(keyId)
	 {
	 case 0:    // 组装ACTSOE信息的报文
	      //------填入SOE事件总数-----------
	 	  num = soe_GetActionSOECount();
	 	  pBuff->TxBuff[pBuff->TxLen++] = ((num>>8)&0xFF);
		  pBuff->TxBuff[pBuff->TxLen++] = (num&0xFF);
		  //----新ACTSOE的序号信息-------
      if (Ram.Eeprom.SOESave.ActionSOESave.current_index == Ram.Eeprom.SOESave.ActionSOESave.comm_index)
		  {
			    //--------没有新的SOE事件------------------------
	            pBuff->TxBuff[pBuff->TxLen++] = 0xFF;
	            pBuff->TxBuff[pBuff->TxLen++] = 0xFF;
	      }
		  else 
		  {
			    //--------有新的SOE事件------------------------
	            pBuff->TxBuff[pBuff->TxLen++] = 0x00;
	            pBuff->TxBuff[pBuff->TxLen++] = Ram.Eeprom.SOESave.ActionSOESave.comm_index;
		  }
		  break;
	case 2:   // 组装DISOE信息报文
	      //----DISOE总数------
		  num = soe_GetDigitalSOECount();
		  pBuff->TxBuff[pBuff->TxLen++] = ((num>>8)&0xFF);
          pBuff->TxBuff[pBuff->TxLen++] = (num&0xFF);
          //----新DISOE的序号需要读取----
          if (Ram.Eeprom.SOESave.DigitalSOESave.current_index == Ram.Eeprom.SOESave.DigitalSOESave.comm_index)
		  {
			    //--------没有新的SOE事件------------------------
	            pBuff->TxBuff[pBuff->TxLen++] = 0xFF;
	            pBuff->TxBuff[pBuff->TxLen++] = 0xFF;
	      }
		  else 
		  {
			    //--------有新的SOE事件------------------------
	            pBuff->TxBuff[pBuff->TxLen++] = 0x00;
	            pBuff->TxBuff[pBuff->TxLen++] = Ram.Eeprom.SOESave.DigitalSOESave.comm_index;
		  }
		  break;
	default:
		 break;
	 } 
}

//---------------------------------------------------------------------------------------
// 函数名  :  _ReadACTSOEData(TBuffModbus * pBuff)
// 函数功能: 组装ACTSOE事件数据报文
// 处理过程:
// 备    注:
// 作    者: yws
// 创建时间: 2021-05-30
// 返回值  : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void _ReadACTSOEData(TBuffModbus * pBuff)
{
      uint16  index, i, measNum;             // 根据地址计算SOE事件的索引值
      TActionSOE  *pActSoe;
	 int16  value;


    index = (pBuff->modbusRegAddr-MODBUS_REG_ACTSOE_START_ADDR)/MODBUS_REG_NUM_OF_ONE_ACTSOE; 
	 pActSoe = &(Ram.Eeprom.SOESave.ActionSOESave.soe[index]);
	 
	 pBuff->TxBuff[pBuff->TxLen++] = MODBUS_REG_NUM_OF_ONE_ACTSOE*2;               // 字节数: 一个SOE事件的字节数为MODBUS_REG_NUM_OF_ONESOE*2字节
	 //----填充SOE事件数据--------------------------------
	 pBuff->TxBuff[pBuff->TxLen++] = ((index>>8) & 0xFF);           //  SOE事件序号  高字节
	 pBuff->TxBuff[pBuff->TxLen++] = (index & 0xFF);                   //  SOE事件序号  低字节
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->type ;                  //  SOE事件类型  高字节
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->result;                 //   SOE事件结果 低字节
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->time.y;                     
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->time.mon;
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->time.d;
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->time.h;
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->time.min;
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->time.s;
	 pBuff->TxBuff[pBuff->TxLen++] = (pActSoe->time.ms>>8) & 0xFF;
	 pBuff->TxBuff[pBuff->TxLen++] = pActSoe->time.ms & 0xFF;
	 //----填充SOE事件的测量值------------------------------------------
	 measNum = ProtMeasInSOE[pActSoe->type-ID_SET_PROTTYPE].nMeasCount;
	 for (i=0; i<measNum; i++)
	 {
	      value = pActSoe->measure.Meas[i].Measure;      // 这里通过索引数组的方式去掉了测量值的排序规则
	 	   pBuff->TxBuff[pBuff->TxLen++] =  ((value >> 8) & 0xFF); 
		   pBuff->TxBuff[pBuff->TxLen++] =  (value  & 0xFF); 
	 }	 
}

//---------------------------------------------------------------------------------------
// 函数名  :  _ReadDISOEData(TBuffModbus * pBuff)
// 函数功能: 组装DISOE事件数据报文
// 处理过程:
// 备    注:
// 作    者: yws
// 创建时间: 2021-05-30
// 返回值  : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void _ReadDISOEData(TBuffModbus * pBuff)
{
      uint16  index, i;             // 根据地址计算SOE事件的索引值
      TDigitalSOE  *pDISoe;
	 int16  value;


    index = (pBuff->modbusRegAddr-MODBUS_REG_DISOE_START_ADDR)/MODBUS_REG_NUM_OF_ONE_DISOE; 
	 pDISoe = &(Ram.Eeprom.SOESave.DigitalSOESave.soe[index]);
	 
	 pBuff->TxBuff[pBuff->TxLen++] = MODBUS_REG_NUM_OF_ONE_DISOE*2;               // 字节数: 一个SOE事件的字节数为MODBUS_REG_NUM_OF_ONESOE*2字节
	 //----填充SOE事件数据--------------------------------
	 pBuff->TxBuff[pBuff->TxLen++] = ((index>>8) & 0xFF);           //  SOE事件序号  高字节
	 pBuff->TxBuff[pBuff->TxLen++] = (index & 0xFF);                   //  SOE事件序号  低字节
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->type ;                  //   SOE事件类型  高字节
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->state;                 //   SOE事件状态  低字节(0x00:1->0; 0xFF:0->1
	 pBuff->TxBuff[pBuff->TxLen++] = ((pDISoe->di>>8) & 0xFF);     //  DISOE事件对应的外部开入编号  高字节
	 pBuff->TxBuff[pBuff->TxLen++] = (pDISoe->di & 0xFF);             //  DISOE事件对应的外部开入编号  低字节
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->time.y;                     
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->time.mon;
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->time.d;
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->time.h;
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->time.min;
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->time.s;
	 pBuff->TxBuff[pBuff->TxLen++] = (pDISoe->time.ms>>8) & 0xFF;
	 pBuff->TxBuff[pBuff->TxLen++] = pDISoe->time.ms & 0xFF;
}

//---------------------------------------------------------------------------------------
// 函数名   :  _ReadSysTime(TBuffModbus * pBuff)
// 函数功能: 组装系统事件数据报文
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void _ReadSysTime(TBuffModbus * pBuff)
{
    //----填写报文字节数--------------------
    pBuff->TxBuff[pBuff->TxLen++] = 2*(pBuff->modbusRegNumOrValue);      // 
      
	//----构建报文------------------------
    pBuff->TxBuff[pBuff->TxLen++] =Ram.now.y;                // 年
    pBuff->TxBuff[pBuff->TxLen++] =Ram.now.mon;            // 月
    pBuff->TxBuff[pBuff->TxLen++] =Ram.now.d;                // 日
    pBuff->TxBuff[pBuff->TxLen++] =Ram.now.h;                // 时
    pBuff->TxBuff[pBuff->TxLen++] =Ram.now.min;             // 分
    pBuff->TxBuff[pBuff->TxLen++] =Ram.now.s;                 // 秒
}

//---------------------------------------------------------------------------------------
// 函数名   :  _CreateMsg(TBuffModbus * pBuff)
// 函数功能: 组装应答报文
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void _CreateMsg(TBuffModbus* pBuff)
{
	 uint16 value;
	  
      pBuff->TxLen = 0;
      //--0. 地址域: Modbus协议中设备地址只有1个字节------------------
      pBuff->TxBuff[pBuff->TxLen++] = pBuff->address & 0xFF;
	 //--1. 功能码以及根据功能码构建应答报文------------------
	 if (pBuff->modbusExpCode == MODBUS_ERR_MSG_NULL){
	 	pBuff->TxBuff[pBuff->TxLen++] = pBuff->modbusCode; 
		switch(pBuff->modbusCode)
		{
		case MODBUS_CODE_01:   // 应答开出状态msg
			_ReadDO(pBuff);
			break;
		case MODBUS_CODE_02:  // 应答开入状态msg
			  _ReadDI(pBuff);
		     break;
		case  MODBUS_CODE_03: // 应答读取定值、系统参数、SOE事件信息、ACTSOE事件msg、DISOE事件信息、系统时间
            if ((pBuff->modbusRegAddr>=MODBUS_REG_SETTING_READ_START_ADDR)
			 	&&(pBuff->modbusRegAddr<(MODBUS_REG_SETTING_READ_START_ADDR+MODBUS_REG_SETTING_NUM)) ){
			 	//----应答读取定值报文---------------------------
			 	_ReadSetting(pBuff);
                
            }
			 else if ((pBuff->modbusRegAddr>=MODBUS_REG_PARA_READ_START_ADDR)
			 	&&(pBuff->modbusRegAddr<(MODBUS_REG_PARA_READ_START_ADDR+MODBUS_REG_PARA_NUM))){
			 	//-----应答读取系统参数报文-----------------------------
			 	_ReadSysPara(pBuff);
		     }	
		     else if ((pBuff->modbusRegAddr>=MODBUS_REG_SOE_STATUS_SUM_ADDR)
			 	&&(pBuff->modbusRegAddr<(MODBUS_REG_SOE_STATUS_SUM_ADDR+MODBUS_REG_SOE_STATUS_NUM))){
			 	//------应答读取SOE事件信息报文-----------------------------
			 	_ReadSOEInfo(pBuff);
		    }
			else if ((pBuff->modbusRegAddr>=MODBUS_REG_ACTSOE_START_ADDR)
			 	&&(pBuff->modbusRegAddr<(MODBUS_REG_ACTSOE_START_ADDR+ACTSOE_NUM*MODBUS_REG_NUM_OF_ONE_ACTSOE))){
			 	//------应答读取ACTSOE数据报文------------------------------------
			 	_ReadACTSOEData(pBuff);
		    }	
			else if ((pBuff->modbusRegAddr>=MODBUS_REG_DISOE_START_ADDR)
			 	&&(pBuff->modbusRegAddr<(MODBUS_REG_DISOE_START_ADDR+ACTSOE_NUM*MODBUS_REG_NUM_OF_ONE_DISOE))){
			 	//------应答读取DISOE数据报文------------------------------------
			 	_ReadDISOEData(pBuff);
		    }	
		    else if ((pBuff->modbusRegAddr>=MODBUS_REG_SYSTIME_READ_START_ADDR)
			 	&&(pBuff->modbusRegAddr<(MODBUS_REG_SYSTIME_READ_START_ADDR+MODBUS_REG_SYSTIME_NUM))){
			 	//------应答读取系统时间报文------------------------
			 	_ReadSysTime(pBuff);
		     }
		     break;
		case  MODBUS_CODE_04:  // 应答读取测量值msg
		     _ReadMeas(pBuff);
		     break;
		case  MODBUS_CODE_05:   // 应答遥控msg,  此装置没有此功能
		     pBuff->TxBuff[pBuff->TxLen++] = ((pBuff->modbusRegAddr>>8) & 0xFF);    // 地址高字节
		     pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegAddr & 0xFF);            // 地址低字节
		     
		     pBuff->TxBuff[pBuff->TxLen++] = ((pBuff->modbusRegNumOrValue>>8) & 0xFF);   // 输出值高字节
		     pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegNumOrValue & 0xFF);          // 输出值低字节
		     break;
		case  MODBUS_CODE_06:    // 应答修改单个定值、单个系统参数、修改单种类型soe事件信息msg
		     //-----应答修改参数报文-----------
		     pBuff->TxBuff[pBuff->TxLen++] = ((pBuff->modbusRegAddr>>8) & 0xFF);    // 地址高字节
		     pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegAddr & 0xFF);            // 地址低字节
		     //-----接收到的数据
		     pBuff->TxBuff[pBuff->TxLen++] = ((pBuff->modbusRegNumOrValue>>8) & 0xFF);   // 输出值高字节
		     pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegNumOrValue & 0xFF);          // 输出值低字节
		     break;
		case MODBUS_CODE_16:       // 修改多个定值、系统时间
		     //-----应答修改参数报文-----------
		     pBuff->TxBuff[pBuff->TxLen++] = ((pBuff->modbusRegAddr>>8) & 0xFF);    // 地址高字节
		     pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegAddr & 0xFF);            // 地址低字节
		     //-----寄存器数量-----------------
		     pBuff->TxBuff[pBuff->TxLen++] = ((pBuff->modbusRegNumOrValue>>8) & 0xFF);        // 寄存器数量高字节
		     pBuff->TxBuff[pBuff->TxLen++] = (pBuff->modbusRegNumOrValue & 0xFF);         // 寄存器数量低字节
		     break;
		}
	 }
	 //---有错误，则构建错误信息编码报文--------
	 else{
	 	pBuff->TxBuff[pBuff->TxLen++] = pBuff->modbusCode+0x80;
		pBuff->TxBuff[pBuff->TxLen++] = pBuff->modbusExpCode;
	 }
	 //--2. CRC域-------------------
	 value = crc16(pBuff->TxBuff, pBuff->TxLen);
	 pBuff->TxBuff[pBuff->TxLen++] = (value & 0xFF);
	 pBuff->TxBuff[pBuff->TxLen++] = ((value>>8) & 0xFF); 
      //--报文解析结束----
      pBuff->TxCount = 0;                  // 当前接收的报文数据作废
      pBuff->bSend = TRUE; 

	 L_ASSERT(pBuff->TxLen<=NUM_TX_BUFF);
}

//---------------------------------------------------------------------------------------
// 函数名   :  _DoCtrlRemote()
// 函数功能: 通信控制操作函数
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : uint8 : 操作结果，也就是modbus的异常码
// 参数说明: TBuffModbus * pBuff :  指向通信报文
// 修改记录:
//   20250729: 修改为对每个DO进行遥控操作
//---------------------------------------------------------------------------------------
uint8 _DoCtrlRemote(TBuffModbus * pBuff)
{
     uint8 index,resultCode;    // 控制指令寄存器地址序号，对起始寄存器地址的偏移量
     resultCode = MODBUS_ERR_MSG_NULL;
	index = pBuff->modbusRegAddr - 	MODBUS_COIL_DO_CTRL_START_ADDR;
     if (pBuff->modbusRegNumOrValue == 0xFF00)
	 {
	     if (GetDigiOutIDByBitPos(index)== DOCONFIG_PT_PAIR2)
	     	{
	     	       ope_DebugSetDO(index, 0);
	     	       hd_DelayMS(100);
	     	       //机械臂通过脉冲信号触发
	     	       ope_DebugSetDO(index, 1);
		       hd_DelayMS(100);
			  ope_DebugSetDO(index, 0); 		 
	     	}
		else
		{
		     if (GetDigiOutIDByBitPos(index)== DOCONFIG_PT_PAIR1)
		     	{
		     	    Ram.ConveyorCtrlLogic.convoyer_before_status = 1;
		     	}
			ope_DebugSetDO(index, 1);
		}
           /*
		 switch(index)
		 {
		 case :   // 遥跳
		        //ope_CommControl(CTRLCMD_TRIP);
				break;
		case 1:   // 遥合
		         ope_CommControl(CTRLCMD_CLOSE);
			    break;
		case 2:  // 复归
		       Reset_ProtLogic();
				break;
		 }*/
      } 
	 else 
	 {
	        if (GetDigiOutIDByBitPos(index)== DOCONFIG_PT_PAIR1)
	        {
	              Ram.ConveyorCtrlLogic.convoyer_before_status = 0;
		        ClearDigiOut(DOCONFIG_PT_PAIR1);
	        }
	        ope_DebugSetDO(index, 0);
	 }
	return resultCode;
}

//---------------------------------------------------------------------------------------
// 函数名   :  _ModifySettingByCom()
// 函数功能: 通信方式修改定值的操作函数, 每次只修改一个定值
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2022-08-01
// 返回值   : uint8 : 操作结果，也就是modbus的异常码
// 参数说明: TBuffModbus * pBuff :  指向通信报文
//---------------------------------------------------------------------------------------
uint8  _ModifySettingByCom(TBuffModbus* pBuff)
{
     uint8 index=4;         // 接收缓冲区第2,3字节是地址，第4个字节才要修改的运行参数值
     uint16 value;
     uint8 settingID;
     uint8  arry[3], resultCode;
	 
	value = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);   // 高位字节在后，低位字节在后

	//---- yws@20210602-----------------------------------------------
	//注意: 这里计算settingID是地址与参数起始地址的差正好对应ID_SET_XXX的值
	//---------------------------------------------------------------------
	settingID = (pBuff->modbusRegAddr-MODBUS_REG_SETTING_WRITE_START_ADDR);    // 定值ID值
	arry[0] =settingID;
	arry[1] = pBuff->RxBuff[index+1];
	arry[2] = pBuff->RxBuff[index];

	resultCode = MODBUS_ERR_MSG_NULL;
	// ---判断定值是否符合要求-----
	if (CheckSettingValue(settingID, value) == TRUE){
		eepwri_ModifySettingsByComm(arry, 3);     // 修改一个定值
	}
	else{
		resultCode = MODBUS_ERR_MSG_VALUE;
	}
	return resultCode;
}

//---------------------------------------------------------------------------------------
// 函数名   :  _ModifySysParaByCom()
// 函数功能: 通信方式修改系统参数操作函数, 每次只修改一个参数
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : uint8 : 操作结果，也就是modbus的异常码
// 参数说明: TBuffModbus * pBuff :  指向通信报文
//---------------------------------------------------------------------------------------
uint8  _ModifySysParaByCom(TBuffModbus* pBuff)
{
     uint8 index=4;         // 接收缓冲区第2,3字节是地址，第4个字节才要修改的运行参数值
     uint16 value;
     uint8 settingID;
     uint8  arry[3], resultCode;
	 
	value = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);

	//---- yws@20210602-----------------------------------------------
	//注意: 这里计算SysConfigID是地址与参数起始地址的差正好对应ID_SYS_XXX的值
	//---------------------------------------------------------------------
	settingID = (pBuff->modbusRegAddr-MODBUS_REG_PARA_WRITE_START_ADDR);    // 定值ID值
	arry[0] =settingID;
	arry[1] = pBuff->RxBuff[index+1];
	arry[2] = pBuff->RxBuff[index];

	resultCode = MODBUS_ERR_MSG_NULL;
	// ---判断定值是否符合要求-----
	if (CheckSysCfgValue(settingID, value) == TRUE){
		eepwri_ModifySysCfgsByComm(arry, 3);     // 修改一个定值
	}
	else{
		resultCode = MODBUS_ERR_MSG_VALUE;
	}
	return resultCode;
}

//---------------------------------------------------------------------------------------
// 函数名  :  _ModifySysTimeByCom()
// 函数功能: 通信方式修改系统时间
// 处理过程:
// 备    注:
// 作    者: yws
// 创建时间: 2021-05-30
// 返回值  : uint8 : 操作结果，也就是modbus的异常码
// 参数说明: TBuffModbus * pBuff :  指向通信报文
//---------------------------------------------------------------------------------------
uint8  _ModifySysTimeByCom(TBuffModbus* pBuff)
{
     uint8 index;      // 接收报文的第7个字节才是具体的数据   
     uint8  resultCode;
	  TDateTime  dt;
	 
	//---- yws@20210602-----------------------------------------------
	//系统时间修改只提供整体修改: year/month/day/hour/minute/second
	//---------------------------------------------------------------------
	if (pBuff->modbusRegAddr != MODBUS_REG_SYSTIME_MODIFY_START_ADDR)
		 resultCode = MODBUS_ERR_OPERATOR;
	else
	{
	    index = 7;   // 接收报文的第7个字节才是具体的数据   
		dt.y = pBuff->RxBuff[index++];
		dt.mon = pBuff->RxBuff[index++];
		dt.d = pBuff->RxBuff[index++];
		dt.h = pBuff->RxBuff[index++];
		dt.min = pBuff->RxBuff[index++];
		dt.s = pBuff->RxBuff[index++];
		dt.ms = MAKEWORD(pBuff->RxBuff[index+1], pBuff->RxBuff[index]);

		//hd_rtc_write_time(&dt);
		if(SetDeviceSystemTime(&dt))	
    	{
    		resultCode = MODBUS_ERR_MSG_NULL;  //设置成功
    	}
    	else
    	{
            resultCode = MODBUS_ERR_MSG_VALUE;  //时间不正确
    	}

		resultCode = MODBUS_ERR_MSG_NULL;
    }	
	return resultCode;
}

//--------------------------------------------------------------------------------------
// 函数名   :  _ModifySOEStatusByCom()
// 函数功能: 通信方式修改SOE事件信息操作函数
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : uint8 : 操作结果，也就是modbus的异常码
// 参数说明: TBuffModbus * pBuff :  指向通信报文
//---------------------------------------------------------------------------------------
uint8  _ModifySOEStatusByCom(TBuffModbus* pBuff)
{
      uint8 resultCode;
	 uint16 value;
	 
	 value = MAKEWORD(pBuff->RxBuff[5],pBuff->RxBuff[4]);  // SOE事件的序号

    
	if (pBuff->modbusRegAddr == MODBUS_REG_SOE_STATUS_MODIFY_ADDR)
	{
	     //----修改ACTSOE事件信息-----
		 //----写入的ACTSOE事件序号超出范围------------------------------
		 if (value >= soe_GetActionSOECount())
		 {
		 	  resultCode = MODBUS_ERR_MSG_VALUE;
		 }
		 //-----修改SOE事件读取序号-----------------------------------
		 else
		 {
		      eepwri_SentOneActionSOE(pBuff->port);	
			  resultCode = MODBUS_ERR_MSG_NULL;
		 }
	}
	else if (pBuff->modbusRegAddr == MODBUS_REG_SOE_STATUS_MODIFY_ADDR+1)
	{
	     //----修改DISOE事件信息-----
		 //----写入的DISOE事件序号超出范围------------------------------
		 if (value >= soe_GetDigitalSOECount())
		 {
		 	  resultCode = MODBUS_ERR_MSG_VALUE;
		 }
		 //-----修改SOE事件读取序号-----------------------------------
		 else
		 {
		      eepwri_SentOneDigitalSOE(pBuff->port);	
			  resultCode = MODBUS_ERR_MSG_NULL;
		 }
	}
	 
	 return resultCode;
}

//---------------------------------------------------------------------------------------
// 函数名   :  _PasreMsg(TBuffModbus * pBuff)
// 函数功能: 报文解析
// 处理过程:
// 备      注:
// 作      者: yws
// 创建时间: 2021-05-30
// 返回值   : void
// 参数说明: TBuffModbus * pBuff : 指向通信报文结构体数据
//---------------------------------------------------------------------------------------
void _PasreMsg(TBuffModbus * pBuff)
{
      uint8 index = 2;                 // index指向接收报文内容的第二个字节，也就是报文实际数据，前面两个字节为地址和功能码
      uint8 regMaxNum=0;
      uint16 value;
      
  	 //--解析报文----------------	 
	 switch(pBuff->modbusCode)
	 {
	 case  MODBUS_CODE_01:     //  读开出状态
	         //--地址解析---------------
	         pBuff->modbusRegAddr = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);			 
	         if((pBuff->modbusRegAddr >=MODBUS_COIL_DO_STATUS_START_ADDR)
			 	&& (pBuff->modbusRegAddr <(MODBUS_COIL_DO_STATUS_START_ADDR+MODBUS_COIL_DO_STATUS_NUM))){
			 	//--数据长度解析---------
				  index += 2;
				  pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
				  if ((pBuff->modbusRegNumOrValue<=0)
				  	||(pBuff->modbusRegNumOrValue>MODBUS_COIL_DO_STATUS_NUM)){
				  	pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
					pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
				  }
	         	}
			else{
			 	pBuff->modbusRegAddr = MODBUS_WORD_NULL;
				pBuff->modbusExpCode = MODBUS_ERR_MSG_ADDR;
	         	}   		  
		  break;
	case MODBUS_CODE_02:    // 读开入
	       //--地址解析-------------------
	       pBuff->modbusRegAddr = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);	
		 if ((pBuff->modbusRegAddr >=MODBUS_COIL_DI_STATUS_START_ADDR)
		 	&&(pBuff->modbusRegAddr<(MODBUS_COIL_DI_STATUS_START_ADDR+MODBUS_COIL_DI_NUM))){
		 	//--数据长度解析---------
		      index += 2;
		      pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
		      if ((pBuff->modbusRegNumOrValue<=0)
		  	     ||(pBuff->modbusRegNumOrValue>MODBUS_COIL_DI_NUM)){
		  	      pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
		      }
		 }
		else{
		 	pBuff->modbusRegAddr = MODBUS_WORD_NULL;
			pBuff->modbusExpCode = MODBUS_ERR_MSG_ADDR;
		 }		 
		  break;
	case MODBUS_CODE_03: //读取定值、系统参数设置、SOE事件信息，动作SOE事件、遥信SOE事件、系统时间
	       //--地址解析---------------
	       pBuff->modbusRegAddr = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
		 //----读取定值寄存器地址判断----------------------------------------
		 if ((pBuff->modbusRegAddr >= MODBUS_REG_SETTING_READ_START_ADDR)
		 	&&(pBuff->modbusRegAddr < (MODBUS_REG_SETTING_READ_START_ADDR+MODBUS_REG_SETTING_NUM))){
		 	 //----- 地址合格之后再解析寄存器数量--------------------
		 	 index += 2;
			 pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			 regMaxNum = (MODBUS_REG_SETTING_READ_START_ADDR+MODBUS_REG_SETTING_NUM-pBuff->modbusRegAddr);
			 if (pBuff->modbusRegNumOrValue<=0 || pBuff->modbusRegNumOrValue > regMaxNum){
			 	pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			 }
		 }
		 // ----系统参数设置寄存器地址判断-----------------------------------
		 else if ((pBuff->modbusRegAddr >=MODBUS_REG_PARA_READ_START_ADDR)
		 	&&(pBuff->modbusRegAddr<(MODBUS_REG_PARA_READ_START_ADDR+MODBUS_REG_PARA_NUM))){  
		 	//----- 地址合格之后再解析寄存器数量--------------------
		 	index += 2;
			 pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			 regMaxNum = (MODBUS_REG_PARA_READ_START_ADDR+MODBUS_REG_PARA_NUM-pBuff->modbusRegAddr);
			 if (pBuff->modbusRegNumOrValue<=0 || pBuff->modbusRegNumOrValue > regMaxNum){
			 	pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			 }
		 }
		 //----SOE事件信息寄存器地址判断-------------------------------------------------
		 else if ((pBuff->modbusRegAddr >=MODBUS_REG_SOE_STATUS_SUM_ADDR)
		 	&&(pBuff->modbusRegAddr<(MODBUS_REG_SOE_STATUS_SUM_ADDR+MODBUS_REG_SOE_STATUS_NUM))){  
		 	//----- 地址合格之后再解析寄存器数量--------------------
		 	index += 2;
			 pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			 regMaxNum = (MODBUS_REG_SOE_STATUS_SUM_ADDR+MODBUS_REG_SOE_STATUS_NUM-pBuff->modbusRegAddr);
			 if ((pBuff->modbusRegNumOrValue<=0||pBuff->modbusRegNumOrValue > regMaxNum)
			 	&&(pBuff->modbusRegNumOrValue%2 != 0)){
			 	pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			 }
		 }
		 // ----系统时间寄存器地址判断--------------------------------------------------
		 else if ((pBuff->modbusRegAddr >=MODBUS_REG_SYSTIME_READ_START_ADDR)
		 	&& (pBuff->modbusRegAddr<(MODBUS_REG_SYSTIME_READ_START_ADDR+MODBUS_REG_SYSTIME_NUM))){
		 	//----- 地址合格之后再解析寄存器数量-----
		 	index += 2;
			pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			//----系统时间只提供整体读取-------------
			if (pBuff->modbusRegNumOrValue != MODBUS_REG_SYSTIME_NUM){
				pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;		      
			}
		 }
		 //----动作SOE事件数据----------------------------------------------
		 else if ((pBuff->modbusRegAddr >= MODBUS_REG_ACTSOE_START_ADDR)
		 	&&(pBuff->modbusRegAddr < (MODBUS_REG_ACTSOE_START_ADDR+ACTSOE_NUM*MODBUS_REG_NUM_OF_ONE_ACTSOE))
		 	&&(((pBuff->modbusRegAddr-MODBUS_REG_ACTSOE_START_ADDR)%MODBUS_REG_NUM_OF_ONE_ACTSOE)==0)){   // 寄存器地址是MODBUS_REG_NUM_OF_ONE_ACTSOE个地址对齐的。
		 	//------地址合格之后，对寄存器数量进行解析-------------------------
		 	index += 2;
			pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			if (pBuff->modbusRegNumOrValue != MODBUS_REG_NUM_OF_ONE_ACTSOE){
				pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
				pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			}
		 }
		 //----遥信SOE事件数据----------------------------------------------
		 else if ((pBuff->modbusRegAddr >= MODBUS_REG_DISOE_START_ADDR)
		 	&&(pBuff->modbusRegAddr < (MODBUS_REG_DISOE_START_ADDR+DISOE_NUM*MODBUS_REG_NUM_OF_ONE_DISOE))
		 	&&(((pBuff->modbusRegAddr-MODBUS_REG_DISOE_START_ADDR)%MODBUS_REG_NUM_OF_ONE_DISOE)==0)){   // 寄存器地址是MODBUS_REG_NUM_OF_ONESOE个地址对齐的。
		 	//------地址合格之后，对寄存器数量进行解析-------------------------
		 	index += 2;
			pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			if (pBuff->modbusRegNumOrValue != MODBUS_REG_NUM_OF_ONE_DISOE){
				pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
				pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			}
		 }
		 //----如果不是上面几类数据，则表示是错误报文-------------------------
		 else {
		 	pBuff->modbusRegAddr = MODBUS_WORD_NULL;
			pBuff->modbusExpCode = MODBUS_ERR_MSG_ADDR;
		 }		 
	     break;	
      case MODBUS_CODE_04:        // 读取测量值
	       //----地址解析-------------------
	       pBuff->modbusRegAddr = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);	
		 //----测量寄存器地址判断
		 if  ((pBuff->modbusRegAddr >=MODBUS_REG_MEAS_START_ADDR)
		 	&&(pBuff->modbusRegAddr<(MODBUS_REG_MEAS_START_ADDR+MODBUS_REG_MEAS_NUM))){   
		 	//----- 地址合格之后再解析寄存器数量--------------------
		 	index += 2;
			 pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			 regMaxNum = (MODBUS_REG_MEAS_START_ADDR+MODBUS_REG_MEAS_NUM-pBuff->modbusRegAddr);	
			 //-----如果寄存器数量出错------
			 if (pBuff->modbusRegNumOrValue<=0 || pBuff->modbusRegNumOrValue > regMaxNum){   
			 	   pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			 }
		 }
		 else
		 {
		       pBuff->modbusRegAddr = MODBUS_WORD_NULL;
			   pBuff->modbusExpCode = MODBUS_ERR_MSG_ADDR;
		 }
		 break;
	case MODBUS_CODE_05:   // 遥控，写单个线圈
	      //---地址解析-----------
	      pBuff->modbusRegAddr = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);	
		if ((pBuff->modbusRegAddr >= MODBUS_COIL_DO_CTRL_START_ADDR)
			&& (pBuff->modbusRegAddr<(MODBUS_COIL_DO_CTRL_START_ADDR+MODBUS_COIL_DO_CTRL_NUM))){
			//---值解析-----
			index += 2;
			value = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);	
			pBuff->modbusRegNumOrValue = value;
			//---值不正确-------
			if (value != 0xFF00 && value != 0x0000){
				pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			}
			else{
				pBuff->modbusExpCode = _DoCtrlRemote(pBuff);				
			}
		}
		break;
	case MODBUS_CODE_06:   // 修改定值、系统参数，修改SOE事件信息(是否被上位机读取)，写单个寄存器
	      //--地址解析-------------------------
	      pBuff->modbusRegAddr = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
		//---修改定值的地址判断--------------------------------------
		if ((pBuff->modbusRegAddr >= MODBUS_REG_SETTING_WRITE_START_ADDR)
			&&(pBuff->modbusRegAddr<(MODBUS_REG_SETTING_WRITE_START_ADDR+MODBUS_REG_SETTING_NUM))){
			pBuff->modbusExpCode = _ModifySettingByCom(pBuff);
		}
		//---修改系统参数的地址判断--------------------------------------
		else if ((pBuff->modbusRegAddr >= MODBUS_REG_PARA_WRITE_START_ADDR)
			&&(pBuff->modbusRegAddr<(MODBUS_REG_PARA_WRITE_START_ADDR+MODBUS_REG_PARA_NUM))){
			pBuff->modbusExpCode = _ModifySysParaByCom(pBuff);
		}
		//---修改SOE事件状态-----------------------------------------
		else if ((pBuff->modbusRegAddr >= MODBUS_REG_SOE_STATUS_MODIFY_ADDR)
			&&(pBuff->modbusRegAddr<(MODBUS_REG_SOE_STATUS_MODIFY_ADDR+MODBUS_REG_SOE_STATUS_MODIFY_NUM))){
			pBuff->modbusExpCode = _ModifySOEStatusByCom(pBuff);
		}
		//---地址错误---------------------------------------------------
		else{
			pBuff->modbusExpCode = MODBUS_ERR_MSG_ADDR;
		}
		index+=2;
		pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);	
		break;
	case MODBUS_CODE_16:     // 修改系统时间、修改多个定值
	    //--地址解析-------------------------
	    pBuff->modbusRegAddr = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			
		//----定值寄存器地址判断
		if  ((pBuff->modbusRegAddr >=MODBUS_REG_SETTING_WRITE_START_ADDR)
		 	&&(pBuff->modbusRegAddr<(MODBUS_REG_SETTING_WRITE_START_ADDR+MODBUS_REG_SETTING_NUM))){   
		 	//----- 地址合格之后再解析寄存器数量--------------------
		 	index += 2;
			pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			regMaxNum = (MODBUS_REG_SETTING_WRITE_START_ADDR+MODBUS_REG_SETTING_NUM-pBuff->modbusRegAddr);	
			//-----如果寄存器数量出错------
			if ((pBuff->modbusRegNumOrValue <= 0)||(pBuff->modbusRegNumOrValue > regMaxNum)){   
			 	pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			 }
			else
			{
			     pBuff->modbusExpCode = _ModifySettingByCom(pBuff);
			}
		 }	
		//----系统时间寄存器地址判断
		else if  ((pBuff->modbusRegAddr >=MODBUS_REG_SYSTIME_MODIFY_START_ADDR)
		 	&&(pBuff->modbusRegAddr<(MODBUS_REG_SYSTIME_MODIFY_START_ADDR+MODBUS_REG_SYSTIME_NUM))){   
		 	//----- 地址合格之后再解析寄存器数量--------------------
		 	index += 2;
			pBuff->modbusRegNumOrValue = MAKEWORD(pBuff->RxBuff[index+1],pBuff->RxBuff[index]);
			
			//-----如果寄存器数量出错------
			if (pBuff->modbusRegNumOrValue != MODBUS_REG_SYSTIME_NUM){   
			 	pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			      pBuff->modbusExpCode = MODBUS_ERR_MSG_VALUE;
			 }
			else
			{
			     pBuff->modbusExpCode = _ModifySysTimeByCom(pBuff);
			}
		 }
		else
		{
		      pBuff->modbusRegNumOrValue = MODBUS_WORD_NULL;
			  pBuff->modbusExpCode = MODBUS_ERR_MSG_ADDR;
	   }
		break;
	 }
      
	if (pBuff->modbusCode != MODBUS_WORD_NULL){
		_CreateMsg(pBuff);
	}

	pBuff->OpTimer=0;	//操作超时重新开始计时
	//--报文解析结束----
      pBuff->RxCount = 0;                  // 当前接收的报文数据作废
      pBuff->bNew = FALSE; 
}


///////////////////////////////////////////////////////////////
//	函 数 名 : Modbus_OnRecieve
//	函数功能 : 接受到数据的处理
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : TBuffModbus * pBuff,
//				 void * pData,
//				 uint16 uLen
///////////////////////////////////////////////////////////////
void Modbus_OnRecieve(TBuffModbus * pBuff, void * pData, uint16 uLen)
{
	int i;
	for (i=0;i<uLen;i++) {
		_OnRecieve_OneByte(pBuff, *((uint8 *)pData+i));
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Modbus_ProcInMainCycle
//	函数功能 : 主循环中Modus通讯处理函数
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : TBuffModbus * pBuff
///////////////////////////////////////////////////////////////
extern void ALL_COM_Send(TBuffBase * pBuff);

void Modbus_ProcInMainCycle(TBuffModbus * pBuff)
{
	L_ASSERT(pBuff->enable);
	
	//有新数据要处理
	if(pBuff->bNew)
	{
		//数据处理
		_PasreMsg(pBuff);
		//检查是否有数据需要发送
		if(pBuff->bSend)
		{
			if(pBuff->port==COMM_PORT_NET1 && GetDeviceModelValue(ID_DEVICEMODEL_COMM)==COMM_485)
			{
				//pBuff->P_TxEnable();	//485通过起中断来触发数据发送
				pBuff->P_CommSend(pBuff->TxBuff,pBuff->TxLen);
				
				//yws@2015-11-12: 统计发送数据
				DebugParamPlus(DBGP_NET1_SENTPACKAGE);
				DebugParamAdd(DBGP_NET1_SENTBYTE, pBuff->TxLen);
				
				pBuff->bSend=FALSE;   // yws@2015-11-12: 发送数据后，就将bsend设置为false,准备接收后面的数据
			}
			else
			{
				ALL_COM_Send((TBuffBase *)pBuff);
			}
		}
	}
	else if(pBuff->bSend)	//在发送态
	{
		//检查发送超时
		if(pBuff->TxTimer>TX_OVERTIME)
		{
			//发送已经超时，置接受态
			pBuff->bSend=FALSE;
			pBuff->TxLen=pBuff->TxCount=0;
			pBuff->TxTimer=0;
			//复位通讯芯片
			if(pBuff->P_PortReset)
			{
				L_TRACE("Port:%d TX OverTime", pBuff->port);
				//pBuff->P_PortReset();
			}			
			//允许接受
			pBuff->P_RxEnable();
		}
	}
	else if(pBuff->RxCount>0 && pBuff->RxTimer>RX_OVERTIME)	//在接受态
	{
		pBuff->RxCount=0;
		pBuff->RxTimer=0;
		//复位通讯芯片
		if(pBuff->P_PortReset)
		{
			L_TRACE("Port:%d RX OverTime", pBuff->port);
			//pBuff->P_PortReset();
		}
	}
	//很长时间没有收到数据了
	else if(pBuff->RxTimer>RX_RESETTIME)
	{
		pBuff->RxTimer=0;
		//复位通讯芯片
		if(pBuff->P_PortReset)
		{
			L_TRACE("Port:%d Reset In RX OverTime2", pBuff->port);
			//pBuff->P_PortReset();
		}
		//允许接受
		pBuff->P_RxEnable();
	}
}


