#include "bootloader.h"
#include "flash.h"
#include "crc.h"

u16 app_depth = 0;
u16 app_crc = 0;
u16 app_check = 0;
APP_FLASH_HandleTypeDef app;

/* --------------------------- 驱动代码 ------------------------------------*/
#ifdef __CC_ARM
__asm void MSR_MSP(u32 addr) 
{
    MSR MSP, r0  //set Main Stack value
    BX r14
}
#elif defined(__GNUC__)||defined(__clang__)
void MSR_MSP(u32 addr)
{
  __ASM volatile("MSR MSP, r0"); 			//set Main Stack value
  __ASM volatile("BX r14");
}
#endif

/* --------------------------- 用户代码 ------------------------------------*/
void APP_depth_get(u16 *pdata)
{
	*pdata = app_depth;
}
u8 APP_depth_set(u16 *pdata)
{
	if(*pdata > APP_DATA_DEPTH)
		return 1;
	app_depth = *pdata;
	return 0;
}
void APP_width_get(u16 *pdata)
{
	*pdata = APP_DATA_WIDTH;
}
void APP_data_get(u16 addr, u16 *pdata, u8 size)
{
	u32 i;
	u32 tmp_addr_start = addr * APP_DATA_WIDTH;
	for(i = 0; i < size; i++){
		*pdata = *(u16 *)(APP_DATA_PAGE_ADDR + tmp_addr_start);
		pdata++;
		tmp_addr_start += 2;
	}
}
u8 APP_data_set(u16 addr, u16 *pdata, u8 size)
{
	u32 tmp_size = (size>>2);
	if((size<<1) != APP_DATA_WIDTH)
		return 1;
	u64 *p = (u64*)pdata;
	u32 tmp_addr_start = (addr * APP_DATA_WIDTH) + APP_DATA_PAGE_ADDR;
	
	if((tmp_addr_start % FLASH_PAGE_SIZE) == 0){
		if(FLASH_page_erase(tmp_addr_start, 10)){
			return 1;
		}
	}
	if(FLASH_data_write(tmp_addr_start, p, tmp_size))
		return 1;
	return 0;
}

void APP_crc_get(u16 *pdata)
{
	*pdata = app_crc;
}
u8 APP_crc_set(u16 *pdata)
{
	app_crc = *pdata;
	return 0;
}
void APP_status_get(u16 *pdata)
{
	t16 tmp_data;
	tmp_data.Byte[B2H] = 'B';
	tmp_data.Byte[B2L] = 'L';
	*pdata = tmp_data.Word;
}
u8 APP_check_set(u16 *pdata)
{
	app_check = *pdata;
	return 0;
}
void APP_check_get(u16 *pdata)
{
	*pdata = app_check;
}
void APP_data_crc_get(u16 *pdata)
{
	u8 *p;
	u8 *tempH,*tempL;
	p = (u8*)APP_DATA_PAGE_ADDR;
	
	*pdata = APP_CRC16(p, app_depth * APP_DATA_WIDTH);
//	*tempH = *pdata >>8;
//	*tempL = *pdata ;
//	*pdata = (*tempL<<8) + *tempH;
}
u8 APP_jump_flag_get(void)
{ 
	app.modbus_addr = *(u16*)(STORE_DATA_PAGE_ADDR);                                                                                                                                            
	//app.modbus_bps = *(u32*)(STORE_DATA_PAGE_ADDR + 4);
  app.status = *(u32*)(STORE_DATA_PAGE_ADDR + 8);
	if(app.status == APP_JUMP_FLAG||app.status == APP_JUMP_FLAG_NULL){
		return 1;
	}
  else if(app.status == APP_JUMP_FLAG + 0x11111111){
		return 0;
	}
  else{
    app.modbus_addr = 0x02;
    app.modbus_bps = 9600;
    return 1;
  }
}
void jump_to_app(uint32_t app_addr)
{
  uint32_t reset_addr = 0;
  APP_FUNC jump2app;
  
	__disable_irq();
	/* 关闭滴答定时器，复位到默认值 */
	SysTick->CTRL = 0;
	SysTick->LOAD = 0;
	SysTick->VAL = 0;
	/* 关闭所有中断，清除所有中断挂起标志 */
	for (int i = 0; i < 8; i++)
	{
		NVIC->ICER[i]=0xFFFFFFFF;
		NVIC->ICPR[i]=0xFFFFFFFF;
	}
	
  /* 跳转之前关闭相应的中断 */  
//  LL_DMA_DisableChannel(MODBUS_DMA, MODBUS_DMA_CHANNEL);
//  NVIC_DisableIRQ(SysTick_IRQn);
//  NVIC_DisableIRQ(DMA1_Channel1_IRQn);  
//  NVIC_DisableIRQ(USART1_IRQn);
  /* 栈顶地址是否合法(这里sram大小为32k) */
  if(((*(uint32_t *)app_addr)&0x2FFFE000) == 0x20000000)
  {
      /* 获取复位地址 */
      reset_addr = *(uint32_t *)(app_addr+4);
      jump2app = ( APP_FUNC )reset_addr;
			//HAL_DeInit();   
      /* 设置栈指针 */
			SCB->VTOR = app_addr;
      MSR_MSP(*(uint32_t *)app_addr);
      jump2app();
  }
  else
  {
      
  }
}





