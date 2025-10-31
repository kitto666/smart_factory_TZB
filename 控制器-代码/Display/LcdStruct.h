///////////////////////////////////////////////////////////////
//	文 件 名 : LcdStruct.h
//	文件功能 : 定义液晶显示数据结构
//	作    者 : 仲伟
//	创建时间 : 2005年9月23日
//	项目名称 : LcmDisp
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _LCDSTRUCT_H
#define _LCDSTRUCT_H
#ifdef _DISP_CPU

//定义是否允许保存LCD buffer
#define LCD_BUFFER

//坐标位置
#ifndef LcdPos
#	define LcdPos int16
#endif

//定义颜色
#ifndef COLOR
#	define COLOR int8
#endif

//定义画笔
#ifndef PEN
#	define PEN int8
#endif

#ifndef ALIGN
#	define ALIGN int8
#endif

//画笔颜色
enum{
	COLOR_BK	=0,		//背景色
	COLOR_FR	=1		//前景色
};

// 画笔模式
enum{
	PEN_COPY,		// 直接copy样子
	PEN_NOT,		// NOT
	PEN_OR,			// OR
    PEN_XOR,        // XOR
	PEN_AND			//AND
};

// 对齐方式
enum{
	ALIGN_LEFT,     //左对齐
	ALIGN_CENTER,   //居中对齐
	ALIGN_RIGHT     //右对齐
};

//根据 X 坐标位置，计算出缓冲区相应的索引
#define GetXIndex(x) (x)
//Y的索引
#define GetYIndex(y)  (((LcdPos)(y))>>3)
// Y点在八位中的位
#define GetYBitPos(y) (((uint8)(y)) & 0x07)
// Y点在八位中的Mask 0x10形式
#define GetYBitMask(y) (1<<GetYBitPos(y))

/******************
1. 由于液晶的编排方式的列方式，如下图所示
	|||||||||||...
	|||||||||||...
	|||||||||||...
	|||||||||||...
	128 * 64点阵的液晶，按列划分，上图一个竖线表示一个字节，控制时是以这个字节为对象的。
	因此字节的划分为128*64个字节
*******************/
//计算显示缓冲区长宽
#define GetLCDBufferWidth(ignore) LCD_WIDTH
#define GetLCDBufferHeight(ignore) (LCD_HEIGHT>>3)  // (64/8)=4

//得到液晶的长宽
#define GetLCDWidth(ignore) LCD_WIDTH
#define GetLCDHeight(ignore) LCD_HEIGHT

// 得到液晶的最大列数和最大行数
#define  GetLcdMaxCols(ignore)  (LCD_MAX_COLS)
#define  GetLcdMaxRows(ignore)  (LCD_MAX_ROWS)

//定义字符串最大长度
#define STRING_MAXLEN 256

//汉字库索引启示地址
#define CNZI_FIRST_INDEX 10000

#define LCD_LED_ON_TIME 30000		//定时液晶灯点亮时间 30秒

typedef uint8 TLcdBuffer[GetLCDBufferWidth()][GetLCDBufferHeight()];

typedef struct tagLCDRECT
{
    LcdPos    left;
    LcdPos    top;
    LcdPos    right;
    LcdPos    bottom;
} LCDRECT, *LPLCDRECT;

typedef const LCDRECT* LPCLCDRECT;    // pointer to read/only RECT

typedef struct tagLCDPOINT
{
    LcdPos  x;
    LcdPos  y;
} LCDPOINT, *LPLCDPOINT;

typedef const LCDPOINT* LPCLCDPOINT;

typedef struct tagLCDSIZE
{
    LcdPos     cx;
    LcdPos     cy;
} LCDSIZE, *LPLCDSIZE;

typedef const LCDSIZE* LPCLCDSIZE;

class TPoint;
class TRect;
/////////////////////////////////////////////////////////////////////////////
// TSize - An extent, similar to Windows SIZE structure.
class TSize : public LCDSIZE
{
public:

// Constructors
	// construct an uninitialized size
	TSize()
	{ cx=0;cy=0; }
	// create from two integers
	TSize(LcdPos initCX, LcdPos initCY)
	{ cx=initCX;cy=initCY; }
	// create from another size
	TSize(LCDSIZE initSize)
	{ *(LCDSIZE*)this = initSize; }
	// create from a point
	TSize(LCDPOINT initPt)
	{ *(LCDPOINT*)this = initPt; }

// Operations
	uint8 operator==(LCDSIZE size) const
	{ return (cx == size.cx && cy == size.cy);}

