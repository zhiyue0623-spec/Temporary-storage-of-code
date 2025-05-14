#ifndef __GDT0136_h__
#define __GDT0136_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_GDT0136 define start -------------------------------------------------*/
#ifndef ENABLE_USE_GDT0136
#define ENABLE_USE_GDT0136      0
#endif
#if(ENABLE_USE_GDT0136)
/* --------------------------------------------------------------------------------*/

//读写操作标志
#define PCF8576  			0X70					//PCF8576地址
#define PCF8576_ADDR			0x60					//器件子地址
#define PCF8576_WRITE 			0x00
#define PCF8576_READ			0x01
// for PCF8576 commands
#define MODESET			        0X40					//设置模式
#define LOAD_DATA_POIT			0X00					//
#define DEVICE_SEL			0X60					//
#define BANK_SEL			0X78					//
#define BLINK    			0x70					//连续命令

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

#define BIAS_1_3     0
#define BIAS_1_2     BIT_B

#define LCD_DISABLED  0
#define LCD_ENABLED   BIT_E

#define NORMAL_MODE    0
#define LOW_POWER_MODE BIT_LP

// for BANK SEL (for static and 1:2 MUX)
#define BIT_I    BIT1					//
#define BIT_O    BIT0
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
//==============================================================================

// fore seg 1-13
#define F_SEG1_13    BIT0
#define E_SEG1_13    BIT1
#define G_SEG1_13    BIT2
#define P_SEG1_13    BIT3
#define A_SEG1_13    BIT4
#define C_SEG1_13    BIT5
#define B_SEG1_13    BIT6
#define D_SEG1_13    BIT7

// fore seg 14-17
#define D_SEG14_17   BIT0
#define B_SEG14_17   BIT1
#define C_SEG14_17   BIT2
#define A_SEG14_17   BIT3
#define E_SEG14_17   BIT4
#define F_SEG14_17   BIT5
#define G_SEG14_17   BIT6
#define P_SEG14_17   BIT7

// fore seg 18-19
#define D_SEG18_19   BIT0
#define B_SEG18_19   BIT1
#define C_SEG18_19   BIT2
#define A_SEG18_19   BIT3
#define P_SEG18_19   BIT4
#define G_SEG18_19   BIT5
#define E_SEG18_19   BIT6
#define F_SEG18_19   BIT7

// fore seg 20
#define SEG20_E      BIT4
#define SEG20_F      BIT5
#define SEG20_G      BIT6

// fore seg 0
#define SEG0_E       BIT1
#define SEG0_G       BIT2
#define SEG0_P       BIT3

//---------------------------------
#define EXT_PWR         0   
#define EXT_PWR_BIT     SEG0_G   
#define BAT_T1          0
#define BAT_T1_BIT      SEG0_E      //T1
#define BAT_T2          1
#define BAT_T2_BIT      P_SEG1_13   //T2
#define BAT_T3          2
#define BAT_T3_BIT      P_SEG1_13   //T3
#define BAT_T4          3
#define BAT_T4_BIT      P_SEG1_13   //T4

#define BAT_BLOCK       0           //T5
#define BAT_BLOCK_BIT   SEG0_P      //T5

//address
//---------------------------------
#define TEMP_POINT      18   
#define TEMP_FLAG       13
#define TEMP_UNIT       12
#define TEMP_H          13
#define TEMP_M          12
#define TEMP_LEN        2
#define TEMP_FLAG_BIT   P_SEG1_13   
#define TEMP_POINT_BIT  P_SEG1_13   
#define TEMP_UNIT_BIT   P_SEG1_13

//---------------------------------
//#define PRESS_POINT     11   
//#define PRESS_FLAG      11
//#define PRESS_UNIT      11
#define PRESS_H         3
#define PRESS_M         2
#define PRESS_L         1
#define PRESS_LEN       3
//#define PRESS_POINT_BIT  P_SEG1_13   
//#define PRESS_UNIT_BIT   P_SEG1_13

//---------------------------------
#define ACC_1       11  
#define ACC_2       10   
#define ACC_3       9  
#define ACC_4       8   
#define ACC_5       7  
#define ACC_6       6   
#define ACC_7       5  
#define ACC_8       4   

#define ACC_POINT   6  
#define ACC_SL      4   
#define ACC_NCM     5 

