/*======================================================================
*@CopyRight: ÄÏ¾©¸èÑôµçÁ¦¿Æ¼¼ÓÐÏÞ¹«Ë¾
*@FileName : adc.c
*@Brief    : adcÇý¶¯³ÌÐòÎÄ¼þ
*@Version  : V1.00
*@Author   : wshyao@126.com
*@Date     : 2015-07-20
*@Note     :
*  1¡¢2023-03-17£ºywsÒÆÖ²µ½CKS32F103Ó²¼þÆ½Ì¨
*=======================================================================*/

#include "board.h"


#define ADC3_0      GPIO_Pin_0        // PA0, channel_0, ai, MIA
#define ADC3_1      GPIO_Pin_1        // PA1, channel_1, ai, MIB
#define ADC3_2      GPIO_Pin_2        // PA2, channel_2, ai, PIC      // IB
#define ADC3_3      GPIO_Pin_3        // PA3, channel_3, ai, PIB      // IA

#define ADC3_10     GPIO_Pin_0        // PC0, channel_10, ai, 3U0    // »·¾³ÎÂ¶È2

#define ADC3_11     GPIO_Pin_1        // PC1, channel_11, ai, 3I0    // IC
#define ADC3_12     GPIO_Pin_2        // PC2, channel_12, ai, Ux
#define ADC3_13     GPIO_Pin_3        // PC3, channel_13, ai, MIC

#define ADC1_4      GPIO_Pin_4        // PA4, channel_4, ai, PIA    // Ä£ÄâÁ¿Êä³ö1
#define ADC1_5      GPIO_Pin_5        // PA5, channel_5, ai, UC     // Ä£ÄâÁ¿Êä³ö2
#define ADC1_6      GPIO_Pin_6        // PA6, channel_6, ai, UB     // »·¾³ÎÂ¶È1
#define ADC1_7      GPIO_Pin_7        // PA7, channel_7, ai, UA     //±äÑ¹Æ÷ÓÍÎÂ

#define ADC1_8      GPIO_Pin_0        // PB0, channel_8, ai, ±¸ÓÃ1
#define ADC1_9      GPIO_Pin_1        // PB1, channel_9, ai, ±¸ÓÃ2
#define ADC1_14     GPIO_Pin_4        // PC4, channel_14, ai, ±¸ÓÃ3
#define ADC1_15     GPIO_Pin_5        // PC5, channel_15, ai, ±¸ÓÃ4


#define  ADC1_DR_ADDRESS            ((uint32_t)0x4001204C)   //Êý¾Ý¼Ä´æÆ÷µØÖ·
#define  ADC2_DR_ADDRESS            ((uint32_t)0x4001214C)   //Êý¾Ý¼Ä´æÆ÷µØÖ·
#define  ADC3_DR_ADDRESS            ((uint32_t)0x4001224C)   //Êý¾Ý¼Ä´æÆ÷µØÖ·


volatile int32 adc_buf[MAX_NUM_CHANNELS]={0};   // »º³åDMA´«ÊäµÄÊý¾Ý

//---µ÷ÊÔADCÓÃÊý¾Ý½á¹¹ --------------------------------------------
#ifdef  DEBUG_ADC 

#define   ADC_BUFF_LEN          72                   // ²ÉÑùÊý¾Ý±£´æ2¸öÖÜ²¨£¬48µãÊý¾Ý
#define	  ADC_TWOBUFF_LEN		    (2*ADC_BUFF_LEN)     // Ã¿ÖÜ²¨(20ms)24µã£¬»º³åÁ½¸öÖÜ²¨(48)£¬²ÉÓÃË«»º³å½á¹¹¡
uint16	adc_data_buf[MAX_NUM_CHANNELS][ADC_TWOBUFF_LEN];	  //¸÷Í¨µÀµÄ²ÉÑùÊý¾Ý,ÒÑ¾­°´ÕÕ_ADC_SAMPLE_CHANNELÅÅÁÐµÄ²ÉÑùÊý¾Ý
uint16  adc_data_index;                               //µ±Ç°´æ·ÅÊý¾ÝµÄÆðÊ¼ÏÂ±ê
uint8   adc_data_valide_flag=FALSE;                   //µ±Ç°ADC×ª»»Êý¾ÝÓÐÐ§±êÖ¾£ºTURE--OK; FALSE--cancel;
#endif

