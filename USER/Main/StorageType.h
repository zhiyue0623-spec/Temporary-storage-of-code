#ifndef __StorageType_h__
#define __StorageType_h__ 

//==============================================================================
#define   PARA_EEPROM          BIT1
#define   DATA_EEPROM          BIT2
#define   FROCK_EEPROM         BIT1+BIT2+BIT3
//==============================================================================
#define   EEPROM_CHECK_ADR_BASR        60
//------------------------------------------------------------------------------
// Internal EEPROM definition (for EEPROM)
// for all parameter save: lowest bit first
//------------------------------------------------------------------------------
#define   PARAMETER_BASE       0x007D
//------------------------------------------------------------------------------
#define   UPGRADE_APP          (PARAMETER_BASE + 0) 
#define   UPGRADE_APP_WIDTH     3 
#define   UPGRADE_APP_CRC      (UPGRADE_APP_WIDTH - 1)           
//------------------------------------------------------------------------------
// for 0x80 start
#define   PROTOCOL             (UPGRADE_APP + UPGRADE_APP_WIDTH) 
#define   PROTOCOL_WIDTH        2  
#define   PROTOCOL_CRC         (PROTOCOL_WIDTH - 1)       

#define   BAUD_RATE            (PROTOCOL + PROTOCOL_WIDTH)
#define   BAUD_RATE_WIDTH       2  
#define   BAUD_RATE_CRC        (BAUD_RATE_WIDTH - 1)

#define   SLAVER_ADDR          (BAUD_RATE + BAUD_RATE_WIDTH)  
#define   SLAVER_ADDR_WIDTH     3
#define   SLAVER_ADDR_CRC      (SLAVER_ADDR_WIDTH - 1)
//------------------------------------------------------------------------------
#define   METER_FACTOR         (SLAVER_ADDR    + SLAVER_ADDR_WIDTH)  
#define   METER_FACTOR_WIDTH    3 
#define   METER_FACTOR_CRC     (METER_FACTOR_WIDTH - 1)

#define   GDCF_FACTOR          (METER_FACTOR   + METER_FACTOR_WIDTH)
#define   GDCF_FACTOR_WIDTH     3 
#define   GDCF_FACTOR_CRC      (GDCF_FACTOR_WIDTH - 1)
//------------------------------------------------------------------------------
#define   WORK_UNIT            (GDCF_FACTOR + GDCF_FACTOR_WIDTH) 
#define   WORK_UNIT_WIDTH       3 
#define   WORK_UNIT_CRC        (WORK_UNIT_WIDTH - 1)
//------------------------------------------------------------------------------
#define   DIS_LANGUAGE         (WORK_UNIT + WORK_UNIT_WIDTH)    
#define   DIS_LANGUAGE_WIDTH    2 
#define   DIS_LANGUAGE_CRC     (DIS_LANGUAGE_WIDTH - 1)

#define   DIS_MOD              (DIS_LANGUAGE + DIS_LANGUAGE_WIDTH)    
#define   DIS_MOD_WIDTH         2 
#define   DIS_MOD_CRC          (DIS_MOD_WIDTH - 1)

#define   DIS_ANX              (DIS_MOD + DIS_MOD_WIDTH)    
#define   DIS_ANX_WIDTH         2 
#define   DIS_ANX_CRC          (DIS_ANX_WIDTH - 1)
//------------------------------------------------------------------------------
#define   COM_DECIMAL_POINT    (DIS_ANX + DIS_ANX_WIDTH) 
#define   COM_DECIMAL_WIDTH     2 
#define   COM_DECIMAL_CRC      (COM_DECIMAL_WIDTH - 1)
//------------------------------------------------------------------------------
#define   OFFSET_GAS           (COM_DECIMAL_POINT + COM_DECIMAL_WIDTH)  
#define   OFFSET_GAS_WIDTH      3 
#define   OFFSET_GAS_CRC       (OFFSET_GAS_WIDTH - 1)

