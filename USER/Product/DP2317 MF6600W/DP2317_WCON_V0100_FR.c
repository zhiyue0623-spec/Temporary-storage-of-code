/****************************************************************************
** DP2317_MF6600W_V0100_APP.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 产品应用程序，
** Note: 
** 文件历史
** 2025-03-18 冯勇创建
*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/Product/DP2317 MF6600W/DP2317_WCON_V0100_FR.h"



#ifdef DP2317_MF6600

__SYS_HandleBitTypeDef							workState;
__SAMPLE_HandleTypeDef							sample;
__VoltageDetected_HandleTypeDef			voltagedetected;



/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
/******************************************************************************/
const u32 SampleANX[SAMPLE_LOOP_MAX] = {
  SAMPLE_ANX1,  SAMPLE_ANX2,  SAMPLE_ANX3,  SAMPLE_ANX4,
  SAMPLE_ANX5,  SAMPLE_ANX6,  SAMPLE_ANX7,  SAMPLE_ANX8,
  SAMPLE_ANX9,  SAMPLE_ANX10, SAMPLE_ANX11, SAMPLE_ANX12,
  SAMPLE_ANX13, SAMPLE_ANX14, SAMPLE_ANX15, SAMPLE_ANX16  };

	
	
	
/******************************************************************************/
void SetSystemForADCSample(void)
{ 
  sample.ANXType = 0;
	sample.ANXIndex = 0;
	sample.Index = 0;
	sample.Group = 0;
	sample.IntADCSum = 0;
	sample.IntADCResult = 0;
	sample.ExtADCSumCS = 0;
	sample.ExtADCSumCSB = 0;
	sample.ExtADCResultCS = 0;
	sample.ExtADCResultCSB = 0;
}

/******************************************************************************/
void ReadSamplingData(void)
{ 
	sample.ExtADCSumCS += (u32)ReadExtADCData(CS);
	sample.ExtADCSumCSB += (u32)ReadExtADCData(CSB);
	//sample.IntADCSum += (u32)HAL_ADC_GetValue(&hadc1);
	
	
	if(sample.Index < 8)//抛掉前8个数据
	{
		sample.ExtADCSumCS = 0;
		sample.ExtADCSumCSB = 0;
		sample.IntADCSum = 0;
	}

	__HAL_ADC_CLEAR_FLAG(&hadc1, HAL_ADC_ERROR_OVR);

	sample.Index++;
	if(sample.Index < (u32)NUMBER_OF_SAMPLING_ANX+8)
	{
//		HAL_ADC_Start(&hadc1);
//		delay_us(100);
		return;
	}
	
	DisableSampleProcessInterrupt();
	HAL_ADC_Stop(&hadc1);
	
	sample.IntADCResult = (u16)(sample.IntADCSum >> SHIFT_OF_SAMPLING_ANX);
	
	sample.ExtADCResultCS = (u16)(sample.ExtADCSumCS >> SHIFT_OF_SAMPLING_ANX);
	sample.ExtADCResultCSB = (u16)(sample.ExtADCSumCSB >> SHIFT_OF_SAMPLING_ANX);
	
	sample.ExtADCResultCS_code = sample.ExtADCResultCS;
	if(LHA7928_cul.channel == CSB_AIN0)sample.V_IRH_code = sample.ExtADCResultCSB;
	if(LHA7928_cul.channel == CSB_AIN1)sample.V_VRH_code = sample.ExtADCResultCSB;
	
	sample.ExtADCResultCS = ComputeExtADCTestVoltage(sample.ExtADCResultCS,LHA7928_cul.Gain1);
	sample.ExtADCResultCSB = ComputeExtADCTestVoltage(sample.ExtADCResultCSB,LHA7928_cul.Gain);
	
	if(LHA7928_cul.channel == CSB_AIN0)sample.V_IRH = sample.ExtADCResultCSB;
	if(LHA7928_cul.channel == CSB_AIN1)sample.V_VRH = sample.ExtADCResultCSB;
	
	workState.SampledOver = 1;
	
}

void DisableSampleProcessInterrupt(void)
{
	__HAL_TIM_CLEAR_IT(&htim6, TIM_IT_UPDATE);
  HAL_TIM_Base_Stop_IT(&htim6);
	
}	
	
