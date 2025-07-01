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
	_24CL256_Init();
	COMM_REG_init();
	COMM_I2C_init();
	ReceivesUserData();
	LORAWAN_reset();
	MBReg[INX_081] = 1;//设备地址
	SensorInit();
	AUTOSEND_Init();
	SYS_serirs_init();
	//set_i2c_addr_to_flash(&comm_i2c_sto.addr);//要放在COMM_I2C_init后面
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
	COMM_I2C_reg_save();
	AUTOSEND_Processing();
}





#endif