#define   OFFSET_AIR           (OFFSET_GAS + OFFSET_GAS_WIDTH)   
#define   OFFSET_AIR_WIDTH      3 
#define   OFFSET_AIR_CRC       (OFFSET_AIR_WIDTH - 1)
//------------------------------------------------------------------------------
#define   SAMPLE_PERIOD        (OFFSET_AIR        + OFFSET_AIR_WIDTH)    
#define   SAMPLE_PERIOD_WIDTH   2 
#define   SAMPLE_PERIOD_CRC    (SAMPLE_PERIOD_WIDTH - 1)
//------------------------------------------------------------------------------
#define   MAX_FLOW             (SAMPLE_PERIOD + SAMPLE_PERIOD_WIDTH)     
#define   MAX_FLOW_WIDTH        5 
#define   MAX_FLOW_CRC         (MAX_FLOW_WIDTH - 1)
//------------------------------------------------------------------------------
#define   CALIB_TEMPERATURE        (MAX_FLOW  + MAX_FLOW_WIDTH) 
#define   CALIB_TEMPERATURE_WIDTH   3 
#define   CALIB_TEMPERATURE_CRC    (CALIB_TEMPERATURE_WIDTH - 1)
//------------------------------------------------------------------------------
#define   SENSOR_SN_BASE       (CALIB_TEMPERATURE + CALIB_TEMPERATURE_WIDTH)    
#define   SENSOR_SN_DEPTH      6  
//------------------------------------------------------------------------------
#define   SERIES_BASE          (SENSOR_SN_BASE + SENSOR_SN_DEPTH)               
#define   SERIES_DEPTH         12  
//------------------------------------------------------------------------------
#define   REVERSE_SCALE        (SERIES_BASE + SERIES_DEPTH)
#define   REVERSE_SCALE_WIDTH   3 
#define   REVERSE_SCALE_CRC    (REVERSE_SCALE_WIDTH - 1)
//------------------------------------------------------------------------------
#define   ZERO_SUPPRESSION     (REVERSE_SCALE + REVERSE_SCALE_WIDTH)
#define   ZERO_SUPPRESSION_WIDTH   3 
#define   ZERO_SUPPRESSION_CRC (ZERO_SUPPRESSION_WIDTH - 1)
//------------------------------------------------------------------------------
#define   GCF_A                (ZERO_SUPPRESSION + ZERO_SUPPRESSION_WIDTH)
#define   GCF_A_WIDTH           5 
#define   GCF_A_CRC            (GCF_A_WIDTH - 1)

#define   GCF_B                (GCF_A + GCF_A_WIDTH)
#define   GCF_B_WIDTH           3 
#define   GCF_B_CRC            (GCF_B_WIDTH - 1)

#define   GCF_C                (GCF_B + GCF_B_WIDTH)
#define   GCF_C_WIDTH           5 
#define   GCF_C_CRC            (GCF_C_WIDTH - 1)
//------------------------------------------------------------------------------
#define   PULSE_UNIT           (GCF_ATYPE + GCF_ATYPE_WIDTH)
#define   PULSE_UNIT_WIDTH      3   
#define   PULSE_UNIT_CRC       (PULSE_UNIT_WIDTH-1)

#define   PULSE_LEVEL          (PULSE_UNIT + PULSE_UNIT_WIDTH)
#define   PULSE_LEVEL_WIDTH     2    
#define   PULSE_LEVEL_CRC      (PULSE_LEVEL_WIDTH-1)
//------------------------------------------------------------------------------
#define   HIGH_FLOW_ALARM      (PULSE_LEVEL + PULSE_LEVEL_WIDTH)
#define   HIGH_FLOW_ALARM_WIDTH  5
#define   HIGH_FLOW_ALARM_CRC  (HIGH_FLOW_ALARM_WIDTH-1)

#define   LOW_FLOW_ALARM       (HIGH_FLOW_ALARM + HIGH_FLOW_ALARM_WIDTH)
#define   LOW_FLOW_ALARM_WIDTH  5
#define   LOW_FLOW_ALARM_CRC   (LOW_FLOW_ALARM_WIDTH-1)

