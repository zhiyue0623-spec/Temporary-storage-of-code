#ifndef __AIP1629_H__
#define __AIP1629_H__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_AIP1629 define start -------------------------------------------------*/
#ifndef ENABLE_USE_AIP1629
#define ENABLE_USE_AIP1629      0
#endif
#if(ENABLE_USE_AIP1629)
/* ---------------------------------------------------------------------------------*/

#define SET_AIP1629()     HAL_GPIO_WritePin(AIP1629_CS_GPIO_Port, AIP1629_CS_Pin, GPIO_PIN_SET)
#define CLR_AIP1629()     HAL_GPIO_WritePin(AIP1629_CS_GPIO_Port, AIP1629_CS_Pin, GPIO_PIN_RESET)

#define SET_SOFT_SCLK()   HAL_GPIO_WritePin(SOFT_SPI_GPIO_Port, SOFT_SCLK_Pin, GPIO_PIN_SET)
#define CLR_SOFT_SCLK()   HAL_GPIO_WritePin(SOFT_SPI_GPIO_Port, SOFT_SCLK_Pin, GPIO_PIN_RESET)
  
#define SET_SOFT_MOSI()   HAL_GPIO_WritePin(SOFT_SPI_GPIO_Port, SOFT_MOSI_Pin, GPIO_PIN_SET)
#define CLR_SOFT_MOSI()   HAL_GPIO_WritePin(SOFT_SPI_GPIO_Port, SOFT_MOSI_Pin, GPIO_PIN_RESET)

//For AIP1629 SETUP
// 数据设置：普通模式，地址自加，写数据到显示寄存器
#define WRITE_DATA      BIT6
#define READ_DATA      (BIT6 + BIT1)
#define ADDR_AUTO_INC   BIT6
#define ADDR_FIXED     (BIT6 + BIT2)
  
// 地址设置 
#define ADDR_SET       (BIT7 + BIT6)
  
// 显示设置
#define DISPLAY_1_16     BIT7
#define DISPLAY_2_16    (BIT7 + BIT0)
#define DISPLAY_4_16    (BIT7 + BIT1)
#define DISPLAY_10_16   (BIT7 + BIT1 + BIT0)
#define DISPLAY_11_16   (BIT7 + BIT2)
#define DISPLAY_12_16   (BIT7 + BIT2 + BIT0)
#define DISPLAY_13_16   (BIT7 + BIT2 + BIT1)
#define DISPLAY_14_16   (BIT7 + BIT2 + BIT1 + BIT0)
  
#define DISPLAY_OFF      BIT7
#define DISPLAY_ON      (BIT7 + BIT3)
//------------------------------------------------------------------------------
#define AIP1629_DIG0     0
#define AIP1629_DIG1     1
#define AIP1629_DIG2     2
#define AIP1629_DIG3     3
#define AIP1629_DIG4     4
#define AIP1629_DIG5     5
#define AIP1629_DIG6     6
#define AIP1629_DIG7     7
#define AIP1629_DIG8     8
#define AIP1629_DIG9     9
#define AIP1629_DIG10    10
#define AIP1629_DIG12    11
#define AIP1629_DIG13    12
#define AIP1629_DIG14    13
#define AIP1629_DIG15    14
#define AIP1629_DIG16    15
//------------------------------------------------------------------------------
#define A_LED_SEG       BIT2   // SEG3
#define B_LED_SEG       BIT7   // SEG8
#define C_LED_SEG       BIT4   // SEG5
#define D_LED_SEG       BIT1   // SEG2
#define E_LED_SEG       BIT0   // SEG1
#define F_LED_SEG       BIT5   // SEG6
#define G_LED_SEG       BIT6   // SEG7
#define DOT_LED_SEG     BIT3   // SEG4
//------------------------------------------------------------------------------ 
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
// for display
#define   ACC_1        0
#define   ACC_2        1
#define   ACC_3        2
#define   ACC_4        3
#define   ACC_5        4   
#define   ACC_6        5
#define   ACC_7        6
#define   ACC_8        7
  
#define   FLOW_1       8   
#define   FLOW_2       9
#define   FLOW_3       10
#define   FLOW_4       11 
  
#define   FLOW_7       8   
#define   FLOW_8       9
#define   FLOW_9       10
#define   FLOW_10      11 
//#define   FLOW_11    12 
  
