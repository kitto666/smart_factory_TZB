#include "MainInc.h"
#include "DispInc.h"
#include "DispPublic.h"

#include <string.h>

#ifdef _DISP_CPU

/************************************************************************/
// 初始化测值显示部分
/************************************************************************/
TMeasDispType MeasDispType;		//测值显示数据结构

//初始化测值显示部分
void Initial_MeasDisp(void)
{
	//清零
	memset(&MeasDispType, 0, sizeof(TMeasDispType));
	
#ifdef IS_MOTOR
	//添加电机状态
	MeasDispType.MeasTypeCount=1;
	MeasDispType.MeasDisp[0].nMeasType=ID_STRING_MEASTYPE_STATUS;
	MeasDispType.MeasDisp[0].nMeasCount=1;

	MeasDispType.MeasDisp[0].pMeasDef[0]=&MeasDefine[GetMeasPosByID(MEAS_ELSE_STATUS)];
#endif
	for (int i=0;i<NUM_MEASURES;i++)
	{
		const TMeasureDefine& def=MeasDefine[i];
		uint16 nMeasID=def.idMeasure;

		//状态量不需要显示出来
		if(def.uTypeID!=0 && IsAdaptCurrentModel(def.uModel) && def.uTypeID!=ID_STRING_MEASTYPE_STATUS)
		{
			//如果是信号量
			if(def.uTypeID==ID_STRING_MEASTYPE_SIGNAL && 
				nMeasID!=MEAS_SIGNAL_DI && nMeasID!=MEAS_SIGNAL_DO)
			{
				//信号量中只有开入开出信号量需要显示
				continue;
			}
			
			//如果是电能或者脉冲信息
			if(def.uTypeID==ID_STRING_MEASTYPE_POWER || def.uTypeID==ID_STRING_MEASTYPE_PULSE)
			{
				//只需要电能低位，高位在显示时自动处理
				//名称一样，说明是电能高位
				if(strcmp(def.pName, MeasDefine[i-1].pName)==0)
				{
					continue;
				}
			}
			
			/*添加这个测值到显示结构中*/
			
			//全部测值添加
			MeasDispType.pMeasAllDef[MeasDispType.MeasAllCount++]=&def;

			//分类测值添加
			int tc;
			for (tc=0;tc<MeasDispType.MeasTypeCount;tc++) {
				TMeasDisp& rMeasDisp=MeasDispType.MeasDisp[tc];
				if(rMeasDisp.nMeasType==def.uTypeID)
				{
					//类型已经存在，添加一个测值到该类型中
					rMeasDisp.pMeasDef[rMeasDisp.nMeasCount++]=&def;
					L_ASSERT(rMeasDisp.nMeasCount<=MAX_PERTYPE_MEAS);
					break;
				}
			}
			
			//该类型现在还不存在
			if(tc>=MeasDispType.MeasTypeCount)
			{
				TMeasDisp& rMeasDisp=MeasDispType.MeasDisp[MeasDispType.MeasTypeCount];
				MeasDispType.MeasTypeCount++;
				L_ASSERT(MeasDispType.MeasTypeCount<=MAX_TYPE_COUNT);
				rMeasDisp.nMeasType=def.uTypeID;
				rMeasDisp.pMeasDef[rMeasDisp.nMeasCount++]=&def;
			}

		}
	}
}

//测值计算
///////////////////////////////////////////////////////////////
//	函 数 名 : CalcMeasure
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	返 回 值 : void
//	参数说明 : const TMeasureDefine * pMeasDef,		测值的定义
//				 int32 &CalValue,					返回测值的数值
//				 uint8 &nPoint						返回测值的小数点
///////////////////////////////////////////////////////////////
void CalcMeasure(const TMeasureDefine * pMeasDef, int32 &CalValue, uint8 &nPoint)
{
	L_ASSERT(pMeasDef!=NULL);

	uint16 nMeasID=pMeasDef->idMeasure;
#ifdef   HAVE_ENERGY_PULSE
	if(nMeasID>=MEAS_ENERGY_BEGIN && nMeasID<(MEAS_ENERGY_BEGIN+ENERGY_COUNT*2))
	{
		if((nMeasID-MEAS_ENERGY_BEGIN)%2)	//高位
		{
			//电能信息
			CalValue= MAKEDWORD(GetMeasValue(nMeasID), GetMeasValue(nMeasID-1));
		}
		else								//低位
		{
			CalValue= MAKEDWORD(GetMeasValue(nMeasID), GetMeasValue(nMeasID+1));
		}
	}
	else
#endif
	{
		CalValue = GetMeasValue(nMeasID);
	}

	CalcMeasureEx(pMeasDef, CalValue, nPoint);
}

