#ifndef __StdEDM7791_h__
#define __StdEDM7791_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_EDM7791 define start -------------------------------------------------*/
#ifndef ENABLE_USE_EDM7791
#define ENABLE_USE_EDM7791      0
#endif

#if(ENABLE_USE_EDM7791)
/* --------------------------------------------------------------------------------*/

//IIC¶Ë¿Ú¶¨Òå
#ifndef HIGH
#define HIGH   1        // HIGH
#define LOW    0        // LOW
#endif

#define PCF8576           0x70  //112
#define PCF8576_WRITE     0
#define PCF8576_READ      1

#define CMD               0x80
#define LAST_CMD          0

//PCF8576 REG
#define MODE_SET          BIT6
#define DATASET           0
#define DEVICE           (BIT6+BIT5)
#define BANK_SEL         (BIT6+BIT5+BIT4+BIT3)
#define BLINK            (BIT6+BIT5+BIT4)

//------------------------------------------------------------------------------
// FOR MODE SET
#define MUX_1_BP          BIT0
#define MUX_2_BP          BIT1
#define MUX_3_BP         (BIT1+BIT0)
#define MUX_4_BP          0

#define BIAS_1_3          0
#define BIAS_1_2          BIT2

#define BLANK_OFF         0
#define BLANK_ON          BIT3

#define NORMAL_MODE       0
#define LOWPOWER_MODE     BIT4

//------------------------------------------------------------------------------
// FOR BLINK
#define NORMAL_BLINK      0
#define ALTER_BLINK       BIT2

#define BLINK_OFF         0
#define BLINK_2HZ         BIT0
#define BLINK_1HZ         BIT1
#define BLINK_0_5HZ      (BIT1+BIT0)

//******************************************************************************
//******************************************************************************
// FOR PCF8576 IC1 (ADR: 0x00)
//******************************************************************************
//code define for flowrate
#define A_SEG_IC0_0       BIT7
#define F_SEG_IC0_0       BIT6
#define E_SEG_IC0_0       BIT5
#define D_SEG_IC0_0       BIT4
#define B_SEG_IC0_0       BIT2
#define G_SEG_IC0_0       BIT1
#define C_SEG_IC0_0       BIT0
//code define for tempreture and pressure
#define B_SEG_IC0_1       BIT7
#define G_SEG_IC0_1       BIT6
#define C_SEG_IC0_1       BIT5
#define A_SEG_IC0_1       BIT3
#define F_SEG_IC0_1       BIT2
#define E_SEG_IC0_1       BIT1
#define D_SEG_IC0_1       BIT0
//==============================================================================
// flowrate address
#define FLOW_1            0  
#define FLOW_2            1   
#define FLOW_3            2  
#define FLOW_4            3   
#define FLOW_5            4  
#define FLOW_6            5   
#define FLOW_7            6  
#define FLOW_8            7   
#define FLOW_9            8  
#define FLOW_10           9   
#define FLOW_11           10  
//---------------------------------
#define FLOW_POINT        FLOW_7  
#define FLOW_POINT_BIT    BIT3  
//---------------------------------
#define FLOW_CHN          FLOW_2   
#define FLOW_ENG          FLOW_1
#define FLOW_CHN_BIT      BIT3  
#define FLOW_ENG_BIT      BIT3 

//==============================================================================
// EMD7791-03D
#define E3D_FLOW_SLPM       FLOW_10   
#define E3D_FLOW_SCFM       FLOW_11   
#define E3D_FLOW_NM3        FLOW_9 

#define E3D_FLOW_SLPM_BIT   BIT3   
#define E3D_FLOW_SCFM_BIT   BIT3   
#define E3D_FLOW_NM3_BIT    BIT3   

//==============================================================================
// EMD7791-06D
#define FLOW_SLPM       FLOW_9  
#define FLOW_SCFM       FLOW_10  
#define FLOW_N          FLOW_11 
#define FLOW_M3         FLOW_8 

#define FLOW_N_BIT      BIT3   
#define FLOW_SLPM_BIT   BIT3   
#define FLOW_SCFM_BIT   BIT3   
#define FLOW_M3_BIT     BIT3  

//==============================================================================
// press address
#define PRESS_1           16    // 
#define PRESS_2           15
#define PRESS_3           14
#define PRESS_4           13
#define PRESS_5           12
#define PRESS_6           11    // low bit
//---------------------------------
#define PRESS_POINT       PRESS_4   
#define PRESS_FLAG        PRESS_6
#define PRESS_POINT_BIT   BIT4   
#define PRESS_FLAG_BIT    BIT4
//==============================================================================
//tempreture address
#define TEMP_L            17
#define TEMP_M            18
#define TEMP_H            19

