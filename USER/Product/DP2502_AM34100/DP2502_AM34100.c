#include "../User/Main/HeaderFileList.h"
#include "../User/Product/DP2502_AM34100/DP2502_AM34100.h"




//for voltage
u16 systemVoltage,voltageDetected[ANX],systemVref;


#ifdef DP2502_AM34101

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemHardWareInit(void)
{
	delay_init(clocktype.sysclk);
	delay_ms(50);
	COMM_REG_init();
	COMM_I2C_init();
	ReceivesUserData();
	
	MBReg[INX_081] = 1;//设备地址
	SYS_serirs_init();
	
	StartRtcWakeUpTimer(clocktype.rtcclk);//设置rtc周期唤醒
	
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemHardWareAutoCheck(void)
{

}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemParameterInit(void)
{

}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  开启DMA接收
  * @param  none
  * @retval none
  */
void SystemPolling(void)
{
	ReceivedDataProcessing();
	
	
	
	#if 0
	
	if(mainTimer.TimedEnd){
		// DisplayProcessing();
		mainTimer.TimedEnd = 0;
	}
		
	if(sysTiming.SampleTimedEnd)    ReadSamplingData();
	else if(sysTiming.MainTimedEnd) MeasurementProcessing();
	if(sysTiming.SampleTimedEnd)    FlowRateComputeProcessing();
		
	// for user modbus communication
  if(comCtrol.state.ReceivedData)    ReceivedDataProcessing();
  else if(comCtrol.state.SendedData) StartReceivingUserData();
	
	#endif
}

//检查传感器发送信息的正确性 0-不正确；1-正确
u8 SensorsInfoCheck(void)
{
	u16 checkbyte=0,sum=0;
	if(UartComm.RxIndex == 32)//帧长度为32个字节
	{
		if(comCtrol.RxdData[0] == 0x42 && comCtrol.RxdData[1] == 0x4d)//帧头通过
		{
			checkbyte = (comCtrol.RxdData[30]<<8) + comCtrol.RxdData[31];
			for(int i=0;i<30;i++)sum += comCtrol.RxdData[i];
			if(sum == checkbyte)
				return 1;
			else
				return 0;
		}
		else
			return 0;
	}
	else
		return 0;
}



#endif


