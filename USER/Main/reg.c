#include "../User/Main/HeaderFileList.h"
#include "../User/Main/reg.h"
#include "../User/Drivers/SlaverI2C.h"


static COMM_REG_CUL_HandleTypeDef comm_reg_cul = {0};
static COMM_REG_STO_HandleTypeDef comm_reg_sto = {0};


void COMM_REG_regmap_default(COMM_REG_STO_HandleTypeDef *tmp_comm_reg_sto)
{
	u32 reg_map_index = 1;
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_I2C_ADDR;									//1：I2C地址
	reg_map_index = 4;
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_GAS;                			//4：温度
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_MH;                 			//5：湿度
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_CONC;              				//6：CO2
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_PM2p5_VAL;              	//7：PM2.5
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_PM10_VAL;           			//8：PM10
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_TVOC_VAL;           			//9：TVOC
	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_CH20_VAL  ;           		//10：甲醛
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_INFO_2;               //8
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_ACC_FLOW_MAX_H;       //9
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_ACC_FLOW_MAX_L  ;     //10
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_INST_FLOW_MAX_H ;     //11
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_INST_FLOW_MAX_L ;     //12
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_INST_FLOW_MIN_H ;     //13
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_INST_FLOW_MIN_L ;     //14
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_ALM_MOD_SET         ;     //15
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_TIMED_REG_ADDR;           //16
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_TIMED_REG_LEN;            //17
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_TIMED_TIME;               //18
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_SWITCH_CTRL;              //19
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_PASSWORD_H;               //20
//	tmp_comm_reg_sto->reg_map[reg_map_index++] = COMM_REG_PASSWORD_L;               //21

	for(; reg_map_index < 0x30; reg_map_index++){
		tmp_comm_reg_sto->reg_map[reg_map_index] = COMM_REG_WRITE_ENABLE;
	}
}

void COMM_REG_regmap_get(u8 addr, u16 *pdata, u8 size)
{
	u8 i;
	for(i = 0; i < size; i++){
		*pdata = comm_reg_sto.reg_map[addr];
		addr++;
		pdata++;
	}
}
u8 COMM_REG_regmap_set(u8 addr, u16 *pdata, u8 size)
{
	u8 i;
	for(i = 0; i < size; i++){
    if(*pdata < COMM_REGC_BASE){
    	comm_reg_sto.reg_map[addr] = *pdata;
    }
    else{
    	comm_reg_sto.reg_map[addr] = COMM_REG_WRITE_ENABLE;
    }
    pdata++;
    addr++;

	}
	return 0;
	//return STO_data_save(STO_DATA_COMM_REG_ADDR, (u8*)&comm_reg_sto, STO_DATA_COMM_REG_SIZE);//需完善
}


STAFeedback COMM_REG_addr_check(u16 addr)
{
	u8 result = OK;
	if(comm_reg_cul.inside_key.DWord == COMM_REG_INSID_PASSWARD)
		return result;
	else{
		if(INSIDE_LOCK_PARAMS(addr))
			result = FALSE;
	}
	if((comm_reg_cul.write_enable_key.Word != COMM_REG_WIRTE_KEY)&&(comm_reg_cul.inside_key.DWord != COMM_REG_INSID_WIRTE_KEY)){
		if(PASSWARD_LOCK_PARAMS(addr))result = FALSE;
	}
	return result;
}