#define   ALARM_FUN            (LOW_FLOW_ALARM + LOW_FLOW_ALARM_WIDTH)
#define   ALARM_FUN_WIDTH       3
#define   ALARM_FUN_CRC        (ALARM_FUN_WIDTH-1)

#define   ALARM_DELAY          (ALARM_FUN + ALARM_FUN_WIDTH)
#define   ALARM_DELAY_WIDTH     3
#define   ALARM_DELAY_CRC      (ALARM_DELAY_WIDTH-1)
//------------------------------------------------------------------------------
#define   OFFSET_PRESSURE      (ALARM_DELAY + ALARM_DELAY_WIDTH)
#define   OFFSET_PRESSURE_WIDTH  3
#define   OFFSET_PRESSURE_CRC  (OFFSET_PRESSURE_WIDTH-1)

#define   OFFSET_PRESSURE_V      (OFFSET_PRESSURE + OFFSET_PRESSURE_WIDTH)
#define   OFFSET_PRESSURE_V_WIDTH  3
#define   OFFSET_PRESSURE_V_CRC  (OFFSET_PRESSURE_V_WIDTH-1)

#define   HIGH_PRESS_ALARM     (OFFSET_PRESSURE_V + OFFSET_PRESSURE_V_WIDTH)
#define   HIGH_PRESS_ALARM_WIDTH 5
#define   HIGH_PRESS_ALARM_CRC (HIGH_PRESS_ALARM_WIDTH-1)

#define   LOW_PRESS_ALARM      (HIGH_PRESS_ALARM + HIGH_PRESS_ALARM_WIDTH)
#define   LOW_PRESS_ALARM_WIDTH 5
#define   LOW_PRESS_ALARM_CRC  (LOW_PRESS_ALARM_WIDTH-1)
//------------------------------------------------------------------------------
#define   KEY_PASSWORD         (LOW_PRESS_ALARM + LOW_PRESS_ALARM_WIDTH)
#define   KEY_PASSWORD_WIDTH    5
#define   KEY_PASSWORD_CRC     (KEY_PASSWORD_WIDTH-1)
//------------------------------------------------------------------------------
#define   FILTER_DEPTH         (KEY_PASSWORD + KEY_PASSWORD_WIDTH)
#define   FILTER_DEPTH_WIDTH    3
#define   FILTER_DEPTH_CRC     (FILTER_DEPTH_WIDTH-1)
//------------------------------------------------------------------------------
#define   CTYPE_WIPER          (FILTER_DEPTH + FILTER_DEPTH_WIDTH)
#define   CTYPE_WIPER_WIDTH     2
#define   CTYPE_WIPER_CRC      (CTYPE_WIPER_WIDTH-1)

#define   ATYPE_WIPER          (CTYPE_WIPER + CTYPE_WIPER_WIDTH)
#define   ATYPE_WIPER_WIDTH     2
#define   ATYPE_WIPER_CRC      (ATYPE_WIPER_WIDTH-1)
//------------------------------------------------------------------------------
#define   TXD_BASE             (ATYPE_WIPER + ATYPE_WIPER_WIDTH)  
#define   TXD_BASE_WIDTH        3
#define   TXD_BASE_CRC         (TXD_BASE_WIDTH-1)

#define   TXD_LEN              (TXD_BASE + TXD_BASE_WIDTH)  
#define   TXD_LEN_WIDTH        3
#define   TXD_LEN_CRC          (TXD_LEN_WIDTH-1)

#define   TXD_TIME             (TXD_LEN + TXD_LEN_WIDTH)  
#define   TXD_TIME_WIDTH        3
#define   TXD_TIME_CRC         (TXD_TIME_WIDTH-1)
//------------------------------------------------------------------------------
// for hardware config
#define   SYS_LCD              (TXD_TIME + TXD_TIME_WIDTH)   
#define   SYS_LCD_WIDTH         2
#define   SYS_LCD_CRC          (SYS_LCD_WIDTH-1)