	uint8 operator!=(LCDSIZE size) const
	{ return (cx != size.cx || cy != size.cy); }
	void operator+=(LCDSIZE size)
	{ cx += size.cx; cy += size.cy; }
	void operator-=(LCDSIZE size)
	{ cx -= size.cx; cy -= size.cy; }
// Operators returning CSize values
	TSize operator+(LCDSIZE size) const
	{ return TSize(cx + size.cx, cy + size.cy); }
	TSize operator-(LCDSIZE size) const
	{ return TSize(cx - size.cx, cy - size.cy); }
	TSize operator-() const
	{ return TSize(-cx, -cy); }
// Operators returning CPoint values
	inline TPoint operator+(LCDPOINT point) const;
	inline TPoint operator-(LCDPOINT point) const;
// Operators returning CRect values
	inline TRect operator+(const LCDRECT* lpRect) const;
	inline TRect operator-(const LCDRECT* lpRect) const;
};

/////////////////////////////////////////////////////////////////////////////
// TPoint - A 2-D point, similar to Windows POINT structure.

class TPoint : public tagLCDPOINT
{
public:
// Constructors

	// create an uninitialized point
	TPoint()
	{ x=0;y=0; }
	// create from two integers
	TPoint(LcdPos initX, LcdPos initY)
	{ x=initX;y=initY; }
	// create from another point
	TPoint(LCDPOINT initPt)
	{ *(LCDPOINT*)this = initPt; }
	// create from a size
	TPoint(LCDSIZE initSize)
	{ *(LCDSIZE*)this = initSize; }
// Operations

// translate the point
	void Offset(LcdPos xOffset, LcdPos yOffset)
	{ x += xOffset; y += yOffset; }	

	void Offset(LCDPOINT point)
	{ x += point.x; y += point.y; }

	void Offset(LCDSIZE size)
	{ x += size.cx; y += size.cy; }

	uint8 operator==(LCDPOINT point) const
	{ return (x == point.x && y == point.y); }

	uint8 operator!=(LCDPOINT point) const
	{ return (x != point.x || y != point.y); }
	
	void operator+=(LCDSIZE size)
	{ x += size.cx; y += size.cy; }
	
	void operator-=(LCDSIZE size)
	{ x -= size.cx; y -= size.cy; }
	
	void operator+=(LCDPOINT point)
	{ x += point.x; y += point.y; }
	
	void operator-=(LCDPOINT point)
	{ x -= point.x; y -= point.y; }

// Operators returning CPoint values
	TPoint operator+(LCDSIZE size) const
	{ return TPoint(x + size.cx, y + size.cy); }

	TPoint operator-(LCDSIZE size) const
	{ return TPoint(x - size.cx, y - size.cy); }
	
	TPoint operator-() const
	{ return TPoint(-x, -y); }

	TPoint operator+(LCDPOINT point) const
	{ return TPoint(x + point.x, y + point.y); }

// Operators returning CSize values
	TSize operator-(LCDPOINT point) const
	{ return TSize(x - point.x, y - point.y); }

// Operators returning CRect values
	inline TRect operator+(const LCDRECT* lpRect) const;
	inline TRect operator-(const LCDRECT* lpRect) const;
};

/////////////////////////////////////////////////////////////////////////////
// TRect - A 2-D rectangle, similar to Windows RECT structure.

class TRect : public tagLCDRECT
{
public:

// Constructors

	// uninitialized rectangle
	TRect()
	{ left=right=bottom=top=0; }
	// from left, top, right, and bottom
	TRect(LcdPos l, LcdPos t, LcdPos r, LcdPos b)
	{ left = l; top = t; right = r; bottom = b; }
	// copy constructor
	TRect(const LCDRECT& srcRect)
	{ *(LCDRECT*)this = srcRect; }
	// from a pointer to another rect
	TRect(LPCLCDRECT lpSrcRect)
	{*(LCDRECT*)this = *lpSrcRect;}
	// from a point and size
	TRect(LCDPOINT point, LCDSIZE size)
	{ right = (left = point.x) + size.cx; bottom = (top = point.y) + size.cy; }
	// from two points
	TRect(LCDPOINT topLeft, LCDPOINT bottomRight)
	{ left = topLeft.x; top = topLeft.y;
		right = bottomRight.x; bottom = bottomRight.y; }
// Attributes (in addition to RECT members)