#define   PRESS_1      ACC_2
#define   PRESS_2      ACC_3
#define   PRESS_3      ACC_4
#define   PRESS_4      ACC_5
#define   PRESS_5      ACC_6
#define   PRESS_6      ACC_7
#define   PRESS_7      ACC_8

//------------------------------------------------------------------------------
//#define   FLOW_SLPM      12  
#define   FLOW_SLPM_BIT  D_LED_SEG      
  
//#define   FLOW_NCMH      12
#define   FLOW_NCMH_BIT  E_LED_SEG
  
//#define   FLOW_SCFH      12
#define   FLOW_SCFH_BIT  A_LED_SEG
  
#define   FLOW_SLPM             12  
#define   EN_FLOW_SLPM_BIT  A_LED_SEG      
  
#define   FLOW_NCMH             12
#define   EN_FLOW_NCMH_BIT  D_LED_SEG
  
#define   FLOW_SCFH             12
#define   EN_FLOW_SCFH_BIT  E_LED_SEG
//------------------------------------------------------------------------------
//#define   ACC_NCM         12  
#define   ACC_NCM_BIT     G_LED_SEG
//  
//#define   ACC_SCF         12  
#define   ACC_SCF_BIT     F_LED_SEG
  
#define   ACC_NCM         12  
#define   EN_ACC_NCM_BIT     F_LED_SEG
  
#define   ACC_SCF         12  
#define   EN_ACC_SCF_BIT     G_LED_SEG

#define   ACC_FLAG        14
#define   ACC_FLAG_BIT    A_LED_SEG
//------------------------------------------------------------------------------
#define   PRESS_UNIT      12
#define   PRESS_UNIT_BIT  B_LED_SEG

#define   PRESS_FLAG      14
#define   PRESS_FLAG_BIT  D_LED_SEG
//------------------------------------------------------------------------------
#define   RF_FLAG         14
#define   RF_FLAG_BIT     E_LED_SEG
  
//******************************************************************************
// for key operaiotn
#define   FUN_BUF_PROMPT1     ACC_4
#define   FUN_BUF_PROMPT2     ACC_5
#define   FUN_BUF_PROMPT3     ACC_6
#define   FUN_BUF_PROMPT4     ACC_7
#define   FUN_BUF_PROMPT5     ACC_8
#define   FUN_BUF_DECIMAL     ACC_8+1   

#define   KEYSET_DOT          FUN_BUF_PROMPT4
#define   KEYSET_DOT_BIT      DOT_LED_SEG

#define   FUN_BUF_CODE1       FLOW_1
#define   FUN_BUF_CODE2       FLOW_2
#define   FUN_BUF_CODE3       FLOW_3
#define   FUN_BUF_CODE4       FLOW_4
    
#define   CodeFlowRate        LedSegmentCode
#define   CodeACC             LedSegmentCode
#define   CodeTemperature     LedSegmentCode
  
#define   LcdWriteDisplay     LedWriteDisplay
#define   LcdModeInit         LedModeInit 
//------------------------------------------------------------------------------
#define   CLEAR_DISPLAY       0
#define   SHOW_ALL            0xFF
//------------------------------------------------------------------------------
  
extern const u8 LedSegmentCode[];    
extern      u16 uiLedDigCtrlCode[];

/******************************************************************************/
void SoftSPIGPIOInit(void);
void delay(void);
void AIP1629WriteData(u8 writeData);
void AIP1629WriteCmd(u16 command);
u8 AIP1629ReadData(void);
u8 AIP1629ReadKey(void);
void LedModeInit(void);
void LedWriteDisplay(void);
void DisplayAll(u8 disData);
void SetDisplayArray(u8 setData);
//void ClearDisplay(void);
void ClearACCDisplay(void);
void FlowrateDisplay(u16 FRUnit);
void FullScreenFlashing(void);
void DisplayOperateError(void);
void ErrorDisplay(u16 error);
void ClearErrorDisplay(u16 error);
void TotalFlowRateDisplay(u16 FRUnit);
void PressDisplay(s32 trmpPress);
void MeterInfoDisplay(void);
void ReadKeyInput(void);

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_AIP1629 define endif------------------------------------------*/

#ifdef __cplusplus
}

#endif

/* __AIP1629_H__ */
#endif