#ifndef  __DAC8760_h__
#define  __DAC8760_h__

#ifdef __cplusplus
extern "C" {
#endif
	
/* ENABLE_LED_DAC8760 define start -------------------------------------------------*/
#ifndef ENABLE_LED_DAC8760
#define ENABLE_LED_DAC8760      0
#endif
#if(ENABLE_LED_DAC8760)
/* ---------------------------------------------------------------------------------*/
	
//******************************************************************************
// 24 bit input shift register define
// address byte:bit 16 to 23
#define  NO_OPERATION        0x00
#define  DATA_REG            0x01
#define  READBACK_REG        0x02
#define  CON_REG             0x55
#define  RESET_REG           0x56
#define  CONFIG_REG          0x57
#define  DAC_GAIN_CAL_REG    0x58
#define  DAC_ZERO_CAL_REG    0x59
#define  WDT_REG             0x95

// data word:bit 0 to bit 15
// readback operation define:bit 0 to bit 1
#define  R_STATUS_REG        0x00
#define  R_DATA_REG          0x01
#define  R_CON_REG           0x02
#define  R_CONFIG_REG        0x0b

//******************************************************************************
// control register define
#define  CON_CLRSEL          BIT15     
#define  CON_OVR             BIT14  
#define  CON_REXT            BIT13
#define  CON_OUTEN           BIT12  
#define  CON_SRCLK3          BIT11
#define  CON_SRCLK2          BIT10
#define  CON_SRCLK1          BIT9
#define  CON_SRCLK0          BIT8
#define  CON_SRSTEP2         BIT7
#define  CON_SRSTEP1         BIT6
#define  CON_SRSTEP0         BIT5
#define  CON_SREN            BIT4  
#define  CON_DCEN            BIT3  
#define  CON_RANGE2          BIT2  
#define  CON_RANGE1          BIT1  
#define  CON_RANGE0          BIT0  

// slew rate updata clock values define
#define  CON_SRCLK_258065    0
#define  CON_SRCLK_200000    CON_SRCLK0
#define  CON_SRCLK_153845    CON_SRCLK1
#define  CON_SRCLK_131145    (CON_SRCLK1+CON_SRCLK0
#define  CON_SRCLK_115940    CON_SRCLK2
#define  CON_SRCLK_69565     (CON_SRCLK2+CON_SRCLK0)
#define  CON_SRCLK_37560     (CON_SRCLK2+CON_SRCLK1)
#define  CON_SRCLK_25805     (CON_SRCLK2+CON_SRCLK1+CON_SRCLK0)
#define  CON_SRCLK_20150     CON_SRCLK3
#define  CON_SRCLK_16030     (CON_SRCLK3+CON_SRCLK0)
#define  CON_SRCLK_10295     (CON_SRCLK3+CON_SRCLK1)
#define  CON_SRCLK_8280      (CON_SRCLK3+CON_SRCLK1+CON_SRCLK0)
#define  CON_SRCLK_6900      (CON_SRCLK3+CON_SRCLK2)
#define  CON_SRCLK_5530      (CON_SRCLK3+CON_SRCLK2+CON_SRCLK0)
#define  CON_SRCLK_4240      (CON_SRCLK3+CON_SRCLK2+CON_SRCLK1)
#define  CON_SRCLK_3300      (CON_SRCLK3+CON_SRCLK2+CON_SRCLK1+CON_SRCLK0)

// slew rate step size options
#define  CON_SRSTEP_1        0
#define  CON_SRSTEP_2        CON_SRSTEP0
#define  CON_SRSTEP_4        CON_SRSTEP1
#define  CON_SRSTEP_8       (CON_SRSTEP1+CON_SRSTEP0)
#define  CON_SRSTEP_16       CON_SRSTEP2
#define  CON_SRSTEP_32      (CON_SRSTEP2+CON_SRSTEP0)
#define  CON_SRSTEP_64      (CON_SRSTEP2+CON_SRSTEP1)
#define  CON_SRSTEP_128     (CON_SRSTEP2+CON_SRSTEP1+CON_SRSTEP0)

//When VOUT and IOUT are simultaneously enabled (dual-output mode) 
//by setting the DUAL OUTEN bit in the Configuration Register, 
//the voltage output is controlled by the RANGE bits in the Control Register 
//and the current output is controlled by the IOUT RANGE bits in the Configuration Register.
//RANGE BITS VERUS VOLTAGE OUTPUT RANGE IN DUAL-OUTPUT MODE
#define  CON_VOUT_0_5V      0
#define  CON_VOUT_0_10V     CON_RANGE0
#define  CON_VOUT_5_5V      CON_RANGE1
#define  CON_VOUT_10_10V   (CON_RANGE1+CON_RANGE0)

//For voltage and current outputs in normal mode (VOUT and IOUT are not simultaneously enabled), 
//the output range is set according to Table 9.
#define  CON_IOUT_4_20MA   (CON_RANGE2+CON_RANGE0)
#define  CON_IOUT_0_20MA   (CON_RANGE2+CON_RANGE1)
#define  CON_IOUT_4_24MA   (CON_RANGE2+CON_RANGE1+CON_RANGE0)

//******************************************************************************
// CONFIG register define
#define  CFG_IRANG1       BITA //BIT10
#define  CFG_IRANG0       BIT9
#define  CFG_DUALOUTEN    BIT8
#define  CFG_APD          BIT7
#define  CFG_CALEN        BIT5
#define  CFG_HARTEN       BIT4
#define  CFG_CRCEN        BIT3
#define  CFG_WDTEN        BIT2

#define  CFG_IOUT_0       0
#define  CFG_IOUT_4_20MA  CFG_IRANG0
#define  CFG_IOUT_0_20MA  CFG_IRANG1 
#define  CFG_IOUT_0_24MA  (CFG_IRANG1+CFG_IRANG0)

#define  CFG_WDT10MS      0
#define  CFG_WDT51MS      BIT0
#define  CFG_WDT102MS     BIT1
#define  CFG_WDT204MS     (BIT1+BIT0)

//******************************************************************************
// status register define
#define  STA_TEMP_FAULT   BIT0
#define  STA_SR_ON        BIT1
#define  STA_IOUT_FAULT   BIT2
#define  STA_WDT_FAULT    BIT3
#define  STA_CRC_FAULT    BIT4

//******************************************************************************
void LatchPinInit(u32 channel);
void DisableChipInput(u32 channel);
void EnableChipInput(u32 channel);
void WriteDAC8760Chip(u8 reg,  u16 data, u32 channel);
u16 ReadDAC8760Chip(u16 data, u32 channel);
void CurrentLoopLopwerMode(void);
void DAC8760Config(u32 channel);
void DAC8760Output(u16 outputValue, u32 channel);
void DAC8760Init(u32 channel);

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_DAC8760 define endif------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* __DAC8760_H__ */