	// retrieves the width
	int Width() const
	{ return right - left; }
	// returns the height
	int Height() const
	{ return bottom - top; }
	// returns the size
	TSize Size() const
	{ return TSize(right - left, bottom - top); }
	// reference to the top-left point
	TPoint& TopLeft()
	{ return *((TPoint*)this); }
	// reference to the bottom-right point
	TPoint& BottomRight()
	{ return *((TPoint*)this+1); }
	// const reference to the top-left point
	const TPoint& TopLeft() const
	{ return *((TPoint*)this); }
	// const reference to the bottom-right point
	const TPoint& BottomRight() const
	{ return *((TPoint*)this+1); }
	// the geometric center point of the rectangle
	TPoint CenterPoint() const
	{ return TPoint((left+right)/2, (top+bottom)/2); }
	// swap the left and right
	static void SwapLeftRight(LPLCDRECT lpRect)
	{ LcdPos temp = lpRect->left; lpRect->left = lpRect->right; lpRect->right = temp; }
	void SwapLeftRight()
	{ SwapLeftRight(LPLCDRECT(this)); }
	// convert between CRect and LPRECT/LPCRECT (no need for &)
	operator LPLCDRECT()
	{ return this; }
	operator LPCLCDRECT() const
	{ return this; }

	// returns TRUE if rectangle has no area
	uint8 IsRectEmpty() const
	{ return (left==right && top==bottom);}
	// returns TRUE if rectangle is at (0,0) and has no area
	uint8 IsRectNull() const
	{ return (left == 0 && right == 0 && top == 0 && bottom == 0); }
	// returns TRUE if point is within rectangle
	uint8 PtInRect(LCDPOINT point) const
	{ return (point.x >=left && point.x<=right && point.y>=top && point.y<=bottom); }
// Operations

	// set rectangle from left, top, right, and bottom
	void SetRect(LcdPos x1, LcdPos y1, LcdPos x2, LcdPos y2)
	{ left=x1;right=x2;top=y1;bottom=y2;}
	void SetRect(LCDPOINT topLeft, LCDPOINT bottomRight)
	{ left=topLeft.x;right=bottomRight.x;top=topLeft.y;bottom=bottomRight.y;}
	// empty the rectangle
	void SetRectEmpty()
	{ left=0;right=0;top=0;bottom=0; }
	// copy from another rectangle
	void CopyRect(LPCLCDRECT lpSrcRect)
	{ *(LCDRECT*)this = *lpSrcRect; }
	uint8 EqualRect(LPCLCDRECT lpRect) const;
	// inflate rectangle's width and height without
	// moving its top or left
	void InflateRect(LcdPos x, LcdPos y)
	{ left -= x;right+=x;top-=y;bottom+=y; }
	void InflateRect(LCDSIZE size)
	{ InflateRect(size.cx,size.cy); }
	void InflateRect(LPCLCDRECT lpRect)
	{InflateRect(lpRect->left, lpRect->top, lpRect->right, lpRect->bottom);}
	void InflateRect(LcdPos l, LcdPos t, LcdPos r, LcdPos b)
	{left -= l;right+=r;top-=t;bottom+=b;}
	// deflate the rectangle's width and height without
	// moving its top or left
	void DeflateRect(LcdPos x, LcdPos y)
	{ left += x;right-=x;top+=y;bottom-=y; }
	void DeflateRect(LCDSIZE size)
	{ DeflateRect(size.cx, size.cy); }
	void DeflateRect(LPCLCDRECT lpRect)
	{DeflateRect(lpRect->left, lpRect->top, lpRect->right, lpRect->bottom);}
	void DeflateRect(LcdPos l, LcdPos t, LcdPos r, LcdPos b)
	{left += l;right-=r;top+=t;bottom-=b;}
	// translate the rectangle by moving its top and left
	void OffsetRect(LcdPos x, LcdPos y)
	{ left += x;right+=x;top+=y;bottom+=y; }
	void OffsetRect(LCDSIZE size)
	{ OffsetRect(size.cx, size.cy); }
	void OffsetRect(LCDPOINT point)
	{ OffsetRect(point.x, point.y); }
	void NormalizeRect();


// Additional Operations
	void operator=(const LCDRECT& srcRect)
	{ *(LCDRECT*)this = srcRect; }
	uint8 operator==(const LCDRECT& rect) const
	{ return EqualRect(&rect); }
	uint8 operator!=(const LCDRECT& rect) const
	{ return !EqualRect(&rect); }
	void operator+=(LCDPOINT point)
	{OffsetRect(point);}
	void operator+=(LCDSIZE size)
	{OffsetRect(size);}
	void operator+=(LPCLCDRECT lpRect)
	{InflateRect(lpRect);}
	void operator-=(LCDPOINT point)
	{OffsetRect(-point.x, -point.y);}
	void operator-=(LCDSIZE size)
	{OffsetRect(-size.cx, -size.cy);}
	void operator-=(LPCLCDRECT lpRect)
	{ DeflateRect(lpRect); }

// Operators returning CRect values
	TRect operator+(LCDPOINT point) const
	{TRect rect(*this); rect.OffsetRect(point); return rect; }
	TRect operator-(LCDPOINT point) const
	{TRect rect(*this); rect.OffsetRect(-point.x, -point.y); return rect; }
	TRect operator+(LCDSIZE size) const
	{TRect rect(*this); rect.OffsetRect(size); return rect; }
	TRect operator-(LCDSIZE size) const
	{TRect rect(*this); rect.OffsetRect(-size.cx, -size.cy); return rect; }
	TRect operator+(LPCLCDRECT lpRect) const
	{ TRect rect(this); rect.InflateRect(lpRect); return rect; }
	TRect operator-(LPCLCDRECT lpRect) const
	{ TRect rect(this); rect.DeflateRect(lpRect); return rect; }
};