STAFeedback COMM_REG_data_get(u16 addr, u16 *pdata, u8 size)
{
	u8 i;
	u16 tmp_addr;	
	if (addr < COMM_REGC_CALIB_DATA_BASE)
	{
		for(i = 0; i < size; i++)
		{
			if(addr < COMM_REG_SERIES_1)						//映射区
			  tmp_addr = comm_reg_sto.reg_map[addr];
		  else
			  tmp_addr = addr;
			
			switch(tmp_addr)
			{
				case COMM_REG_SERIES_1 				: SYS_serirs_get(0, pdata, 1);  break;//仪表号
				case COMM_REG_SERIES_2 				: SYS_serirs_get(2, pdata, 1);  break;
				case COMM_REG_SERIES_3 				: SYS_serirs_get(4, pdata, 1);  break;
				case COMM_REG_SERIES_4 				: SYS_serirs_get(6, pdata, 1);  break;
				case COMM_REG_SERIES_5 				: SYS_serirs_get(8, pdata, 1);  break;
				case COMM_REG_SERIES_6 				: SYS_serirs_get(10, pdata, 1); break;
				
//				case COMM_REG_IAQI_VAL				:
//					*pdata = SensorModule.IAQI_VAL;
//				break;
//				case COMM_REG_TEMP_VAL				: 
//					*pdata = SensorModule.TEMP_VAL;
//				break;
//				case COMM_REG_HUMI_VAL				: 
//					*pdata = SensorModule.HUMI_VAL; 
//				break;
//				case COMM_REG_PM1p0_VAL				: 
//					*pdata = SensorModule.PM1p0_VAL; 
//				break;
				case COMM_REG_PM2p5_VAL				: 
					*pdata = SensorModule.PM2p5_VAL; 
				break;
				case COMM_REG_PM10_VAL				: 
					*pdata = SensorModule.PM10_VAL; 
				break;
//				case COMM_REG_CO2_VAL					: 
//					*pdata = SensorModule.CO2_VAL; 
//				break;
				case COMM_REG_CH20_VAL				: 
					*pdata = SensorModule.CH2O_VAL; 
				break;
				case COMM_REG_TVOC_VAL				: 
					*pdata = SensorModule.TVOC_VAL; 
				break;
				
				
//				case COMM_REG_ALM_INFO_1      : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_ALM_INFO_2      : ALARM_inf_get(pdata); break;
//				case COMM_REG_ALM_INFO_3      : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_ALM_INFO_4      : *pdata = COMM_REG_DATA_NULL; break;
				
//				case COMM_REG_INST_FLOW_H     : FLOW_user_inst_flow_get(pdata, W2H); break;
//				case COMM_REG_INST_FLOW_L     : FLOW_user_inst_flow_get(pdata, W2L); break;
// 				case COMM_REG_ACC_FLOW_INT_H  : FLOW_accflow_int_get(pdata, W2H); break;
//				case COMM_REG_ACC_FLOW_INT_L  : FLOW_accflow_int_get(pdata, W2L); break;
//				case COMM_REG_ACC_FLOW_DEC    : FLOW_accflow_dec_get(pdata); break;
//				case COMM_REG_TA              : SENSOR_temp_a_get(pdata); break;
				case COMM_REG_GAS             	: *pdata = SensorModule.TEMP_VAL;break;
				
//				case COMM_REG_EH              : *pdata = COMM_REG_DATA_NULL; break;
				case COMM_REG_MH              	: *pdata = SensorModule.HUMI_VAL; break;
				case COMM_REG_CONC            	: *pdata = SensorModule.CO2_VAL; break;
//				case COMM_REG_INTER_PRESS_H     : HTS1510_data_get(pdata, W2H); break;
//				case COMM_REG_INTER_PRESS_L     : HTS1510_data_get(pdata, W2L); break;
//				case COMM_REG_BAT_CAP_1				: *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_BAT_VOL_1       : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_BAT_USED_DAY_1  : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_BAT_REMAIN_DAY_1: *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_BAT_CAP_2       : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_BAT_VOL_2       : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_BAT_USED_DAY_2  : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_BAT_REMAIN_DAY_2: *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_TIME_USED_MIN   : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_TIME_USED_HOUR  : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_RTRCD           : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_SPO2            : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_PR              : *pdata = COMM_REG_DATA_NULL; break;
//
				case COMM_REG_VERSION							   : *pdata = SYS_VERSION; break;
//				case COMM_REG_INST_FLOW_MIN_H        : FLOW_inst_flow_min_get(pdata, W2H); break;
//				case COMM_REG_INST_FLOW_MIN_L        : FLOW_inst_flow_min_get(pdata, W2L); break;
//				case COMM_REG_INST_FLOW_MAX_H        : FLOW_inst_flow_max_get(pdata, W2H); break;
//				case COMM_REG_INST_FLOW_MAX_L        : FLOW_inst_flow_max_get(pdata, W2L); break;
//				case COMM_REG_ANALOG_OUT_MIN_H       : ANALOG_out_value_get(0, pdata); break;
//				case COMM_REG_ANALOG_OUT_MIN_L       : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_ANALOG_OUT_MAX_H       : ANALOG_out_value_get(1, pdata); break;
//				case COMM_REG_ANALOG_OUT_MAX_L       : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_GCF                    : CORRECT_gcf_get(pdata); break;
//				case COMM_REG_FLITER_DEPTH           : SENSOR_filter_depth_get(pdata); break;
//				case COMM_REG_RESP_TIME              : FLOW_resp_time_get(pdata); break;
//				case COMM_REG_ZERO_CODE_A            : FLOW_zero_code_get(pdata); break;
//				case COMM_REG_ZERO_CODE_C            : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_FLOW_UNIT              : FLOW_unit_get(pdata); break;
//				case COMM_REG_ALM_ACC_FLOW_MAX_H		 : ALARM_accflow_int_max_get(pdata, W2H); break;
//				case COMM_REG_ALM_ACC_FLOW_MAX_L     : ALARM_accflow_int_max_get(pdata, W2L); break;
//				case COMM_REG_ALM_INST_FLOW_MAX_H    : ALARM_inst_flow_max_get(pdata, W2H); break;
//				case COMM_REG_ALM_INST_FLOW_MAX_L    : ALARM_inst_flow_max_get(pdata, W2L); break;
//				case COMM_REG_ALM_INST_FLOW_MIN_H    : ALARM_inst_flow_min_get(pdata, W2H); break;
//				case COMM_REG_ALM_INST_FLOW_MIN_L    : ALARM_inst_flow_min_get(pdata, W2L); break;
//				case COMM_REG_ALM_MOD_SET            : ALARM_mod_get(pdata); break;
#if I2CS_EN
				case COMM_REG_I2C_ADDR            		: COMM_I2C_addr_get(pdata); break;
#endif
				case COMM_REG_TIMED_REG_ADDR				 : AUTOSEND_start_reg_get(pdata); break;
				case COMM_REG_TIMED_REG_LEN          : AUTOSEND_reg_len_get(pdata); break;
				case COMM_REG_TIMED_TIME             : AUTOSEND_time_get(pdata); break;
				case COMM_REGA_STATUS					     	 : SYS_app_status_get(pdata); break;
//				case COMM_REG_LORA_ADDR							 : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_LORA_NET_ID            : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_LORA_CHANNL            : *pdata = COMM_REG_DATA_NULL; break;
//				case COMM_REG_LORA_MODE              : *pdata = COMM_REG_DATA_NULL; break;
#if(ENABLE_KEY)
				case COMM_REG_PASSWORD_H             : KEY_password_get(pdata, W2H); break;
				case COMM_REG_PASSWORD_L             : KEY_password_get(pdata, W2L); break;
#endif
//				case COMM_REG_MAP_SET_0              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_1              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_2              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_3              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_4              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_5              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_6              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_7              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_8              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_9              : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_10             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_11             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_12             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_13             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_14             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_15             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_16             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_17             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_18             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_19             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_20             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_21             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_22             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_23             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_24             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_25             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_26             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_27             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_28             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_29             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_30             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_31             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_32             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_33             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_34             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_35             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_36             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_37             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_38             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_39             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_40             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_41             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_42             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_43             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_44             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_45             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_46             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//				case COMM_REG_MAP_SET_47             : COMM_REG_regmap_get(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
				
				case COMM_REGC_SERIES_1            : SYS_serirs_get(0, pdata, 1);  break;
				case COMM_REGC_SERIES_2            : SYS_serirs_get(2, pdata, 1);  break;
				case COMM_REGC_SERIES_3            : SYS_serirs_get(4, pdata, 1);  break;
				case COMM_REGC_SERIES_4            : SYS_serirs_get(6, pdata, 1);  break;
				case COMM_REGC_SERIES_5            : SYS_serirs_get(8, pdata, 1);  break;
				case COMM_REGC_SERIES_6            : SYS_serirs_get(10, pdata, 1); break;
				
				default:                           *pdata = COMM_REG_DATA_NULL; break;
		
			}
			pdata++;
		  addr++;
		}
	}
	else		//读校准数据
	{
		if(addr == COMM_REGC_CALIB_DATA_BASE){
		//CORRRECT_num_get(pdata);//后续补充
			}
		else ;
	}
	return OK;
}