#define   PRESS_MOD            (SYS_LCD + SYS_LCD_WIDTH) 
#define   PRESS_MOD_WIDTH       2
#define   PRESS_MOD_CRC        (PRESS_MOD_WIDTH-1)

#define   SYS_LOOP_CHIP        (PRESS_MOD + PRESS_MOD_WIDTH)
#define   SYS_LOOP_CHIP_WIDTH   2
#define   SYS_LOOP_CHIP_CRC    (SYS_LOOP_CHIP_WIDTH - 1)
//------------------------------------------------------------------------------
// for tempreture config
#define   TEMP_FACTOR          (SYS_LOOP_CHIP + SYS_LOOP_CHIP_WIDTH)
#define   TEMP_FACTOR_WIDTH     2    
#define   TEMP_FACTOR_CRC      (TEMP_FACTOR_WIDTH-1)  
//------------------------------------------------------------------------------
// for IO config
#define   OUTPUT_IO_CONFIG          (TEMP_FACTOR + TEMP_FACTOR_WIDTH)  
#define   OUTPUT_IO_CONFIG_WIDTH     3    
#define   OUTPUT_IO_CONFIG_CRC      (OUTPUT_IO_CONFIG_WIDTH-1)  
//------------------------------------------------------------------------------
#define   STATIC_LOW_TA        (NRH_HIGH + NRH_HIGH_WIDTH)  
#define   STATIC_LOW_TA_WIDTH   3
#define   STATIC_LOW_TA_CRC    (STATIC_LOW_TA_WIDTH-1)  

#define   STATIC_HIGH_TA       (STATIC_LOW_TA + STATIC_LOW_TA_WIDTH)  
#define   STATIC_HIGH_TA_WIDTH  3
#define   STATIC_HIGH_TA_CRC   (STATIC_HIGH_TA_WIDTH-1)  
//------------------------------------------------------------------------------
#define   TA_CORRECT           (STATIC_HIGH_TA + STATIC_HIGH_TA_WIDTH)          // for STD TA temperature
#define   TA_CORRECT_WIDTH     3      
#define   TA_CORRECT_CRC       (TA_CORRECT_WIDTH-1)      

#define   TA_DELTA             (TA_CORRECT + TA_CORRECT_WIDTH)                  // for PCB temperature
#define   TA_DELTA_WIDTH       3      
#define   TA_DELTA_CRC         (TA_DELTA_WIDTH-1)      
//------------------------------------------------------------------------------
#define   CODE_CORREF          (TA_DELTA + TA_DELTA_WIDTH)                      // for PCB temperature
#define   CODE_CORREF_WIDTH     3      
#define   CODE_CORREF_CRC      (CODE_CORREF_WIDTH-1)      

#define   TGAS_DELTA           (CODE_CORREF + CODE_CORREF_WIDTH)                // for PCB temperature
#define   TGAS_DELTA_WIDTH      3      
#define   TGAS_DELTA_CRC       (TGAS_DELTA_WIDTH-1)      
//------------------------------------------------------------------------------
#define   DAC_CALIBH           (RES_FACTOR + RES_FACTOR_WIDTH)                  // for PCB temperature
#define   DAC_CALIBH_WIDTH      3      
#define   DAC_CALIBH_CRC       (DAC_CALIBH_WIDTH-1)     

#define   DAC_CALIBM           (DAC_CALIBH + DAC_CALIBH_WIDTH)                  // for PCB temperature
#define   DAC_CALIBM_WIDTH      3      
#define   DAC_CALIBM_CRC       (DAC_CALIBM_WIDTH-1)     

