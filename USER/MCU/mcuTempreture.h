#ifndef __mcuTempreture_h__
#define __mcuTempreture_h__

#ifdef __cplusplus
extern "C" {
#endif
/* ---------------------------------------------------------------------------------*/


#define VREFIN_CAL_ADDR 	((u16*)((u32) 0x1FFF75AA))	// 内部基准
#define TEMP130_CAL_ADDR 	((u16*)((u32) 0x1FFF75CA))	// 130摄氏度时的MCU内部温度传感器校准值
#define TEMP30_CAL_ADDR 	((u16*)((u32) 0x1FFF75A8))	// 30摄氏度时的MCU内部温度传感器校准值

#define TEMPSENSOR_CAL1_TEMP (( int32_t) 30) /* Internal temperature sensor, temperature at which temperature sensor has been calibrated in production for data into TEMPSENSOR_CAL1_ADDR (tolerance: +-5 DegC) (unit: DegC). */
#define TEMPSENSOR_CAL2_TEMP (( int32_t) 130) /* Internal temperature sensor, temperature at which temperature sensor has been calibrated in production for data into TEMPSENSOR_CAL2_ADDR (tolerance: +-5 DegC) (unit: DegC). */
#define TEMPSENSOR_CAL_VREFANALOG ( 3000UL) /* Analog voltage reference (Vref+) voltage with which temperature sensor has been calibrated in production (tolerance: +-10 mV) (unit: mV). */


extern TypeSecondary Secondary;

void ComputeTemperature(u16 code, u16 systemVoltage);

 /* --------------------------------------------------------------------------------- */
#ifdef __cplusplus
}

#endif

/* __mcuUart1_H__ */
#endif

