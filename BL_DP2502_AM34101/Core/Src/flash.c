
#include "flash.h"
#include "delay.h"

static uint32_t GetPage(uint32_t Addr)
{
  return (Addr - FLASH_BASE) / FLASH_PAGE_SIZE;
}

static void FLASH_unlock(void)
{
	WRITE_REG(FLASH->KEYR, FLASH_KEY1);
  WRITE_REG(FLASH->KEYR, FLASH_KEY2);
}

static void FLASH_lock(void)
{
	/* Set the LOCK Bit to lock the FLASH Registers access */
  SET_BIT(FLASH->CR, FLASH_CR_LOCK);
}

static FLASH_STATUS FLASH_status_get(void)
{
	u32 tmp_res = 0;
	tmp_res = READ_REG(FLASH->SR);
	if(READ_BIT(tmp_res, FLASH_SR_BSY1)) return FLASH_STATUS_BUSY;
	//else if(READ_BIT(tmp_res, FLASH_SR_RDERR)) return FLASH_STATUS_ERROR;
	else if(READ_BIT(tmp_res, FLASH_SR_OPTVERR)) return FLASH_STATUS_ERROR;
	else if(READ_BIT(tmp_res, FLASH_SR_SIZERR)) return FLASH_STATUS_ERROR;
	else if(READ_BIT(tmp_res, FLASH_SR_PGAERR)) return FLASH_STATUS_ERROR;
	else if(READ_BIT(tmp_res, FLASH_SR_WRPERR)) return FLASH_STATUS_ERROR;
	else return FLASH_STATUS_OK;	
}

static FLASH_STATUS FLASH_wait_done(u32 time_out)
{
	FLASH_STATUS tmp_res = FLASH_STATUS_OK;
	do
	{
		tmp_res = FLASH_status_get();
		if(tmp_res != FLASH_STATUS_BUSY) break;//非忙,无需等待了,直接退出.
		delay_ms(1);
		time_out--;
	 }while(time_out);
	 if(time_out == 0) tmp_res = FLASH_STATUS_TIMEOUT;//TIMEOUT
	 return tmp_res;	
}

static FLASH_STATUS FLASH_erase(u32 page_address)
{
	FLASH_STATUS tmp_res = FLASH_STATUS_OK;
  u32 tmp_page = GetPage(page_address);
  u32 tmp_reg;
  if(tmp_page > FLASH_PAGE_MAX){
    return FLASH_STATUS_ERROR;
  }
	tmp_res = FLASH_wait_done(2000);
	
	if(tmp_res == FLASH_STATUS_OK){
		/* Get configuration register, then clear page number */
    tmp_reg = (FLASH->CR & ~FLASH_CR_PNB);
   
    /* Set page number, Page Erase bit & Start bit */
    FLASH->CR = (tmp_reg | (FLASH_CR_STRT | (tmp_page <<  FLASH_CR_PNB_Pos) | FLASH_CR_PER));

		tmp_res = FLASH_wait_done(2000);
		
		if(tmp_res != FLASH_STATUS_BUSY){ 
			CLEAR_BIT(FLASH->CR, FLASH_CR_PER);
		}
	}
	
	return tmp_res;
}

