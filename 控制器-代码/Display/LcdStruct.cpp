#include "MainInc.h"
#include "DispInc.h"
#include "LcdStruct.h"
#include <string.h>
#include <stdio.h>
#ifdef _DISP_CPU

/************************************************************************/
// 一些公共处理函数
/************************************************************************/

//在汉字库中查找
#define	NOFIND 0XFFFF       // 没找到汉字
uint16 FindCnCharIndex(uint16 code)
{
	uint16 low,mid,high;
	
	high=ZIKUNUM;
	low=0;
	high--;
	while(low<=high)
	{
		mid=(low+high)/2;
		if(code<zilib[mid].code)
			high=mid-1;
		else if(code>zilib[mid].code)
			low=mid+1;
		else
			return (mid);
	}
	return NOFIND;
}

//判断字符串格式
enum{
	TEXT_ALL_EN,		// 全英文
	TEXT_ALL_CN,		// 全汉字
	TEXT_EN_CN,			// 中应文混合
	TEXT_UNKNOW         // 未知
};

int8 JudgeStringText(const uint16 * pStr, uint16 nLen)
{
	int8 flagEN=FALSE;
	int8 flagCN=FALSE;
	for (int i=0;i<nLen;i++) {
		uint16 zi=pStr[i];
		if(zi>=CNZI_FIRST_INDEX)
		{
			flagCN=TRUE;
		}
		else if(zi!='\n' && zi!='\r' && zi!=' ' && zi!='\t')
		{
			flagEN=TRUE;
		}
	}

	// 全是英文字符
	if((flagCN==FALSE) && (flagEN==TRUE))
		return TEXT_ALL_EN;
	
	// 全是中文
	if( (flagCN==TRUE) && (flagEN==FALSE))
		return TEXT_ALL_CN;
	
	// 混和型字符串
	if((flagCN==TRUE) && (flagEN==TRUE))
		return TEXT_EN_CN;

	return TEXT_ALL_EN;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : FindStringFirstLine
//	函数功能 : 查找字符串数组第一行，将第一行长度返回，并将下以行存放在pNext中
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16  返回第一行字符个数
//	参数说明 : uint16 * pString,
//				 uint16 nLen
///////////////////////////////////////////////////////////////
uint16 FindStringFirstLine(const uint16 * pString, uint16 nLen, const uint16 ** pNext)
{
	int count=nLen;
	*pNext=NULL;
	int i;
	for (i=0;i<nLen;i++)
	{
		uint16 zi=pString[i];
		if(zi=='\r' || zi=='\n')
		{
			count=i;
			break;
		}
	}

	//查找下一行字符
	for (;i<nLen;i++)
	{
		uint16 zi=pString[i];
		if(zi!='\r' && zi!='\n')
		{
			*pNext=&pString[i];
			break;
		}
	}

	return count;
}

//计算文字行宽
uint16 GetStringLineWidth(const uint16 * pString, uint16 nLen)
{
	uint16 nWidth=0;
	for (int i=0;i<nLen;i++) 
	{
		if(pString[i]>=CNZI_FIRST_INDEX)
		{
			nWidth+=16;
		}
		else
		{
			nWidth+=8;
		}
	}

	return nWidth;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : String2Resource
//	所属类名 : 
//	函数功能 : 将字符串转换为资源数组的形式
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : uint16				实际数组长度
//	参数说明 : uint16 * pBuff,		资源数组
//				 char * pString,	字符串
//				 uint16 nBuffLen	资源数组长度
///////////////////////////////////////////////////////////////
uint16 String2Resource(uint16 * pBuff, const char * pString, uint16 nBuffLen)
{
	int count=0;
	int i=0;
	while (i<strlen(pString)) 
	{
		char c1=pString[i];
		char c2=pString[i+1];
		uint16 index=NOFIND;
		if( (c1 & 0x80) && ( c2&0x80 ))
		{
			//中文字符
			uint16 code= ((uint16)c1) | (((uint16)c2)<<8);
			index=FindCnCharIndex(code);
			if(index!=NOFIND)
			{
				index+=CNZI_FIRST_INDEX;
			}
			i+=2;
		}
		else	//英文字符
		{
			index=c1;
			i++;
		}

		if(index!=NOFIND)
		{
			if(count < nBuffLen)
			{
				pBuff[count++]=index;
			}
			else
			{
				break;	//退出
			}
		}
	}

	return count;
}


void TRect::NormalizeRect()
{
	LcdPos nTemp;
	if (left > right)
	{
		nTemp = left;
		left = right;
		right = nTemp;
	}
	if (top > bottom)
	{
		nTemp = top;
		top = bottom;
		bottom = nTemp;
	}
}

uint8 TRect::EqualRect(LPCLCDRECT lpRect) const
{
	return (left==lpRect->left && top==lpRect->top && right==lpRect->right && bottom==lpRect->bottom);
}

/************************************************************************/
//	TDC
//	绘图接口
//
/************************************************************************/
#ifdef LCD_BUFFER
TLcdBuffer TDC::m_LcdBuff;
#endif
uint8 TDC::m_nLcdLed=FALSE;

TDC::TDC()
{
#ifdef LCD_BUFFER
	memset(m_LcdBuff, 0, sizeof(TLcdBuffer));
#endif
}
TDC::~TDC()
{

}

//得到某一点的颜色
COLOR TDC::GetPixel(LcdPos x, LcdPos y)
{
	L_ASSERT(x>=0 && x<GetLCDWidth() && y>=0 && y<GetLCDHeight());
	
	//范围检查
	if(x>=GetLCDWidth() || y>=GetLCDHeight() || x<0 || y <0)
	{
		return COLOR_BK;
	}

#ifdef LCD_BUFFER
	if(m_LcdBuff[GetXIndex(x)][GetYIndex(y)] & GetYBitMask(y))
	{
		return COLOR_FR;
	}
	else
	{
		return COLOR_BK;
	}
#else
#error "LCD Do Not Support Read Pixel!"
#endif
}

//画点
void TDC::DrawPixel(LcdPos x, LcdPos y, COLOR cr/*=COLOR_FR*/)
{
	L_ASSERT(x>=0 && x<GetLCDWidth() && y>=0 && y<GetLCDHeight());

	//范围检查
	if(x>=GetLCDWidth() || y>=GetLCDHeight() || x<0 || y <0)
	{
		return;
	}

#ifdef LCD_BUFFER
	uint8& b=m_LcdBuff[GetXIndex(x)][GetYIndex(y)];
	if(cr==COLOR_FR)
	{
		b |= GetYBitMask(y);
	}
	else
	{
		b &= ~ GetYBitMask(y);
	}

	//写到液晶
	hd_LCD_WriteData(GetXIndex(x), GetYIndex(y), b);
#else
#error "LCD Do Not Support Read Pixel!"
#endif
}

void TDC::DrawPixelEx(LcdPos x, LcdPos y,COLOR cr, PEN pen/*=PEN_COPY*/)
{
	L_ASSERT(x>=0 && x<GetLCDWidth() && y>=0 && y<GetLCDHeight());

	//范围检查
	if(x>=GetLCDWidth() || y>=GetLCDHeight() || x<0 || y <0)
	{
		return;
	}

	switch(pen) {
	case PEN_COPY:
		{
			DrawPixel(x,y,cr);
		}
		break;
	case PEN_NOT:
		{
			//取液晶屏对应点当前颜色的反色
			DrawPixel(x,y,!GetPixel(x,y));
		}
		break;
	case PEN_OR:
		{
			//如果是1就画，如果是零，就和当前状态一致，不画
			if(cr==COLOR_FR)
				DrawPixel(x,y,cr);
		}
		break;
	case PEN_XOR:
		{
			cr ^= GetPixel(x,y);
			DrawPixel(x,y,cr);
		}
		break;
	case PEN_AND:
		{
			cr &= GetPixel(x,y);
			DrawPixel(x,y,cr);
		}
		break;
	}
}

void TDC::Redraw(void)
{
#ifdef LCD_BUFFER
	for (int col=0;col<GetLCDBufferWidth();col++) 
		for(int row=0;row<GetLCDBufferHeight();row++)
		{
			_LcdWriteData(col, row);
		}
#endif
}

void TDC::DrawLine(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr/*=COLOR_FR*/)
{
	int16 i;
	LcdPos  dx,dy,e;
	LcdPos x,y;
	
	L_ASSERT(x0<GetLCDWidth() && x1<GetLCDWidth() && 
				y0<GetLCDHeight() && y1<GetLCDHeight());

	//垂直线
	if(x0==x1)
	{
		if(y0>y1)
		{
			i=y0;
			y0=y1;
			y1=i;
		}

//		for (i=y0;i<y1;i++) {
//			DrawPixel(x0, i, cr);
//		}
		//可以按字节进行优化
		for (i=GetYIndex(y0); i<=GetYIndex(y1); i++) {
			LcdPos j;
			//检查是否完整的一个字节
			for (j=max(i*8, y0);j<=min((i+1)*8-1, y1);j++) {
				if(GetXIndex(x0)<GetLCDBufferWidth() && i<GetLCDBufferHeight()
					&& GetXIndex(x0)>=0 && i>=0)
				{
					if(cr==COLOR_FR)
					{
						m_LcdBuff[GetXIndex(x0)][i] |= GetYBitMask(j);
					}
					else
					{
						m_LcdBuff[GetXIndex(x0)][i] &= ~ GetYBitMask(j);
					}
				}

			}
			
			_LcdWriteData(x0, i);
		}
	}
	else if (y0==y1) // 水平线
	{
		if(x0>x1)
		{
			i=x0;
			x0=x1;
			x1=i;
		}
		
		for (i=x0;i<=x1;i++) {
			DrawPixel(i, y0, cr);
		}
	}
	else	//任意斜线
	{
		//交换直线的起始点
		if(x0>x1)
		{
			i=x0;
			x0=x1;
			x1=i;
			i=y0;
			y0=y1;
			y1=i;
		}
		
		dx=x1-x0;
		dy=y1-y0;
		e=-dx; x=x0; y=y0;    
		
		if(aabs(dy)<dx)                  //0<斜率的绝对值 <1
		{
			if(dy>0)                    //0<斜率<=1
			{
				for(i=0; i<=dx; i++)    
				{
					DrawPixel(x, y, cr);
					x+=1;
					e=e+dy+dy;
					if(e>=0)
					{
						y+=1;
						e=e-dx-dx;
					}
				}//end for
				
				return;
			}//end if
			
			if(dy<0)
			{			
				for(i=0; i<=dx; i++)    
				{
					DrawPixel(x, y, cr);
					x+=1;
					e=e-dy-dy;
					if(e>=0)
					{
						y-=1;
						e=e-dx-dx;
					}
				}//end for
				
				return;
			}//end if 
			
		}//end if
		else
		{
			if(dy>=0)                               // 无穷>斜率>1
			{
				e=-dy;
				for(i=0; i<=dy; i++)
				{
					DrawPixel(x, y, cr);
					y+=1;
					e=e+dx+dx;
					if(e>=0)
					{
						x+=1;
						e=e-dy-dy;
					}
				}//end for
				
				return;
			}//end if 
			
			if(dy<=0)
			{
				e=dy;
				for(i=0; i<=-dy; i++)
				{
					DrawPixel(x, y, cr);
					y-=1;
					e=e+dx+dx;
					if(e>=0)
					{
						x+=1;
						e=e+dy+dy;
					}
				}//end for
				return;
			}//endif		
		}//end else	
	}
}

void TDC::DrawLineEx(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr/*=COLOR_FR*/, PEN pen/*=PEN_COPY*/)
{
	L_ASSERT(x0<GetLCDWidth() && x1<GetLCDWidth() && 
				y0<GetLCDHeight() && y1<GetLCDHeight());

	switch(pen) {
	case PEN_COPY:
		{
			DrawLine(x0,y0,x1,y1,cr);
		}
		break;
	case PEN_OR:
		{
			if(cr==COLOR_FR)
				DrawLine(x0,y0,x1,y1,cr);
		}
		break;
	case PEN_XOR:
	case PEN_NOT:
	case PEN_AND:
		{
			//与液晶屏当前点颜色有关，需要进一部处理
			int16 i;
			LcdPos  dx,dy,e;
			LcdPos x,y;
			
			//垂直线
			if(x0==x1)
			{
				if(y0>y1)
				{
					i=y0;
					y0=y1;
					y1=i;
				}
				
				for (i=y0;i<=y1;i++) {
					DrawPixelEx(x0, i, cr, pen);
				}
			}
			else if (y0==y1) // 水平线
			{
				if(x0>x1)
				{
					i=x0;
					x0=x1;
					x1=i;
				}
				
				for (i=x0;i<=x1;i++) {
					DrawPixelEx(i, y0, cr, pen);
				}
			}
			else	//任意斜线
			{
				//交换直线的起始点
				if(x0>x1)
				{
					i=x0;
					x0=x1;
					x1=i;
					i=y0;
					y0=y1;
					y1=i;
				}
				
				dx=x1-x0;
				dy=y1-y0;
				e=-dx; x=x0; y=y0;    
				
				if(aabs(dy)<dx)                  //0<斜率的绝对值 <1
				{
					if(dy>0)                    //0<斜率<=1
					{
						for(i=0; i<=dx; i++)    
						{
							DrawPixelEx(x, y, cr,pen);
							x+=1;
							e=e+dy+dy;
							if(e>=0)
							{
								y+=1;
								e=e-dx-dx;
							}
						}//end for
						
						return;
					}//end if
					
					if(dy<0)
					{			
						for(i=0; i<=dx; i++)    
						{
							DrawPixelEx(x, y, cr,pen);
							x+=1;
							e=e-dy-dy;
							if(e>=0)
							{
								y-=1;
								e=e-dx-dx;
							}
						}//end for
						
						return;
					}//end if 
					
				}//end if
				else
				{
					if(dy>=0)                               // 无穷>斜率>1
					{
						e=-dy;
						for(i=0; i<=dy; i++)
						{
							DrawPixelEx(x, y, cr,pen);
							y+=1;
							e=e+dx+dx;
							if(e>=0)
							{
								x+=1;
								e=e-dy-dy;
							}
						}//end for
						
						return;
					}//end if 
					
					if(dy<=0)
					{
						e=dy;
						for(i=0; i<=-dy; i++)
						{
							DrawPixelEx(x, y, cr,pen);
							y-=1;
							e=e+dx+dx;
							if(e>=0)
							{
								x+=1;
								e=e+dy+dy;
							}
						}//end for
						return;
					}//endif		
				}//end else	
			}
		}
		break;
	}
}

void TDC::DrawBlock(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr/*=COLOR_FR*/)
{
	L_ASSERT(x0<GetLCDWidth() && x1<GetLCDWidth() && 
				y0<GetLCDHeight() && y1<GetLCDHeight());

	for (int x=x0;x<=x1;x++)
	{
		DrawLine(x, y0, x, y1, cr);
	}
}

void TDC::DrawBlockEx(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr/*=COLOR_FR*/, PEN pen/*=PEN_COPY*/)
{
	L_ASSERT(x0<GetLCDWidth() && x1<GetLCDWidth() && 
				y0<GetLCDHeight() && y1<GetLCDHeight());

	for (int x=x0;x<=x1;x++)
	{
		DrawLineEx(x, y0, x, y1, cr, pen);
	}
}

void TDC::DrawRect(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr/*=COLOR_FR*/)
{
	L_ASSERT(x0<GetLCDWidth() && x1<GetLCDWidth() && 
				y0<GetLCDHeight() && y1<GetLCDHeight());

	if(x0==x1)
	{
		DrawLine(x0,y0,x0,y1,cr);
	}
	else if(y0==y1)
	{
		DrawLine(x0,y1,x1,y0,cr);
	}
	else
	{
		DrawLine(x0, y0, x1,y0,cr);
		DrawLine(x1, y0, x1,y1,cr);
		DrawLine(x1, y1, x0,y1,cr);
		DrawLine(x0, y1, x0,y0,cr);
	}
}

void TDC::DrawRectEx(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr/*=COLOR_FR*/, PEN pen/*=PEN_COPY*/)
{
	L_ASSERT(x0<GetLCDWidth() && x1<GetLCDWidth() && 
				y0<GetLCDHeight() && y1<GetLCDHeight());

	if(x0==x1)
	{
		DrawLineEx(x0,y0,x0,y1, cr, pen);
	}
	else if(y0==y1)
	{
		DrawLineEx(x0,y1,x1,y0, cr, pen);
	}
	else
	{
		TRect rect(x0, y0, x1, y1);
		rect.NormalizeRect();
		DrawLineEx(rect.left, rect.top, rect.right, rect.top, cr, pen);
		DrawLineEx(rect.right, rect.top+1, rect.right, rect.bottom,cr, pen);
		DrawLineEx(rect.right-1, rect.bottom, rect.left, rect.bottom,cr, pen);
		DrawLineEx(rect.left, rect.bottom-1, rect.left, rect.top+1,cr, pen);
	}
}

static const uint8 mask1[]={0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x7F, 0xFF};

void TDC::_DrawByteArray(LcdPos x, LcdPos y, uint8 nH, uint8 nV, const uint8 * pBuff)
{

	if( (y&0x07) ==0 )
	{
		//如果纵向8对其的可以对其进行优化
		for (int col=0;col<nH;col++) {
			for (int row=0;row<nV;row++) {
				int X=GetXIndex(x)+col;
				int Y=GetYIndex(y)+row;
				if(X<GetLCDBufferWidth() && Y<GetLCDBufferHeight() && X>=0 && Y>=0)
				{
					m_LcdBuff[X][Y]=pBuff[col*nV+row];
					_LcdWriteData(X,Y);
				}
			}
		}
	}
	else
	{
		//不是对其的，进行优化处理比价复杂
		for (int col=0;col<nH;col++) {
			for (int row=0;row<nV;row++) {
				int index=col*nV+row;
				//对应到某两个字节的液晶缓冲中去
				int X=GetXIndex(x)+col;
				
				int Y1=GetYIndex(y)+row;
				int Y2=GetYIndex(y)+row+1;

				uint8 b=pBuff[index];
				
				//前一个字节的处理
				if(X<GetLCDBufferWidth() && Y1<GetLCDBufferHeight() && X>=0 && Y1>=0)
				{
					m_LcdBuff[X][Y1] = (m_LcdBuff[X][Y1] & (mask1[GetYBitPos(y)]) ) | ((b & (mask1[8-GetYBitPos(y)])) << GetYBitPos(y));
					_LcdWriteData(X,Y1);
				}
				//后一个字节的处理
				if(X<GetLCDBufferWidth() && Y2<GetLCDBufferHeight() && X>=0 && Y2>=0)
				{
					m_LcdBuff[X][Y2] = (m_LcdBuff[X][Y2] & (~mask1[GetYBitPos(y)]) ) | ((b & (~mask1[8-GetYBitPos(y)])) >> (8-GetYBitPos(y)));
					_LcdWriteData(X,Y2);
				}
			}
		}		
	}
}

void TDC::_DrawByteArrayEx(LcdPos x, LcdPos y, uint8 nH, uint8 nV, const uint8 * pBuff, PEN pen)
{
	
	if( (y&0x07) ==0 )
	{
		//如果纵向8对其的可以对其进行优化
		for (int col=0;col<nH;col++) {
			for (int row=0;row<nV;row++) {
				int X=GetXIndex(x)+col;
				int Y=GetYIndex(y)+row;
				if(X<GetLCDBufferWidth() && Y<GetLCDBufferHeight() && X>=0 && Y>=0)
				{
					
					switch(pen) {
					case PEN_COPY:
						m_LcdBuff[X][Y]=pBuff[col*nV+row];
						break;
					case PEN_NOT:
						m_LcdBuff[X][Y]=~pBuff[col*nV+row];
						break;
					case PEN_OR:
						m_LcdBuff[X][Y] |= pBuff[col*nV+row];
						break;
					case PEN_XOR:
						m_LcdBuff[X][Y] ^= pBuff[col*nV+row];
						break;
					case PEN_AND:
						m_LcdBuff[X][Y] &= pBuff[col*nV+row];
						break;
					}

					_LcdWriteData(X,Y);
				}
			}
		}
	}
	else
	{
		//不是对其的，进行优化处理比价复杂
		for (int col=0;col<nH;col++) {
			for (int row=0;row<nV;row++) {
				int index=col*nV+row;
				//对应到某两个字节的液晶缓冲中去
				int X=GetXIndex(x)+col;
				
				int Y1=GetYIndex(y)+row;
				int Y2=GetYIndex(y)+row+1;

				uint8 b=pBuff[index];

				//前一个字节的处理
				if(X<GetLCDBufferWidth() && Y1<GetLCDBufferHeight() && X>=0 && Y1>=0)
				{
					switch(pen) {
					case PEN_COPY:
						m_LcdBuff[X][Y1] = (m_LcdBuff[X][Y1] & (mask1[GetYBitPos(y)]) ) | ((b & (mask1[8-GetYBitPos(y)])) << GetYBitPos(y));
						break;
					case PEN_NOT:
						m_LcdBuff[X][Y1] = (m_LcdBuff[X][Y1] & (mask1[GetYBitPos(y)]) ) | (((~b) & (mask1[8-GetYBitPos(y)])) << GetYBitPos(y));
						break;
					case PEN_OR:
						m_LcdBuff[X][Y1] |= ((b & (mask1[8-GetYBitPos(y)])) << GetYBitPos(y));
						break;
					case PEN_XOR:
						m_LcdBuff[X][Y1] = (m_LcdBuff[X][Y1] & (mask1[GetYBitPos(y)]) ) | (( (m_LcdBuff[X][Y1]) ^ ((b & (mask1[8-GetYBitPos(y)])) << GetYBitPos(y)) ) & (~mask1[GetYBitPos(y)]));
						break;
					case PEN_AND:
						m_LcdBuff[X][Y1] &= ((b & (mask1[8-GetYBitPos(y)])) << GetYBitPos(y)) | mask1[GetYBitPos(y)];
						break;
					}
					
					_LcdWriteData(X,Y1);
				}
				//后一个字节的处理
				if(X<GetLCDBufferWidth() && Y2<GetLCDBufferHeight() && X>=0 && Y2>=0)
				{
					switch(pen) {
					case PEN_COPY:
						m_LcdBuff[X][Y2] = (m_LcdBuff[X][Y2] & (~mask1[GetYBitPos(y)]) ) | ((b & (~mask1[8-GetYBitPos(y)])) >> (8-GetYBitPos(y)));
						break;
					case PEN_NOT:
						m_LcdBuff[X][Y2] = (m_LcdBuff[X][Y2] & (~mask1[GetYBitPos(y)]) ) | (((~b) & (~mask1[8-GetYBitPos(y)])) >> (8-GetYBitPos(y)));
						break;
					case PEN_OR:
						m_LcdBuff[X][Y2] |=  ((b & (~mask1[8-GetYBitPos(y)])) >> (8-GetYBitPos(y)));
						break;
					case PEN_XOR:
						m_LcdBuff[X][Y2] = (m_LcdBuff[X][Y2] & (~mask1[GetYBitPos(y)]) ) | (( (m_LcdBuff[X][Y2]) ^ ((b & (~mask1[8-GetYBitPos(y)])) >> (8-GetYBitPos(y))) ) & (mask1[GetYBitPos(y)]));
						break;
					case PEN_AND:
						m_LcdBuff[X][Y2] &=  ((b & (~mask1[8-GetYBitPos(y)])) >> (8-GetYBitPos(y))) | (~mask1[GetYBitPos(y)]);
						break;
					}

					_LcdWriteData(X,Y2);
				}
			}
		}		
	}
}

void TDC::DrawIcon(LcdPos x, LcdPos y, uint16 iIconID, PEN pen/*=PEN_COPY*/)
{
	L_ASSERT(iIconID< NUM_ICON);
	
	const TIconResource * pIcon=&IconRes[iIconID];
	
	int nH=pIcon->nWidth;
	int nV=pIcon->nHeight / 8+(pIcon->nHeight%8==0?0:1);
	
	if(pen==PEN_COPY)
		_DrawByteArray(x,y,nH,nV,pIcon->pBmp);
	else
		_DrawByteArrayEx(x,y,nH,nV,pIcon->pBmp, pen);
}

//画一个英文文字函数
void TDC::DrawEnChar(LcdPos x, LcdPos y, char ch, PEN pen/*=PEN_COPY*/)
{
	if(ch<0x20 || (ch-0x20)>=NUM_ENCHAR || ch=='\t')
	{
		ch=' ';
	}
	if(pen==PEN_COPY)
		_DrawByteArray(x,y,8,2,asclib16_8[ch-0x20]); //yws@2015-10-04:字符是2行8列
	else
		_DrawByteArrayEx(x,y,8,2,asclib16_8[ch-0x20], pen);
}


void TDC::DrawCnChar(LcdPos x, LcdPos y, uint16 iID, PEN pen/*=PEN_COPY*/)
{
	L_ASSERT(iID <ZIKUNUM);
	if(pen==PEN_COPY)
		_DrawByteArray(x,y,16,2,zilib[iID].m); //yws@2015-10-04:汉字是2行16列
	else
		_DrawByteArrayEx(x,y,16,2,zilib[iID].m, pen);
}

void TDC::DrawChar(LcdPos x, LcdPos y, uint16 index, PEN pen/*=PEN_COPY*/)
{
	if( index< CNZI_FIRST_INDEX)
	{
		DrawEnChar(x,y,index,pen);
	}
	else
	{
		DrawCnChar(x,y,index-CNZI_FIRST_INDEX,pen);
	}
}

void TDC::DrawCnCharCode(LcdPos x, LcdPos y, uint16 code, PEN pen/*=PEN_COPY*/)
{
	int nID=FindCnCharIndex(code);
	if(nID != NOFIND)
		DrawCnChar(x,y,nID,pen);
}

void TDC::DrawCharCode(LcdPos x, LcdPos y, uint16 code, PEN pen/*=PEN_COPY*/)
{
	if(code>=256)
	{
		//中文字符
		DrawCnCharCode(x,y,code,pen);
	}
	else
	{
		//英文字符
		DrawEnChar(x,y,code,pen);
	}
}

//最简单的绘制字符串的函数，不需要换行处理，返回本行占用空间范围
LCDRECT TDC::_DrawString(LcdPos x, LcdPos y, const uint16 * pCode, uint16 nLen, PEN pen/*=PEN_COPY*/)
{
	LCDRECT rect;
	rect.right=rect.left=x;
	rect.top=rect.bottom=y;
	
	if(x>=GetLCDWidth() || y>= GetLCDHeight())
	{
		return rect;
	}
	
	int8 nTextStyle=JudgeStringText(pCode, nLen);

	switch(nTextStyle) {
	case TEXT_ALL_EN:
//		rect.bottom+=8;
//		break;
	case TEXT_ALL_CN:
	case TEXT_EN_CN:
		rect.bottom+=16;
		break;
	}
	
	for (int i=0;i<nLen;i++) {
		uint16 zi=pCode[i];
		if(zi>=CNZI_FIRST_INDEX)
		{
			//中文
			DrawCnChar(rect.right, rect.top, zi-CNZI_FIRST_INDEX, pen);
			rect.right+=16;	//右移16象素
		}
		else //英文
		{
		  //yws@2015-10-04:因为英文字符和中文字符的高度一样，
		  // 所以中英文混合字符串中英文字符和纯英文字符的显示是一样的。
		  DrawEnChar(rect.right, rect.top,zi,pen);
			rect.right+=8;
			/*
			switch(nTextStyle) {
			case TEXT_ALL_EN:
				DrawEnChar(rect.right, rect.top,zi,pen);
				rect.right+=8;
				break;
			case TEXT_EN_CN:
				//上半部填充空格
//				DrawEnChar(rect.right, rect.top,' ',pen);
				//下半部写英文字符
//				DrawEnChar(rect.right, rect.top+8,zi,pen);
				DrawEnChar(rect.right, rect.top,zi,pen);
				rect.right+=8;				
				break;
			default:
				L_ASSERT(FALSE);	//不可能出现这种情况
			}*/
		}
	}

	return rect;
}

//绘制字符串资源
void TDC::DrawString(LcdPos x, LcdPos y, uint16 uStringResID, PEN pen/*=PEN_COPY*/, ALIGN nAlign/*=ALIGN_LEFT*/)
{
	L_ASSERT(uStringResID<NUM_STRINGRESOURCE);
	const TStringResource * pStrRes=&StringRes[uStringResID];
	switch(GetSysCfgValue(ID_SYS_LANGUAGE)) {
	case LANG_EN:
		//输出英文字符
		DrawString(x,y,pStrRes->en, pen, nAlign);
		break;
	default:		//默认输出中文
		DrawStringA(x,y,pStrRes->cn, pStrRes->cnlen, pen, nAlign);
	}
}
//绘制字符串 char *
void TDC::DrawString(LcdPos x, LcdPos y, const char * pString, PEN pen/*=PEN_COPY*/, ALIGN nAlign/*=ALIGN_LEFT*/)
{
	//将字符串转换为资源数组的形式
	uint16 str[STRING_MAXLEN];
	uint16 nLen=String2Resource(str, pString, STRING_MAXLEN);
	DrawStringA(x, y, str, nLen, pen, nAlign);
}

//以资源数组的形式
void TDC::DrawStringA(LcdPos x, LcdPos y, const uint16 * pCode, uint16 nLen, PEN pen/*=PEN_COPY*/, ALIGN nAlign/*=ALIGN_LEFT*/)
{
	const uint16 * pNext=pCode;
	while(pNext!=NULL)
	{
		const uint16 * pTemp;
		uint16 n=FindStringFirstLine(pNext, nLen-(pNext-pCode), &pTemp);
		LCDRECT rect;
		switch(nAlign) {
		case ALIGN_LEFT:
			{
				rect=_DrawString(x,y,pNext, n, pen);
				y=rect.bottom+1;
			}
			break;
		case ALIGN_RIGHT:
			{
				uint16 nWidth=GetStringLineWidth(pNext, n);
				rect=_DrawString(x-nWidth,y,pNext, n, pen);
				y=rect.bottom+1;				
			}
			break;
		case ALIGN_CENTER:
			{
				uint16 nWidth=GetStringLineWidth(pNext, n);
				rect=_DrawString(x-nWidth/2,y,pNext, n, pen);
				y=rect.bottom+1;
			}
			break;
		}
		pNext=pTemp;
	}
}

//液晶重挥
void TDC::ClearScreen(void)
{
	//清缓冲
#ifdef LCD_BUFFER
	memset(m_LcdBuff, 0, sizeof(m_LcdBuff));
#endif
	//清液晶
	hd_LCD_ClearScreen();
}

void TDC::ClearSomeScreen(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1)
{
	//清部分缓冲区
#ifdef LCD_BUFFER
    for (int j=x0; j<=x1; j++)
			for (int i=(y0/8); i<=(y1/8); i++)
				m_LcdBuff[j][i] = 0;
#endif
    //清液晶
    hd_LCD_ClearSomeScreen(x0, y0>>3, x1,  y1>>3);
}


//////////////////////////////////////////////////////////////////////
// TDCEx Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

TDCEx::TDCEx()
{

}

TDCEx::~TDCEx()
{

}

void TDCEx::NumberValue(uint8 x, uint8 y, int32 value,  uint8 point,uint8 width,uint8 pen, uint8 Align)
{
	static char str[32];
  Int32FloatToStringConstLen( value, point, width,str);
	DrawString(x,y,str,pen, Align);	
}

// 保存整个屏幕区的像素信息
void TDCEx::SaveScreen(TLcdBuffer& LcdBuff)
{
    memcpy(LcdBuff,m_LcdBuff,sizeof(TLcdBuffer));
}

// 设置整个屏幕区的像素信息
void TDCEx::RestoreScreen(const TLcdBuffer& LcdBuff)
{
    memcpy(m_LcdBuff,LcdBuff,sizeof(TLcdBuffer));	
	Redraw();
}

// 显示操作进行中
void TDCEx::DrawProcess(void)
{
	ClearScreen();
	DrawString(1,GetLCDHeight()/2-8,ID_STRING_OPERATING);// 信息
	// 显示边框
	DrawRect(0,GetLCDHeight()/2-16,127,GetLCDHeight()/2+16);
	// 显示信息图标
	DrawIcon(GetLCDWidth()-24,GetLCDHeight()/2,ID_ICON_INFO);
}


//////////////////////////////////////////////////////////////////////
// Data convert functions
//////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////
//	函 数 名 : Uint32ToString
//	函数功能 : 将整数值转换为字符串
//	处理过程 : 
//	备    注 : 
//	时    间 : 
//	返 回 值 : void
//	参数说明 : uint32 value   要转换的数
//			   char *pValue   存放结果的字符数组
///////////////////////////////////////////////////////////////
void Uint32ToString(uint32 value, char *pValue)
{
	sprintf(pValue, "%u", value);
}


///////////////////////////////////////////////////////////////
//	函 数 名 : Int32FloatToString
//	函数功能 : 将定点数转为字字符串。
//	处理过程 : 
//	备    注 : 
//	时    间 : 
//	返 回 值 : void
//	参数说明 : uint32 value    要转换的数，可正可负
//             uint8 iPoint   小数位数,要求不超过3位
//			   char *pValue   存放结果的字符数组
///////////////////////////////////////////////////////////////
void Int32FloatToString(int32 value,uint8 iPoint,char *pValue) 
{
	if(value>=0)
	{
		// 有小数部分
		if(iPoint)
		{
			char * pTemp=isprintf("%%d.%%0%dd", iPoint);
			sprintf(pValue, pTemp, value/TenMultiple[iPoint], value%TenMultiple[iPoint]);
		}
		else
		{
			sprintf(pValue, "%d", value);
		}
	}
	else
	{// 负数处理
		
		// 有小数部分
		if(iPoint)
		{
			char * pTemp=isprintf("-%%d.%%0%dd", iPoint);
			sprintf(pValue, pTemp, aabs(value)/TenMultiple[iPoint], aabs(value)%TenMultiple[iPoint]);
		}
		else
		{
			sprintf(pValue, "-%d", aabs(value));
		}
	}
	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Int32FloatToStringConstLen
//	函数功能 : 将定点数转为字字符串,并且保证字符串为定长，如果转换结果小于设定的字符串长度,
//             则在前面扩充空格，如果超过，则直接输出.
//	处理过程 : 
//	备    注 : 
//	时    间 : 
//	返 回 值 : void
//	参数说明 : uint32 value   要转换的数，可正可负
//             uint8 iPoint   小数位数,要求不超过3位
//			   char *pValue   存放结果的字符数组
///////////////////////////////////////////////////////////////
void Int32FloatToStringConstLen(int32 value,uint8 iPoint,uint8 iWidth,char *pValue)
{
	int i;
	uint8 actlen,length;
	Int32FloatToString(value,iPoint,pValue);
	actlen=strlen(pValue);//字符串的实际长度
	if(actlen<iWidth)
	{
		length=iWidth-actlen;  //要扩充的长度
		for(i=actlen;i>=0;i--)
		{
			pValue[i+length]=pValue[i];
		}
		
		for(i=0;i<length;i++)
		{
			pValue[i]=' ';//空格
		}
	}
}

#endif //_DISP_CPU
