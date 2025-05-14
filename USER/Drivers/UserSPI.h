/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __UserSPI_h__
#define __UserSPI_h__
#ifdef __cplusplus
 extern "C" {
#endif

/* ----------------------------------------------------------------------------------------------------*/


/* º¯ÊýÉùÃ÷ ----------------------------------------------------------------*/ 
void SPIDelay(void);
void SPIInit(u32 Polarity,u32 Phase);
void SPI1_GPIO_Init(void);
void EnableSPI(u8 mode);
void DisableSPI(void);
void SPIWriteData(u8 wData);
u8 SPIReadData(void);
u8 SPIWriteReadData(u8 wData);
void SPIWriteMultiData(u8 *wData, u8 size);
void SPIReadMultiData(u8 *WData, u8 *rData, u8 size);
/*--------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif
