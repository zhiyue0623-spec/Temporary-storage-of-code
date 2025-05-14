/********************************************************************************************************
**                                        HY3106常数与子程序定义头文件
**
**                                      Copyright (c) Siargo, Ltd. 2011
**                                            All Rights Reserved.
**
**-------------------------------------------------------------------------------------------------------
********************************************************************************************************/
#ifndef __UnitConverter_h__
#define __UnitConverter_h__

//==============================================================================
// Update V2006
//******************************************************************************
#if(FR_STD_UNIT==NCMH)
//******************************************************************************
// for acc
#define   ACC_STD_UINT          NM3
//mL
#define   ONE_STD_ACC_TO_ML     1000000.0                     
#define   ONE_ML_TO_STD_ACC     (long double)(1/ONE_STD_ACC_TO_ML)
//SL
#define   ONE_STD_ACC_TO_SL     1000.0          
#define   ONE_SL_TO_STD_ACC     (long double)(1/ONE_STD_ACC_TO_SL)
//NM3
#define   ONE_STD_ACC_TO_NCM    1.0
#define   ONE_NCM_TO_STD_ACC    1.0
//SCF
#define   ONE_STD_ACC_TO_SCF    35.314724827664
#define   ONE_SCF_TO_STD_ACC   (long double)(1/ONE_STD_ACC_TO_SCF)

//KG
#define   ONE_STD_ACC_TO_KG     1.205
#define   ONE_KG_TO_STD_ACC     (long double)(1/ONE_STD_ACC_TO_KG)
//-----------------------------------------------------------------------------
// flowRate
// SCCM
#define   ONE_STD_FR_TO_SCCM    (long double)(ONE_STD_ACC_TO_ML/60)       
#define   ONE_SCCM_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SCCM)
// SLPM
#define   ONE_STD_FR_TO_SLPM    (long double)(ONE_STD_ACC_TO_SL/60)         
#define   ONE_SLPM_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SLPM)
// NCMH
#define   ONE_STD_FR_TO_NCMH    1.0
#define   ONE_NCMH_TO_STD_FR    1.0
// SCFH
#define   ONE_STD_FR_TO_SCFH    ONE_STD_ACC_TO_SCF
#define   ONE_SCFH_TO_STD_FR   (long double)(1/ONE_STD_FR_TO_SCFH)
// SCFM
#define   ONE_STD_FR_TO_SCFM   (long double)(ONE_STD_FR_TO_SCFH/60)      // 35.314724827664 /60 for(SCFM)
#define   ONE_SCFM_TO_STD_FR   (long double)(1/ONE_STD_FR_TO_SCFM)

// KGH
#define   ONE_STD_FR_TO_KGH     ONE_STD_ACC_TO_KG
#define   ONE_KGH_TO_STD_FR     ONE_KG_TO_STD_ACC

//******************************************************************************
#elif(FR_STD_UNIT==SLPM)
//******************************************************************************
// for acc
#define   ACC_STD_UINT          NM3
//mL
#define   ONE_STD_ACC_TO_ML     1000000。0                      
#define   ONE_ML_TO_STD_ACC     (1/ONE_STD_ACC_TO_ML)
//SL
#define   ONE_STD_ACC_TO_SL     1000.0          
#define   ONE_SL_TO_STD_ACC     (1/ONE_STD_ACC_TO_SL)
//NM3
#define   ONE_STD_ACC_TO_NCM    1.0
#define   ONE_NCM_TO_STD_ACC    1.0
//SCF
#define   ONE_STD_ACC_TO_SCF    35.314724827664
#define   ONE_SCF_TO_STD_ACC   (long double)(1/ONE_STD_ACC_TO_SCF)

//KG
#define   ONE_STD_ACC_TO_KG     1.205
#define   ONE_KG_TO_STD_ACC     (long double)(1/ONE_STD_ACC_TO_KG)