// adc»º³åÊý¾ÝÓëchannel²ÉÑùÊý¾Ý¶ÔÓ¦¹ØÏµ±í£¬ÏÂ±ê:adcË³Ðò; Öµ: channelµÄÎ»ÖÃ ----------*/
const uint8 adc_channel[]={
	CHANNEL_N_PIA,            // ADC1_4
	CHANNEL_N_UC,             // ADC1_5	
    CHANNEL_N_UB,             // ADC1_6  
	CHANNEL_N_UA,             // ADC1_7   
//  CHANNEL_N_BAK1,           // ADC1_8 :±¸ÓÃÍ¨µÀ
//  CHANNEL_N_BAK2,           // ADC1_9
//  CHANNEL_N_BAK3,           // ADC1_14
//  CHANNEL_N_BAK4,           // ADC1_15
	CHANNEL_N_MIA,            // ADC3_0
	CHANNEL_N_MIB,            // ADC3_1
	CHANNEL_N_PIC,            // ADC3_2    
    CHANNEL_N_PIB,            // ADC3_3    
    CHANNEL_N_3U0,            // ADC3_10   
    CHANNEL_N_3I0,              // ADC3_11   
    CHANNEL_N_UX,            // ADC3_12   
	CHANNEL_N_MIC             // ADC3_13	
};


/******************************************************************************
*@º¯ Êý Ãû£º hd_ADC1_DMA_Config()
*@Ãè    Êö£º ADC1+DMA1ÅäÖÃº¯Êý,ADC1¶ÔÓ¦DMA1µÄÍ¨µÀ1
*@Êä    Èë£º ÎÞ
*@Êä    ³ö£º ÎÞ
*@·µ »Ø Öµ£º ÎÞ
*@È«¾Ö±äÁ¿£º ÎÞ
*@µ÷ÓÃÄ£¿é£º ÎÞ
*@×÷    Õß£º wshyao@126.com
*@´´½¨ÈÕÆÚ£º 2015.7.21
*@Æä    Ëû£º
*@Àú    Ê·£º 
******************************************************************************/
void hd_ADC1_DMA_Config(void)
{
	ADC_InitTypeDef       ADC_InitStructure;
	DMA_InitTypeDef       DMA_InitStructure;
	GPIO_InitTypeDef      GPIO_InitStructure;

	// Enable ADC1, DMA1 and GPIOA, GPIOB,GPIOC clocks  --------------------
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);    
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1 | RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC,ENABLE);

    //yws@20221208:²Î¿¼ÕýµãÔ­×ÓÑùÀý£ºÉèÖÃADC·ÖÆµÒò×Ó6 72M/6=12,ADC×î´óÊ±¼ä²»ÄÜ³¬¹ý14M
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);   
	
    // Configure PA4(ADC1_4,PIA),PA5(ADC1_5,UC),PA6(ADC1_6,UB),PA7(ADC1_7,UA) as analog input -----------------------------
	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_7 | GPIO_Pin_6 | GPIO_Pin_5 | GPIO_Pin_4;   
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

    
/*    // Configure PB0(ADC1_8,bak1),PB1(ADC1_9,bak2) as analog input -----------------------------
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_0;   
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
     
    // Configure PC4(ADC1_14,bak3),PC5(ADC1_15,bak4) as analog input -----------------------------
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4;   
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure); 
*/
	// ADC config------------------------------------------------------
    ADC_DeInit(ADC1);   //¸´Î»ADC1
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;   // Èí¼þ´¥·¢
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_NbrOfChannel = ADC1_NUM;

	ADC_Init(ADC1, &ADC_InitStructure);

	// ADC1 regular channel configuration ---------------------------
	ADC_RegularChannelConfig(ADC1, ADC_Channel_4, 1, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_5, 2, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_6, 3, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_7, 4, ADC_SampleTime_55Cycles5);
