/****************************************************************************
** sys.h
**
** Copyright (c) Siargo Ltd. 2020
** All Rights Reserved.
**
** BY HYY
**
** sys.c的宏定义和声明
**
**
** 文件历史
** 2020-12-14 韩堉元创建
*****************************************************************************/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __sys_H
#define __sys_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "GlobeTypeDef.h"

/* 宏定义 ----------------------------------------------------------------*/ 
#define SYS_SERIRS_SIZE 12
#define SYS_VERSION	  0X0100

#define SYS_BASE_TIM	  		  hlptim1
#define SYS_BASE_TIM_RCC	    32768
#define SYS_BASE_TIM_PERIOD	  1
#define SYS_BASE_TIM_TIMEOUT	4096

#define SYS_BASE_TIME         (SYS_BASE_TIM_TIMEOUT * 1000 / (SYS_BASE_TIM_RCC / (SYS_BASE_TIM_PERIOD)))

#define SYS_BASE_TIM_START()	  HAL_LPTIM_TimeOut_Start_IT(&SYS_BASE_TIM, SYS_BASE_TIM_PERIOD, SYS_BASE_TIM_TIMEOUT)
#define SYS_BASE_TIM_STOP()	  HAL_LPTIM_TimeOut_Stop_IT(&SYS_BASE_TIM)

typedef enum SYS_MOD
{
	SYS_MOD_RUN = 0,
	SYS_MOD_LPRUN,
	SYS_MOD_SLEEP,
}SYS_MOD;

//#define SYS_MOD_RUN		0
//#define SYS_MOD_LPRUN	1
//#define SYS_MOD_SLEEP	2

#define SYS_TIM_SLEEP_COUNT_1S      					(1000/SYS_BASE_TIME          )
#define SYS_TIM_SLEEP_COUNT_10S      					(SYS_TIM_SLEEP_COUNT_1S*10   )
#define SYS_TIM_SLEEP_COUNT_30S      					(SYS_TIM_SLEEP_COUNT_1S*30   )
#define SYS_TIM_SLEEP_COUNT_60S      					(SYS_TIM_SLEEP_COUNT_1S*60   )
#define SYS_TIM_SLEEP_COUNT_5MIN      				(SYS_TIM_SLEEP_COUNT_60S*5   )
#define SYS_TIM_SLEEP_COUNT_1H      					(SYS_TIM_SLEEP_COUNT_5MIN*12 )
#define SYS_TIM_SLEEP_COUNT_6H      					(SYS_TIM_SLEEP_COUNT_1H*6    )


#define SYS_MODBUS_WAIT_SLEEP_COUNT      			 SYS_TIM_SLEEP_COUNT_30S
#define SYS_FLOW_WAIT_SLEEP_COUNT              SYS_TIM_SLEEP_COUNT_5MIN
#define SYS_WAKEUP_WAIT_SLEEP_COUNT            SYS_TIM_SLEEP_COUNT_30S

#define SYS_TIM_COUNT_START      					0
#define SYS_TIM_COUNT_HEAT_OPEN  					SYS_TIM_COUNT_START
#define SYS_TIM_COUNT_SENSOR_SAMP_START 	(SYS_TIM_COUNT_HEAT_OPEN + 1        )
#define SYS_TIM_COUNT_ALARM 							(SYS_TIM_COUNT_SENSOR_SAMP_START + 2)
#define SYS_TIM_COUNT_WAKEUP 							(SYS_TIM_COUNT_ALARM + 1)
#define SYS_TIM_COUNT_MAX 								(SYS_TIM_COUNT_WAKEUP + 1           )

#define SYS_RUN_TIME 											(SYS_TIM_COUNT_MAX*SYS_BASE_TIME)
/* 变量声明 ----------------------------------------------------------------*/ 
typedef struct
{  
  u8 heat:1;                   
	u8 sensor_samp:1;            
	u8 modbus:1;                         
	u8 alarm:1;
	u8 wakeup:1;
	u8 sleep:1;
	u8 mode_switch:1;
	u8 :1;                                                
} __SYS_FLAG_BIT_TypeDef;

typedef union
{  
  u8 all;                   
	__SYS_FLAG_BIT_TypeDef bit;                                                
} __SYS_FLAG_TypeDef;

typedef struct
{
	__SYS_FLAG_TypeDef flag;
	SYS_MOD mode;
	u16 base_tim_count;
	u32 sleep_tim_count;
} SYS_CUL_HandleTypeDef;
typedef struct
{
	u8 serirs[SYS_SERIRS_SIZE];
	u16 lprun_response_time;
	u16 sleep_response_time;
} SYS_STO_HandleTypeDef;

extern SYS_CUL_HandleTypeDef sys_cul;
/* 函数声明 ----------------------------------------------------------------*/ 
//u8 SYS_serirs_set(u8 addr, u16 *pdata, u8 size);
//void SYS_serirs_get(u8 addr, u16 *pdata, u8 size);
//u8 SYS_lprun_response_time_set(u16 *pdata);
//void SYS_lprun_response_time_get(u16 *pdata);
//u8 SYS_sleep_response_time_set(u16 *pdata);
//void SYS_sleep_response_time_get(u16 *pdata);
//u8 SYS_mode_set(u16 *pdata);
//void SYS_mode_get(u16 *pdata);
u8 SYS_init(void);
//u8 SYS_work_start(void);
void SYS_polling(void);
//void SYS_BASE_TIM_Callback(void);

#ifdef __cplusplus
}
#endif
#endif /*__ sys_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ Copyright (c) Siargo Ltd. 2020 *****END OF FILE****/
