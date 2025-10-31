///////////////////////////////////////////////////////////////
//	文 件 名 : DispPublic.h
//	文件功能 : 显示部分公共模块
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LmcMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _DISP_PUBLIC_H
#define _DISP_PUBLIC_H
#ifdef _DISP_CPU


/************************************************************************/
// 定义测值显示信息
/************************************************************************/
#define MAX_PERTYPE_MEAS	40		//定义每种类型测值的最大数目
#define MAX_TYPE_COUNT		10		//定义测值类型数目的最大值
typedef struct{
	uint16 nMeasType;		//测值类型
	uint8 nMeasCount;		//测值数目
	const TMeasureDefine* pMeasDef[MAX_PERTYPE_MEAS];	//测值定义
}TMeasDisp;

typedef struct{
	uint8 MeasTypeCount;					//实际需要显示的测值类型数目
	TMeasDisp MeasDisp[MAX_TYPE_COUNT];

	uint8 MeasAllCount;						//全部测值数
	const TMeasureDefine* pMeasAllDef[NUM_MEASURES];	//全部测值定义
}TMeasDispType;

extern TMeasDispType MeasDispType;
void Initial_MeasDisp(void);
void CalcMeasure(const TMeasureDefine * pMeasDef, int32 &CalValue, uint8 &nPoint);
void CalcMeasure(uint16 uMeasureID, int32 &CalValue, uint8 &nPoint);
void CalcMeasureEx(const TMeasureDefine * pMeasDef, int32 &CalValue, uint8 &nPoint);
void CalcMeasureEx(uint16 uMeasureID, int32 &CalValue, uint8 &nPoint);

#endif
#endif