#define   DAC_CALIBL           (DAC_CALIBM + DAC_CALIBM_WIDTH)                  // for PCB temperature
#define   DAC_CALIBL_WIDTH      3      
#define   DAC_CALIBL_CRC       (DAC_CALIBL_WIDTH-1)     
//------------------------------------------------------------------------------
#define   MASS_DENSITY         (DAC_CALIBL + DAC_CALIBL_WIDTH)
#define   MASS_DENSITY_WIDTH    3 
#define   MASS_DENSITY_CRC     (MASS_DENSITY_WIDTH - 1)
//------------------------------------------------------------------------------
#define   CUTOFF_FLOW_RATIO         (MASS_DENSITY + MASS_DENSITY_WIDTH) 
#define   CUTOFF_FLOW_RATIO_WIDTH   3 
#define   CUTOFF_FLOW_RATIO_CRC     (CUTOFF_FLOW_WIDTH - 1)

#define   PRESS_FS            (CUTOFF_FLOW_RATIO + CUTOFF_FLOW_RATIO_WIDTH) 
#define   PRESS_FS_WIDTH       5
#define   PRESS_FS_CRC        (PRESS_FS_WIDTH-1)
//------------------------------------------------------------------------------
#define   TX_DELAY            (PRESS_FS + PRESS_FS_WIDTH) 
#define   TX_DELAY_WIDTH       3
#define   TX_DELAY_CRC        (TX_DELAY_WIDTH-1)

//------------------------------------------------------------------------------
#define   PARAMETER_DIFINE_OVER   (TX_DELAY + TX_DELAY_WIDTH) 
//******************************************************************************
#if(PARAMETER_DIFINE_OVER >= 0x180)
#pragma message("**[Error]** [PARAMETER_DIFINE] Parameter address definitions overlap!")
#endif
//******************************************************************************
// for modbus map setup
#define   MAP_SET1             0x180
#define   MAP_SET_WIDTH        3
#define   MAP_SET_CRC         (MAP_SET_WIDTH-1)
#define   MAP_SET2            (MAP_SET1  + MAP_SET_WIDTH)
#define   MAP_SET3            (MAP_SET2  + MAP_SET_WIDTH)
#define   MAP_SET4            (MAP_SET3  + MAP_SET_WIDTH)
#define   MAP_SET5            (MAP_SET4  + MAP_SET_WIDTH)
#define   MAP_SET6            (MAP_SET5  + MAP_SET_WIDTH)
#define   MAP_SET7            (MAP_SET6  + MAP_SET_WIDTH)
#define   MAP_SET8            (MAP_SET7  + MAP_SET_WIDTH)
#define   MAP_SET9            (MAP_SET8  + MAP_SET_WIDTH)
#define   MAP_SET10           (MAP_SET9  + MAP_SET_WIDTH)
#define   MAP_SET11           (MAP_SET10 + MAP_SET_WIDTH)
#define   MAP_SET12           (MAP_SET11 + MAP_SET_WIDTH)
#define   MAP_SET13           (MAP_SET12 + MAP_SET_WIDTH)
#define   MAP_SET14           (MAP_SET13 + MAP_SET_WIDTH)
#define   MAP_SET15           (MAP_SET14 + MAP_SET_WIDTH)
#define   MAP_SET16           (MAP_SET15 + MAP_SET_WIDTH)
#define   MAP_SET17           (MAP_SET16 + MAP_SET_WIDTH)
#define   MAP_SET18           (MAP_SET17 + MAP_SET_WIDTH)
#define   MAP_SET19           (MAP_SET18 + MAP_SET_WIDTH)
#define   MAP_SET20           (MAP_SET19 + MAP_SET_WIDTH)
#define   MAP_SET21           (MAP_SET20 + MAP_SET_WIDTH)
#define   MAP_SET22           (MAP_SET21 + MAP_SET_WIDTH)
#define   MAP_SET23           (MAP_SET22 + MAP_SET_WIDTH)
#define   MAP_SET24           (MAP_SET23 + MAP_SET_WIDTH)
#define   MAP_SET25           (MAP_SET24 + MAP_SET_WIDTH)
#define   MAP_SET26           (MAP_SET25 + MAP_SET_WIDTH)
#define   MAP_SET27           (MAP_SET26 + MAP_SET_WIDTH)
#define   MAP_SET28           (MAP_SET27 + MAP_SET_WIDTH)
#define   MAP_SET29           (MAP_SET28 + MAP_SET_WIDTH)
#define   MAP_SET30           (MAP_SET29 + MAP_SET_WIDTH)
#define   MAP_SET31           (MAP_SET30 + MAP_SET_WIDTH)
#define   MAP_SET32           (MAP_SET31 + MAP_SET_WIDTH)
#define   MAP_SET33           (MAP_SET32 + MAP_SET_WIDTH)
#define   MAP_SET34           (MAP_SET33 + MAP_SET_WIDTH)
#define   MAP_SET35           (MAP_SET34 + MAP_SET_WIDTH)
#define   MAP_SET36           (MAP_SET35 + MAP_SET_WIDTH)
#define   MAP_SET37           (MAP_SET36 + MAP_SET_WIDTH)
#define   MAP_SET38           (MAP_SET37 + MAP_SET_WIDTH)
#define   MAP_SET39           (MAP_SET38 + MAP_SET_WIDTH)
#define   MAP_SET40           (MAP_SET39 + MAP_SET_WIDTH)
#define   MAP_SET41           (MAP_SET40 + MAP_SET_WIDTH)
#define   MAP_SET42           (MAP_SET41 + MAP_SET_WIDTH)
#define   MAP_SET43           (MAP_SET42 + MAP_SET_WIDTH)
#define   MAP_SET44           (MAP_SET43 + MAP_SET_WIDTH)
#define   MAP_SET45           (MAP_SET44 + MAP_SET_WIDTH)
#define   MAP_SET46           (MAP_SET45 + MAP_SET_WIDTH)
#define   MAP_SET47           (MAP_SET46 + MAP_SET_WIDTH)
#define   MAP_SET48           (MAP_SET47 + MAP_SET_WIDTH)
#define   MAP_SET_DIFINE_END  (MAP_SET48 + MAP_SET_WIDTH)
//******************************************************************************
#if(MAP_SET_DIFINE_END >= 0x220)
#pragma message("**[Error]** [MAP_SET] Parameter address definitions overlap!")
#endif
//******************************************************************************
#define   DCOEF_NUM            0x220                                            // EEPROM address for the number of intervals for device coefficients
#define   DCOEF_NUM_WIDTH      2                                                // 2byte
#define   DCOEF_NUM_CRC        (DCOEF_NUM_WIDTH-1)                              // 2byte