//  ADC_RegularChannelConfig(ADC1, ADC_Channel_8, 5, ADC_SampleTime_55Cycles5);
//  ADC_RegularChannelConfig(ADC1, ADC_Channel_9, 6, ADC_SampleTime_55Cycles5);
//  ADC_RegularChannelConfig(ADC1, ADC_Channel_14, 7, ADC_SampleTime_55Cycles5);
//  ADC_RegularChannelConfig(ADC1, ADC_Channel_15, 8, ADC_SampleTime_55Cycles5);

	// Enable ADC1 ------------------------------------------------
	ADC_Cmd(ADC1, ENABLE);

	// Enable ADC1 reset calibaration register 
	ADC_ResetCalibration(ADC1);

	// Check the end of ADC1 reset calibration register 
    while(ADC_GetResetCalibrationStatus(ADC1));

    // Start ADC1 calibaration 
    ADC_StartCalibration(ADC1);
    // Check the end of ADC1 calibration 
    while(ADC_GetCalibrationStatus(ADC1));
     
    // Start ADC1 Software Conversion 
    //ADC_SoftwareStartConvCmd(ADC1, ENABLE);

    // DMA1 channel1 configuration ---------------------------------
    DMA_DeInit(DMA1_Channel1);
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32)&(ADC1->DR);    //ADC1_DR_ADDRESS;
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32)adc_buf;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;  // ´ÓÍâÉè¶Á
    DMA_InitStructure.DMA_BufferSize = ADC1_NUM;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Word;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Word;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;         
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);
    DMA_Cmd(DMA1_Channel1, ENABLE);
    // Enable ADC1 DMA --------------------------------------------
    ADC_DMACmd(ADC1, ENABLE);	
}

