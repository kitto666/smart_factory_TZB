/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : NetA.h
*@Brief     : 485通信A口驱动头文件
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-10-06
*@Note      :
*
*=======================================================================*/
#ifndef  _NETA_485_H
#define  _NETA_485_H

/* function declare -------------------------------*/
uint8  hd_NET485A_Init(uint32 Baud/*波特率*/);

void NET485A_RxEnable(void);

void NET485A_TxEnable(void);

uint16 NET485A_Send(uint8 *buf, uint16 len);

uint8 NET485A_IsTx(void);

void NetSendArryofInt(int16  data[], int num);    // 发送一个整型数组

#if 1
void NetTest(uint16 c);
#endif

#endif 
/* End of NetA_485.h --------------------------------------------------*/