#define   DCOEF_UNIT           (DCOEF_NUM+DCOEF_NUM_WIDTH) 
#define   DCOEF_UNIT_WIDTH     2

#define   DCOEF_BASE           (DCOEF_UNIT+DCOEF_UNIT_WIDTH)                    
#define   DCOEF_DATA_WIDTH     6
#define   DCOEF_WIDTH          7                                                // DCOEF_WIDTH byte required for each device coefficient data
#define   DCOEF_CRC            (DCOEF_WIDTH-1) 
#define   DCOEF_MAX            16                                               // the max allowable number of intervals for for device coefficients
#define   DCOEF_DIFINE_END     (DCOEF_BASE+DCOEF_MAX*DCOEF_WIDTH)
// DCOEF FORMAT
// CRC + NODE1(3Byte) + Vaule(2Byte)
//******************************************************************************
#if(DCOEF_DIFINE_END >= 0x300)
#pragma message("**[Error]** [DCOEF_DIFINE] Parameter address definitions overlap!")
#endif

//******************************************************************************
#define   PARAMETER_0X300_START           0x300
// 存储区域根据产品不同存储不同，主要是涉及到MEMS参数及产品特殊参数，不太通用的
//------------------------------------------------------------------------------
#define   INT_DWREG_WIDTH         5
#define   INT_DWREG_CRC          (INT_DWREG_WIDTH-1) 
#define   INT_DWREG1_ADR          PARAMETER_0X300_START
#define   INT_DWREG2_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 1)
#define   INT_DWREG3_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 2)
#define   INT_DWREG4_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 3)
#define   INT_DWREG5_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 4)
#define   INT_DWREG6_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 5)
#define   INT_DWREG7_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 6)
#define   INT_DWREG8_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 7)
#define   INT_DWREG9_ADR         (INT_DWREG1_ADR + INT_DWREG_WIDTH * 8)
#define   INT_DWREG10_ADR        (INT_DWREG1_ADR + INT_DWREG_WIDTH * 9)
#define   INT_DWREG11_ADR        (INT_DWREG1_ADR + INT_DWREG_WIDTH * 10)
#define   INT_DWREG12_ADR        (INT_DWREG1_ADR + INT_DWREG_WIDTH * 11)
#define   INT_DWREG13_ADR        (INT_DWREG1_ADR + INT_DWREG_WIDTH * 12)
#define   INT_DWREG14_ADR        (INT_DWREG1_ADR + INT_DWREG_WIDTH * 13)
#define   INT_DWREG15_ADR        (INT_DWREG1_ADR + INT_DWREG_WIDTH * 14)
#define   INT_DWREG16_ADR        (INT_DWREG1_ADR + INT_DWREG_WIDTH * 15)
#define   INT_DWREG_ADR_END      (INT_DWREG1_ADR + INT_DWREG_WIDTH * 16)
//------------------------------------------------------------------------------
#define   INT_WREG_WIDTH         3
#define   INT_WREG_CRC          (INT_WREG_WIDTH-1) 
#define   INT_WREG1_ADR         (INT_DWREG_ADR_END)
#define   INT_WREG2_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 1)
#define   INT_WREG3_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 2)
#define   INT_WREG4_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 3)
#define   INT_WREG5_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 4)
#define   INT_WREG6_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 5)
#define   INT_WREG7_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 6)
#define   INT_WREG8_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 7)
#define   INT_WREG9_ADR         (INT_WREG1_ADR + INT_WREG_WIDTH * 8)
#define   INT_WREG10_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 9)
#define   INT_WREG11_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 10)
#define   INT_WREG12_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 11)
#define   INT_WREG13_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 12)
#define   INT_WREG14_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 13)
#define   INT_WREG15_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 14)
#define   INT_WREG16_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 15)
#define   INT_WREG17_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 16)
#define   INT_WREG18_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 17)
#define   INT_WREG19_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 18)
#define   INT_WREG20_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 19)
#define   INT_WREG21_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 20)
#define   INT_WREG22_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 21)
#define   INT_WREG23_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 22)
#define   INT_WREG24_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 23)
#define   INT_WREG25_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 24)
#define   INT_WREG26_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 25)
#define   INT_WREG27_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 26)
#define   INT_WREG28_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 27)
#define   INT_WREG29_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 28)
#define   INT_WREG30_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 29)
#define   INT_WREG31_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 30)
#define   INT_WREG32_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 31)
#define   INT_WREG33_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 32)
#define   INT_WREG34_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 33)
#define   INT_WREG35_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 34)
#define   INT_WREG36_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 35)
#define   INT_WREG37_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 36)
#define   INT_WREG38_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 37)
#define   INT_WREG39_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 38)
#define   INT_WREG40_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 39)
#define   INT_WREG41_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 40)
#define   INT_WREG42_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 41)
#define   INT_WREG43_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 42)
#define   INT_WREG44_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 43)
#define   INT_WREG45_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 44)
#define   INT_WREG46_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 45)
#define   INT_WREG47_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 46)
#define   INT_WREG48_ADR        (INT_WREG1_ADR + INT_WREG_WIDTH * 47)
#define   INT_WREG_ADR_END      (INT_WREG1_ADR + INT_WREG_WIDTH * 48)  

