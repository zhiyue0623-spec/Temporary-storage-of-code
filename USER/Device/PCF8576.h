#ifndef __PCF8576_h__
#define __PCF8576_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_PCF8576 define start -------------------------------------------------*/
#ifndef ENABLE_USE_PCF8576
#define ENABLE_USE_PCF8576      0
#endif

#if(ENABLE_USE_PCF8576)
/* ---------------------------------------------------------------------------------*/
	
//读写操作标志
#define PCF8576  			    0X70					//PCF8576地址
#define PCF8576_ADDR			0x60					//器件子地址
#define PCF8576_WRITE 		0x00
#define PCF8576_READ			0x01
// for PCF8576 commands
#define MODESET			      0X40					//设置模式
#define LOAD_DATA_POIT	  0X00					//
#define DEVICE_SEL			  0X60					//
#define BANK_SEL			    0X78					//
#define BLINK    			    0x70					//连续命令

#define COM_CONTINUE			0x80					//连续命令
#define LAST_COMMAND			0					//
// for MODSET COMMAND
#define BIT_M0       BIT0
#define BIT_M1       BIT1
#define BIT_B        BIT2
#define BIT_E        BIT3
#define BIT_LP       BIT4

#define MUX_STATIC   BIT_M0
#define MUX_1_2      BIT_M1
#define MUX_1_3     (BIT_M1 + BIT_M0)
#define MUX_1_4      0

#define BIAS_1_3       0
#define BIAS_1_2       BIT_B

#define LCD_DISABLED   0
#define LCD_ENABLED    BIT_E

#define NORMAL_MODE    0
#define LOW_POWER_MODE BIT_LP

// for BANK SEL (for static and 1:2 MUX)
#define BIT_I        BIT1					//
#define BIT_O        BIT0
#define BANK1_RAM0   0
#define BANK1_RAM2   BIT_I
#define BANK2_RAM0   0
#define BANK2_RAM2   BIT_O

// for BLINK command
#define BIT_BF0      BIT0
#define BIT_BF1      BIT1
#define BIT_A        BIT2

#define BLINK_OFF    0
#define BLINK_2HZ    BIT_BF0
#define BLINK_1HZ    BIT_BF1
#define BLINK_05HZ  (BIT_BF1 + BIT_BF0)
#define NORMAL_BLINK 0
#define ALTER_BLINK  BIT_A

//------------------------------------------------------------------------------
void LcdModeInit(void);
void LcdWriteDisplay(void);
void LcdLowpowerMode(void);
void ClearDisplay(void);
void AllDisplay(void);
void BatteryGridDisplay(u8 gird);
void TotalFlowRateDisplay(u8 unit);
void FlowrateDisplay(u8 unit);
void TempretureDisplay(u16 tmpD);
void CommAddrDisplay(u16 tmpD);
void GasChangeDisplay(void);
void AirDisplay(void);
void AlarmFlashDisplay(void);
void ErrorDisplay(u16 error);
void ZeroFlowrateDisplay(void);

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_PCF8576 define endif------------------------------------------*/

#ifdef __cplusplus
}
#endif

/* __PCF8576_H__ */
#endif 