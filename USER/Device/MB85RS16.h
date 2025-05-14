#ifndef __MB85RS16_h__
#define __MB85RS16_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_MB85RS16 define start -------------------------------------------------*/
#ifndef ENABLE_USE_MB85RS16
#define ENABLE_USE_MB85RS16      0
#endif
#if(ENABLE_USE_MB85RS16)
/* --------------------------------------------------------------------------------*/

//-----------------------------------------------------------------
#define BYTE_MAX   2048
//-----------------------------------------------------------------
//register 
#define FRAM_WREN  0x06         // 0000 0110B Set Write Enable Latch
#define FRAM_WRDI  0x04         // 0000 0100B Reset Write Enable Latch
#define FRAM_RDSR  0x05         // 0000 0101B Read Status Register
#define FRAM_WRSR  0x01         // 0000 0001B Write Status Register
#define FRAM_READ  0x03         // 0000 0011B Read Memory Code
#define FRAM_WRITE 0x02         // 0000 0010B Write Memory Code
#define FRAM_RDID  0x9f         // 1001 1111B Read Device ID

//Status Register
#define WPEN       0x80
#define BP1        0x08
#define BP0        0x04
#define WEL        0x02

#define NO_PROTECTION 0
#define QUARTER_ARRAY_PROTECTION  BP0
#define HALF_ARRAY_PROTECTION     BP1
#define FULL_ARRAY_PROTECTION    (BP1 + BP0)

void FRAMInit(void);
void EnableFRAM(void);
void DisableFRAM(void);
void EnableFRAMWrite(void);
void DisableFRAMWrite(void);
void ProtectFRAM(void);
void UnProtectFRAM(void);
void WriteByteToFRAM(u16 address, u8 data);
u8 ReadByteFromFRAM(u16 address);
void WriteMultiByteToFRAM(u16 address, u8 *pointer, u8 length);
void ReadMultiByteFromFRAM(u16 address, u8 *pointer, u8 length);
bool ReadFRAMDeviceID(void);


 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_MB85RS16 */

#ifdef __cplusplus
}
#endif

#endif /* __MB85RS16_h__ */