/******************************************************************************
*@º¯ Êý Ãû£º hd_ADC3_DMA_Config()
*@Ãè    Êö£º ADC3+DMAÅäÖÃº¯Êý
*@Êä    Èë£º ÎÞ
*@Êä    ³ö£º ÎÞ
*@·µ »Ø Öµ£º ÎÞ
*@È«¾Ö±äÁ¿£º ÎÞ
*@µ÷ÓÃÄ£¿é£º ÎÞ
*@×÷    Õß£º wshyao@126.com
*@´´½¨ÈÕÆÚ£º 2015.7.21
*@Æä    Ëû£º
*@Àú    Ê·£º 
******************************************************************************/
void hd_ADC3_DMA_Config(void)
{
	ADC_InitTypeDef       ADC_InitStructure;
	DMA_InitTypeDef       DMA_InitStructure;
	GPIO_InitTypeDef      GPIO_InitStructure;

	// Enable ADC3, DMA2 and GPIOA,GPIOC,clocks  --------------------
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2,ENABLE);    
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3| RCC_APB2Periph_GPIOA |RCC_APB2Periph_GPIOC,ENABLE);

    //yws@20221208:²Î¿¼ÕýµãÔ­×ÓÑùÀý£ºÉèÖÃADC·ÖÆµÒò×Ó6 72M/6=12,ADC×î´óÊ±¼ä²»ÄÜ³¬¹ý14M
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);   
    
    // Configure PA0(ADC3_0,MIA),PA1(ADC3_1,MIB),PA2(ADC3_2,PIC),PA3(ADC3_3,PIB), as analog input -----------------------------
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;   
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

    // Configure PC0(ADC3_10,3U0),PC1(ADC3_11,Ux),PC2(ADC3_12,3I0),PC3(ADC3_13,MIC), as analog input -----------------------------
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;   
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	// ADC config------------------------------------------------------
    ADC_DeInit(ADC3);  // ¸´Î»ADC3
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;   // Èí¼þ´¥·¢
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_NbrOfChannel = MAX_NUM_CHANNELS-ADC1_NUM;

	ADC_Init(ADC3, &ADC_InitStructure);

	// ADC3 regular channel configuration ---------------------------
	ADC_RegularChannelConfig(ADC3, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC3, ADC_Channel_1, 2, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC3, ADC_Channel_2, 3, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC3, ADC_Channel_3, 4, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC3, ADC_Channel_10, 5, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC3, ADC_Channel_11, 6, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC3, ADC_Channel_12, 7, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC3, ADC_Channel_13, 8, ADC_SampleTime_55Cycles5);

	// Enable ADC3 DMA --------------------------------------------
	ADC_DMACmd(ADC3, ENABLE);

    // Enable ADC3 reset calibaration register 
	ADC_ResetCalibration(ADC3);

	// Check the end of ADC3 reset calibration register 
    while(ADC_GetResetCalibrationStatus(ADC3));

    // Start ADC3 calibaration 
    ADC_StartCalibration(ADC3);
    // Check the end of ADC3 calibration 
    while(ADC_GetCalibrationStatus(ADC3));
     
    // Start ADC3 Software Conversion 
    //ADC_SoftwareStartConvCmd(ADC3, ENABLE);

    // DMA2 channel5 configuration ---------------------------------
	DMA_DeInit(DMA2_Channel5);
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32)&(ADC3->DR);    //ADC3_DR_ADDRESS;
	DMA_InitStructure.DMA_MemoryBaseAddr = (uint32)(adc_buf+ADC1_NUM);
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;  // ´ÓÍâÉè¶Á
	DMA_InitStructure.DMA_BufferSize = MAX_NUM_CHANNELS-ADC1_NUM;
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Word;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Word;
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
	DMA_InitStructure.DMA_Priority = DMA_Priority_High;
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;         
	DMA_Init(DMA2_Channel5, &DMA_InitStructure);
	DMA_Cmd(DMA2_Channel5, ENABLE);	

    // Enable ADC3 ------------------------------------------------
	ADC_Cmd(ADC3, ENABLE);
}

/******************************************************************************
*@º¯ Êý Ãû£º adc_init()
*@Ãè    Êö£º ADC×ª»»³õÊ¼»¯º¯Êý
*@Êä    Èë£º ÎÞ
*@Êä    ³ö£º ÎÞ
*@·µ »Ø Öµ£º ÎÞ
*@È«¾Ö±äÁ¿£º ÎÞ
*@µ÷ÓÃÄ£¿é£º ÎÞ
*@×÷    Õß£º wshyao@126.com
*@´´½¨ÈÕÆÚ£º 2015.7.25
*@Æä    Ëû£º
*@Àú    Ê·£º 
******************************************************************************/
void hd_adc_init(void)
{
	hd_ADC1_DMA_Config();
	hd_ADC3_DMA_Config();
}

