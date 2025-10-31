//===================================================================
// 	文 件 名 : ModbusDefine.h
//	文件功能 : Modbus规约的一些公共定义
//	作    者 : yws
//	创建时间 : 2021年6月2日
//	项目名称 : FanControl
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//===================================================================
#ifndef _MODBUSDEFINE_H
#define _MODBUSDEFINE_H


#define  MODBUS_WORD_NULL    0xFFFF               // modbus字无效值
#define  MODBUS_BYTE_NULL      0xFF                   // modbus字节无效值

//---一些特殊报文处理的宏定义----
#define  MODBUS_CODE_16_HEAD_LEN  7       // 0X10写多个寄存器报文头长度

//支持的Modbus功能码
enum{
	MODBUS_CODE_01		= 0x01,		      //0x01号，读线圈
	MODBUS_CODE_02		= 0x02,		      //0x02号，读开入
	MODBUS_CODE_03		= 0x03,		      //0x03号，读保持寄存器
	MODBUS_CODE_04       = 0x04,           // 0x04 读输入寄存器
	MODBUS_CODE_05       = 0x05,           // 0x05  写当个线圈
	MODBUS_CODE_06       = 0x06,           // 0x06  写单个寄存器
	MODBUS_CODE_15        = 0x0f,          // 0x0F  写多个线圈
	MODBUS_CODE_16        = 0x10,          // 0x10  写多个寄存器
	MODBUS_CODE_20        = 0x14,          // 0x14  读文件
	MODBUS_CODE_21        = 0x15,          // 0x15  写文件
	MODBUS_CODE_22        = 0x16,          // 0x16   标记写寄存器，Mask write register
	MODBUS_CODE_23        = 0x17,          // 0x17  读写多个寄存器
	MODBUS_CODE_43        = 0x2B         // 读设备标识	
};

//定义寄存器分类: yws@20230320: 没有使用
enum{
	MODBUS_REG_TIME			=0,			//时间信息
	MODBUS_REG_MEASURE		=1,			//测值信息
	MODBUS_REG_SETTING		=2,			//定值信息
	MODBUS_REG_DI			=3,			//开入信息
	MODBUS_REG_DO			=4,			//开出信息
	MODBUS_REG_SELFCHK		=5			//自检信息
};

//--定义异常码---
enum{
    MODBUS_ERR_MSG_NULL         = 0x00,                // 没有错误
    MODBUS_ERR_MSG_CODE         =0x01,                 // 错误的功能码
    MODBUS_ERR_MSG_ADDR         =0x02,                // 错误地址或错误的地址+数量
    MODBUS_ERR_MSG_VALUE       = 0x03,                // 错误的数量 or 错误的值
    MODBUS_ERR_OPERATOR          = 0x04                 // 读取数据错误
};

//--开入寄存器起始地址和数量---
#define  MODBUS_COIL_DI_STATUS_START_ADDR   0x1100
#define  MODBUS_COIL_DI_NUM                                 DI_REALCOUNT    // 实际的外部开入数量

//--开出寄存器起始地址和数量---
#define MODBUS_COIL_DO_STATUS_START_ADDR   0x1000
#define MODBUS_COIL_DO_STATUS_NUM                           DO_MAXCOUNT     // 实际外部开出数量


//--遥测值寄存器起始地址和数量---
#define  MODBUS_REG_MEAS_START_ADDR        0x2000
#define  MODBUS_REG_MEAS_NUM               MEAS_COM_NUM1                    // 定义在测量值的ID定义里

//--定值参数读写寄存器起始地址和数量---------
#define  MODBUS_REG_SETTING_READ_START_ADDR         0x3000
#define  MODBUS_REG_SETTING_WRITE_START_ADDR        0x3300
#define  MODBUS_REG_SETTING_NUM                     NUM_SETTINGS           // 定义在定值定义位置

//--SOE事件信息地址定义----
#define  MODBUS_REG_SOE_STATUS_SUM_ADDR          0x4000
#define  MODBUS_REG_SOE_STATUS_NUM               4

//--修改SOE事件状态地址定义---
#define  MODBUS_REG_SOE_STATUS_MODIFY_ADDR   0x4040
#define  MODBUS_REG_SOE_STATUS_MODIFY_NUM    2

//--Action SOE事件记录寄存器地址和数量-----
#define   MODBUS_REG_ACTSOE_START_ADDR          0x4100
#define   MODBUS_REG_ACTSOE_SECOND_ADDR         0x4118            // 这个地址需要根据ACTSOE事件长度进行修改，具体参见通信点表
#define   MODBUS_REG_NUM_OF_ONE_ACTSOE          (MODBUS_REG_ACTSOE_SECOND_ADDR-MODBUS_REG_ACTSOE_START_ADDR)
#define   ACTSOE_NUM                            NUM_ACTIONSOE

//--DI SOE事件记录寄存器地址和数量----
#define  MODBUS_REG_DISOE_START_ADDR              0x4500
#define  MODBUS_REG_DISOE_SECOND_ADDR             0x4507          // 这个地址需要根据DISOE事件长度进行修改，具体参见通信点表
#define  MODBUS_REG_NUM_OF_ONE_DISOE               (MODBUS_REG_DISOE_SECOND_ADDR-MODBUS_REG_DISOE_START_ADDR)
#define  DISOE_NUM                                 NUM_DIGITALSOE

//--遥控寄存器起始地址和数量-----
#define  MODBUS_COIL_DO_CTRL_START_ADDR          0x1800
#define  MODBUS_COIL_DO_CTRL_NUM                 DO_MAXCOUNT     // 实际的DO都允许遥控

//--装置系统参数读/写寄存器起始地址和数量----
#define  MODBUS_REG_PARA_READ_START_ADDR      0x2800
#define  MODBUS_REG_PARA_WRITE_START_ADDR     0x2830
#define  MODBUS_REG_PARA_NUM                  NUM_SYSCFGS 

//--系统时间读/写寄存器起始地址和数量------
#define  MODBUS_REG_SYSTIME_READ_START_ADDR       0x2900
#define  MODBUS_REG_SYSTIME_MODIFY_START_ADDR     0x2907
#define  MODBUS_REG_SYSTIME_NUM                   4



#endif

/* End of ModbusDefine.h ----------------------------------------------------------------------------------------------------*/

