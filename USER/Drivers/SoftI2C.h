#ifndef __SoftI2C_h__
#define __SoftI2C_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_AD5420 define start -------------------------------------------------*/
#ifndef ENABLE_USE_SOFTI2C
#define ENABLE_USE_SOFTI2C      1
#endif

#if(ENABLE_USE_SOFTI2C)
/* --------------------------------------------------------------------------------*/

//IIC¶Ë¿Ú¶¨Òå
#ifndef HIGH
#define HIGH   1                                                                // HIGH
#define LOW    0                                                                // LOW
#endif

#ifndef WR
#define WR     0                                                                // WRITE
#define RD     1                                                                // READ
#endif

#define I2C_Delay()      __NOP();

//#define I2C_Delay()    delay_us(1)

//void I2C_Delay(void);
void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Ack(void);
void I2C_NoAck(void);
u8 I2C_TestAck(void);
u8 I2C_Write(u8 writeData);
u8 I2C_Read(void);
u8 I2C_Unlock(void);

u8 I2CReadByteAddrData(u8 address, u8 *wrtData, u32 dataLenth, u8 DevAddress);
u8 I2CReadTwoByteAddrData(u16 address, u8 *wrtData, u32 dataLenth, u8 DevAddress);
u8 I2CWriteTwoByteAddrData(u16 address, u8 *wrtData, u32 dataLenth, u8 DevAddress);
u8 I2CWriteByteAddrData(u8 address, u8 *wrtData, u32 dataLenth, u8 DevAddress);

 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_SOFTI2C */

#ifdef __cplusplus
}
#endif

#endif /* __SOFTI2C_H__ */