/******************************************************************************
*@º¯ Êý Ãû£º adc_start()
*@Ãè    Êö£º ½«½ÓÊÕµ½µÄDMA´«ÊäµÄadc²ÉÑùÊý¾Ý±£´æµ½adc²ÉÑùÊý¾Ý»º³åÇø,È»ºóÖØÐÂÆô¶¯ADC²ÉÑù
*@Êä    Èë£º ÎÞ
*@Êä    ³ö£º ÎÞ
*@·µ »Ø Öµ£º ÎÞ
*@È«¾Ö±äÁ¿£º ÎÞ
*@µ÷ÓÃÄ£¿é£º ÎÞ
*@×÷    Õß£º wshyao@126.com
*@´´½¨ÈÕÆÚ£º 2015.7.25
*@Æä    Ëû£º
*@Àú    Ê·£º 
******************************************************************************/
void hd_adc_start(void)
{
    int32 AD_Data[MAX_NUM_CHANNELS];
    uint8 i;	
	/*step1: ±£´æÔÝ´æÊý¾Ý --------------------------------*/
#ifdef DEBUG_ADC
	
	if (adc_data_valide_flag == FALSE)
	{
		adc_data_valide_flag = TRUE;
	}
	else if(adc_data_valide_flag == TRUE)
	{
		for(i=0; i<CHANNEL_NUM; i++)
		{
			adc_data_buf[adc_channel[i]][adc_data_index] = adc_buf[i]&0xFFF;
			adc_data_buf[adc_channel[i]][adc_data_index-ADC_BUFF_LEN] = adc_data_buf[adc_channel[i]][adc_data_index];
		}
		adc_data_index = (adc_data_index+1)%ADC_TWOBUFF_LEN;
		adc_data_index = (adc_data_index==0)?(adc_data_index+ ADC_BUFF_LEN):adc_data_index;
	}
#else
    for(i=0; i< MAX_NUM_CHANNELS; i++)
    {
        //----½«²ÉÑùÊý¾Ý°´ÕÕÍ¨µÀË³Ðò´æ·Å---------
        AD_Data[adc_channel[i]] = adc_buf[i]&0xFFF;
		adc_buf[i] = 0;
    }
    SimpleProc_InADInt(AD_Data);
#endif
    //----CKS32F103µÄDMAÎÊÌâ£ºÔÚ DMA Ñ­»·Ä£Ê½½áÊøÒ»´Î´«Êäºó£¬¹Ø±Õ DMA ÔÙ¿ªÆô£¬DMA_CNDTRx Öµ²»»á
    //   ×Ô¶¯¸´Î»¡£DMA_CNDTRx Öµ²»ÄÜ×Ô¶¯¸´Î»»áµ¼ÖÂ£¬DMA Í¨µÀÊý¾Ý»á´íÎ»£¬³öÏÖÊý¾Ý´«Êä´íÎóµÄÏÖÏó
    //   Èç¹û¹ý³ÌÖÐ¿ªÆô DMAÖÐ¶Ï£¬»á¶ªÊ§ DMAÖÐ¶Ï¡£----------------------------
    //yws@20221205:¸ù¾Ý¡¶CKS32F103´óÈÝÁ¿ÏµÁÐÐ¾Æ¬×¢ÒâÏîËµÃ÷Êé.pdf¡·ÊÖ¶¯Çå³ýDMA_CNDTRx
    // ÖØÐÂ³õÊ¼»¯ADC1µÄDMAÍ¨µÀµÄDMA_CNDTRxµÄÖµ
    DMA_Cmd(DMA1_Channel1, DISABLE);
    DMA_SetCurrDataCounter(DMA1_Channel1,ADC1_NUM);
    hd_DelayUS(20);  //yws@20230209: ¼¯¿Ø×°ÖÃ³öÏÖÍ¨µÀ´®Î»£¬ËùÒÔÔÚÕâÀïÔö¼ÓÒ»¸öÑÓÊ±£¬¿´¿´ÊÇ·ñ²»»á³öÏÖ´®Î»ÎÊÌâ¡£
    DMA_Cmd(DMA1_Channel1,ENABLE);
    // ÖØÐÂ³õÊ¼»¯ADC3µÄDMAÍ¨µÀµÄDMA_CNDTRxµÄÖµ
    DMA_Cmd(DMA2_Channel5, DISABLE);
    DMA_SetCurrDataCounter(DMA2_Channel5,MAX_NUM_CHANNELS-ADC1_NUM);
    hd_DelayUS(20);  //yws@20230209: ¼¯¿Ø×°ÖÃ³öÏÖÍ¨µÀ´®Î»£¬ËùÒÔÔÚÕâÀïÔö¼ÓÒ»¸öÑÓÊ±£¬¿´¿´ÊÇ·ñ²»»á³öÏÖ´®Î»ÎÊÌâ¡£
    DMA_Cmd(DMA2_Channel5,ENABLE);

    hd_DelayUS(20);

	/*step2: Æô¶¯ADC×ª»» ---------------------------------*/
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
	ADC_SoftwareStartConvCmd(ADC3, ENABLE);		
}