/////////////////////////////////////////////////////////////////////////////
// inline functions

//TPoint Inline
inline TPoint TSize::operator+(LCDPOINT point) const
{
	return TPoint(cx + point.x, cy + point.y);
}

inline TPoint TSize::operator-(LCDPOINT point) const
{
	return TPoint(cx - point.x, cy - point.y);
}

inline TRect TSize::operator+(const LCDRECT* lpRect) const
{
	return TRect(lpRect) + (TSize)*this;
}

inline TRect TSize::operator-(const LCDRECT* lpRect) const
{
	return TRect(lpRect) - (TSize)*this;
}

inline TRect TPoint::operator+(const LCDRECT* lpRect) const
{
	{ return TRect(lpRect) + (TPoint)*this; }
}

inline TRect TPoint::operator-(const LCDRECT* lpRect) const
{
	{ return TRect(lpRect) - (TPoint)*this; }
}


//定义光标位置数据数据结构
typedef struct
{
	LcdPos Row;			//行 
	LcdPos Col;			//列
} TCursorStruct;

//定义菜单链接
typedef struct  
{
	uint16		nMenuID;          //菜单ID号
	uint16		nResourceID;      //菜单项名字
}TMenuStruct;

///////////////////////////////////////////////////////////////
//	类    名 : TDC
//	基    类 : 
//	描    述 : 用于界面显示的画板
//	功    能 : 
//	历史记录 : 
//	使用说明 : 
//	作    者 : 仲伟
//	时    间 : 2005年9月23日
//	备    注 : 
///////////////////////////////////////////////////////////////
class TDC{
public:
	TDC();
	~TDC();
/******* 绘图函数 *******/
public:
	//画线
	void DrawLine(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr=COLOR_FR);
	void DrawLineEx(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr=COLOR_FR, PEN pen=PEN_COPY);
	//画块
	void DrawBlock(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr=COLOR_FR);
	void DrawBlockEx(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr=COLOR_FR, PEN pen=PEN_COPY);
	void DrawBlock(const LCDRECT& rect, COLOR cr=COLOR_FR)
	{
		DrawBlock(rect.left, rect.top, rect.right, rect.bottom, cr);
	}

	void DrawBlockEx(const LCDRECT& rect, COLOR cr=COLOR_FR, PEN pen=PEN_COPY)
	{
		DrawBlockEx(rect.left, rect.top, rect.right, rect.bottom, cr , pen);
	}
	//画矩形框
	void DrawRect(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr=COLOR_FR);
	void DrawRectEx(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1, COLOR cr=COLOR_FR, PEN pen=PEN_COPY);
	void DrawRect(const LCDRECT& rect, COLOR cr=COLOR_FR)
	{
		DrawRect(rect.left, rect.top, rect.right, rect.bottom, cr);
	}

	void DrawRectEx(const LCDRECT& rect, COLOR cr=COLOR_FR, PEN pen=PEN_COPY)
	{
		DrawRectEx(rect.left, rect.top, rect.right, rect.bottom, cr , pen);
	}	
	//画图标
	void DrawIcon(LcdPos x, LcdPos y, uint16 iIconID, PEN pen=PEN_COPY);

	//画字函数
	void DrawChar(LcdPos x, LcdPos y, uint16 index, PEN pen=PEN_COPY);	//根据ID画字符，ID指字符串资源中的对应文字索引
	