#define TEMP_POINT        TEMP_M   
#define TEMP_FLAG         TEMP_L
#define TEMP_MINUS        TEMP_H
//---------------------------------
#define TEMP_FLAG_BIT     BIT4
#define TEMP_DOT_BIT      BIT4
//******************************************************************************
//******************************************************************************
// FOR PCF8576 IC2 (ADR: 0x01)
//******************************************************************************
#define E_SEG_IC2_0      BIT7
#define G_SEG_IC2_0      BIT6
#define F_SEG_IC2_0      BIT5
#define A_SEG_IC2_0      BIT4
#define D_SEG_IC2_0      BIT3
#define C_SEG_IC2_0      BIT2
#define B_SEG_IC2_0      BIT1
//==============================================================================
#define ACC_1            20  
#define ACC_2            21   
#define ACC_3            22  
#define ACC_4            23   
#define ACC_5            24  
#define ACC_6            25   
#define ACC_7            26  
#define ACC_8            27   
#define ACC_9            28  
#define ACC_10           29   
#define ACC_11           30  
#define ACC_12           31   
//---------------------------------
#define ACC_POINT        32  
#define ACC_POINT_BIT    BIT7 
//---------------------------------
#define ACC_CHN          ACC_1   
#define ACC_ENG          ACC_3 
#define ACC_CHN_BIT      BIT0  
#define ACC_ENG_BIT      BIT0   

//------------------------------------------------------------------------------
// EMD7791-03D
#define E3D_ACC_SL         ACC_POINT //12   
#define E3D_ACC_SCF        ACC_POINT //12   
#define E3D_ACC_M3         ACC_POINT //12 

#define E3D_ACC_SL_BIT     BIT6   
#define E3D_ACC_SCF_BIT    BIT5   
#define E3D_ACC_M3_BIT     BIT4  

//------------------------------------------------------------------------------
// FOR EDM7791-06D
#define ACC_SCF        ACC_POINT //12   
#define ACC_N          ACC_POINT //12  
#define ACC_M3         ACC_POINT //12  
#define ACC_NM3        ACC_POINT //12 

#define ACC_SCF_BIT    BIT6   
#define ACC_N_BIT      BIT5 
#define ACC_M3_BIT     BIT4  

#define ACC_SL         FLOW_6    // flowrate area 
#define ACC_SL_BIT     BIT3

//==============================================================================
#define ERR_1            ACC_6
#define ERR_2            ACC_9
#define ERR_3            ACC_10
#define ERR_4            ACC_11
#define ERR_5            ACC_12
//---------------------------------
#define ERR_1_BIT        BIT0
#define ERR_2_BIT        BIT0
#define ERR_3_BIT        BIT0
#define ERR_4_BIT        BIT0
#define ERR_5_BIT        BIT0
//==============================================================================
#define BATTERY_H        32  
#define BATTERY_L        33   
//---------------------------------
#define BAT_T1           BIT5   //T1
#define BAT_T2           BIT6   //T2
#define BAT_T3           BIT2   //T3
#define BAT_T4           BIT7   //T4
#define BAT_BLOCK        BIT3   //T5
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
#define   CLEAR_DISPLAY       0
#define   SHOW_ALL            0xFF
//******************************************************************************
// for key operaiotn
#define FUN_BUF_PROMPT1     ACC_4
#define FUN_BUF_PROMPT2     ACC_5
#define FUN_BUF_PROMPT3     ACC_6
#define FUN_BUF_PROMPT4     ACC_7
#define FUN_BUF_PROMPT5     ACC_8
#define FUN_BUF_DECIMAL     ACC_9   

#define KEYSET_DOT          ACC_POINT
#define KEYSET_DOT_BIT      ACC_POINT_BIT

#define FUN_BUF_CODE1       FLOW_1
#define FUN_BUF_CODE2       FLOW_2
#define FUN_BUF_CODE3       FLOW_3
#define FUN_BUF_CODE4       FLOW_4

//******************************************************************************
extern u8 display_data[];
extern const u8 DigitalSN[];
extern const u8 CodeFlowRate[], CodeACC[], CodeTemperature[];

//******************************************************************************
void LcdModeInit(void);
void LcdWriteDisplay(void);
void FullScreenFlashing(void);
void LcdWriteDisplayFirst(void);
void LcdWriteDisplaySecond(void);
void SetDisplayArray(u8 setData);
//void ClearDisplayArray(void);
void ClearDisplay(void);
void DisplayAll(u8 disData);
void TemperatureDisplay(u16 tmpD);
void PressDisplay(u32 tmpD);
void BatteryGridDisplay(u8 gird);
void TotalFlowRateDisplay(u16 FRUnit);
void FlowrateDisplay(u16 FRUnit);
void ErrorDisplay(u16 error);
void HardWareAlarmInfo(u16 error);
void ClearACCDisplay(void);
void ClearFlowRateDisplay(void);
void ClearErrorDisplay(u16 error);
void SetFlowDisplayToZero(void);
void GasChangeDisplay(void);
void CalibrationDisplay(void);
void DebugDisplay(void);
void CommAddrDisplay(u16 tmpD);
void MeterInfoDisplay(void);

void DisplyaLcdOldVersion(void);
void DisplyaLcdNewVersion(void);

void DisplayOperateError(void);

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_EDM7791 define endif------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* __EDM7791_H__ */
