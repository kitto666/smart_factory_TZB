/*======================================================================
*@CopyRight: 南京歌阳电力科技有限公司
*@FileName : adc.h
*@Brief    : adc驱动头文件
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*
*=======================================================================*/

#ifndef _ADC_H
#define _ADC_H


/* 硬件支持的最大ADC采样通道数 ----------------------------------------------*/
#define  ADC1_NUM              4         // yws@20210924:表示ADC1使用的采样通道数，也代表了ADC1在ADC数据缓冲区的元素个数
#define  MAX_NUM_CHANNELS      12        //本平台只用了16个通道，所以这里暂时只定义了16，如果要增加通道，需要根据总通道数修改这个定义
                                         // simple.h中定义的NUM_SIMPLE_CHANNELS必须与小于等于这个值


/* Function declare -----------------------------------*/
void hd_adc_init(void);
void hd_adc_start(void);

void timer2_ADC_init(void);                      // ADC采样定时器配置
void SetADTimerInterval(uint32 value);           // 调整ADC采样时间间隔
uint32 GetADTimerInterval(void);                 // 获取ADC采样时间间隔




#endif 
/* End of definition adc.h ---------------------------------------------*/