	void DrawCharCode(LcdPos x, LcdPos y, uint16 code, PEN pen=PEN_COPY);	//根据字编码画字符

	void DrawEnChar(LcdPos x, LcdPos y, char ch, PEN pen=PEN_COPY);		//打印英文
	void DrawCnChar(LcdPos x, LcdPos y, uint16 iID, PEN pen=PEN_COPY);	//打印根据索引打印中文
	void DrawCnCharCode(LcdPos x, LcdPos y, uint16 code, PEN pen=PEN_COPY);	//根据中文区位码打印
	
	//画字符串函数
	void DrawString(LcdPos x, LcdPos y, uint16 uStringResID, PEN pen=PEN_COPY, ALIGN nAlign=ALIGN_LEFT);
	void DrawString(LcdPos x, LcdPos y, const char * pString, PEN pen=PEN_COPY, ALIGN nAlign=ALIGN_LEFT);
	void DrawStringA(LcdPos x, LcdPos y, const uint16 * pCode, uint16 nLen, PEN pen=PEN_COPY, ALIGN nAlign=ALIGN_LEFT);
	
	//画点
	void DrawPixel(LcdPos x, LcdPos y, COLOR cr=COLOR_FR);
	void DrawPixelEx(LcdPos x, LcdPos y, COLOR cr, PEN pen=PEN_COPY);
	
	//其他
	void Redraw(void);//画面重画
	void ClearScreen(void);
	void ClearSomeScreen(LcdPos x0, LcdPos y0, LcdPos x1, LcdPos y1);
/********** 操作接口 ********/
	COLOR GetPixel(LcdPos x, LcdPos y);
/********** 液晶灯操作 ******/
	void TurnOnLed(void){hd_LCD_SetLed();m_nLcdLed=TRUE;}	//点亮液晶灯
	void TurnOffLed(void){hd_LCD_ClrLed();m_nLcdLed=FALSE;}	//熄灭液晶灯
	uint8 GetLedStatus(void) const{return m_nLcdLed;}
public:


protected:
	void _LcdWriteData(LcdPos col, LcdPos row)
	{
		L_ASSERT(col<GetLCDBufferWidth() && row<GetLCDBufferHeight());
//		if(col>=GetLCDBufferWidth() || row>=GetLCDBufferHeight())
//		{
//			return;
//		}
		hd_LCD_WriteData(col, row, m_LcdBuff[col][row]);
	}
	void _DrawByteArray(LcdPos x, LcdPos y, uint8 nH, uint8 nV, const uint8 * pBuff);
	void _DrawByteArrayEx(LcdPos x, LcdPos y, uint8 nH, uint8 nV, const uint8 * pBuff, PEN pen);
	
	LCDRECT _DrawString(LcdPos x, LcdPos y, const uint16 * pCode, uint16 nLen, PEN pen=PEN_COPY);

protected:
#ifdef LCD_BUFFER
	//定义显示缓冲区 LCD_WIDTH/8, LCD_HEIGHT 每位表示一个点的状态
	static TLcdBuffer m_LcdBuff;
#endif
	static uint8 m_nLcdLed;	//液晶灯状态

};

//////////////////////////////////////////////////////////////////////
// TDCEx Class
//////////////////////////////////////////////////////////////////////
class TDCEx : public TDC  
{
public:
	// Construction / destruction:	
	TDCEx();
	virtual ~TDCEx();

public:
	// 显示一个int32数值型变量
	void NumberValue(uint8 x, uint8 y, int32 value,  uint8 point,uint8 width,uint8 pen=PEN_COPY, uint8 Align=ALIGN_LEFT);
	// 保存整个屏幕区的像素信息
	void SaveScreen(TLcdBuffer& LcdBuff);
	// 设置整个屏幕区的像素信息
    void RestoreScreen(const TLcdBuffer& LcdBuff);

	// 显示操作进行中
    void DrawProcess(void);
	
protected:
};



//////////////////////////////////////////////////////////////////////
// Data convert functions
//////////////////////////////////////////////////////////////////////
// 将整数值转换为字符串
void Uint32ToString       (uint32 value,  char *pValue);    
// 将定点数转为字字符串
void Int32FloatToString   (int32 value,   uint8 iPoint,  char *pValue);   
// 将定点数转为字字符串
void Int32FloatToStringConstLen( int32 value, uint8 iPoint, uint8 iWidth,  char *pValue); 

#endif //_DISP_CPU
#endif