/* Function ------------------------------------------------------------------*/
/**
  * @brief  MeasurementProcessing() 测试采样流程管理程序
						初始化ADC芯片、初始化ADC采集通道
  * @param  none
  * @retval none
  */
void MeasurementProcessing(void)
{ 

	LHA7928_Init();

  sample.ANXIndex &= (u16)SAMPLE_LOOP_SHIELD;
  sample.ANXType = SampleANX[sample.ANXIndex];
  //InternalADCInit(sample.ANXType);
	
  sample.ANXIndex++;
	
	StartTimer6Timing(1);//2ms定时器
}


/* Function ------------------------------------------------------------------*/
/**
  * @brief  StartNormolFlowMeasurement()
						相关通道的计算处理
  * @param  none
  * @retval none
  */
void ComputeFlowRateIndexAndFlowRate(void)
{  
  // all code： for adc oversample: *16
  switch(sample.ANXType) 
  {
		case SAMPLE_MCU_TEMP_CHN:
    //===========================================================================
    // for compute Temperature
    ComputeTemperature(sample.IntADCResult,voltagedetected.SystemVoltage);
    break;

//------------------------------------------------------------------
		case SAMPLE_MCU_VDD_CHN:
    // *VREFIN_CAL_ADDR: VREF CODE （其厂内校准:在外部供3V电源）
    // compute Vref = (vrefCode * VDD3V)/4096
    // compute VDD  = (Vref * 65536)/code      //( for adc oversample: *16 )
    tmpLB   = *VREFIN_CAL_ADDR;
    tmpLB  *= (u32)3000;                                                        // 0.0mV  
    tmpLB <<= 4;		//*16
    tmpLB  /= (u32)sample.IntADCResult;
    voltagedetected.SystemVoltage = (u16)tmpLB;  
		//voltagedetected.SystemVoltage = VDD;
    break;
	
		default: ;break ;
  }
//	switch(sample.Group)
//	{
//		case SAMPLE_VREF_CHN:
//		systemVref = ComputeExtADCTestVoltage(sample.ExtADCResult,1.0);
//		break;
//	}
}	
	
/* Function ------------------------------------------------------------------*/
/**
  * @brief  ComputeExtADCTestVoltage()
						计算外部电压值,单位mV
  * @param  none
  * @retval none
  */
u16 ComputeExtADCTestVoltage(u16 VrefCode ,u16 Gain)
{
	//u32 tempF = VREF_BIT;
	s32 tempBuf;
	
	tempBuf = (s32)VrefCode;
	//tempBuf  -= 0x00008000;
	tempBuf *= VREF;
	tempBuf /= VREF_BIT;
	tempBuf	/= Gain;

  return (u16)tempBuf;
}	
	
void ReadADCSampleProcessing(void)
{
	if(RTCTimer.TimedEnd)//在125ms内完成adc采集
	{
		if(RTCTimer.Flag)
		{
			MeasurementProcessing();
			RTCTimer.Flag = 0;
			HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_2);
		}
		if(Timer6.TimedEnd)//2ms定时器
		{
			if(workState.SampledOver == 0)ReadSamplingData();
			Timer6.TimedEnd = 0;
			HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_2);			//IO口翻转
		}
		if(workState.SampledOver)
		{
			ComputeFlowRateIndexAndFlowRate();//得到校准后的VDD和温度
			ReadADCSampleEnd();//一个采样循环结束
		}
	}
}
void ReadADCSampleEnd(void)
{
	workState.SampledOver = 0;
	RTCTimer.TimedEnd = 0;
	sample.Index = 0;
	sample.IntADCSum = 0;
	sample.IntADCResult = 0;
	sample.ExtADCSumCS = 0;
	sample.ExtADCSumCSB = 0;
	LHA7928_cul.ConvertFlag++;
	if(LHA7928_cul.ConvertFlag == 0x100)LHA7928_cul.ConvertFlag=0;//两个通道切换
}


/* Function ------------------------------------------------------------------*/
/**
  * @brief  TurnOffAnalogCircuit() 关闭模拟部分电路 
  * @param  none
  * @retval none
  */
