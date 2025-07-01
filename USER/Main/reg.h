#ifndef __REG_H__
#define __REG_H__

 #define COMM_REG_DATA_NULL					0X0000			//空值
 
 #define COMM_REG_WIRTE_KEY_TIME		30
 #define COMM_REG_WIRTE_KEY					0XAA55
 #define COMM_REG_INSID_PASSWARD		0X53494152			//SIAR
 #define COMM_REG_INSID_WIRTE_KEY		0X41413535			//AA55
 
//#define COMM_REG_IAQI_VAL 					   					(u16)0X005E
//#define COMM_REG_TEMP_VAL 					   					(u16)0X005F		0x40
//#define COMM_REG_HUMI_VAL 					   					(u16)0X0060		0x42
//#define COMM_REG_PM1p0_VAL 					   					(u16)0X0061
#define COMM_REG_PM2p5_VAL 					   					(u16)0X0061
#define COMM_REG_PM10_VAL					   						(u16)0X0062
//#define COMM_REG_CO2_VAL 					   						(u16)0X0064		0x43
#define COMM_REG_CH20_VAL 					   					(u16)0X0063
#define COMM_REG_TVOC_VAL 					   					(u16)0X0064
#define Sensor_length 													7
 
 
 
 #define COMM_REG_SERIES_1 					   					(u16)0X0030		//仪表号
 #define COMM_REG_SERIES_2 					   					(u16)0X0031
 #define COMM_REG_SERIES_3 					   					(u16)0X0032
 #define COMM_REG_SERIES_4 					   					(u16)0X0033
 #define COMM_REG_SERIES_5 					   					(u16)0X0034
 #define COMM_REG_SERIES_6 					   					(u16)0X0035
 #define COMM_REG_ALM_INFO_1                   	(u16)0X0036
 #define COMM_REG_ALM_INFO_2                   	(u16)0X0037
 #define COMM_REG_ALM_INFO_3                   	(u16)0X0038
 #define COMM_REG_ALM_INFO_4                   	(u16)0X0039
 #define COMM_REG_INST_FLOW_H                  	(u16)0X003A
 #define COMM_REG_INST_FLOW_L                  	(u16)0X003B
 #define COMM_REG_ACC_FLOW_INT_H               	(u16)0X003C
 #define COMM_REG_ACC_FLOW_INT_L               	(u16)0X003D
 #define COMM_REG_ACC_FLOW_DEC                 	(u16)0X003E
 #define COMM_REG_TA                           	(u16)0X003F
 #define COMM_REG_GAS                          	(u16)0X0040
 #define COMM_REG_EH                           	(u16)0X0041
 #define COMM_REG_MH                           	(u16)0X0042
 #define COMM_REG_CONC                         	(u16)0X0043
 #define COMM_REG_INTER_PRESS_H                 (u16)0X0045
 #define COMM_REG_INTER_PRESS_L                 (u16)0X0046
 #define COMM_REG_BAT_CAP_1					   					(u16)0X0048
 #define COMM_REG_BAT_VOL_1                    	(u16)0X0049
 #define COMM_REG_BAT_USED_DAY_1               	(u16)0X004A
 #define COMM_REG_BAT_REMAIN_DAY_1             	(u16)0X004B
 #define COMM_REG_BAT_CAP_2                    	(u16)0X004C
 #define COMM_REG_BAT_VOL_2                    	(u16)0X004D
 #define COMM_REG_BAT_USED_DAY_2               	(u16)0X004E
 #define COMM_REG_BAT_REMAIN_DAY_2             	(u16)0X004F
 #define COMM_REG_TIME_USED_MIN                	(u16)0X0050
 #define COMM_REG_TIME_USED_HOUR               	(u16)0X0051
 #define COMM_REG_RTRCD                        	(u16)0X0052
 #define COMM_REG_SPO2                         	(u16)0X0053
 #define COMM_REG_PR                           	(u16)0X0054

 #define COMM_REG_VERSION                      	(u16)0x007F		//软件版本号

 #define COMM_REG_COMM_PROT					   					(u16)0X0080
 #define COMM_REG_COMM_ADDR                    	(u16)0X0081
 #define COMM_REG_COMM_BPS                     	(u16)0X0082
 #define COMM_REG_INST_FLOW_MIN_H              	(u16)0X0083
 #define COMM_REG_INST_FLOW_MIN_L              	(u16)0X0084
 #define COMM_REG_INST_FLOW_MAX_H              	(u16)0X0085
 #define COMM_REG_INST_FLOW_MAX_L              	(u16)0X0086
 #define COMM_REG_ANALOG_OUT_MIN_H             	(u16)0X0087
 #define COMM_REG_ANALOG_OUT_MIN_L             	(u16)0X0088
 #define COMM_REG_ANALOG_OUT_MAX_H             	(u16)0X0089
 #define COMM_REG_ANALOG_OUT_MAX_L             	(u16)0X008A
 #define COMM_REG_GCF                          	(u16)0X008B
 #define COMM_REG_FLITER_DEPTH                 	(u16)0X008C
 #define COMM_REG_RESP_TIME                    	(u16)0X008D
 #define COMM_REG_ZERO_CODE_A                  	(u16)0X008E
 #define COMM_REG_ZERO_CODE_C                  	(u16)0X008F
 #define COMM_REG_FLOW_UNIT                    	(u16)0X0090
 #define COMM_REG_ALM_ACC_FLOW_MAX_H		   			(u16)0X0096
 #define COMM_REG_ALM_ACC_FLOW_MAX_L           	(u16)0X0097
 #define COMM_REG_ALM_INST_FLOW_MAX_H          	(u16)0X0098
 #define COMM_REG_ALM_INST_FLOW_MAX_L          	(u16)0X0099
 #define COMM_REG_ALM_INST_FLOW_MIN_H          	(u16)0X009A
 #define COMM_REG_ALM_INST_FLOW_MIN_L          	(u16)0X009B
 #define COMM_REG_ALM_MOD_SET                  	(u16)0X009C
 #define COMM_REG_I2C_ADDR			   							(u16)0X00A4
 #define COMM_REG_TIMED_REG_ADDR			   				(u16)0X00A6
 #define COMM_REG_TIMED_REG_LEN                	(u16)0X00A7
 #define COMM_REG_TIMED_TIME                   	(u16)0X00A8
 #define COMM_REG_LORA_ADDR					   					(u16)0X00AA
 #define COMM_REG_LORA_NET_ID                  	(u16)0X00AB
 #define COMM_REG_LORA_CHANNL                  	(u16)0X00AC
 #define COMM_REG_LORA_MODE                    	(u16)0X00AD
 #define COMM_REG_PASSWORD_H                   	(u16)0X00AE
 #define COMM_REG_PASSWORD_L                   	(u16)0X00AF

 #define COMM_REG_CALIB_ZERO_CODE			   				(u16)0X00F0
 #define COMM_REG_CALIB_ZERO_PUSH              	(u16)0X00F1
 #define COMM_REG_FLOW_CLEAR                   	(u16)0X00F2
 #define COMM_REG_DEFAULT_RST                  	(u16)0X00F3
 #define COMM_REG_BOTTOM_FLOW_RST              	(u16)0X00F4
 #define COMM_REG_SWITCH_CTRL                  	(u16)0X00F5
 #define COMM_REG_WRITE_ENABLE				   				(u16)0X00FF
 
 /*映射寄存器配置寄存器*/
 #define COMM_REG_MAP_SET_0 				  COMM_REG_MAP_SET_BASE + 0
 #define COMM_REG_MAP_SET_1 				  COMM_REG_MAP_SET_BASE + 1
 #define COMM_REG_MAP_SET_2 				  COMM_REG_MAP_SET_BASE + 2
 #define COMM_REG_MAP_SET_3 				  COMM_REG_MAP_SET_BASE + 3
 #define COMM_REG_MAP_SET_4 				  COMM_REG_MAP_SET_BASE + 4
 #define COMM_REG_MAP_SET_5 				  COMM_REG_MAP_SET_BASE + 5
 #define COMM_REG_MAP_SET_6 				  COMM_REG_MAP_SET_BASE + 6
 #define COMM_REG_MAP_SET_7 				  COMM_REG_MAP_SET_BASE + 7
 #define COMM_REG_MAP_SET_8 				  COMM_REG_MAP_SET_BASE + 8
 #define COMM_REG_MAP_SET_9 				  COMM_REG_MAP_SET_BASE + 9
 #define COMM_REG_MAP_SET_10 				  COMM_REG_MAP_SET_BASE + 10
 #define COMM_REG_MAP_SET_11 				  COMM_REG_MAP_SET_BASE + 11
 #define COMM_REG_MAP_SET_12 				  COMM_REG_MAP_SET_BASE + 12
 #define COMM_REG_MAP_SET_13 				  COMM_REG_MAP_SET_BASE + 13
 #define COMM_REG_MAP_SET_14 				  COMM_REG_MAP_SET_BASE + 14
 #define COMM_REG_MAP_SET_15 				  COMM_REG_MAP_SET_BASE + 15
 #define COMM_REG_MAP_SET_16 				  COMM_REG_MAP_SET_BASE + 16
 #define COMM_REG_MAP_SET_17 				  COMM_REG_MAP_SET_BASE + 17
 #define COMM_REG_MAP_SET_18 				  COMM_REG_MAP_SET_BASE + 18
 #define COMM_REG_MAP_SET_19 				  COMM_REG_MAP_SET_BASE + 19
 #define COMM_REG_MAP_SET_20 				  COMM_REG_MAP_SET_BASE + 20
 #define COMM_REG_MAP_SET_21 				  COMM_REG_MAP_SET_BASE + 21
 #define COMM_REG_MAP_SET_22 				  COMM_REG_MAP_SET_BASE + 22
 #define COMM_REG_MAP_SET_23 				  COMM_REG_MAP_SET_BASE + 23
 #define COMM_REG_MAP_SET_24 				  COMM_REG_MAP_SET_BASE + 24
 #define COMM_REG_MAP_SET_25 				  COMM_REG_MAP_SET_BASE + 25
 #define COMM_REG_MAP_SET_26 				  COMM_REG_MAP_SET_BASE + 26
 #define COMM_REG_MAP_SET_27 				  COMM_REG_MAP_SET_BASE + 27
 #define COMM_REG_MAP_SET_28 				  COMM_REG_MAP_SET_BASE + 28
 #define COMM_REG_MAP_SET_29 				  COMM_REG_MAP_SET_BASE + 29
 #define COMM_REG_MAP_SET_30 				  COMM_REG_MAP_SET_BASE + 30
 #define COMM_REG_MAP_SET_31 				  COMM_REG_MAP_SET_BASE + 31
 #define COMM_REG_MAP_SET_32 				  COMM_REG_MAP_SET_BASE + 32
 #define COMM_REG_MAP_SET_33 				  COMM_REG_MAP_SET_BASE + 33
 #define COMM_REG_MAP_SET_34 				  COMM_REG_MAP_SET_BASE + 34
 #define COMM_REG_MAP_SET_35 				  COMM_REG_MAP_SET_BASE + 35
 #define COMM_REG_MAP_SET_36 				  COMM_REG_MAP_SET_BASE + 36
 #define COMM_REG_MAP_SET_37 				  COMM_REG_MAP_SET_BASE + 37
 #define COMM_REG_MAP_SET_38 				  COMM_REG_MAP_SET_BASE + 38
 #define COMM_REG_MAP_SET_39 				  COMM_REG_MAP_SET_BASE + 39
 #define COMM_REG_MAP_SET_40 				  COMM_REG_MAP_SET_BASE + 40
 #define COMM_REG_MAP_SET_41 				  COMM_REG_MAP_SET_BASE + 41
 #define COMM_REG_MAP_SET_42 				  COMM_REG_MAP_SET_BASE + 42
 #define COMM_REG_MAP_SET_43 				  COMM_REG_MAP_SET_BASE + 43
 #define COMM_REG_MAP_SET_44 				  COMM_REG_MAP_SET_BASE + 44
 #define COMM_REG_MAP_SET_45 				  COMM_REG_MAP_SET_BASE + 45
 #define COMM_REG_MAP_SET_46 				  COMM_REG_MAP_SET_BASE + 46
 #define COMM_REG_MAP_SET_47 				  COMM_REG_MAP_SET_BASE + 47
 
 #define COMM_REG_MAP_SET_BASE 				    	0X0100
 #define COMM_REGC_BASE 										0x8000
 #define COMM_REGC_CALIB_DATA_BASE 					0xE000
 #define COMM_REGC_WIRELESS_CMD          		0x7FE0  //无线模块指令透传
 #define COMM_REG_END 											0X016C
  //程序更新寄存器
 #define COMM_REGA_STATUS                      	 0xDF00      //更新程序状态更改及状态读取