//------------------------------------------------------------------------------
#define   PARAMETER_0X300_END   (INT_WREG_ADR_END)
//******************************************************************************
#if(PARAMETER_0X300_END >= 0x400)
#pragma message("**[Error]** [PARAMETER_0X300] Parameter address definitions overlap!")
#endif

//******************************************************************************
#define   TACURVE_NUM             0x400
#define   TACURVE_NUM_WIDTH       2                                             // 2byte
#define   TACURVE_NUM_CRC         (TACURVE_NUM_WIDTH-1)                         // 2byte

#define   TACURVE_DATA_BASE      (TACURVE_NUM+TACURVE_NUM_WIDTH)
#define   TACURVE_DATA_WIDTH      5    
#define   TACURVE_DATA_CRC       (TACURVE_DATA_WIDTH-1)

#define   CURVE_DATA_MAX           36
#define   TACURVE_DATA_DIFINE_END (TACURVE_DATA_BASE+CURVE_DATA_MAX*TACURVE_DATA_WIDTH)
//******************************************************************************
#if(TACURVE_DATA_DIFINE_END >= 0x500)
#pragma message("**[Error]** [TACURVE_DATA] Parameter address definitions overlap!")
#endif

//******************************************************************************
#define   ATYPECURVE_NUM           0x500
#define   ATYPECURVE_NUM_WIDTH     2                                             // 2byte
#define   ATYPECURVE_NUM_CRC      (ATYPECURVE_NUM_WIDTH-1)                       // 2byte