STAFeedback COMM_REG_data_set(u16 addr, u16 *pdata, u8 size)
{
	u8 i;
  u16 tmp_addr;
	TypeLong tmp_data32 = {0};
	u16 tmp_buf16[32];
	u8 error_num = 0;

	if(addr < COMM_REGC_CALIB_DATA_BASE){
		for(i = 0; i < size; i++){
      if(addr < COMM_REG_SERIES_1){
				tmp_addr = comm_reg_sto.reg_map[addr];
			}
      else{
        tmp_addr = addr;
			}
			if(COMM_REG_addr_check(tmp_addr))
				return FALSE;
			switch(tmp_addr){

//				case COMM_REG_ACC_FLOW_INT_H  : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_ACC_FLOW_INT_L  : tmp_data32.Word[W2L] = *pdata;
//                                      FLOW_accflow_int_set(&tmp_data32.Long); break;
//				case COMM_REG_ACC_FLOW_DEC    : FLOW_accflow_dec_set(pdata); break;
//				case COMM_REG_COMM_PROT							 : break;
#if(ENABLE_USER_COMM_USART)				
				case COMM_REG_COMM_ADDR              : error_num += COMM_UART_addr_set(pdata); break;
				case COMM_REG_COMM_BPS               : error_num += COMM_UART_bps_set(pdata); break;
#endif				
//				case COMM_REG_INST_FLOW_MIN_H        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_INST_FLOW_MIN_L        : tmp_data32.Word[W2L] = *pdata;
//																						 error_num += FLOW_inst_flow_min_set(&tmp_data32.SLong); break;
//				case COMM_REG_INST_FLOW_MAX_H        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_INST_FLOW_MAX_L        : tmp_data32.Word[W2L] = *pdata;
//																						 error_num += FLOW_inst_flow_max_set(&tmp_data32.SLong); break;
//				case COMM_REG_ANALOG_OUT_MIN_H       : error_num += ANALOG_out_value_set(0, pdata); break;
//				case COMM_REG_ANALOG_OUT_MIN_L       : break;
//				case COMM_REG_ANALOG_OUT_MAX_H       : error_num += ANALOG_out_value_set(1, pdata); break;
//				case COMM_REG_ANALOG_OUT_MAX_L       : break;
//				case COMM_REG_GCF                    : error_num += CORRECT_gcf_set(pdata); break;
//				case COMM_REG_FLITER_DEPTH           : break;
//				case COMM_REG_RESP_TIME              : error_num += FLOW_resp_time_set(pdata);break;
//				case COMM_REG_ZERO_CODE_A            : error_num += FLOW_zero_code_set(pdata); break;
//				case COMM_REG_ZERO_CODE_C            : break;
//				case COMM_REG_FLOW_UNIT              : UNIT_unit_set(pdata); break;
//				case COMM_REG_ALM_ACC_FLOW_MAX_H		 : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_ALM_ACC_FLOW_MAX_L     : tmp_data32.Word[W2L] = *pdata;
//																						 error_num += ALARM_accflow_int_max_set(&tmp_data32.Long); break;
//				case COMM_REG_ALM_INST_FLOW_MAX_H    : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_ALM_INST_FLOW_MAX_L    : tmp_data32.Word[W2L] = *pdata;
//																						 error_num += ALARM_inst_flow_max_set(&tmp_data32.SLong); break;
//				case COMM_REG_ALM_INST_FLOW_MIN_H    : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_ALM_INST_FLOW_MIN_L    : tmp_data32.Word[W2L] = *pdata;
//																						 error_num += ALARM_inst_flow_min_set(&tmp_data32.SLong); break;
//				case COMM_REG_ALM_MOD_SET            : error_num += ALARM_mod_set(pdata); break;

#if I2CS_EN
				case COMM_REG_I2C_ADDR            		: error_num += COMM_I2C_addr_set(pdata); break;
#endif	
				case COMM_REG_TIMED_REG_ADDR				 : error_num += AUTOSEND_start_reg_set(pdata); break;
				case COMM_REG_TIMED_REG_LEN          : error_num += AUTOSEND_reg_len_set(pdata); break;
				case COMM_REG_TIMED_TIME             : error_num += AUTOSEND_time_set(pdata); break;
//				case COMM_REG_LORA_ADDR							 : break;
//				case COMM_REG_LORA_NET_ID            : break;
//				case COMM_REG_LORA_CHANNL            : break;
//				case COMM_REG_LORA_MODE              : break;
#if(ENABLE_KEY)
				case COMM_REG_PASSWORD_H             : tmp_data32.Word[W2H] = *pdata;break;
				case COMM_REG_PASSWORD_L             : tmp_data32.Word[W2L] = *pdata;
																							error_num += KEY_password_set(&tmp_data32.SLong);break;
#endif
//
//				case COMM_REG_CALIB_ZERO_CODE				: error_num += APP_FUNC_zero_IQ_set(pdata); break;
//				case COMM_REG_CALIB_ZERO_PUSH				: break;
//				case COMM_REG_FLOW_CLEAR     				: error_num += FLOW_accflow_clear(pdata);
//
//                                            break;
//				case COMM_REG_DEFAULT_RST    				: error_num += COMM_REG_regmap_default_set(pdata);
//                                            error_num += CORRECT_dcof_default_set(pdata);
//                                            break;
//				case COMM_REG_BOTTOM_FLOW_RST				: break;
				case COMM_REG_SWITCH_CTRL    				: error_num += AUTOSEND_flag_set(pdata); 
																							//error_num += VALVE_data_set(pdata); //阀门控制
																							break;
//				case COMM_REG_WRITE_ENABLE					: comm_reg_cul.write_enable_key.Word = *pdata; 
//																							comm_reg_cul.write_key_time = COMM_REG_WIRTE_KEY_TIME/125; break;



//        case COMM_REG_MAP_SET_0              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_1              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_2              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_3              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_4              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_5              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_6              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_7              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_8              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_9              : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_10             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_11             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_12             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_13             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_14             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_15             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_16             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_17             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_18             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_19             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_20             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_21             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_22             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_23             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_24             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_25             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_26             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_27             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_28             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_29             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_30             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_31             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_32             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_33             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_34             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_35             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_36             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_37             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_38             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_39             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_40             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_41             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_42             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_43             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_44             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_45             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_46             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;
//        case COMM_REG_MAP_SET_47             : error_num += COMM_REG_regmap_set(tmp_addr - COMM_REG_MAP_SET_0, pdata, 1); break;






//				case COMM_REG_DCOEF_NUM              : CORRECT_dcoef_num_get(pdata); break;
//				case COMM_REG_DCOEF_NODE1            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE1  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(0, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE2            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE2  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(1, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE3            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE3  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(2, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE4            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE4  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(3, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE5            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE5  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(4, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE6            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE6  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(5, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE7            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE7  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(6, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE8            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE8  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(7, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE9            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE9  + 1       : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(8, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE10           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE10  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(9, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE11           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE11  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(10, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE12           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE12  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(11, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE13           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE13  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(12, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE14           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE14  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(13, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE15           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE15  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(14, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE16           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE16  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(15, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE17           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE17  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(16, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE18           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE18  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(17, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE19           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE19  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(18, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_NODE20           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REG_DCOEF_NODE20  + 1      : tmp_data32.Word[W2L] = *pdata;
//				                                     error_num += CORRECT_dcoef_node_set(19, &tmp_data32.SLong, 1); break;
//				case COMM_REG_DCOEF_VALUE1           : CORRECT_dcoef_value_set(0, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE2           : CORRECT_dcoef_value_set(1, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE3           : CORRECT_dcoef_value_set(2, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE4           : CORRECT_dcoef_value_set(3, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE5           : CORRECT_dcoef_value_set(4, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE6           : CORRECT_dcoef_value_set(5, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE7           : CORRECT_dcoef_value_set(6, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE8           : CORRECT_dcoef_value_set(7, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE9           : CORRECT_dcoef_value_set(8, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE10          : CORRECT_dcoef_value_set(9, pdata, 1);  break;
//				case COMM_REG_DCOEF_VALUE11          : CORRECT_dcoef_value_set(10, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE12          : CORRECT_dcoef_value_set(11, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE13          : CORRECT_dcoef_value_set(12, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE14          : CORRECT_dcoef_value_set(13, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE15          : CORRECT_dcoef_value_set(14, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE16          : CORRECT_dcoef_value_set(15, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE17          : CORRECT_dcoef_value_set(16, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE18          : CORRECT_dcoef_value_set(17, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE19          : CORRECT_dcoef_value_set(18, pdata, 1); break;
//				case COMM_REG_DCOEF_VALUE20          : CORRECT_dcoef_value_set(19, pdata, 1); break;
//
        case COMM_REGC_WIRELESS_CMD          :  if(i == 0){
                                                WIRELESS_cmd_set(pdata, size); return 0;
                                              }
//
//
				case COMM_REG_SERIES_1 				: tmp_buf16[0] = *pdata; break;//仪表号
				case COMM_REG_SERIES_2 				: tmp_buf16[1] = *pdata; break;
				case COMM_REG_SERIES_3 				: tmp_buf16[2] = *pdata; break;
				case COMM_REG_SERIES_4 				: tmp_buf16[3] = *pdata; break;
				case COMM_REG_SERIES_5 				: tmp_buf16[4] = *pdata; break;
				case COMM_REG_SERIES_6 				: tmp_buf16[5] = *pdata;																			
																			error_num += SYS_serirs_set(0, tmp_buf16, 6); break;				
																							
				case COMM_REGC_SERIES_1            : tmp_buf16[0] = *pdata; break;
				case COMM_REGC_SERIES_2            : tmp_buf16[1] = *pdata; break;
				case COMM_REGC_SERIES_3            : tmp_buf16[2] = *pdata; break;
				case COMM_REGC_SERIES_4            : tmp_buf16[3] = *pdata; break;
				case COMM_REGC_SERIES_5            : tmp_buf16[4] = *pdata; break;
				case COMM_REGC_SERIES_6            : tmp_buf16[5] = *pdata;
																					 error_num += SYS_serirs_set(0, tmp_buf16, 6); break;
//				case COMM_REGC_DAC1_ADJUST         : error_num += ANALOG_adj_value_set(0, pdata); break;
//				case COMM_REGC_DAC2_ADJUST         : error_num += ANALOG_adj_value_set(1, pdata); break;
//				case COMM_REGC_DAC3_ADJUST         : error_num += ANALOG_adj_value_set(2, pdata); break;
//				case COMM_REGC_DAC_ADJUST_OVER     : error_num += ANALOG_adj_value_set(3, pdata); break;
//				case COMM_REGC_DAC_TEST						 : error_num += ANALOG_test_value_set(pdata); break;
//				case COMM_REGC_AUTO_DOP     			 : break;
//				case COMM_REGC_AUTO_OFFSETSC       : break;
//				case COMM_REGC_DP_DAC1_ADJUST      : break;
//				case COMM_REGC_DP_DAC3_ADJUST      : break;
//				case COMM_REGC_DP_DAC_ADJUST_OVER  : break;
				case COMM_REGC_PASSWORD_H          : comm_reg_cul.inside_key.Word[W2H] = *pdata; break;
				case COMM_REGC_PASSWORD_L          : comm_reg_cul.inside_key.Word[W2L] = *pdata; break;
//				case COMM_REGC_PGA_SCALE           : error_num += SENSOR_pga_set(pdata); break;
//				case COMM_REGC_BL_FLOW             : break;
//				case COMM_REGC_DOP_VALUE           : error_num += APP_FUNC_cat5171_set(pdata); break;
//				case COMM_REGC_DP_CODE             : break;
//				case COMM_REGC_DP_OFFSET           : break;
//				case COMM_REGC_DP_MIN_H					   : break;
//				case COMM_REGC_DP_MIN_L					   : break;
//				case COMM_REGC_DP_MAX_H					   : break;
//				case COMM_REGC_DP_MAX_L					   : break;
//				case COMM_REGC_TEMP_CAL						: error_num += SENSOR_temp_cal_set(pdata); break;
//				case COMM_REGC_TEMP_F_CAL         : error_num += SENSOR_temp_f_cal_set(pdata); break;
//				case COMM_REGC_SYS_MOD						 : error_num += SYS_mode_set(pdata); break;
//				case COMM_REGC_LPRUN_TIME					 : error_num += SYS_lprun_response_time_set(pdata); break;
//				case COMM_REGC_SLEEP_TIME					 : error_num += SYS_sleep_response_time_set(pdata); break;
//        case COMM_REGC_SYS_DEFAULT         : STO_default_sys();
				case COMM_REGA_STATUS					   : error_num += SYS_app_status_set(pdata); break;
//				case COMM_REGC_WAVE					     : error_num += WAVE_frequency_set(pdata); break;
//				case COMM_REGC_TIMAVG					   : error_num += APP_FUNC_timavg_set(pdata); break;
//				case COMM_REGC_SAMPLE_RATE		   : error_num += APP_FUNC_sample_rate_set(pdata); break;
//				case COMM_REGC_SAMPLE_NUM			   : error_num += APP_FUNC_sample_num_set(pdata); break;
//				case COMM_REGC_MOVINGAVG_SIZE	   : error_num += APP_FUNC_acq_movingavg_size_set(pdata); break;
//				case COMM_REGC_PH_MULT       	   : error_num += APP_FUNC_ph_mult_set(pdata); break;
				
//				case COMM_REGC_ZERO_RUI_H         : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ZERO_RUI_L         : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_offset_set(0, &tmp_data32.Long); break;
//				case COMM_REGC_ZERO_RUQ_H         : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ZERO_RUQ_L					: tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_offset_set(1, &tmp_data32.Long); break;
//				case COMM_REGC_ZERO_RDI_H         : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ZERO_RDI_L					: tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_offset_set(2, &tmp_data32.Long); break;
//				case COMM_REGC_ZERO_RDQ_H         : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ZERO_RDQ_L         : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_offset_set(3, &tmp_data32.Long); break;
//				case COMM_REGC_ZERO_DIR_H         : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ZERO_DIR_L         : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_offset_set(4, &tmp_data32.Long); break;
//				case COMM_REGC_TOF_A_H						: tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_TOF_A_L		        : tmp_data32.Word[W2L] = *pdata; 
//                                          error_num += APP_FUNC_tof_set(0, &tmp_data32.Long); break;
//				case COMM_REGC_TOF_B_H            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_TOF_B_L					  : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_tof_set(1, &tmp_data32.Long); break;
//				case COMM_REGC_TOF_C_H            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_TOF_C_L					  : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_tof_set(2, &tmp_data32.Long); break;
//				case COMM_REGC_TOF_D_H            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_TOF_D_L					  : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_tof_set(3, &tmp_data32.Long); break;
//				case COMM_REGC_TOF_E_H            : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_TOF_E_L            : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_tof_set(4, &tmp_data32.Long); break;
//				case COMM_REGC_POLY_A_H						: tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_POLY_A_L		        : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_poly_set(0, &tmp_data32.Long); break;
//				case COMM_REGC_POLY_B_H           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_POLY_B_L					  : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_poly_set(1, &tmp_data32.Long); break;
//				case COMM_REGC_POLY_C_H           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_POLY_C_L					  : tmp_data32.Word[W2L] = *pdata; 
//				                                  error_num += APP_FUNC_poly_set(2, &tmp_data32.Long); break;
//				case COMM_REGC_POLY_D_H           : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_POLY_D_L					  : tmp_data32.Word[W2L] = *pdata; 
//                                          error_num += APP_FUNC_poly_set(3, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE1_H					: tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE1_L	        : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(0, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE1_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE1_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(1, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE2_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE2_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(2, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE2_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE2_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(3, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE3_H					: tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE3_L	        : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(4, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE3_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE3_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(5, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE4_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE4_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(6, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE4_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE4_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(7, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE5_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE5_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(8, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE5_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE5_L				  : tmp_data32.Word[W2L] = *pdata; 
//                                                error_num += APP_FUNC_correction_set(9, &tmp_data32.Long); break;
//        case COMM_REGC_CORR_FLOWRATE6_H					: tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE6_L	        : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(10, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE6_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE6_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(11, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE7_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE7_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(12, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE7_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE7_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(13, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE8_H					: tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE8_L	        : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(14, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE8_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE8_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(15, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE9_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE9_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(16, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE9_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE9_L				  : tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(17, &tmp_data32.Long); break;
//				case COMM_REGC_CORR_FLOWRATE10_H	      : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_CORR_FLOWRATE10_L				: tmp_data32.Word[W2L] = *pdata; 
//				                                        error_num += APP_FUNC_correction_set(18, &tmp_data32.Long); break;
//				case COMM_REGC_ERR_FLOWRATE10_H	        : tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_ERR_FLOWRATE10_L				  : tmp_data32.Word[W2L] = *pdata; 
//                                                error_num += APP_FUNC_correction_set(19, &tmp_data32.Long); break; 

//				case COMM_REGC_FLAG_RD	                :error_num += APP_FUNC_flag_set(0, pdata); break;
//				case COMM_REGC_FLAG_RU	                :error_num += APP_FUNC_flag_set(1, pdata); break;
//				case COMM_REGC_FLAG_RH	                :error_num += APP_FUNC_flag_set(2, pdata); break;
//				case COMM_REGC_FLAG_DIR                 :error_num += APP_FUNC_flag_set(3, pdata); break;

//				case COMM_REGC_MIX_PH_H	        				: tmp_data32.Word[W2H] = *pdata; break;
//				case COMM_REGC_MIX_PH_L				  				: tmp_data32.Word[W2L] = *pdata; 
//                                                error_num += APP_FUNC_correction_set(20, &tmp_data32.Long); break;				


//				case COMM_REGC_TEMP_M_K_H				  			: tmp_data32.Word[W2H] = *pdata; break; 
//				case COMM_REGC_TEMP_M_K_L				  			: tmp_data32.Word[W2L] = *pdata; 
//                                                error_num += SENSOR_temp_cal_k_set(&tmp_data32.Long); break;


//				case COMM_REGC_TEMP_M_C				  				:SENSOR_temp_cal_c_set(pdata); break; 
//				
//				
//				case COMM_REGC_INITIAL_CODE	        :error_num += APP_FUNC_initial_code_set(pdata); break;
//				case COMM_REGC_SWITCH_AMP				  	:error_num += APP_FUNC_switch_amplitude_set(pdata); break;


//				case COMM_REGC_AMP_COMP				  	:APP_FUNC_AMP_COMP_set(pdata); break;

		
				default:
					;
			}
			pdata++;
			addr++;
		}
	}
	else{
		if(COMM_REG_addr_check(addr))
			return FALSE;
		if(addr == COMM_REGC_CALIB_DATA_BASE){
			//error_num += CORRRECT_num_set(pdata); //待完善 
		}
		else 
			;
	}
	if(error_num > 0)
		return FALSE;
	return OK;
}

void COMM_REG_write_key_reset(void)
{	
	if(comm_reg_cul.write_enable_key.Word == COMM_REG_WIRTE_KEY){
		if(!comm_reg_cul.write_key_time--){
			comm_reg_cul.write_enable_key.Word = 0;
			comm_reg_cul.write_key_time = COMM_REG_WIRTE_KEY_TIME;
		}		
	}
}

STAFeedback COMM_REG_init(void)
{
	COMM_REG_regmap_default(&comm_reg_sto);
	//if(STO_data_init(STO_DATA_COMM_REG_ADDR, (u8*)&comm_reg_sto, STO_DATA_COMM_REG_SIZE))
	//return FALSE;
	comm_reg_cul.inside_key.DWord = 0;
	comm_reg_cul.write_enable_key.Word = 0;
	comm_reg_cul.write_key_time = COMM_REG_WIRTE_KEY_TIME;
	return OK;
}
