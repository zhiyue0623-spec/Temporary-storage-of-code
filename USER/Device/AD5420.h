#ifndef  __AD5420_h__
#define  __AD5420_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_AD5420 define start -------------------------------------------------*/
#ifndef ENABLE_USE_AD5420
#define ENABLE_USE_AD5420      0
#endif

#if(ENABLE_USE_AD5420)
/* --------------------------------------------------------------------------------*/

// 24 bit input shift register define
// address byte:bit 16 to 23
#define  NO_OPERATION  0X00
#define  DATA_REG      0X01
#define  READBACK_REG  0X02
#define  CON_REG       0x55
#define  RESET_REG     0X56

// data word:bit 0 to bit 15
// readback operation define:bit 0 to bit 1
#define  R_STATUS_REG  0X0000
#define  R_DATA_REG    0X0001
#define  R_CON_REG     0X0002

// control register define
#define  CON_REXT      0X2000    // select the external current setting resistor
#define  CON_OUTEN     0X1000    // output enable
#define  CON_SREN      0X0010    // digital slew rate control enable
#define  CON_DCEN      0X0008    // daisy-chain enable
#define  CON_4_20      0X0005    // output range select
#define  CON_0_20      0X0006
#define  CON_0_24      0X0007

// slew rate updata clock values define
#define  CON_SRCLK_257730   0X0000
#define  CON_SRCLK_198410   0X0100
#define  CON_SRCLK_152440   0X0200
#define  CON_SRCLK_131580   0X0300
#define  CON_SRCLK_115740   0X0400
#define  CON_SRCLK_69440    0X0500
#define  CON_SRCLK_37590    0X0600
#define  CON_SRCLK_25770    0X0700
#define  CON_SRCLK_20160    0X0800
#define  CON_SRCLK_16030    0X0900
#define  CON_SRCLK_10290    0X0A00
#define  CON_SRCLK_8280     0X0B00
#define  CON_SRCLK_6900     0X0C00
#define  CON_SRCLK_5530     0X0D00
#define  CON_SRCLK_4240     0X0E00
#define  CON_SRCLK_3300     0X0F00

// slew rate step size options
#define  CON_SRSTEP_1       0X0000
#define  CON_SRSTEP_2       0X0020
#define  CON_SRSTEP_4       0X0040
#define  CON_SRSTEP_8       0X0060
#define  CON_SRSTEP_16      0X0080
#define  CON_SRSTEP_32      0X00A0
#define  CON_SRSTEP_64      0X00C0
#define  CON_SRSTEP_128     0X00E0

// status register define
#define  STA_IOUT_FAULT   0X0004
#define  STA_SLEW_ACTIVE  0X0002
#define  STA_OVER_TEMP    0X0001


void WriteAD5420Chip( u8 reg,  u16 data );
void AD5420Init(void);
void AD5420Output(u16 outputValue);

 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_AD5420 */

#ifdef __cplusplus
}
#endif

/* __AD5420_H__ */
#endif 