/******************************************************************************
* º¯ Êý Ãû£º timer2_ADC_init()
* Ãè    Êö£º ¶¨Ê±Æ÷2ÖÐ¶Ï³õÊ¼»¯£¬
* Êä    Èë£º ÎÞ
* Êä    ³ö£º ÎÞ
* ·µ »Ø Öµ£º ÎÞ
* È«¾Ö±äÁ¿£º ÎÞ
* µ÷ÓÃÄ£¿é£º ÎÞ
* ×÷    Õß£º wshyao@126.com
* ´´½¨ÈÕÆÚ£º 2015.07.25
* Æä    Ëû£º 
* Àú    Ê·£º 
*******************************************************************************/
void timer2_ADC_init(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;//¶¨Òå½á¹¹Ìå±äÁ¿

    //Ê¹ÄÜtimer2µÄÊ±Õë -----------------------------------
    //yws@20221007: ¶¨Ê±Æ÷Timer2µÄÊ±ÖÓÆµÂÊÊ¼ÖÕÓëAHBµÄÆµÂÊÒ»ÖÂ£¬±¾»úAHBµÄÊ±ÖÓÆµÂÊÎª72MHz --------
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
    /*ÅäÖÃtimer2 -----------------------------------------*/	
    TIM_DeInit(TIM2);//¸´Î»Ê±ÖÓTIM2£¬»Ö¸´µ½³õÊ¼×´Ì¬
#if 0   // 24µã²ÉÑùµÄ¶¨Ê±Æ÷Öµ
    TIM_TimeBaseStructure.TIM_Period=24;   // yws@2015-10-05:ÖÜÆÚ¾ÍÊÇÖ¸×Ô¶¯ÖØÔØµÄÖµ£¬ÉèÖÃµ½TIMx->ARR
    TIM_TimeBaseStructure.TIM_Prescaler=1999;
#endif
#if 0
    /*----48µã²ÉÑùÉèÖÃ---------------*/
    TIM_TimeBaseStructure.TIM_Period=10;   // yws@2015-10-05:ÖÜÆÚ¾ÍÊÇÖ¸×Ô¶¯ÖØÔØµÄÖµ£¬ÉèÖÃµ½TIMx->ARR
    TIM_TimeBaseStructure.TIM_Prescaler=2272;
#endif 
#if 1
   /*----72µã²ÉÑùÉèÖÃ£¬20ms²ÉÑù72µã --------------*/
   TIM_TimeBaseStructure.TIM_Period=499;   // yws@2022-10-05:ÖÜÆÚ¾ÍÊÇÖ¸×Ô¶¯ÖØÔØµÄÖµ£¬ÉèÖÃµ½TIMx->ARR
   TIM_TimeBaseStructure.TIM_Prescaler=39;
#endif  
#if 0  // ---ÎÂ¶È²ÉÓÃÖÜÆÚ---------
    //----ÒÔ20ms²ÉÑù24µãÎª»ù´¡£¬²ÉÑùÖÜÆÚÀ©´ó25±¶£¬µÃµ½500msµÄ²ÉÑùÖÜÆÚ£¬0.5s²ÉÑùÒ»¸öµã-----
    TIM_TimeBaseStructure.TIM_Period=2999;   // yws@2015-10-05:ÖÜÆÚ¾ÍÊÇÖ¸×Ô¶¯ÖØÔØµÄÖµ£¬ÉèÖÃµ½TIMx->ARR
    TIM_TimeBaseStructure.TIM_Prescaler=9999;
#endif
    TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; //TIM2Ê±ÖÓ·ÖÆµ yws@2015-10-05:¼¸¸öÊ±ÖÓÖÜÆÚ¼ÆÊýÒ»´Î
    TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //¼ÆÊý·½Ê½
    /* ¶¨Ê±Ê±¼äT¼ÆËã¹«Ê½£º 
     *T=(TIM_Period+1)*(TIM_Prescaler+1)/TIMxCLK=(499+1)*(39+1)/72MHz=5/18ms=20/72ms; 
	 */
    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseStructure); //³õÊ¼»¯
    
	/* ÅäÖÃtimer2ÖÐ¶Ï ------------------------------------*/
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);                  //Çå³ý±êÖ¾
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);              //Ê¹ÄÜÖÐ¶ÏÔ´
	

	/*Ñ¡ÔñÖÐ¶ÏÍ¨µÀ¡£×¢Òâ£º¹Ì¼þ¿âÖÐÎªXXX_IRQChannel£¬µ«¸Ã³ÌÐòÔ¤¶¨ÒåÎªXXX_IRQn£¬ËùÒÔÒªÌØ±ð×¢Òâ */
	NVIC_InitStructure.NVIC_IRQChannel=TIM2_IRQn;
	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=ADC_Time2_Priority;	//ÇÀÕ¼ÓÅÏÈ¼¶
	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=ADC_Time2_Subpriority;	    //ÏìÓ¦ÓÅÏÈ¼¶	
	
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;			//Ê¹ÄÜÖÐ¶ÏÏòÁ¿ÅäÖÃ
	
	NVIC_Init(&NVIC_InitStructure);	
	
   
    TIM_Cmd(TIM2,ENABLE);                    //Ê¹ÄÜTIM2
}

