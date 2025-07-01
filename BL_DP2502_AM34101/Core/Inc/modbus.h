/****************************************************************************
** modbus.h
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** modbus.c的宏定义和声明
**
**
** 文件历史
** 2020-12-11 韩堉元创建
*****************************************************************************/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __modbus_H
#define __modbus_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "GlobeTypeDef.h"

/* 宏定义 ----------------------------------------------------------------*/ 
//#define MODBUS_UART 				LPUART1
#define MODBUS_UART 				      USART3
#define MODBUS_DMA 				        DMA1
#define MODBUS_DMA_CHANNEL 				LL_DMA_CHANNEL_1
#define MODBUS_RX_BUF_SIZE	256
#define MODBUS_TIMEOUT 			1000

#define MODBUS_TXEN_GPIO_Port 		GPIOA
#define MODBUS_TXEN_Pin           LL_GPIO_PIN_3
 
#define MODBUS_MIN_SIZE					8
#define MODBUS_BOARDCASE_ADDR		0
#define MODBUS_DATA_NULL				0X0000

#define MODBUS_READ 				0X03
#define MODBUS_WRITE_ONE  	0X06
#define MODBUS_WRITE_MORE 	0X10

#define MODBUS_RECV_IT_ENABLE()  						LL_USART_EnableIT_IDLE(MODBUS_UART)//开启IDLE中断

#define MODBUS_CRC16(pDATA, SIZE)           MODBUS_crc16(pDATA, SIZE)
   						
//#define MODBUS_RECV_DISABLE()   						HAL_UART_DMAStop(&MODBUS_UART)
//#define MODBUS_RECV_ENABLE(pDATA)           HAL_UART_Receive_DMA(&MODBUS_UART, pDATA, MODBUS_RX_BUF_SIZE)

//#define MODBUS_DATA_SEND(pDATA, SIZE)                                       																			\
//														do {                									 																			\
//																	HAL_GPIO_WritePin(RS485_DEN_GPIO_Port, RS485_DEN_Pin, GPIO_PIN_SET);  \
//																	HAL_GPIO_WritePin(RS485_REN_GPIO_Port, RS485_REN_Pin, GPIO_PIN_SET);  \
//																	HAL_UART_Transmit(&MODBUS_UART, pDATA, SIZE, MODBUS_TIMEOUT);         \
//																	HAL_GPIO_WritePin(RS485_DEN_GPIO_Port, RS485_DEN_Pin, GPIO_PIN_RESET);  \
//															    HAL_GPIO_WritePin(RS485_REN_GPIO_Port, RS485_REN_Pin, GPIO_PIN_RESET);  \
//                               } while(0)

#define MODBUS_WIRTE_KEY				0XAA55
#define MODBUS_INSID_PASSWARD		0X53494152
#define MODBUS_INSID_WIRTE_KEY	0X41413535
															 
#define MB_REG_SERIES_1 										0X0030
#define MB_REG_SERIES_2 										0X0031
#define MB_REG_SERIES_3 										0X0032
#define MB_REG_SERIES_4 										0X0033
#define MB_REG_SERIES_5 										0X0034
#define MB_REG_SERIES_6 										0X0035
#define MB_REG_ALM_INFO_1                   0X0036
#define MB_REG_ALM_INFO_2                   0X0037
#define MB_REG_ALM_INFO_3                   0X0038
#define MB_REG_ALM_INFO_4                   0X0039
#define MB_REG_INST_FLOW_H                  0X003A
#define MB_REG_INST_FLOW_L                  0X003B
#define MB_REG_ACC_FLOW_INT_H               0X003C
#define MB_REG_ACC_FLOW_INT_L               0X003D
#define MB_REG_ACC_FLOW_DEC                 0X003E
#define MB_REG_TA                           0X003F
#define MB_REG_GAS                          0X0040
#define MB_REG_EH                           0X0041
#define MB_REG_MH                           0X0042
#define MB_REG_CONC                         0X0043
#define MB_REG_BAT_CAP_1										0X0048              
#define MB_REG_BAT_VOL_1                    0X0049
#define MB_REG_BAT_USED_DAY_1               0X004A
#define MB_REG_BAT_REMAIN_DAY_1             0X004B
#define MB_REG_BAT_CAP_2                    0X004C
#define MB_REG_BAT_VOL_2                    0X004D
#define MB_REG_BAT_USED_DAY_2               0X004E
#define MB_REG_BAT_REMAIN_DAY_2             0X004F
#define MB_REG_TIME_USED_MIN                0X0050
#define MB_REG_TIME_USED_HOUR               0X0051
#define MB_REG_RTRCD                        0X0052
#define MB_REG_SPO2                         0X0053
#define MB_REG_PR                           0X0054

#define MB_REG_VERSION                      0x007F

