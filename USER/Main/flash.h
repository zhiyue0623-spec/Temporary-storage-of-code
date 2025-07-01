#ifndef __FLASH_H__
#define __FLASH_H__


//#define FLASH_SIZE_DATA_REGISTER        FLASHSIZE_BASE

//#define FLASH_SIZE                      (((*((uint32_t *)FLASH_SIZE_DATA_REGISTER)) & (0x00FFU)) << 10U)

//#define FLASH_PAGE_SIZE                 0x00000800U    /*!< FLASH Page Size, 2 KBytes */
#define FLASH_PAGE_MAX           (FLASH_SIZE / FLASH_PAGE_SIZE)

#define FLASH_END                 (FLASH_BASE + FLASH_SIZE - 1)    /*!< FLASH end address in the alias region */


#define FLASH_PEKEY1               ((uint32_t)0x89ABCDEFU) /*!< Flash program erase key1 */
#define FLASH_PEKEY2               ((uint32_t)0x02030405U) /*!< Flash program erase key: used with FLASH_PEKEY2*/

#define FLASH_PRGKEY1              ((uint32_t)0x8C9DAEBFU) /*!< Flash program memory key1 */
#define FLASH_PRGKEY2              ((uint32_t)0x13141516U) /*!< Flash program memory key2: used with FLASH_PRGKEY2*/

#define FLASH_KEY1                      0x45670123U   /*!< Flash key1 */
#define FLASH_KEY2                      0xCDEF89ABU   /*!< Flash key2: used with FLASH_KEY1
                                                           to unlock the FLASH registers access */
#define FLASH_OPTKEY1                   0x08192A3BU   /*!< Flash option byte key1 */
#define FLASH_OPTKEY2                   0x4C5D6E7FU   /*!< Flash option byte key2: used with FLASH_OPTKEY1
                                                           to allow option bytes operations */
 
#define STO_DATA_PAGE 				1
#define STO_DATA_BUFF_SIZE 		(STO_DATA_PAGE*FLASH_PAGE_SIZE)
#define STO_DATA_END 					0x08020000
#define STO_DATA_PAGE_ADDR 		(STO_DATA_END - STO_DATA_BUFF_SIZE)

#define BL_DATA_PAGE 				8
#define BL_DATA_SIZE 				(BL_DATA_PAGE*FLASH_PAGE_SIZE)
#define BL_DATA_END 				(BL_DATA_PAGE_ADDR + BL_DATA_SIZE)
#define BL_DATA_PAGE_ADDR 	FLASH_BASE

#define APP_DATA_PAGE 			(FLASH_PAGE_MAX - BL_DATA_PAGE - STO_DATA_PAGE)
#define APP_DATA_SIZE 			(APP_DATA_PAGE*FLASH_PAGE_SIZE)
#define APP_DATA_END 				(APP_DATA_PAGE_ADDR + BL_DATA_SIZE)
#define APP_DATA_PAGE_ADDR 	BL_DATA_END

#define STORE_DATA_PAGE_ADDR (STO_DATA_PAGE_ADDR)



typedef enum FLASH_STATUS
{
	FLASH_STATUS_OK = 0,
	FLASH_STATUS_BUSY,
	FLASH_STATUS_ERROR,
	FLASH_STATUS_TIMEOUT,
}FLASH_STATUS;	

u8 FLASH_page_erase(u32 page_address, u32 time_out);
u8 FLASH_data_write(u32 start_address, u64 *pBuffer, u16 Size);
u8 FLASH_data_fast_write(u32 start_address, u64 *pBuffer, u16 Size);

#endif