#define   ATYPECURVE_DATA_BASE        (ATYPECURVE_NUM+ATYPECURVE_NUM_WIDTH)
#define   ATYPECURVE_DATA_WIDTH        5    
#define   ATYPECURVE_DATA_CRC         (ATYPECURVE_DATA_WIDTH-1)
#define   ATYPECURVE_DATA_DIFINE_END  (ATYPECURVE_DATA_BASE+CURVE_DATA_MAX*ATYPECURVE_DATA_WIDTH)
//******************************************************************************
#define   PARAMETER_END          0x0600
//------------------------------------------------------------------------------
#if(DCOEF_DIFINE_END >= 0x600)
#pragma message("**[Error]** [ATYPE_CURVE_DATA] Parameter address definitions overlap!")
#endif

//******************************************************************************
// ACC record define
// ACC Data save
// For EEPROM(< 0x0200)
#define   REC_BASE                0x0600                                        // the start EEPROM address of acc data
#define   REC_WIDTH               16
#define   BLOCK_WIDTH             7                                             // 0x100(256) + 14*4 = 0x138(312)
//#define   BLOCK2_START            0x140                                       // 0x180(256) + 14*4 = 0x1B8
#define   REC_DEPTH               64 
#define   REC_DEPTH_MASK         (REC_DEPTH-1)
#define   ACC_REC_DEFINE_END     (REC_BASE+REC_DEPTH*REC_WIDTH)

//******************************************************************************
#define   REC_BASE_BLOCK2         0x0A00
//******************************************************************************
#if(ACC_REC_DEFINE_END >= 0x1000)
#pragma message("**[Error]** [ATYPE_CURVE_DATA] Parameter address definitions overlap!")
#endif
//******************************************************************************
// calibration data start address
//******************************************************************************
#if(ENABLE_FLASH_CALIB_DATA)
#define   CALI_DATA_ADDR         0x0800b800   
#else
#define   CALI_DATA_ADDR         0x1000                                           // for EEPROM store calibration data start addr
#endif
//******************************************************************************

//备份参数区
#define  PARAMETER_BACKUP_ADDR_BASE    0xF000
#define  PARAMETER_MAX                 (PARAMETER_END - PARAMETER_BASE)
#define  SAVE_PARA_MAX                 40                                       // (page = 64byte, 4*64=0x100)

//******************************************************************************
// for BootLoader and upgrade programm
//==============================================================================
#define  FLASH_INFO_OFFSET     0x08080000   
#define  PARA_LEN             (UPGRADE_APP_WIDTH+PROTOCOL_WIDTH+BAUD_RATE_WIDTH+SLAVER_ADDR_WIDTH)

#endif
