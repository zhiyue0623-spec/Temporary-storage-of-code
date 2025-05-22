#ifndef __ACC0001_H__
#define __ACC0001_H__



typedef struct{
	u16 IAQI_VAL;		//空气质量分指数
	u16 TEMP_VAL;		//温度
	u16 HUMI_VAL;		//湿度
	u16 PM1p0_VAL;
	u16 PM2p5_VAL;
	u16 PM10_VAL;
	u16 CO2_VAL;
	u16 CH2O_VAL;
	u16 TVOC_VAL;
}Sensor_Module_Typedef;
extern Sensor_Module_Typedef 		SensorModule;




STAFeedback Sensor_Val_set(u8 addr,u8 *pdata);
STAFeedback SensorsInfoCheck(void);
void SensorInit(void);

#endif