#define MB_REG_COMM_PROT										0X0080               
#define MB_REG_COMM_ADDR                    0X0081
#define MB_REG_COMM_BPS                     0X0082
#define MB_REG_INST_FLOW_MIN_H              0X0083
#define MB_REG_INST_FLOW_MIN_L              0X0084
#define MB_REG_INST_FLOW_MAX_H              0X0085
#define MB_REG_INST_FLOW_MAX_L              0X0086
#define MB_REG_ANALOG_OUT_MIN_H             0X0087
#define MB_REG_ANALOG_OUT_MIN_L             0X0088
#define MB_REG_ANALOG_OUT_MAX_H             0X0089
#define MB_REG_ANALOG_OUT_MAX_L             0X008A
#define MB_REG_GCF                          0X008B
#define MB_REG_FLITER_DEPTH                 0X008C
#define MB_REG_RESP_TIME                    0X008D
#define MB_REG_ZERO_CODE_A                  0X008E
#define MB_REG_ZERO_CODE_C                  0X008F
#define MB_REG_FLOW_UNIT                    0X0090
#define MB_REG_ALM_ACC_FLOW_MAX_H						0X0096
#define MB_REG_ALM_ACC_FLOW_MAX_L           0X0097
#define MB_REG_ALM_INST_FLOW_MAX_H          0X0098
#define MB_REG_ALM_INST_FLOW_MAX_L          0X0099
#define MB_REG_ALM_INST_FLOW_MIN_H          0X009A
#define MB_REG_ALM_INST_FLOW_MIN_L          0X009B
#define MB_REG_ALM_MOD_SET                  0X009C
#define MB_REG_TIMED_REG_ADDR								0X00A6          
#define MB_REG_TIMED_REG_LEN                0X00A7
#define MB_REG_TIMED_TIME                   0X00A8
#define MB_REG_LORA_ADDR										0X00AA               
#define MB_REG_LORA_NET_ID                  0X00AB
#define MB_REG_LORA_CHANNL                  0X00AC
#define MB_REG_LORA_MODE                    0X00AD
#define MB_REG_PASSWORD_H                   0X00AE
#define MB_REG_PASSWORD_L                   0X00AF
	
#define MB_REG_CALIB_ZERO_CODE							0X00F0
#define MB_REG_CALIB_ZERO_PUSH              0X00F1
#define MB_REG_FLOW_CLEAR                   0X00F2
#define MB_REG_DEFAULT_RST                  0X00F3
#define MB_REG_BOTTOM_FLOW_RST              0X00F4
#define MB_REG_SWITCH_CTRL                  0X00F5
#define MB_REG_WRITE_ENABLE									0X00FF


/*二次修正寄存器*/
#define  MB_REG_DCOEF_NUM             0x130
#define  MB_REG_DCOEF_NODE1          (MB_REG_DCOEF_NUM+1) 
#define  MB_REG_DCOEF_VALUE1         (MB_REG_DCOEF_NODE1+2) 
#define  MB_REG_DCOEF_NODE2          (MB_REG_DCOEF_VALUE1+1)
#define  MB_REG_DCOEF_VALUE2         (MB_REG_DCOEF_NODE2+2) 
#define  MB_REG_DCOEF_NODE3          (MB_REG_DCOEF_VALUE2+1)
#define  MB_REG_DCOEF_VALUE3         (MB_REG_DCOEF_NODE3+2) 
#define  MB_REG_DCOEF_NODE4          (MB_REG_DCOEF_VALUE3+1)
#define  MB_REG_DCOEF_VALUE4         (MB_REG_DCOEF_NODE4+2) 
#define  MB_REG_DCOEF_NODE5          (MB_REG_DCOEF_VALUE4+1)
#define  MB_REG_DCOEF_VALUE5         (MB_REG_DCOEF_NODE5+2) 
#define  MB_REG_DCOEF_NODE6          (MB_REG_DCOEF_VALUE5+1)
#define  MB_REG_DCOEF_VALUE6         (MB_REG_DCOEF_NODE6+2) 
#define  MB_REG_DCOEF_NODE7          (MB_REG_DCOEF_VALUE6+1)
#define  MB_REG_DCOEF_VALUE7         (MB_REG_DCOEF_NODE7+2) 
#define  MB_REG_DCOEF_NODE8          (MB_REG_DCOEF_VALUE7+1)
#define  MB_REG_DCOEF_VALUE8         (MB_REG_DCOEF_NODE8+2) 
#define  MB_REG_DCOEF_NODE9          (MB_REG_DCOEF_VALUE8+1)
#define  MB_REG_DCOEF_VALUE9         (MB_REG_DCOEF_NODE9+2) 
#define  MB_REG_DCOEF_NODE10         (MB_REG_DCOEF_VALUE9+1)
#define  MB_REG_DCOEF_VALUE10        (MB_REG_DCOEF_NODE10+2) 
#define  MB_REG_DCOEF_NODE11         (MB_REG_DCOEF_VALUE10+1)
#define  MB_REG_DCOEF_VALUE11        (MB_REG_DCOEF_NODE11+2)
#define  MB_REG_DCOEF_NODE12         (MB_REG_DCOEF_VALUE11+1)
#define  MB_REG_DCOEF_VALUE12        (MB_REG_DCOEF_NODE12+2) 
#define  MB_REG_DCOEF_NODE13         (MB_REG_DCOEF_VALUE12+1)
#define  MB_REG_DCOEF_VALUE13        (MB_REG_DCOEF_NODE13+2) 
#define  MB_REG_DCOEF_NODE14         (MB_REG_DCOEF_VALUE13+1)
#define  MB_REG_DCOEF_VALUE14        (MB_REG_DCOEF_NODE14+2) 
#define  MB_REG_DCOEF_NODE15         (MB_REG_DCOEF_VALUE14+1)
#define  MB_REG_DCOEF_VALUE15        (MB_REG_DCOEF_NODE15+2) 
#define  MB_REG_DCOEF_NODE16         (MB_REG_DCOEF_VALUE15+1)
#define  MB_REG_DCOEF_VALUE16        (MB_REG_DCOEF_NODE16+2) 
#define  MB_REG_DCOEF_NODE17         (MB_REG_DCOEF_VALUE16+1)
#define  MB_REG_DCOEF_VALUE17        (MB_REG_DCOEF_NODE17+2) 
#define  MB_REG_DCOEF_NODE18         (MB_REG_DCOEF_VALUE17+1)
#define  MB_REG_DCOEF_VALUE18        (MB_REG_DCOEF_NODE18+2) 
#define  MB_REG_DCOEF_NODE19         (MB_REG_DCOEF_VALUE18+1)
#define  MB_REG_DCOEF_VALUE19        (MB_REG_DCOEF_NODE19+2) 
#define  MB_REG_DCOEF_NODE20         (MB_REG_DCOEF_VALUE19+1)
#define  MB_REG_DCOEF_VALUE20        (MB_REG_DCOEF_NODE20+2) 
#define  MB_REG_DEFINE_MAX           (MB_REG_DCOEF_VALUE20+1)