/******************************************************************************
* º¯ Êý Ãû£º timer2_irq()
* Ãè    Êö£º ¶¨Ê±Æ÷2ÖÐ¶Ï,Èí¼þ¿ªÆôADC×ª»»£¬Çå¶¨Ê±Æ÷ÖÐ¶Ï±êÖ¾Î»
* Êä    Èë£º ÎÞ
* Êä    ³ö£º ÎÞ
* ·µ »Ø Öµ£º ÎÞ
* È«¾Ö±äÁ¿£º ÎÞ
* µ÷ÓÃÄ£¿é£º ÎÞ
* ×÷    Õß£º gooseli@163.com
* ´´½¨ÈÕÆÚ£º 2010.3.20
* Æä    Ëû£º 
* Àú    Ê·£º 
*******************************************************************************/
void timer2_ADC_irq(void)
{
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET) {
		hd_adc_start();
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);		
	}
}

/******************************************************************************
* º¯ Êý Ãû£º SetADTimerInterval()
* Ãè    Êö£º µ÷Õû²ÉÑùÆµÂÊ
* Êä    Èë£º ÎÞ
* Êä    ³ö£º ÎÞ
* ·µ »Ø Öµ£º ÎÞ
* È«¾Ö±äÁ¿£º ÎÞ
* µ÷ÓÃÄ£¿é£º ÎÞ
* ×÷    Õß£º yws
* ´´½¨ÈÕÆÚ£º 2015.10.05
* Æä    Ëû£º 
* Àú    Ê·£º 
*******************************************************************************/
void SetADTimerInterval(uint32 value)
{
    TIM_SetAutoreload(TIM2, value-1);
}

/******************************************************************************
* º¯ Êý Ãû£º GetADTimerInterval()
* Ãè    Êö£º »ñÈ¡²ÉÑùÆµÂÊ¼ä¸ô
* Êä    Èë£º ÎÞ
* Êä    ³ö£º ÎÞ
* ·µ »Ø Öµ£º ÎÞ
* È«¾Ö±äÁ¿£º ÎÞ
* µ÷ÓÃÄ£¿é£º ÎÞ
* ×÷    Õß£º yws
* ´´½¨ÈÕÆÚ£º 2015.10.05
* Æä    Ëû£º 
* Àú    Ê·£º 
*******************************************************************************/
uint32 GetADTimerInterval(void)
{
    return TIM2->ARR&0xFFFF;
}




//---End of adc.c -------------------------------------------------------------------------


