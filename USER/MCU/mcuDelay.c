/****************************************************************************
** mcuSystemClock.c
**
** Copyright (c) Siargo Ltd. 2025
** All Rights Reserved.
**
** BY FY/LYY
**
** 定时器设置
** Note: 
** 文件历史
** 2025-03-18 冯勇创建
*****************************************************************************/

#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuDelay.h"

static uint32_t fac_us=0;							//us?óê±±?3?êy
/* Function ------------------------------------------------------------------*/
/**
  * @brief  延时初始化，打开systick时钟
  * @param  
  * @retval none
  */
void delay_init(uint32_t sysfreq)
{
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
	fac_us = sysfreq;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以us为基准单位
  * @param  
  * @retval none
  */
void delay_us(u16 us)
{		
	uint32_t ticks;
	uint32_t told,tnow,tcnt = 0;
	uint32_t reload = SysTick->LOAD;		  //LOADμ??μ	 
	
	ticks= us*fac_us; 						        //Dèòaμ??ú??êy 
	told=SysTick->VAL;        				    //????è?ê±μ???êy?÷?μ
	
	while(1) {
		tnow = SysTick->VAL;
		
		if(tnow!=told) {	    
			if(tnow<told) tcnt+=told-tnow;	  //?aà?×￠òaò???SYSTICKê?ò???μY??μ???êy?÷?í?éò?á?.
			else   				tcnt+=reload-tnow+told;	    
			told = tnow;
			if(tcnt>=ticks) break;			      //ê±??3?1y/μèóúòa?ó3ùμ?ê±??,?òí?3?.
		}  
	}
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  定时以us为基准单位
  * @param  
  * @retval none
  */
void delay_ms(u16 ms)
{
  u16 i;
	for(i=0;i<ms;i++) {
		delay_us(1000);
	}
}