void CalcMeasure(uint16 uMeasureID, int32 &CalValue, uint8 &nPoint)
{
	const TMeasureDefine * pMeasDef=&MeasDefine[GetMeasPosByID(uMeasureID)];
	CalcMeasure(pMeasDef, CalValue, nPoint);
}

//输入CalValue，计算出显示值
void CalcMeasureEx(const TMeasureDefine * pMeasDef, int32 &CalValue, uint8 &nPoint)
{
	L_ASSERT(pMeasDef!=NULL);

	switch(pMeasDef->Character) {
#ifdef HAVE_RATEI
	case MEAS_CHARACTER_I:			//电流型数据
		{
			// 纯测控装置用
			//CalValue = CalValue * GetDeviceModelValue(ID_DEVICEMODEL_MOTORIE);  //ID_DEVICEMODEL_MOTORIE是5，非500
			// 保护装置用
			CalValue = CalValue * GetSettingValue(ID_SET_RATEDI) / 100 ;

			
			if(pMeasDef->uTypeID==ID_STRING_MEASTYPE_MEAS)	//测量量才显示一次值
			{
				if(pMeasDef->idMeasure==MEAS_MEAS_I0 && GetDeviceModelValue(ID_DEVICEMODEL_I0MODE)==DM_I0MODE_OUT)	//零序电流需要与零序CT变比（外加零序情况下）
				{
					CalValue = CalValue * GetSysCfgValue(ID_SYS_CT0_SCALE_ONE) /GetSysCfgValue(ID_SYS_CT0_SCALE_TWO);		//乘零序CT变比
				}
				else
				{
					CalValue = CalValue * GetSysCfgValue(ID_SYS_CT_SCALE_ONE) /GetSysCfgValue(ID_SYS_CT_SCALE_TWO);		//乘CT变比
				}
			}

			CalValue /= 10;
			nPoint   = 2;	//小数点两位
		}
		break;
#endif
	case MEAS_CHARACTER_U:		//相电压型数据   需要除1.732
		{
			CalValue = CalValue * GetDeviceModelValue(ID_DEVICEMODEL_MOTORUE) * 100 / 1732 ;

			if(pMeasDef->uTypeID==ID_STRING_MEASTYPE_MEAS)	//测量量才显示一次值
			{
				CalValue = CalValue * GetSysCfgValue(ID_SYS_PT_SCALE_ONE) / GetSysCfgValue(ID_SYS_PT_SCALE_TWO);		//乘PT变比
			}

			CalValue /= 10;
			nPoint   = 2;
		}
		break;
	case MEAS_CHARACTER_UL:		//线电压型数据
		{
			CalValue = CalValue * GetDeviceModelValue(ID_DEVICEMODEL_MOTORUE) / 10;

			if(pMeasDef->uTypeID==ID_STRING_MEASTYPE_MEAS)	//测量量才显示一次值
			{
				CalValue = CalValue * GetSysCfgValue(ID_SYS_PT_SCALE_ONE) / GetSysCfgValue(ID_SYS_PT_SCALE_TWO);		//乘PT变比
			}
			
			CalValue /= 10;
			nPoint   = 2;
		}
		break;
	default:					//其他类型
		{
			//电能信息
			nPoint   = pMeasDef->point;
		}
	}	
}

void CalcMeasureEx(uint16 uMeasureID, int32 &CalValue, uint8 &nPoint)
{
	const TMeasureDefine * pMeasDef=&MeasDefine[GetMeasPosByID(uMeasureID)];
	CalcMeasureEx(pMeasDef, CalValue, nPoint);
}

#endif