/******************************************************************************/
#if 0
void TurnOffAnalogCircuit(void)
{
  // turn off AType power
  TURN_OFF_ATYPE_POWER();
  ExtADCLowPower(); 
	IntADCLowPower();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  NormalHeating() 正常加热
  * @param  none
  * @retval none
  */
void NormalHeating(void)
{
  TURN_ON_ATYPE_POWER();  
  TURN_ON_CTYPE_POWER();
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  Check sensor error() 判断传感器故障
  * @param  none
  * @retval none
  */
bool CheckSensor(void)
{  
       if(voltageDetected[NIDX] > 65000)  MEMSErrorCounter++; 
  else if(voltageDetected[NIDX] < 535  )  MEMSErrorCounter++; 
  else if(voltageDetected[VRH]  < 600  )  MEMSErrorCounter++; 
  //else if((voltageDetected[NVRH] > 2800) && (voltageDetected[NIDX] < 37768)) MEMSErrorCounter++; 
  else MEMSErrorCounter = 0;
  
  if(MEMSErrorCounter > 30)
  {
    alarmState |= (u16)SENSOR_ERROR;
    return 1;     
  }
  else 
  {
    alarmState &= ~(u16)SENSOR_ERROR;   
    return 0;
  }   
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  LowTemperatureParameterWriting() 低温传感器参数保存
  * @param  none
  * @retval none
  */
void LowTemperatureParameterWriting(void)
{
  if(voltageDetected[TPCB] > ENABLE_WRITE_TA_LOW)
  {
    calibType = ('E'<<8)+'R';
    return;
  }
  
  tempL.Word[0] = voltageDetected[TPCB];
  staticLowTemperature = (u16)WriteShortParameterToEEPROM(STATIC_LOW_TA, STATIC_LOW_TA_WIDTH);
  
  tempL.Word[0] = voltageDetected[NVRH];
  VRHCalib[TLOW] = (u16)WriteShortParameterToEEPROM(VRH_LOW, VRH_LOW_WIDTH);  
  
  tempL.Word[0] = voltageDetected[NRH];
  NRHCalib[TLOW] = (u16)WriteShortParameterToEEPROM(NRH_LOW, NRH_LOW_WIDTH); 
  
  tempL.Word[0] = voltageDetected[NRR];
  NRRCalib[TLOW]  = (u16)WriteShortParameterToEEPROM(NRR_LOW, NRR_LOW_WIDTH);  
  
  tempL.Word[0] = voltageDetected[NVHH];
  VHHCalib[TLOW] = WriteShortParameterToEEPROM(VHH_LOW, VHH_LOW_WIDTH);
    
  tempL.Word[0] = voltageDetected[NIDX];
  OffsetLow = WriteShortParameterToEEPROM(OFFSET_0, OFFSET_0_WIDTH); 

  calibType = INTCMD_CALIB_LTEMP_END;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  HighTemperatureParameterWriting() 高温传感器参数保存
  * @param  none
  * @retval none
  */
void HighTemperatureParameterWriting(void)
{
  if(voltageDetected[TPCB] < ENABLE_WRITE_TA_HIGH)
  {
    calibType = ('E'<<8)+'R';
    return;
  }
  
  tempL.Word[0] = voltageDetected[TPCB];
  staticHighTemperature = (u16)WriteShortParameterToEEPROM(STATIC_HIGH_TA, STATIC_HIGH_TA_WIDTH);
  
  tempL.Word[0] = voltageDetected[VRH];
  VRHCalib[THIGH] = (u16)WriteShortParameterToEEPROM(VRH_HIGH, VRH_HIGH_WIDTH);  
  
  tempL.Word[0] = voltageDetected[NRH];
  NRHCalib[THIGH] = (u16)WriteShortParameterToEEPROM(NRH_HIGH, NRH_HIGH_WIDTH); 
  
  tempL.Word[0] = voltageDetected[NRR];
  NRRCalib[THIGH] = (u16)WriteShortParameterToEEPROM(NRR_HIGH, NRR_HIGH_WIDTH);  
  
  tempL.Word[0] = voltageDetected[NVHH];
  VHHCalib[THIGH] = WriteShortParameterToEEPROM(VHH_HIGH, VHH_HIGH_WIDTH);
    
  tempL.Word[0] = voltageDetected[NIDX];
  OffsetHigh = WriteShortParameterToEEPROM(OFFSET_50, OFFSET_50_WIDTH); 

  calibType =  INTCMD_CALIB_HTEMP_END;
}



/* Function ------------------------------------------------------------------*/
/**
  * @brief  PreCalibrationParameterWriting() 标定前保存静态下参数
  * @param  none
  * @retval none
  */
void PreCalibrationParameterWriting(void)
{
  tempL.Word[0] = voltageDetected[NIDX];
  offsetGas = WriteShortParameterToEEPROM(OFFSET_GAS, OFFSET_GAS_WIDTH);	
	
  //---------------------------------------------------------------------------
  tempL.Word[0] = voltageDetected[NRR];
  NRRCalib[TROOM] = WriteShortParameterToEEPROM(NRR_ROOM, NRR_ROOM_WIDTH);   
  
  tempL.Word[0] = voltageDetected[NVHH];
  VHHCalib[TROOM] = WriteShortParameterToEEPROM(VHH_ROOM, VHH_ROOM_WIDTH);
  
  tempL.Word[0] = voltageDetected[VRH];
  VRHCalib[TROOM] = (u16)WriteShortParameterToEEPROM(VRH_ROOM, VRH_ROOM_WIDTH);  
  
  tempL.Word[0] = voltageDetected[NRH];
  NRHCalib[TROOM] = (u16)WriteShortParameterToEEPROM(NRH_ROOM, NRH_ROOM_WIDTH); 
  
  //---------------------------------------------------------------------------
  tempL.Word[0] = voltageDetected[TPCB];
	
  //---------------------------------------------------------------------------
  calibTemperature = WriteShortParameterToEEPROM(CALIB_TEMPERATURE, CALIB_TEMPERATURE_WIDTH);  

  //---------------------------------------------------------------------------
  calibType = INTCMD_PRESET_OFFSET_END;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  SaveVHHAndNRHInTempretureMode() 根据当前温度进行判断是否需要保存参数
  * @param  none
  * @retval none
  */
void SaveVHHAndNRHInTempretureMode(void)
{
  if(isEnableRecordOffset != 1) return;
    
  if((voltageDetected[TPCB] > ENABLE_WRITE_TA_LOW) && (voltageDetected[TPCB] < ENABLE_WRITE_TA_HIGH)) 
  {   
    compareBaseCounter = 0;
    compareBaseValue = voltageDetected[TPCB];
    return;
  }
  
  if(   (voltageDetected[TPCB] > compareBaseValue + ENABLE_WRITE_TA_SCALE) 
     || (voltageDetected[TPCB] < compareBaseValue - ENABLE_WRITE_TA_SCALE)  )
  { 
    compareBaseValue = voltageDetected[TPCB];
  }
  else 
  {
    //compareBaseCounter += (u32)systemTiming;
		// 计数值采用主定时器值
    if(compareBaseCounter < (u32)EXIT_5400S) return;                            // 1hours     // 1hours
    if(voltageDetected[TPCB] >= ENABLE_WRITE_TA_HIGH) HighTemperatureParameterWriting();
    else if(voltageDetected[TPCB] <= ENABLE_WRITE_TA_LOW)  LowTemperatureParameterWriting();
  }
  
  compareBaseCounter = 0;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  RHCircuitParameterInit() AType传感器电路参数初始化
  * @param  none
  * @retval none
  */
void RHCircuitParameterInit(void)
{
   // A type external gain res
   RRExtGainRes = (u16)ReadParameterFromEEPROM(RR_GAINRES, RR_GAINRES_WIDTH, RR_GAINRES_DEFAULT);
  // RRExtGain  = (float)RR_OPGAIN_RES;
  // RRExtGain /= (float)RRExtGainRes;   
  // RRExtGain += 1.0;
  // RRExtGain  = 1.0/RRExtGain;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ComputeRRParameter() 计算RR的参数值
  * @param  none
  * @retval none
  */
void ComputeRRParameter(void)
{ 
   float tmpRR;

   voltageDetected[VRR]  = ComputeExtADCTestVoltage(voltageDetected[RRIDX], VRR_ADC_GAIN);

   tmpRR  = (float)voltageDetected[VRR];
   tmpRR -= (float)VRR_VREF;
   tmpRR /= (float)RRExtGainRes;
   voltageDetected[NRR] = (u16)(VRR_VREF/tmpRR);
   voltageDetected[NRR]  = MovingAverage(voltageDetected[NRR], 30, NRR);   
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  ComputeRHParameter() 计算RH的参数值
  * @param  none
  * @retval none
  */
void ComputeRHParameter(void)
{ 
   float tmpVRH, tmpIRH;
   
   // compute IRH   
//   tmpIRH = (float)ComputeVoltage(voltageResult);  
//   tmpIRH /= (float)VHH_REF;
//   voltageDetected[IRH] = (u16)(tmpIRH*1000);
//   
//   // compute RH  
//   tmpVRH  = (float)voltageDetected[VRH];
//   tmpVRH -= tmpIRH * (float)RH_TOTAL_LIMIT_RES;
//   voltageDetected[PDRH] = (u16)(tmpVRH * tmpIRH);                            // mW
//   
//   voltageDetected[NRH] = (u16)(tmpVRH*10/tmpIRH);
//   voltageDetected[NRH]  = MovingAverage(voltageDetected[NRH], 30, NRH);   
   

  tmpIRH  = (float)VREF_BIT;
  tmpIRH *= (float)(voltageDetected[NVHH]-32768);    
  tmpIRH /= (float)VHH_REF;
  voltageDetected[IRH] = (u16)(tmpIRH*1000);
  
  tmpVRH  = voltageDetected[VRH];
  tmpVRH -= tmpIRH * (float)RH_TOTAL_LIMIT_RES;
  voltageDetected[PDRH] = (u16)(tmpVRH * tmpIRH);                            // mW
 
  voltageDetected[NRH] = (u16)(tmpVRH*10/tmpIRH);
  voltageDetected[NRH]  = MovingAverage(voltageDetected[NRH], 30, NRH);  
}
#endif





#if 0
/* Function ------------------------------------------------------------------*/
/**
  * @brief  FlowRateProcessing() 测试采样流程管理程序
  * @param  none
  * @retval none
  */
void FlowRateProcessing(void)
{        
  //----------------------------------------------------------------------------
#ifndef ENABLE_USE_CTYPE_DCP 
#pragma message("**[undefined]** ENABLE_USE_CTYPE_DCP")
#elif(ENABLE_USE_CTYPE_DCP)
  if(calibType == ('C'<<8)+'P') AutoAdjustCTypeWiper();
#endif

  //----------------------------------------------------------------------------
  InitPulseUnit();
  
  //----------------------------------------------------------------------------
  ComputeFlowRateIndexAndFlowRate();
  tempL.DWord = flowRate;
  voltageDetected[FR_H] = tempL.Word[1];
  voltageDetected[FR_L] = tempL.Word[0];
  
  //----------------------------------------------------------------------------
  ComputePulsePeriod();
  
  //----------------------------------------------------------------------------
#ifndef ENABLE_PRESS_DIGITAL 
#pragma message("**[undefined]** ENABLE_PRESS_DIGITAL")
#elif(ENABLE_PRESS_DIGITAL)
  ReadPressureData();
#endif
       
  JudgeAlarmFlowRate();
  if(workState.EnablePress) JudgeAlarmPressure();  
  
  //---------------------------------------------------------------------------- 
#ifndef ENABLE_DIGITAL_OUTPUT 
#pragma message("**[undefined]** ENABLE_DIGITAL_OUTPUT")
#elif(ENABLE_DIGITAL_OUTPUT)
  DigitalOutput();
#endif
  
  //----------------------------------------------------------------------------
#ifndef ENABLE_4_20MA_OUTPUT 
#pragma message("**[undefined]** ENABLE_4_20MA_OUTPUT")
#elif(ENABLE_4_20MA_OUTPUT)
// DAC8760Config(); 
   ComputCurrentLoopAndOutput(); 
#endif
   
  //---------------------------------------------------------------------------- 
#ifndef ENABLE_DAC_OUTPUT 
#pragma message("**[undefined]** ENABLE_DAC_OUTPUT")
#elif(ENABLE_DAC_OUTPUT)
   AnalogComputeAndOutput(flowRate);
#endif
     
  //---------------------------------------------------------------------------- 
  workState.SampledOver = 0;
  systemProcessing &= ~FR_HANDLE;
}
#endif

#endif