#define ACC_POINT_BIT  P_SEG1_13  
#define ACC_SL_BIT     P_SEG1_13   
#define ACC_NCM_BIT    P_SEG1_13 

//---------------------------------
#define FLOW_1      14  
#define FLOW_2      15  
#define FLOW_3      16  
#define FLOW_4      17   
#define FLOW_5      18  
#define FLOW_6      19   


#define FLOW_POINT  18  
#define FLOW_DEC_PONIT 16 
#define FLOW_SL     20   
#define FLOW_NCM    20   

#define FLOW_POINT_BIT      P_SEG18_19
#define FLOW_DEC_PONIT_BIT  P_SEG14_17
#define FLOW_SL_BIT         SEG20_E   
#define FLOW_NCM_BIT        SEG20_G   

//---------------------------------
#define TOTAL       11  
#define TOTAL_BIT   P_SEG1_13

#define PW          10  
#define PW_BIT      P_SEG1_13

#define ALARM       9 
#define ALARM_BIT   P_SEG1_13

#define COMM        15 
#define COMMM_BIT   P_SEG14_17

#define EXIT        14 
#define EXIT_BIT    P_SEG14_17

#define FLOW        20 
#define FLOW_BIT    SEG20_F

#define SETTING     7 
#define SETTING_BIT P_SEG1_13

#define DONE        17 
#define DONE_BIT    P_SEG14_17
//******************************************************************************
//******************************************************************************
#define WORD_0          0
#define WORD_1          1
#define WORD_2          2
#define WORD_3          3
#define WORD_4          4
#define WORD_5          5
#define WORD_6          6
#define WORD_7          7
#define WORD_8          8
#define WORD_9          9
#define WORD_A         10
#define WORD_B         11
#define WORD_C         12
#define WORD_D         13
#define WORD_E         14
#define WORD_F         15
#define WORD_G         16
#define WORD_H         17
#define WORD_I         18
#define WORD_J         19
#define WORD_K         20
#define WORD_L         21
#define WORD_M         22                                    
#define WORD_N         23
#define WORD_O         24
#define WORD_P         25
#define WORD_Q         26
#define WORD_R         27
#define WORD_S         28
#define WORD_T         29
#define WORD_U         30     
#define WORD_V         31     
#define WORD_W         32
#define WORD_X         33
#define WORD_Y         34
#define WORD_Z         35
#define WORD_LINE      36
#define WORD_NULL      37

//******************************************************************************
// for key operaiotn
#define FUN_BUF_PROMPT1     ACC_1
#define FUN_BUF_PROMPT2     ACC_2
#define FUN_BUF_PROMPT3     ACC_3
#define FUN_BUF_PROMPT4     ACC_4
#define FUN_BUF_PROMPT5     ACC_5
#define FUN_BUF_DECIMAL     ACC_6   

#define KEYSET_DOT_BIT      ACC_POINT_BIT

#define FUN_BUF_CODE1       FLOW_1
#define FUN_BUF_CODE2       FLOW_2
#define FUN_BUF_CODE3       FLOW_3
#define FUN_BUF_CODE4       FLOW_4

// for display code table
//------------------------------------------------------------------------------
extern unsigned char display_data[];
extern const unsigned char CodeACC[], CodeFlowRate[];
//------------------------------------------------------------------------------
void LcdModeInit(void);
void LcdLowpowerMode(void);
void LcdWriteDisplay(void);
void LcdWriteDisplayFirst(void);
void SetDisplayArray(unsigned char setData);
void ClearDisplay(void);
void DisplayAll(void);
void BatteryGridDisplay(unsigned char gird);
void TotalFlowRateDisplay(unsigned short FRUnit);
void FlowrateDisplay(unsigned short FRUnit);
void TemperatureDisplay(unsigned short tmpD);
void CommAddrDisplay(unsigned short tmpD);
void GasChangeDisplay(void);
void AirDisplay(void);
void DebugDisplay(void);
void CalibrationDisplay(void);
void ErrorDisplay(unsigned short error);
void HardWareAlarmInfo(unsigned short error);
void ClearACCDisplay(void);
void ZeroFlowrateDisplay(void);

 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_AD5420 */

#ifdef __cplusplus
}
#endif

#endif /* __CAT5171_h__ */