//-----------------------------------------------------------------------------
// flowRate
// SCCM
#define   ONE_STD_FR_TO_SCCM    (long double)(1000.0/60)                 
#define   ONE_SCCM_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SCCM)
// SLPM
#define   ONE_STD_FR_TO_SLPM    1.0           
#define   ONE_SLPM_TO_STD_FR    1.0
// NCMH
#define   ONE_STD_FR_TO_NCMH    (long double)(0.001*60)
#define   ONE_NCMH_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_NCMH)
// SCFH
#define   ONE_STD_FR_TO_SCFH    (long double)(0.035314724827664*60) 
#define   ONE_SCFH_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SCFH)
// SCFM
#define   ONE_STD_FR_TO_SCFM    (long double)0.035314724827664     
#define   ONE_SCFM_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SCFM)

// KGH
#define   ONE_STD_FR_TO_KGH     (long double)(0.001205*60)
#define   ONE_KGH_TO_STD_FR     (long double)(1/ONE_STD_FR_TO_KGH)

//******************************************************************************
#elif(FR_STD_UNIT==SCCM)
//******************************************************************************
// for acc
#define   ACC_STD_UINT          SL
//mL
#define   ONE_STD_ACC_TO_ML     1000.0                      
#define   ONE_ML_TO_STD_ACC     (long double)(1/ONE_STD_ACC_TO_ML)
//SL
#define   ONE_STD_ACC_TO_SL     1.0          
#define   ONE_SL_TO_STD_ACC     1.0
//NM3
#define   ONE_STD_ACC_TO_NCM    0.001
#define   ONE_NCM_TO_STD_ACC    1000.0
//SCF
#define   ONE_STD_ACC_TO_SCF    0.035314724827664
#define   ONE_SCF_TO_STD_ACC   (long double)(1/ONE_STD_ACC_TO_SCF)

//KG
#define   ONE_STD_ACC_TO_KG     0.001205
#define   ONE_KG_TO_STD_ACC     (long double)(1/ONE_STD_ACC_TO_KG)

//-----------------------------------------------------------------------------
// flowRate
// SCCM
#define   ONE_STD_FR_TO_SCCM    1.0              
#define   ONE_SCCM_TO_STD_FR    1.0
// SLPM
#define   ONE_STD_FR_TO_SLPM    0.001      
#define   ONE_SLPM_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SLPM)
// NCMH
#define   ONE_STD_FR_TO_NCMH    (long double)(0.000001*60)
#define   ONE_NCMH_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_NCMH)
// SCFH
#define   ONE_STD_FR_TO_SCFH    (long double)(0.000035314724827664*60)
#define   ONE_SCFH_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SCFH)
// SCFM
#define   ONE_STD_FR_TO_SCFM    0.000035314724827664     
#define   ONE_SCFM_TO_STD_FR    (long double)(1/ONE_STD_FR_TO_SCFM)

// KGH
#define   ONE_STD_FR_TO_KGH     (long double)(0.000001205*60)
#define   ONE_KGH_TO_STD_FR     (long double)(1/ONE_STD_FR_TO_KGH)

//---------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
//******************************************************************************
#define   ONE_KPA_TO_BAR     0.01
#define   ONE_KPA_TO_PSI     0.1450377

#define   ONE_BAR_TO_KPA     100.0
#define   ONE_BAR_TO_PSI     14.5037743897

#define   ONE_PSI_TO_KPA     6.894757 
#define   ONE_PSI_TO_BAR     0.0689476

//******************************************************************************

void CombinedUnitByFlowRate(void);
void CombinedUnitByACC(void);
u8 JudgeflowUserUnit(u16 judgeUnit);
u8 JudgeflowUserMetricUnit(u16 judgeUnit);
u8 JudgeflowAccUnit(u16 judgeUnit);
u8 JudgeflowAccMetricUnit(u16 judgeUnit);
u8 JudgeflowUnit(u16 judgeUnit);
u32 UpdateNewMassDensity(u32 updateFlow, u16 newMassDensity);
void ConvertAllFlowWithNewMassDensity(u16 newMassDensity);
u32 ConvertFlowrate(u32 flowRateBuf, u16 targetUnit, u16 originalUnit);
void ConvertAllFlowRateAndSave(u16 NewFlowUnit);
u32 ReturnStartUnitBit(u32 stdBit);
u8 JudgePressUnit(u16 judgeUnit);
void UnitConverterInit(void);

#endif