#define MB_REG_MAP_BASE 				  		0X0000
#define MB_REG_READ_ONLY_BASE 				MB_REG_SERIES_1
#define MB_REG_READ_WRITE_BASE 				MB_REG_COMM_PROT
#define MB_REG_WRITE_ONLY_BASE 				MB_REG_CALIB_ZERO_CODE
#define MB_REG_MAP_SET_BASE 				  0X0100
#define MB_REG_DCOEF_BASE 						0X0130
#define MB_REG_END 										0X016C
#define MB_REGC_BASE 									0x8000
#define MB_REGC_CALIB_DATA_BASE 			0xE000

//程序更新寄存器
#define MB_REGA_STATUS                      	 0xDF00      //更新程序状态更改及状态读取
#define MB_REGA_DATA_LEN                    	 0xDF01      //更新程序的数据帧数
#define MB_REGA_DATA_CRC                    	 0xDF02      //更新程序的效验码 
#define MB_REGA_DATA_WIDTH                  	 0xDF03      //更新程序数据帧宽度
#define MB_REGA_DATA_CHECK                  	 0xDF04      //更新程序启动校验
#define MB_REGA_DATA_WRITE                  	 0xF000      //更新程序寄存器

#define PASSWARD_LOCK_PARAMS(ADDRESS)   (0)
																				 
#define INSIDE_LOCK_PARAMS(ADDRESS)    (0)
																				 
#define MODBUS_UART_BPS_INDEX_4800			0
#define MODBUS_UART_BPS_INDEX_9600			1
#define MODBUS_UART_BPS_INDEX_19200			2
#define MODBUS_UART_BPS_INDEX_38400			3
#define MODBUS_UART_BPS_INDEX_57600			4
#define MODBUS_UART_BPS_INDEX_115200		5

/* 变量声明 ----------------------------------------------------------------*/ 
typedef struct
{
	vt32 inside_key;
	vt16 write_enable_key;
	u8 rx_buf[MODBUS_RX_BUF_SIZE];
	u8 rx_data_len;
} MODBUS_CUL_HandleTypeDef;
typedef struct
{
	u8 addr;
	u8 bps;
} MODBUS_STO_HandleTypeDef;

/* 函数声明 ----------------------------------------------------------------*/ 
u8 MODBUS_init(void);
void MODBUS_UART_PeriodElapsedCallback(void);
void MODBUS_lp_enter(void);
void MODBUS_lp_exit(void);
void MODBUS_done(void);
void MODBUS_UART_ErrorCallback(void);
u16 MODBUS_crc16(uint8_t pBuffer[], uint32_t BufferLength);


#ifdef __cplusplus
}
#endif
#endif /*__ modbus_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ Copyright (c) Siargo Ltd. 2020 *****END OF FILE****/