// #define COMM_REGA_DATA_LEN                    	 0xDF01      //更新程序的数据帧数
// #define COMM_REGA_DATA_CRC                    	 0xDF02      //更新程序的效验码
// #define COMM_REGA_DATA_WIDTH                  	 0xDF03      //更新程序数据帧宽度
// #define COMM_REGA_DATA_CHECK                  	 0xDF04      //更新程序启动校验
 
 //内部寄存器
 #define COMM_REGC_SERIES_1                        0x8000  //序列号
 #define COMM_REGC_SERIES_2                        0x8001
 #define COMM_REGC_SERIES_3                        0x8002
 #define COMM_REGC_SERIES_4                        0x8003
 #define COMM_REGC_SERIES_5                        0x8004
 #define COMM_REGC_SERIES_6                        0x8005
 
 #define COMM_REGC_DAC1_ADJUST                    0x8101  // 第一点模拟输出校准
 #define COMM_REGC_DAC2_ADJUST                    0x8102  // 第二点模拟输出校准
 #define COMM_REGC_DAC3_ADJUST                    0x8103  // 第三点模拟输出校准
 #define COMM_REGC_DAC_ADJUST_OVER                0x8104  // 结束模拟输出校准
 #define COMM_REGC_AUTO_DOP                       0x8106  //校准数字电位器
 #define COMM_REGC_AUTO_OFFSETSC                  0x8107  // 校准零点(调整电位器模式)
 #define COMM_REGC_DP_DAC1_ADJUST                 0x8108  // 第一点模拟输出校准
 #define COMM_REGC_DP_DAC3_ADJUST                 0x8109  // 第三点模拟输出校准
 #define COMM_REGC_DP_DAC_ADJUST_OVER             0x810A  // 结束模拟输出校准
 #define COMM_REGC_DAC_TEST             					0x810B  // 测试模拟输出命令
 
 #define COMM_REGC_PASSWORD_H                     0x8200  //写入密码
 #define COMM_REGC_PASSWORD_L              	      0x8201

 #define COMM_REGC_CALIB_FAC                      0x820A  //校准数据压缩率
 #define COMM_REGC_CALIB_DEPTH                    0x820B  //校准数据帧数
 #define COMM_REGC_CALIB_WIDTH                    0x820C  //校准数据每帧长度

 #define COMM_REGC_PGA_SCALE                      0x8305 //PGA放大倍数
 #define COMM_REGC_BL_FLOW                        0x830E //双向传感器
 #define COMM_REGC_DOP_VALUE                      0x830F //数字电位器内码值
 #define COMM_REGC_DP_CODE                        0x8311 //压力传感器内码值
 #define COMM_REGC_DP_OFFSET                      0x8312 //压力传感器零点值（有符号数）默认为0
 #define COMM_REGC_DP_MIN_H					      0x8313 //压力最小输出（有符号数）
 #define COMM_REGC_DP_MIN_L					      0x8314
 #define COMM_REGC_DP_MAX_H					      0x8315 //压力最大输出（有符号数）
 #define COMM_REGC_DP_MAX_L					      0x8316
 #define COMM_REGC_TEMP_CAL					      0x8320 //温度校准
 #define COMM_REGC_TEMP_F_CAL					    0x8321

 #define COMM_REGC_SYS_MOD					      0x8400 //工作模式
 #define COMM_REGC_LPRUN_TIME					    0x8401 //低功耗模式响应时间
 #define COMM_REGC_SLEEP_TIME					    0x8402 //休眠模式响应时间
 #define COMM_REGC_SYS_DEFAULT					  0x8403 //全部参数初始化
 #define COMM_REGC_WAVE					  			  0x8500 //改变方波频率
 #define COMM_REGC_TIMAVG					  		  0x8501 //通讯采样时间
 #define COMM_REGC_SAMPLE_RATE					  0x8502 //adc采样速率
 #define COMM_REGC_SAMPLE_NUM					    0x8503 //adc采样数量
 #define COMM_REGC_MOVINGAVG_SIZE				  0x8504 //滑动滤波深度
 #define COMM_REGC_PH_MULT						  	0x8505 //滑动滤波深度
 #define COMM_REGC_ZERO_RUI_H					  	0x8510 //零点相关参数读取
 #define COMM_REGC_ZERO_RUI_L					  	0x8511 //零点相关参数读取
 #define COMM_REGC_ZERO_RUQ_H					  	0x8512 //零点相关参数读取
 #define COMM_REGC_ZERO_RUQ_L					  	0x8513 //零点相关参数读取
 #define COMM_REGC_ZERO_RDI_H					  	0x8514 //零点相关参数读取
 #define COMM_REGC_ZERO_RDI_L					  	0x8515 //零点相关参数读取
 #define COMM_REGC_ZERO_RDQ_H					  	0x8516 //零点相关参数读取
 #define COMM_REGC_ZERO_RDQ_L					  	0x8517 //零点相关参数读取 
 #define COMM_REGC_ZERO_DIR_H					  	0x8518 //零点相关参数读取
 #define COMM_REGC_ZERO_DIR_L					  	0x8519 //零点相关参数读取 

 #define COMM_REGC_TOF_A_H					  			0x8520 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_A_L					  			0x8521 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_B_H					  			0x8522 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_B_L					  			0x8523 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_C_H					  			0x8524 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_C_L					  			0x8525 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_D_H					  			0x8526 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_D_L					  			0x8527 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_E_H					  			0x8528 //流量计算系数相关参数读取
 #define COMM_REGC_TOF_E_L					  			0x8529 //流量计算系数相关参数读取
 
 #define COMM_REGC_POLY_A_H					  			0x8530 //流量计算系数相关参数读取
 #define COMM_REGC_POLY_A_L					  			0x8531 //流量计算系数相关参数读取
 #define COMM_REGC_POLY_B_H					  			0x8532 //流量计算系数相关参数读取
 #define COMM_REGC_POLY_B_L					  			0x8533 //流量计算系数相关参数读取
 #define COMM_REGC_POLY_C_H					  			0x8534 //流量计算系数相关参数读取
 #define COMM_REGC_POLY_C_L					  			0x8535 //流量计算系数相关参数读取
 #define COMM_REGC_POLY_D_H					  			0x8536 //流量计算系数相关参数读取
 #define COMM_REGC_POLY_D_L					  			0x8537 //流量计算系数相关参数读取
 
 #define COMM_REGC_CORR_FLOWRATE1_H					  			0x8540 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE1_L					  			0x8541 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE1_H					  			0x8542 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE1_L					  			0x8543 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE2_H		  						0x8544 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE2_L		  						0x8545 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE2_H		  						0x8546 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE2_L		  						0x8547 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE3_H					  			0x8548 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE3_L					  			0x8549 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE3_H					  			0x854A //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE3_L					  			0x854B //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE4_H						  		0x854C //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE4_L						  		0x854D //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE4_H						  		0x854E //流量修正系数相关参数读取 
 #define COMM_REGC_ERR_FLOWRATE4_L									0x854F //流量修正系数相关参数读取 
 #define COMM_REGC_CORR_FLOWRATE5_H						  		0x8550 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE5_L						  		0x8551 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE5_H						  		0x8552 //流量修正系数相关参数读取 
 #define COMM_REGC_ERR_FLOWRATE5_L									0x8553 //流量修正系数相关参数读取 
 #define COMM_REGC_CORR_FLOWRATE6_H					  			0x8554 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE6_L					  			0x8555 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE6_H					  			0x8556 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE6_L					  			0x8557 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE7_H		  						0x8558 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE7_L		  						0x8559 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE7_H		  						0x855A //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE7_L		  						0x855B //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE8_H					  			0x855C //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE8_L					  			0x855D //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE8_H					  			0x855E //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE8_L					  			0x855F //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE9_H						  		0x8560 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE9_L						  		0x8561 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE9_H						  		0x8562 //流量修正系数相关参数读取 
 #define COMM_REGC_ERR_FLOWRATE9_L									0x8563 //流量修正系数相关参数读取 
 #define COMM_REGC_CORR_FLOWRATE10_H						  	0x8564 //流量修正系数相关参数读取
 #define COMM_REGC_CORR_FLOWRATE10_L						  	0x8565 //流量修正系数相关参数读取
 #define COMM_REGC_ERR_FLOWRATE10_H						  		0x8566 //流量修正系数相关参数读取 
 #define COMM_REGC_ERR_FLOWRATE10_L									0x8567 //流量修正系数相关参数读取 
 
 #define COMM_REGC_FLAG_RU						  							0x8568 //原始数据系数相关参数读取
 #define COMM_REGC_FLAG_RD						  							0x8569 //原始数据系数相关参数读取
 #define COMM_REGC_FLAG_RH					  								0x856A //原始数据系数相关参数读取 
 #define COMM_REGC_FLAG_DIR														0x856B //原始数据系数相关参数读取 
 
 
  #define PASSWARD_LOCK_PARAMS(ADDRESS)    (((ADDRESS) == COMM_REG_INST_FLOW_MIN_H  	)   	|| \
                                          ((ADDRESS) == COMM_REG_INST_FLOW_MIN_L  	)   	|| \
                                          ((ADDRESS) == COMM_REG_INST_FLOW_MAX_H  	)   	|| \
																					((ADDRESS) == COMM_REG_INST_FLOW_MAX_L  	)   	|| \
                                          ((ADDRESS) == COMM_REG_ANALOG_OUT_MIN_H 	)   	|| \
																					((ADDRESS) == COMM_REG_ANALOG_OUT_MIN_L 	)   	|| \
																					((ADDRESS) == COMM_REG_ANALOG_OUT_MAX_H 	)   	|| \
																					((ADDRESS) == COMM_REG_ANALOG_OUT_MAX_L 	)   	|| \
                                          ((ADDRESS) == COMM_REG_GCF              	)   	|| \
																					((ADDRESS) == COMM_REG_RESP_TIME			)   	|| \
                                          ((ADDRESS) == COMM_REG_ZERO_CODE_A		)   	|| \
																					((ADDRESS) == COMM_REG_ZERO_CODE_C		)   	|| \
																					((ADDRESS) == COMM_REG_FLOW_CLEAR			))
 
  #define INSIDE_LOCK_PARAMS(ADDRESS)    ((((ADDRESS) >= COMM_REGC_SERIES_1)&&((ADDRESS) <= COMM_REGC_DP_DAC_ADJUST_OVER))			|| \
 										((ADDRESS) >= COMM_REGC_CALIB_FAC))

 typedef struct
 {
 	TypeLong inside_key;
 	TypeWord write_enable_key;
	__IO u16 write_key_time;
 } COMM_REG_CUL_HandleTypeDef;

 typedef struct
 {
   u16 reg_map[0x30];
 } COMM_REG_STO_HandleTypeDef;


void COMM_REG_regmap_default(COMM_REG_STO_HandleTypeDef *tmp_comm_reg_sto);
void COMM_REG_regmap_get(u8 addr, u16 *pdata, u8 size);
u8 COMM_REG_regmap_set(u8 addr, u16 *pdata, u8 size);
STAFeedback COMM_REG_addr_check(u16 addr);
STAFeedback COMM_REG_data_get(u16 addr, u16 *pdata, u8 size);
STAFeedback COMM_REG_data_set(u16 addr, u16 *pdata, u8 size);
void COMM_REG_write_key_reset(void);
u8 COMM_REG_init(void);









#endif

