#include "../Main/HeaderFileList.h"
#include "../User/Device/ACC0001.h"


Sensor_Module_Typedef 		SensorModule = {0};
u32 count=0;



/*读出传感器值*/
STAFeedback Sensor_Val_set(u8 addr,u8 *pdata)
{
	u8 i,temp_H,temp_L;
	u16 temp[9]={0};
	
	for(i = 4; i < 22; i++){
		temp_H = pdata[i];
		i++;
		temp_L = pdata[i];
		temp[addr] = (temp_H << 8)+temp_L;
		addr++;
	}
	SensorModule.IAQI_VAL 	= temp[0];
	SensorModule.TEMP_VAL 	= temp[1];
	SensorModule.HUMI_VAL 	= temp[2];
	SensorModule.PM1p0_VAL 	= temp[3];
	SensorModule.PM2p5_VAL 	= temp[4];
	SensorModule.PM10_VAL 	= temp[5];
	SensorModule.CO2_VAL 		= temp[6];
	SensorModule.CH2O_VAL 	= temp[7];
	SensorModule.TVOC_VAL 	= temp[8];
	if(count==0xFFFFFFFF)count=0;
	count++;
//	if(STO_data_save(STO_DATA_SYS_ADDR, (u8 *)&sys_sto, STO_DATA_SYS_SIZE))
//		return FALSE;
	return OK;
}

//检查传感器发送信息的正确性
STAFeedback SensorsInfoCheck(void)
{
	u16 checkbyte=0,sum=0;
	if(UartComm.RxIndex == 32)//帧长度为32个字节
	{
		if(UartComm.RxdData[0] == 0x42 && UartComm.RxdData[1] == 0x4d)//帧头通过
		{
			checkbyte = (UartComm.RxdData[30]<<8) + UartComm.RxdData[31];
			for(int i=0;i<30;i++)sum += UartComm.RxdData[i];
			if(sum == checkbyte)
				return OK;
			else
				return FALSE;
		}
		else
			return FALSE;
	}
	else
	{
		
		memset(UartComm.RxdData,0,RXD_MAX_DATA);
		return FALSE;
	}
		
}

void SensorInit(void)
{
	SensorModule.IAQI_VAL 	= 0;
	SensorModule.TEMP_VAL 	= 0;
	SensorModule.HUMI_VAL 	= 0;
	SensorModule.PM1p0_VAL 	= 0;
	SensorModule.PM2p5_VAL 	= 0;
	SensorModule.PM10_VAL 	= 0;
	SensorModule.CO2_VAL 		= 0;
	SensorModule.CH2O_VAL 	= 0;
	SensorModule.TVOC_VAL 	= 0;
}

