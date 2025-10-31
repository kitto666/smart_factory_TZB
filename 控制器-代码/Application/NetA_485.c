/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : NetA.c
*@Brief     : 485通信A口驱动源文件,也就是COMM_PORT_NET1网络口
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-10-06
*@Note      :
*
*=======================================================================*/


#include "board.h"
#include <stdio.h>
#include  <string.h>

/* 通信口硬件信息相关宏定义 ------------------------------------------*/

#define NET485_DATAB 8         //字长度，5/6/7/8

#define NET485_STOPB 1         //停止位，1/2

#define NET485_PARITY 0        //奇偶校验位，0为无校验，1奇数校验，2为偶数校验

/*Private variable define ---------------------------------------------*/
#define	USART1_TX	  GPIO_Pin_9	  		//PA9, out, usart1 tx
#define	USART1_RX	  GPIO_Pin_10	  		//PA10, in, usart1 rx
#define	USART1_RTX	  GPIO_Pin_12	  		//PA12, out, usart1 rtx

/******************************************************************************
* 函 数 名： _usart_set_recv,  _usart_set_send
* 描    述： 串口方向选择
* 输    入： 无
* 输    出： 无
* 返 回 值： 无
* 全局变量： 无
* 调用模块： 无
* 作    者： wshyao@126.com
* 创建日期： 2015.07.23
* 其    他： Bit_RESET = low, Bit_SET = high
* 历    史：
*******************************************************************************/
static void _usart_set_send()
{
	hd_DelayUS(500);

	GPIO_ResetBits(GPIOA,USART1_RTX);
}

static void _usart_set_recv()
{
	GPIO_SetBits(GPIOA,USART1_RTX);

	hd_DelayUS(500);
}

/******************************************************************************
*@函 数 名： NetA485_GPIO_Config(void)
*@描    述： Usart1口的GPIO配置,RS485/RS232通信接口
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
void NetA485_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	/* Enable GPIO clock: GPIOA(PA9,PA10,PA12) -----------------*/
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

	/* Enable UART clock ---------------------------------------*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

	/* Connect PXx to USARTx_Tx --------------------------------*/
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1);

	/* Connect PXx to USARTx_Rx --------------------------------*/
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1);
    
	/* Configure USART Tx/Rx as alternate function -------------*/
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);  /*GPIOD口初始化*/
	GPIO_ResetBits(GPIOA,GPIO_Pin_12);   /*关闭所有的输出*/

}

/******************************************************************************
*@函 数 名： NetA485_Uart_Config(uint32 Baud,uint8 parity, uint8 stopBits)
*@描    述： Usart1的参数配置
*@输    入： uint32 Baud: 通信波特率
*@           uint8 parity: 校验位数
*@           uint8 stopBits: 停止位数
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
void NetA485_Uart_Config( uint32 baudrate,uint8 parity, uint8 stopBits )
{
	USART_InitTypeDef     USART_InitStruct;  
	NVIC_InitTypeDef      NVIC_InitStruct;
  
	USART_InitStruct.USART_BaudRate = baudrate;
	if(parity == 2) 
	{
		USART_InitStruct.USART_WordLength = USART_WordLength_9b;
		USART_InitStruct.USART_Parity = USART_Parity_Even;
	}
	else if(parity == 1) 
	{
		USART_InitStruct.USART_WordLength = USART_WordLength_9b;
		USART_InitStruct.USART_Parity = USART_Parity_Odd;
	}
	else 
	{
		USART_InitStruct.USART_WordLength = USART_WordLength_8b;
		USART_InitStruct.USART_Parity = USART_Parity_No;
	}
	if(stopBits == 2) 
	{
		USART_InitStruct.USART_StopBits = USART_StopBits_2;
	}
	else 
	{
		USART_InitStruct.USART_StopBits = USART_StopBits_1;
	}
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    	
	/* USART configuration ------------------------------------*/
	USART_Init(USART1, &USART_InitStruct);  // 根据USART_Mode配置了RE和TE

	/* USART1_Tx_DMA_Channel (triggered by USART1 Tx event) Config -----*/
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);   // 使能DMA2时针	

	/* Enable USARTy DMA TX request ---------------------------*/
//	USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
	
	/*init nvic -----------------------------------------------*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0x05;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0x00;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
	/* 使能接收数据寄存器非空中断，允许接收数据 ----------------*/
//	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

	/*设置接收方向控制线 ---------------------------------------*/
//	_usart_set_recv();
	
	/*Enable USART --------------------------------------------*/
	USART_Cmd(USART1, ENABLE);
}

/******************************************************************************
*@函 数 名： hd_NET485A_Init(void)
*@描    述： NetA的485通信初始化
*@输    入： uint32  Baud: 波特率
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
uint8  hd_NET485A_Init(uint32 Baud/*波特率*/)
{
    NetA485_GPIO_Config();
    NetA485_Uart_Config(Baud,NET485_PARITY,NET485_STOPB);
	
    return TRUE;
}


