#include "../User/Main/HeaderFileList.h"
#include "../User/MCU/mcuDelay.h"

static uint32_t fac_us=0;							//us延时倍乘数

/**
	* @brief 	delay函数初始化程序
  * @note  	如果需要使用此delay函数则需要先初始化
  * @param 	系统时钟（单位M）
  * @retval 无
  */
void udelay_init(uint32_t sysfreq)
{
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
	fac_us = sysfreq;
}


void udelay_us(uint32_t nus)
{		
	uint32_t ticks;
	uint32_t told,tnow,tcnt=0;
	uint32_t reload=SysTick->LOAD;				//LOAD的值	    	 
	ticks=nus*fac_us; 						//需要的节拍数 
	told=SysTick->VAL;        				//刚进入时的计数器值
	while(1) {
		tnow=SysTick->VAL;	
		if(tnow!=told) {	    
			if(tnow<told)
				tcnt+=told-tnow;	//这里注意一下SYSTICK是一个递减的计数器就可以了.
			else 
				tcnt+=reload-tnow+told;	    
			told=tnow;
			if(tcnt>=ticks)
				break;			//时间超过/等于要延迟的时间,则退出.
		}  
	}
}

void udelay_ms(uint16_t nms)
{
	uint32_t i;
	for(i=0;i<nms;i++) 
		udelay_us(1000);
}





