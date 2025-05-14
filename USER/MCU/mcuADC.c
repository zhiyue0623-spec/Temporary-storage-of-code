
#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuADC.h"


u16 ADC_Read(u32 channel)
{
	ADC_ChannelConfTypeDef sConfig = {0};
	sConfig.Channel = channel;
  sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1,HAL_MAX_DELAY);
	return (u16)HAL_ADC_GetValue(&hadc1);
}


void InternalADCInit(u32 adcCHN)
{
	ADC_ChannelConfTypeDef sConfig = {0};
    
  __HAL_ADC_CLEAR_FLAG(&hadc1,  HAL_ADC_ERROR_OVR);
  HAL_ADCEx_Calibration_Start(&hadc1);    
  
  sConfig.Channel =  adcCHN;            
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_ADC_CLEAR_FLAG(&hadc1,  HAL_ADC_ERROR_OVR);
  if(HAL_ADC_Start(&hadc1) != HAL_OK)
  {
   //Error_Handler();
  }
	delay_us(100);
	//HAL_ADC_PollForConversion(&hadc1,10);
}

u16 ReadExtADCData(u16 adcType)
{
	u16 adcvalue;
	#if ENABLE_USE_LHA7928
	if(adcType == CSB)
	{
		if(LHA7928_cul.ConvertFlag % 2 == 0 )
		{
			LHA7928_cul.config.Bit.MUX  = AIN0_GND;  
			LHA7928_cul.config.Bit.PGA  = FSR_2048;
			LHA7928_cul.config.Bit.NOP = UPDATE_CONFIG;
			LHA7928_Setup();//重新配置
			LHA7928_cul.config.Bit.NOP = 0;
			LHA7928_cul.Gain = 1;
			LHA7928_cul.channel = CSB_AIN0;
		}
		if(LHA7928_cul.ConvertFlag % 2 == 1)
		{
			LHA7928_cul.config.Bit.MUX  = AIN1_GND;  
			LHA7928_cul.config.Bit.PGA  = FSR_2048;
			LHA7928_cul.config.Bit.NOP = UPDATE_CONFIG;
			LHA7928_Setup();//重新配置
			LHA7928_cul.config.Bit.NOP = 0;
			LHA7928_cul.Gain = 1;
			LHA7928_cul.channel = CSB_AIN1;
		}
		HAL_GPIO_WritePin(ADC_CSB_GPIO_Port,ADC_CSB_Pin,GPIO_PIN_RESET);
	}
	else if(adcType == CS)
	{
		LHA7928_cul.config.Bit.MUX  = AIN0_AIN1;  
		LHA7928_cul.config.Bit.PGA  = FSR_064;
		LHA7928_cul.config.Bit.NOP = UPDATE_CONFIG;
		LHA7928_Setup();//重新配置
		LHA7928_cul.config.Bit.NOP = 0;
		LHA7928_cul.Gain1 = 32;
		HAL_GPIO_WritePin(ADC_CS_GPIO_Port,ADC_CS_Pin,GPIO_PIN_RESET);
	}
	else return 0;
	adcvalue = LHA7928_Get_Data();
	HAL_GPIO_WritePin(ADC_CS_GPIO_Port,ADC_CS_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(ADC_CSB_GPIO_Port,ADC_CSB_Pin,GPIO_PIN_SET);
	
	#endif
	return adcvalue;
}

