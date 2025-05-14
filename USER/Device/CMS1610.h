#ifndef  __CMS1610_h__
#define  __CMS1610_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_USE_CMS1610 define start -------------------------------------------------*/
#ifndef ENABLE_USE_CMS1610
#define ENABLE_USE_CMS1610      0
#endif
#if(ENABLE_USE_CMS1610)
/* --------------------------------------------------------------------------------*/

#define PRESS_DEVADDR           0x50
#define PRESS_CMD_SN            0x00		                                //序列号		
#define PRESS_CMD_LP            0xA8		                                //低功耗		
#define PRESS_CMD_START         0xA9		                                //唤醒		   
#define PRESS_CMD_SAMP_1        0xAA                                            //单次采样
#define PRESS_CMD_SAMP_2        0xAC                                            //2次采样
#define PRESS_CMD_SAMP_4        0xAD                                            //4次采样
#define PRESS_CMD_SAMP_8        0xAE                                            //8
#define PRESS_CMD_SAMP_16       0xAF                                            //16

// for stauts
#define POWERED                 BIT6

//压力传感器设置     
// PSI=(PAMX-PMIN)*((Pcode-0.1*MAX)/(0.8*MAX))+PMIN
// PRESS_KD = (PAMX-PMIN)/(0.8*MAX)
// PRESS_A  =  0.1*MAX
// PRESS_B  =  0.8*MAX
#define PRESS_CODE_MAX		65536			                        // 最大内码
#define PRESS_KA		(u32)(PRESS_CODE_MAX*0.1)
#define PRESS_KB		(u32)(PRESS_CODE_MAX*0.8)
#define PRESS_CODE_OFFSET       PRESS_KA

#define PRESS_MIN		0	                                        // 反向压力  Pa
#define PRESS_UNIT_STD          KPA

#ifndef PRESS_UNIT_STD
#pragma message("**[undefined]** PRESS_UNIT_STD")
#elif(PRESS_UNIT_STD == KPA)
   #define ONE_STD_TO_KPA     1
   #define ONE_STD_TO_PSI     ONE_KPA_TO_PSI
   #define ONE_STD_TO_BAR     ONE_KPA_TO_BAR

   #define ONE_KPA_TO_STD     1
   #define ONE_BAR_TO_STD     ONE_BAR_TO_KPA
   #define ONE_PSI_TO_STD     ONE_PSI_TO_KPA

#elif(PRESS_UNIT_STD == BAR)
   #define ONE_STD_TO_KPA     ONE_BAR_TO_KPA
   #define ONE_STD_TO_PSI     ONE_BAR_TO_PSI
   #define ONE_STD_TO_BAR     1

   #define ONE_KPA_TO_STD     ONE_KPA_TO_BAR
   #define ONE_BAR_TO_STD     1
   #define ONE_PSI_TO_STD     ONE_PSI_TO_BAR

#elif(PRESS_UNIT_STD == PSI)
   #define ONE_STD_TO_KPA     ONE_PSI_TO_KPA
   #define ONE_STD_TO_PSI     1
   #define ONE_STD_TO_BAR     ONE_PSI_TO_BAR

   #define ONE_KPA_TO_STD     ONE_KPA_TO_PSI
   #define ONE_BAR_TO_STD     ONE_BAR_TO_PSI
   #define ONE_PSI_TO_STD     1

#else
   #define ONE_STD_TO_KPA     1
   #define ONE_STD_TO_PSI     ONE_KPA_TO_PSI
   #define ONE_STD_TO_BAR     ONE_KPA_TO_BAR

   #define ONE_KPA_TO_STD     1
   #define ONE_BAR_TO_STD     ONE_BAR_TO_KPA
   #define ONE_PSI_TO_STD     ONE_PSI_TO_KPA
#endif

#define PRESS_150PSI   1
#define PRESS_300PSI   2

void WritePressureCommand(u8 cmd);
void ReadPressureData(void);

 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_CMS1610 */

#ifdef __cplusplus
}
#endif

/* __CMS1610_H__ */
#endif 