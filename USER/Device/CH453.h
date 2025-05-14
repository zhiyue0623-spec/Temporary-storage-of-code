#ifndef  __CH453_h__
#define  __CH453_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_CAT5171 define start -------------------------------------------------*/
#ifndef ENABLE_USE_CH453
#define ENABLE_USE_CH453      0
#endif
#if(ENABLE_USE_CH453)
/* --------------------------- -------------------------------------------------*/
  
#define A_LED_SEG       BIT0
#define B_LED_SEG       BIT1
#define C_LED_SEG       BIT2
#define D_LED_SEG       BIT3
#define E_LED_SEG       BIT4
#define F_LED_SEG       BIT5
#define G_LED_SEG       BIT6
#define DOT_LED_SEG     BIT7
  
#define CH453_SYSOFF    0x0400			    // 关闭显示
#define CH453_SYSON1    0x0401			    // 开启显示
#define CH453_DIG0      0x1000		            // 数码管位0显示,需另加8位数据
#define CH453_DIG1      0x1100		            // 数码管位1显示,需另加8位数据
#define CH453_DIG2      0x1200		            // 数码管位2显示,需另加8位数据
#define CH453_DIG3      0x1300		            // 数码管位3显示,需另加8位数据
#define CH453_DIG4      0x1400		            // 数码管位4显示,需另加8位数据
#define CH453_DIG5      0x1500			    // 数码管位5显示,需另加8位数据
#define CH453_DIG6      0x1600			    // 数码管位6显示,需另加8位数据
#define CH453_DIG7      0x1700		            // 数码管位7显示,需另加8位数据
#define CH453_DIG8      0x1800			    // 数码管位8显示,需另加8位数据
#define CH453_DIG9      0x1900			    // 数码管位9显示,需另加8位数据
#define CH453_DIG10     0x1A00		            // 数码管位10显示,需另加8位数据
#define CH453_DIG11     0x1B00		            // 数码管位11显示,需另加8位数据
#define CH453_DIG12     0x1C00		            // 数码管位12显示,需另加8位数据
#define CH453_DIG13     0x1D00		            // 数码管位13显示,需另加8位数据
#define CH453_DIG14     0x1E00		            // 数码管位14显示,需另加8位数据
#define CH453_DIG15     0x1F00		            // 数码管位15显示,需另加8位数据
  
// BCD译码方式下的特殊字符
#define	CH453_BCD_SPACE						0x10
#define	CH453_BCD_PLUS						0x11
#define	CH453_BCD_MINUS						0x12
#define	CH453_BCD_EQU						0x13
#define	CH453_BCD_LEFT						0x14
#define	CH453_BCD_RIGHT						0x15
#define	CH453_BCD_UNDER						0x16
#define	CH453_BCD_CH_H						0x17
#define	CH453_BCD_CH_L						0x18
#define	CH453_BCD_CH_P						0x19
#define	CH453_BCD_DOT						0x1A
#define	CH453_BCD_SELF						0x1E
#define	CH453_BCD_TEST						0x88
#define	CH453_BCD_DOT_X						0x80
  
  // 有效按键代码
#define	CH453_KEY_MIN						0x40
#define	CH453_KEY_MAX						0x7F
  
// 2线接口的CH452定义
#define	CH453_ADDR0						0x40					// CH452的ADDR=0时的地址
#define	CH453_ADDR1						0x60					// CH452的ADDR=1时的地址,默认值
#define	CH453_MASK						0x3E					// CH452的2线接口高字节命令掩码
 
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
#define   ACC_1     0
#define   ACC_2     1
#define   ACC_3     2
#define   ACC_4     3
#define   ACC_5     4   
#define   ACC_6     5
#define   ACC_7     6
#define   ACC_8     7
  
#define   FLOW_1    8   
#define   FLOW_2    9
#define   FLOW_3    10
#define   FLOW_4    11 
  
#define   FLOW_7    8   
#define   FLOW_8    9
#define   FLOW_9    10
#define   FLOW_10   11 
//#define   FLOW_11   12 
  
#define   PRESS_1   ACC_2
#define   PRESS_2   ACC_3
#define   PRESS_3   ACC_4
#define   PRESS_4   ACC_5
#define   PRESS_5   ACC_6
#define   PRESS_6   ACC_7
#define   PRESS_7   ACC_8
  
#define   FLOW_NCMH      12
#define   FLOW_NCMH_BIT  0XFF // C_LED_SEG
    
#define   FLOW_SLPM      13  
#define   FLOW_SLPM_BIT  0XFF // D_LED_SEG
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
    
#define   CodeFlowRate      LedSegmentCode
#define   CodeACC           LedSegmentCode
#define   CodeTemperature   LedSegmentCode
  
#define   LcdWriteDisplay   LedWriteDisplay
#define   LcdModeInit       LedModeInit 
//******************************************************************************
#define   CLEAR_DISPLAY       0
#define   SHOW_ALL            0xFF
//******************************************************************************
extern const u8 LedSegmentCode[];    
extern u16 uiLedDigCtrlCode[];

/******************************************************************************/
u8 CH453ReadKey(void);
void CH453WriteCmd(u16 cmd);
void CH453BufWrite(u16 cmd) ;
void LedModeInit(void);
void LedWriteDisplay(void);
void DisplayAll(u8 setData);
void SetDisplayArray(u8 setData);
void ClearDisplay(void);
void ClearACCDisplay(void);
void FlowrateDisplay(u16 FRUnit);
void FullScreenFlashing(void);
void PressDisplay(s32 trmpPress);
void ErrorDisplay(u16 error);
void ClearErrorDisplay(u16 error);
void TotalFlowRateDisplay(u16 FRUnit);
void MeterInfoDisplay(void);
void DisplayOperateError(void);

 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_CH453 */

#ifdef __cplusplus
}
#endif

/* __CH453_H__ */
#endif