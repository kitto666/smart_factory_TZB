/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : drv_helper.h
*@Brief     : 一些辅助函数
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-23
*@Note      :
*
*=======================================================================*/
#ifndef		__DRV_HELPER_H
#define		__DRV_HELPER_H


int32 string_length(const uint8 string[]);
int32 string_copy(uint8 copy[], const uint8 string[]);
int32 string_cat(uint8 copy[], const uint8 string[]);

int32 array_copy(uint8 copy[], const uint8 source[], int32 length);
int32 array_set(uint8 buf[], uint8 ch, int32 len);

int8  array_cmp(uint8* pBuffer1, uint8* pBuffer2, uint16 BufferLength);



#endif

/*End of defintion file: drv_helper.h ----------------------------------*/

