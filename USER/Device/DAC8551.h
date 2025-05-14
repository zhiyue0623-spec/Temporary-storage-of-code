#ifndef __DAC8551_H__
#define __DAC8551_H__

#ifdef __cplusplus
extern "C" {
#endif
	
/* ENABLE_LED_DAC8551 define start -------------------------------------------------*/
#ifndef ENABLE_LED_DAC8551
#define ENABLE_LED_DAC8551      0
#endif
#if(ENABLE_LED_DAC8551)
/* ---------------------------------------------------------------------------------*/

#define  POT_MAX          65535
#define  POT_DEFAULT      32768

#define  NORMAL_OPERATE   0
#define  GND_1K           BIT16
#define  GND_100K         BIT17
#define  HIGH_Z          (BIT16 + BIT17)

#define SET_DAC8551()     HAL_GPIO_WritePin(DAC_LATCH_GPIO_Port, DAC_LATCH_pin, GPIO_PIN_SET)
#define CLR_DAC8551()     HAL_GPIO_WritePin(DAC_LATCH_GPIO_Port, DAC_LATCH_pin, GPIO_PIN_RESET)

#define SET_DAC_SCLK()    HAL_GPIO_WritePin(DAC_SPI_GPIO_Port, DAC_SCLK_Pin, GPIO_PIN_SET)
#define CLR_DAC_SCLK()    HAL_GPIO_WritePin(DAC_SPI_GPIO_Port, DAC_SCLK_Pin, GPIO_PIN_RESET)
  
#define SET_DAC_MOSI()    HAL_GPIO_WritePin(DAC_SPI_GPIO_Port, DAC_MOSI_Pin, GPIO_PIN_SET)
#define CLR_DAC_MOSI()    HAL_GPIO_WritePin(DAC_SPI_GPIO_Port, DAC_MOSI_Pin, GPIO_PIN_RESET)

void DACPinInit(void);
void WriteDAC8551(u8 outMode, u16 ucData);
void DAC8551LowPower(void);

 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_DAC8551 */

#ifdef __cplusplus
}
#endif

#endif /* __DAC8551_H__ */

