/*======================================================================
*@CopyRight : 南京歌阳电力科技有限公司
*@FileName  : drv_helper.c
*@Brief     : 一些辅助函数
*@Version   : V1.00
*@Author    : wshyao@126.com
*@Date      : 2015-07-23
*@Note      :
*
*=======================================================================*/

#include	"board.h"


int32 string_length(const uint8 string[])		//计算字符串长度
{
	int32	length;
	
	length = strlen((char *)string);
	
	return length;
}

int32 string_copy(uint8 copy[], const uint8 string[])	//字符串拷贝
{
	int32	length;
	
	length = (int)strcpy((char *)copy, (char *)string);
	
	return length;
}

int32 string_cat(uint8 copy[], const uint8 string[])	//字符串追加
{
	int32	length;
	
	length = (int)strcat((char *)copy, (char *)string);
	
	return length;
}

int32 array_copy(uint8 copy[], const uint8 source[], int32 length)
{
	if(source == NULL || copy == NULL || length < 0)
	{
		length = 0;
	}
	else
	{
		memcpy(copy, source, length);
	}
	
	return length;
}

int32 array_set(uint8 buf[], uint8 ch, int32 len)
{
	int32	i;
	
	for(i = 0; i < len; i ++)
	{
		buf[i] = ch;
	}
		
	return len;
}

/**
  * @brief  Compares two buffers.
  * @param  pBuffer1, pBuffer2: buffers to be compared.
  * @param  BufferLength: buffer's length
  * @retval TRUE: pBuffer1 identical to pBuffer2
  *         FALSE: pBuffer1 differs from pBuffer2
  */
int8  array_cmp(uint8* pBuffer1, uint8* pBuffer2, uint16 BufferLength)
{
  while(BufferLength--)
  {
    if(*pBuffer1 != *pBuffer2)
    {
      return FALSE;
    }
    
    pBuffer1++;
    pBuffer2++;
  }

  return TRUE;  
}


/*End -----------------------------------------------------------------------*/