static FLASH_STATUS FLASH_write(u32 address, u64 data)
{
	FLASH_STATUS tmp_res = FLASH_STATUS_OK;

	tmp_res = FLASH_wait_done(2000);
	
	if(tmp_res == FLASH_STATUS_OK){
		/* Set PG bit */
    SET_BIT(FLASH->CR, FLASH_CR_PG);
  
    /* Program first word */
    *(uint32_t *)address = (uint32_t)data;
  
    /* Barrier to ensure programming is performed in 2 steps, in right order
      (independently of compiler optimization behavior) */
    __ISB();
  
    /* Program second word */
    *(uint32_t *)(address + 4U) = (uint32_t)(data >> 32U);

		tmp_res = FLASH_wait_done(2000);
    CLEAR_BIT(FLASH->CR, FLASH_CR_PG);
	}
	
	return tmp_res;
}
static FLASH_STATUS FLASH_fast_write(u32 address, u32 data_address)
{
	FLASH_STATUS tmp_res = FLASH_STATUS_OK;
  u32 primask_bit;
  u32 index = 0;
	tmp_res = FLASH_wait_done(2000);
	
	if(tmp_res == FLASH_STATUS_OK){
		/* Set FSTPG bit */
    SET_BIT(FLASH->CR, FLASH_CR_FSTPG);

      /* Enter critical section: row programming should not be longer than 7 ms */
    primask_bit = __get_PRIMASK();
    __disable_irq();
  
    /* Fast Program : 64 words */
    while (index < 64U)
    {
      *(uint32_t *)address = *(uint32_t *)data_address;
      data_address += 4U;
      address += 4U;
      index++;
    }
  
    /* wait for BSY1 in order to be sure that flash operation is ended befoire
      allowing prefetch in flash. Timeout does not return status, as it will
      be anyway done later */
    while ((FLASH->SR & FLASH_SR_BSY1) != 0x00U)
    {
    }
  
    /* Exit critical section: restore previous priority mask */
    __set_PRIMASK(primask_bit);

		tmp_res = FLASH_wait_done(2000);
    CLEAR_BIT(FLASH->CR, FLASH_CR_FSTPG);
	}
	
	return tmp_res;
}
/* --------------------------- 用户代码 ------------------------------------*/

/**
	* @brief 	页擦除
  * @note  	擦除指定页的flash数据
  * @param 	页地址
	* @param 	超时时间(ms)
  * @retval 错误代码
  */
u8 FLASH_page_erase(u32 page_address, u32 time_out)
{
	
	FLASH_unlock();
	
	while(FLASH_erase(page_address) != FLASH_STATUS_OK)
	{
		time_out--;
		if(time_out == 0) 
			return 1;
	}		
  FLASH_lock();
	return 0;
}

/**
	* @brief 	写flash数据
  * @note  	在指定地址写数据，最多写一页
  * @param 	页地址
	* @param 	数组指针
	* @param 	数组大小
  * @retval 错误代码
  */
u8 FLASH_data_write(u32 start_address, u64 *pBuffer, u16 Size)
{
	u8 i;
	t32 tmp_data[2];
	FLASH_unlock();
	for(i = 0; i < Size; i++){
		*(u64*)tmp_data = *pBuffer;
		tmp_data[0].Word[W2H] = BigtoLittle16(tmp_data[0].Word[W2H]);
		tmp_data[0].Word[W2L] = BigtoLittle16(tmp_data[0].Word[W2L]);
    tmp_data[1].Word[W2H] = BigtoLittle16(tmp_data[1].Word[W2H]);
		tmp_data[1].Word[W2L] = BigtoLittle16(tmp_data[1].Word[W2L]);
		if (FLASH_write(start_address, *(u64*)tmp_data) == FLASH_STATUS_OK){
			start_address = start_address + 8;
			pBuffer++;
		}
		else return 1;
	}
	FLASH_lock();
	return 0;
}
/**
	* @brief 	写flash数据
  * @note  	在指定地址写数据，最多写一页
  * @param 	页地址
	* @param 	数组指针
	* @param 	数组大小
  * @retval 错误代码
  */
u8 FLASH_data_fast_write(u32 start_address, u64 *pBuffer, u16 Size)
{
	u32 i,j;
	t32 tmp_data[64];  
  if(Size % 64)
    return 0;
  Size = Size >> 6;
	FLASH_unlock();
  for(j = 0; j < Size; j++){
    for(i = 0; i < 64; i++){
      tmp_data[i].Long = *(u32*)pBuffer;
      tmp_data[i].Word[W2H] = BigtoLittle16(tmp_data[i].Word[W2H]);
      tmp_data[i].Word[W2L] = BigtoLittle16(tmp_data[i].Word[W2L]);
    }
      if (FLASH_write(start_address, (u32)tmp_data) == FLASH_STATUS_OK){
        start_address = start_address + (64*4);
        pBuffer+=64;
      }
      else return 1;
	}
	FLASH_lock();
	return 0;
}