/******************************************************************************
*@函 数 名： NET485A_RxEnable(void)
*@描    述： NetA的485接受使能
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
*  notes: 在改变发送/接收方向之前必须设置好中断,否则就会导致发送接收不成功,使得一直在死等串口发送/接收状态恢复.
*****************************************************************************/
void NET485A_RxEnable(void)
{
    /* disable send irq -------------------------------------*/
	USART_ITConfig(USART1, USART_IT_TC, DISABLE);
//	USART_ITConfig(USART1, USART_IT_TXE, DISABLE);        //2017-03-16@yws:使用中断方式发送数据，每发送一个字节就产生一个中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);   

//	USART1->CR1 &= ~(0x08);  // 2017-03-16@yws: 禁止发送
 //   USART1->CR1 |= 0x04;      // 2017-03-16@yws: 使能接受 
	_usart_set_recv();

}

/******************************************************************************
*@函 数 名： NET485A_TxEnable(void)
*@描    述： NetA的485发送使能
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
void NET485A_TxEnable(void)
{    
	USART_ITConfig(USART1, USART_IT_RXNE, DISABLE);
	USART_ITConfig(USART1, USART_IT_TC, ENABLE);
//	USART_ITConfig(USART1, USART_IT_TXE, ENABLE);        //2017-03-16@yws:使用中断方式发送数据，每发送一个字节就产生一个中断

//	USART1->CR1 |= 0x08;  // 2017-03-16@yws: 禁止发送
 //   USART1->CR1 &= ~(0x04);      // 2017-03-16@yws: 使能接受 
	_usart_set_send();
}


/******************************************************************************
*@函 数 名： NET485A_IsTx(void)
*@描    述： 判断NetA的485在发送态
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
uint8 NET485A_IsTx(void)
{
    return (GPIO_ReadOutputDataBit(GPIOA, USART1_RTX) == Bit_RESET);
}


/******************************************************************************
*@函 数 名： NET485A_Send(void)
*@描    述： NetA的485发送数据
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
uint16 NET485A_Send(uint8 *buf, uint16 len)
{
	  uint16  i=0;
      if (len < 1)   // 
	     return 0;  

/*------直接发送方式:在发送数据过程中一定等待，直到全部数据发送完毕-------------------*/	     
	 /* 0表示如果缓冲区中的数据已经被发送，1表示正在发送缓冲区数据 ------------*/
	 NET485A_TxEnable();
	 hd_DelayMS(10);
	// _usart_set_send();
	 
	 for (i=0; i<len; i++)
	 {
	       while( (USART1->SR & USART_SR_TXE) != USART_SR_TXE );
	       USART1->DR = buf[i];
	 }
	 hd_DelayMS(10);
	 NET485A_RxEnable();

/*-------采用中断方式发送:每次中断发送一个字节-----------------------------------------*/
      // 2017-03-16@yws: 此函数只需设置发送数据起始地址和数据长度，然后启动发送。
/*     NET485A_TxEnable();    
     for (i=0; i<len; i++)
     {
     	while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) != RESET);
     	USART1->DR = buf[i];
     }
*/    
	 return len;
} 

/******************************************************************************
*@函 数 名： NetA485_irq(void)
*@描    述： NetA的中断处理函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
void NetA485_irq(void)
{
	uint16 c;
	static uint16 index=0;

	/* 接收数据 -----------------------------------------------*/
	while(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) 
	{
	    /*接受数据循环 --------------------------------*/
		c = USART_ReceiveData(USART1);
#if 0
	    NetTest(c);                                            // 测试串口
#endif
		NetAPort_OnRecieve(&c,1);            // 接受数据
		//NET485A_TxEnable();
	}

	/*---2017-03-16@yws: 中断方式发送数据，每次中断发送一个数据------*/
	// 此方法不可行，因为没有清楚中断标志
/*	if (USART_GetITStatus(USART1, USART_IT_TXE) != RESET)
	{
		 if (index < Comm[COMM_PORT_NET1].MsgBuff.BuffGY.TxLen)
		 {
		 		USART1->DR = Comm[COMM_PORT_NET1].MsgBuff.BuffGY.TxBuff[index];
		 		index++;
		 }
		 else
		 {
		 	   index = 0;
		 }
	}
*/
	/* 发送完毕，设置标志为2，表示串口数据已经发送完毕，请求切换到接收状态 ------*/
	if (USART_GetITStatus(USART1, USART_IT_TC) != RESET) 
	{
		/* disable send irq -------------------------------------*/
		//USART_ITConfig(USART1, USART_IT_TC, DISABLE);      
		//_usart_set_recv();
        //USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

        NET485A_RxEnable();
	}
}


/******************************************************************************
*@函 数 名： NetTest(void)
*@描    述： NetA串口测试函数
*@输    入： 无
*@输    出： 无
*@返 回 值： 无
*@全局变量： 无
*@调用模块： 无
*@作    者： wshyao@126.com
*@创建日期： 2015.7.21
*@其    他：
*@历    史： 
******************************************************************************/
#if 0
char gbuff[500];

void NetTest(uint16 c)
{
      static uint16 len=0;

	  gbuff[len++] = c;    // 将接收到的数据存放到缓冲区
	 	  

	  if ((c == 0x03) && (gbuff[len-2] == 0x03) && (gbuff[len-3] == 0x03))     // 如果接受到连续3个0x03,则将数据发送回pc
	  {
	  		NET485A_TxEnable();     // 使能发送状态
	  		hd_DelayUS(100);
	  		NET485A_Send((uint8*)gbuff, len);
	  		len = 0;                              // 清数据长度
	  }
	  
}

#endif

