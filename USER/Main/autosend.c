#include "../User/Main/HeaderFileList.h"
#include "../User/Main/autosend.h"


static AUTOSEND_STO_HandleTypeDef autosend_sto = {0};
static AUTOSEND_CUL_HandleTypeDef autosend_cul = {0};

void AUTOSEND_flag_get(u16 *pdata)
{
	*pdata = autosend_sto.flag.all;
}

u8 AUTOSEND_flag_set(u16 *pdata)
{
	u16 tmp_data16 = *pdata;
  if(tmp_data16 == 0x8002){
		#if(MODBUS_EN)
    autosend_sto.flag.bit.modbus = 1;
		#endif
		#if(I2CS_EN)
    autosend_sto.flag.bit.lorawan = 1;
		#endif
  }
  else if(tmp_data16 == 0x0002){
		#if(MODBUS_EN)
    autosend_sto.flag.bit.modbus = 0;
		#endif
		#if(I2CS_EN)
    autosend_sto.flag.bit.lorawan = 0;
		#endif
  }
  else return 1;
	//是否存储
//	if(STO_data_save(STO_DATA_AUTOSEND_FLAG_ADDR, (u8 *)&autosend_sto.flag, STO_DATA_AUTOSEND_FLAG_SIZE))
//		return 1;
	return 0;
}
void AUTOSEND_start_reg_get(u16 *pdata)
{
	*pdata = autosend_sto.start_reg;
}
u8 AUTOSEND_start_reg_set(u16 *pdata)
{
	u16 tmp_data16 = *pdata;
  if(tmp_data16 > COMM_REG_END) return 1;
	autosend_sto.start_reg = tmp_data16;
//	if(STO_data_save(STO_DATA_AUTOSEND_START_REG_ADDR, (u8 *)&autosend_sto.start_reg, STO_DATA_AUTOSEND_START_REG_SIZE))
//		return 1;
	return 0;
}

void AUTOSEND_time_get(u16 *pdata)
{
	*pdata = autosend_sto.time;
}
u8 AUTOSEND_time_set(u16 *pdata)
{
	u16 tmp_data16 = *pdata;
  if(tmp_data16 > AUTOSEND_TIME_MAX) return 1;
	autosend_sto.time = tmp_data16;
  autosend_cul.time_count = 0;
	RTCTimercount.number = 0;
	if(STO_data_save(STO_DATA_AUTOSEND_TIME_ADDR, (u8 *)&autosend_sto.time, STO_DATA_AUTOSEND_TIME_SIZE))
		return 1;
	return 0;
}
void AUTOSEND_reg_len_get(u16 *pdata)
{
	*pdata = autosend_sto.reg_len;
}
u8 AUTOSEND_reg_len_set(u16 *pdata)
{
	u16 tmp_data16 = *pdata;
  if(tmp_data16 > RXD_MAX_DATA) return 1;
	autosend_sto.reg_len = tmp_data16;
//	if(STO_data_save(STO_DATA_AUTOSEND_REG_LEN_ADDR, (u8 *)&autosend_sto.reg_len, STO_DATA_AUTOSEND_REG_LEN_SIZE))
//		return 1;
	return 0;
}

void AUTOSEND_Processing(void)
{
	if(autosend_sto.flag.bit.lorawan == 1)
	{
		if(RTCTimercount.number * clocktype.rtcclk >= 60000 )//1min
		{
			autosend_sto.time_flag++;
			RTCTimercount.number = 0;
		}
		if(autosend_sto.time_flag >= autosend_sto.time)
		{
			WIRELESS_autosend(autosend_sto.start_reg, autosend_sto.reg_len);
			autosend_sto.time_flag = 0;
		}
	}
	else
		RTCTimercount.number = 0;
	if(wireless_cul.wireless_flag == 1)//lorawan回复
	{
		wireless_cul.wireless_flag=0;
	}
}

void AUTOSEND_Init(void)
{
	STO_data_get(STO_DATA_AUTOSEND_TIME_ADDR, (u8*)&autosend_sto.time, STO_DATA_AUTOSEND_TIME_SIZE);
	autosend_sto.start_reg = 0x0004;//上位机起始地址
	autosend_sto.reg_len = Sensor_length;
	if(autosend_sto.time == 0xFFFF)autosend_sto.time = 5;//初始化5min自动发送一次
	autosend_sto.flag.bit.lorawan = 1;
}

