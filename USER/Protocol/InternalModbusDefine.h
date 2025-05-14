#ifndef  __InternalModbusDefine_h__
#define  __InternalModbusDefine_h__

/******************************************************************************/
#define   INT_METER_INFO              0x8000       // 仪表控制命令寄存器区
#define   INT_METER_COMMAND           0x8200       // 仪表控制命令寄存器区
#define   INT_METER_PARAMETER         0x8200       // 仪表内部16bit寄存器参数区
#define   INT_METER_CODE              0x8300       // 仪表实时信息区
#define   INT_METER_SYS               0x8500       // 仪表内部32bit寄存器参数区

#define   INT_METER_BASIC             0x8700
#define   INT_METER_BASIC_MASK        0xff00
#define   INT_METER_BASIC_MAX        (INT_METER_BASIC + BASIC_DATA_MAX)

#define   INT_METER_9000              0x9000
#define   INT_METER_A000              0xA000
#define   INT_METER_D000              0xD000
#define   INT_METER_E000              0xE000
#define   INT_METER_F000              0xF000
#define   INT_MASK                    0xFF00

/******************************************************************************/
#define   INT_METER_INFO_MAX          (INT_METER_INFO+0x00ff)
#define   INT_METER_PARA_MAX          (INT_METER_PARA+0x00ff)
#define   INT_METER_CODE_MAX          (INT_METER_CODE+0x00ff)
#define   INT_METER_SYS_MAX           (INT_METER_SYS+0x00ff)
//#define   INT_METER_85FF              +0x00ff)
//#define   INT_METER_86FF              +0x00ff)

/******************************************************************************/
// for factory control
// define start
#define   INT_PARAMETER_PROTOCOL    0x8000           
// Fixed Address for product series
#define   INT_SERIES_BASE           0x8000                                     // [Enable Read And Write]
#define   INT_SERIES_BASE1          INT_SERIES_BASE    
#define   INT_SERIES_BASE2          (INT_SERIES_BASE+1)    
#define   INT_SERIES_BASE3          (INT_SERIES_BASE+2)     
#define   INT_SERIES_BASE4          (INT_SERIES_BASE+3)    
#define   INT_SERIES_BASE5          (INT_SERIES_BASE+4)     
#define   INT_SERIES_BASE6          (INT_SERIES_BASE+5)    
#define   INT_TIME_BASE             (INT_SERIES_BASE+6)                        // [Enable Read And Write]
// Fixed Address for dcoef num
#define   INT_CURVE_NUM             0x8009                                     // [Enable Read And Write] // max:20
#define   INT_CURVE_BASE            0x800A                                     // [Enable Read And Write]
#define   INT_CURVE_WIDTH           3
#define   CURVE_DATA_WIDTH          6
#define   INT_CURVE_NODE1           0x800A
#define   INT_CURVE_NODE2          (INT_CURVE_BASE+3)
#define   INT_CURVE_NODE3          (INT_CURVE_BASE+6)
#define   INT_CURVE_NODE4          (INT_CURVE_BASE+9)
#define   INT_CURVE_NODE5          (INT_CURVE_BASE+12)
#define   INT_CURVE_NODE6          (INT_CURVE_BASE+15)
#define   INT_CURVE_NODE7          (INT_CURVE_BASE+18)
#define   INT_CURVE_NODE8          (INT_CURVE_BASE+21)
#define   INT_CURVE_NODE9          (INT_CURVE_BASE+24)
#define   INT_CURVE_NODE10         (INT_CURVE_BASE+27)
#define   INT_CURVE_NODE11         (INT_CURVE_BASE+30)
#define   INT_CURVE_NODE12         (INT_CURVE_BASE+33)
#define   INT_CURVE_NODE13         (INT_CURVE_BASE+36)
#define   INT_CURVE_NODE14         (INT_CURVE_BASE+39)
#define   INT_CURVE_NODE15         (INT_CURVE_BASE+42)
#define   INT_CURVE_NODE16         (INT_CURVE_BASE+45)
#define   INT_CURVE_NODE17         (INT_CURVE_BASE+48)
#define   INT_CURVE_NODE18         (INT_CURVE_BASE+51)
#define   INT_CURVE_NODE19         (INT_CURVE_BASE+54)
#define   INT_CURVE_NODE20         (INT_CURVE_BASE+57)
#define   INT_CURVE_NODE21         (INT_CURVE_BASE+60)
#define   INT_CURVE_NODE22         (INT_CURVE_BASE+63)
#define   INT_CURVE_NODE23         (INT_CURVE_BASE+66)
#define   INT_CURVE_NODE24         (INT_CURVE_BASE+69)
#define   INT_CURVE_NODE25         (INT_CURVE_BASE+72)
#define   INT_CURVE_NODE26         (INT_CURVE_BASE+75)
#define   INT_CURVE_NODE27         (INT_CURVE_BASE+78)
#define   INT_CURVE_NODE28         (INT_CURVE_BASE+81)
#define   INT_CURVE_NODE29         (INT_CURVE_BASE+84)
#define   INT_CURVE_NODE30         (INT_CURVE_BASE+87)
#define   INT_CURVE_NODE31         (INT_CURVE_BASE+90)
#define   INT_CURVE_NODE32         (INT_CURVE_BASE+93)
#define   INT_CURVE_NODE33         (INT_CURVE_BASE+96)
#define   INT_CURVE_NODE34         (INT_CURVE_BASE+99)
#define   INT_CURVE_NODE35         (INT_CURVE_BASE+102)
#define   INT_CURVE_NODE36         (INT_CURVE_BASE+105)
#define   INT_CURVE_MAX            (INT_CURVE_NODE1 + CURVE_DATA_MAX*3)

//----------------------------------------------------------------------------------------------
#define   INT_FIX_INFO_MAX            0x8200 
#define   INT_REG_BASE                0x8200 
// fixed Read Address
#define   INT_KEY_ID                  0x8200                                    // Fixed Address  write parameter ID Key 0x9600  [Disable Read]
#define   INT_KEY_ID_L                0x8201 
#define   INT_CURVE_TYPE              0x8202                                    // select curve type
#define   INT_RTC_SECOND              0x8203                                    // 0x8203
//#define   INT_SOFT_BUILD_DATE2        0x8204                                  // 0x8203,4,5,6,7,8
//#define   INT_SOFT_BUILD_DATE3        0x8205                                  // 0x8203,4,5,6,7,8
//#define   INT_SOFT_BUILD_DATE4        0x8206                                  // 0x8203,4,5,6,7,8
//#define   INT_SOFT_BUILD_DATE5        0x8207                                  // 0x8203,4,5,6,7,8
//#define   INT_SOFT_BUILD_DATE6        0x8208                                  // 0x8203,4,5,6,7,8
#define   INT_CALIB_FAC               0x820A                                    // 2Byte    [Disable Write]
#define   INT_CALIB_DEPTH             0x820B                                    // 2Byte    [Disable Write]
#define   INT_CALIB_WIDTH             0x820C                                    // 2Byte    [Disable Write]
// Variable Address
#define   INT_COMMAND                 0x820D                                    //internal control start address    [Disable Read]
#define   INT_CONTROL                 0x820D                                    // mode control:9d 45, 9D 00, 55    [Disable Read]
#define   INT_CLEAR_RECORD            0x820E                                    // clear data record:               [Disable Read]
#define   INT_TEST_OFFSET             0x820F                                    //                                  [Disable Read]

//--------------------------------------------------------------------------------------------------------------------------------
// parameter Address
// 固定系统参数定义区
#define   INT_PARAMETER               0x8210                                    // internal parameter write and read address start
#define   INT_PROTOCOL                0x8210                                    // MODBUS Slaver Addr
#define   INT_SLAVER_ADDR             0x8211                                    // MODBUS Slaver Addr
#define   INT_METER_FACTOR            0x8212                                 
#define   INT_GDCF                    0x8213     
#define   INT_MAX_FLOW                0x8214    
#define   INT_OFFSET_GAS              0x8216    
#define   INT_OFFSET_AIR              0x8217 
#define   INT_SAMPLE_PERIOD           0x8218 
#define   INT_HISTORY_PERIOD          0x8219      
#define   INT_PULSE_UNIT              0x821A       
#define   INT_SENSOR_SN               0x821D                                    // 0x821D/0x821E/0x821F
#define   INT_TOTAL_ACC               0x8220                                    // 0x8220-0x8225
#define   INT_CALIB_TA                0x8226                                    // 0x8226
#define   INT_OFFSET_A_GAS            0x8227
#define   INT_OFFSET_A_AIR            0x8228
#define   INT_ATYPE_INDEX_GAIN        0x8229
#define   INT_GDCF_ATYPE              0x822A
#define   INT_GDCF_CTYPE              0x822B
#define   INT_CALIB_PIPE              0x822C
#define   INT_WORK_PIPE               0x822D
#define   INT_WORK_UNIT               0x822E
#define   INT_DIS_LANGUAGE            0x822F 

//==============================================================================
// for 4字节参数内部定义区，预留16个参数区域   // 8240
#define   INT_DWREG_BASE       0x8240                      // 8240
#define   INT_DWREG_1         (INT_DWREG_BASE+0)           // 8240	
#define   INT_DWREG_2         (INT_DWREG_BASE+2)           // 8242	
#define   INT_DWREG_3         (INT_DWREG_BASE+4)           // 8244	
#define   INT_DWREG_4         (INT_DWREG_BASE+6)           // 8246	
#define   INT_DWREG_5         (INT_DWREG_BASE+8)           // 8248	
#define   INT_DWREG_6         (INT_DWREG_BASE+10)           // 824A	
#define   INT_DWREG_7         (INT_DWREG_BASE+12)           // 824C	
#define   INT_DWREG_8         (INT_DWREG_BASE+14)           // 824E	
#define   INT_DWREG_9         (INT_DWREG_BASE+16)           // 8250	
#define   INT_DWREG_10        (INT_DWREG_BASE+18)           // 8252	
#define   INT_DWREG_11        (INT_DWREG_BASE+20)           // 8254	
#define   INT_DWREG_12        (INT_DWREG_BASE+22)           // 8256	
#define   INT_DWREG_13        (INT_DWREG_BASE+24)           // 8258	
#define   INT_DWREG_14        (INT_DWREG_BASE+26)           // 825A	
#define   INT_DWREG_15        (INT_DWREG_BASE+28)           // 825C	
#define   INT_DWREG_16        (INT_DWREG_BASE+30)           // 825E	
#define   INT_DWREG_END       (INT_DWREG_BASE+30)           // 8260	

//#define   INT_DWREG_WIDTH      4
//#define   INT_DWREG_CRC       (INT_DWREG_WIDTH-1) 
//==============================================================================
// for 2字节参数内部定义区: 预留128个参数区域
#define   INT_WREG_BASE       0x8280
#define   INT_WREG_1         (INT_WREG_BASE+0)            // 8280	
#define   INT_WREG_2         (INT_WREG_BASE+1)            // 8281	
#define   INT_WREG_3         (INT_WREG_BASE+2)            // 8282	
#define   INT_WREG_4         (INT_WREG_BASE+3)            // 8283	
#define   INT_WREG_5         (INT_WREG_BASE+4)            // 8284	
#define   INT_WREG_6         (INT_WREG_BASE+5)            // 8285	
#define   INT_WREG_7         (INT_WREG_BASE+6)            // 8286	
#define   INT_WREG_8         (INT_WREG_BASE+7)            // 8287	
#define   INT_WREG_9         (INT_WREG_BASE+8)            // 8288	
#define   INT_WREG_10        (INT_WREG_BASE+9)            // 8289	
#define   INT_WREG_11        (INT_WREG_BASE+10)           // 828A	
#define   INT_WREG_12        (INT_WREG_BASE+11)           // 828B	
#define   INT_WREG_13        (INT_WREG_BASE+12)           // 828C	
#define   INT_WREG_14        (INT_WREG_BASE+13)           // 828D	
#define   INT_WREG_15        (INT_WREG_BASE+14)           // 828E	
#define   INT_WREG_16        (INT_WREG_BASE+15)           // 828F	
#define   INT_WREG_17        (INT_WREG_BASE+16)           // 8290	
#define   INT_WREG_18        (INT_WREG_BASE+17)           // 8291	
#define   INT_WREG_19        (INT_WREG_BASE+18)           // 8292	
#define   INT_WREG_20        (INT_WREG_BASE+19)           // 8293	
#define   INT_WREG_21        (INT_WREG_BASE+20)           // 8294	
#define   INT_WREG_22        (INT_WREG_BASE+21)           // 8295	
#define   INT_WREG_23        (INT_WREG_BASE+22)           // 8296	
#define   INT_WREG_24        (INT_WREG_BASE+23)           // 8297	
#define   INT_WREG_25        (INT_WREG_BASE+24)           // 8298	
#define   INT_WREG_26        (INT_WREG_BASE+25)           // 8299	
#define   INT_WREG_27        (INT_WREG_BASE+26)           // 829A	
#define   INT_WREG_28        (INT_WREG_BASE+27)           // 829B	
#define   INT_WREG_29        (INT_WREG_BASE+28)           // 829C	
#define   INT_WREG_30        (INT_WREG_BASE+29)           // 829D	
#define   INT_WREG_31        (INT_WREG_BASE+30)           // 829E	
#define   INT_WREG_32        (INT_WREG_BASE+31)           // 829F	
#define   INT_WREG_33        (INT_WREG_BASE+32)           // 82A0	
#define   INT_WREG_34        (INT_WREG_BASE+33)           // 82A1	
#define   INT_WREG_35        (INT_WREG_BASE+34)           // 82A2	
#define   INT_WREG_36        (INT_WREG_BASE+35)           // 82A3	
#define   INT_WREG_37        (INT_WREG_BASE+36)           // 82A4	
#define   INT_WREG_38        (INT_WREG_BASE+37)           // 82A5	
#define   INT_WREG_39        (INT_WREG_BASE+38)           // 82A6	
#define   INT_WREG_40        (INT_WREG_BASE+39)           // 82A7	
#define   INT_WREG_41        (INT_WREG_BASE+40)           // 82A8	
#define   INT_WREG_42        (INT_WREG_BASE+41)           // 82A9	
#define   INT_WREG_43        (INT_WREG_BASE+42)           // 82AA	
#define   INT_WREG_44        (INT_WREG_BASE+43)           // 82AB	
#define   INT_WREG_45        (INT_WREG_BASE+44)           // 82AC	
#define   INT_WREG_46        (INT_WREG_BASE+45)           // 82AD	
#define   INT_WREG_47        (INT_WREG_BASE+46)           // 82AE	
#define   INT_WREG_48        (INT_WREG_BASE+47)           // 82AF	
#define   INT_WREG_END       (INT_WREG_BASE+48)
//==============================================================================
// Variable Address(read:MAX 8 Line)
#define   INT_READ_CODE1              0x8300    // flowrate
#define   INT_READ_CODE_MASK          0xfff0
#define   INT_READ_CODE_BASE          INT_READ_CODE1
#define   INT_READ_CODE2             (INT_READ_CODE1 + 1)     // 
#define   INT_READ_CODE3             (INT_READ_CODE2 + 1)     // 
#define   INT_READ_CODE4             (INT_READ_CODE3 + 1)     // 
#define   INT_READ_CODE5             (INT_READ_CODE4 + 1)     // 
#define   INT_READ_CODE6             (INT_READ_CODE5 + 1)     // 
#define   INT_READ_CODE7             (INT_READ_CODE6 + 1)     // 
#define   INT_READ_CODE8             (INT_READ_CODE7 + 1)     //
#define   INT_READ_CODE9             (INT_READ_CODE8 + 1)     // 
#define   INT_READ_CODE10            (INT_READ_CODE9 + 1)     // 
#define   INT_READ_CODE11            (INT_READ_CODE10 + 1)    // 
#define   INT_READ_CODE12            (INT_READ_CODE11 + 1)    // 
#define   INT_READ_CODE13            (INT_READ_CODE12 + 1)    // 
#define   INT_READ_CODE14            (INT_READ_CODE13 + 1)    // 
#define   INT_READ_CODE15            (INT_READ_CODE14 + 1) 
#define   INT_READ_CODE16            (INT_READ_CODE15 + 1) 

#define   INT_SAMPLING_BASE1         (INT_READ_CODE16 + 1 ) // 0x8310
#define   INT_SAMPLING_BASE2         (INT_SAMPLING_BASE1 + 0x10)
#define   INT_SAMPLING_DATA1          INT_SAMPLING_BASE1
#define   INT_SAMPLING_DATA2         (INT_SAMPLING_DATA1+1)
#define   INT_SAMPLING_DATA3         (INT_SAMPLING_DATA1+2)
#define   INT_SAMPLING_DATA4         (INT_SAMPLING_DATA1+3)
#define   INT_SAMPLING_DATA5         (INT_SAMPLING_DATA1+4)
#define   INT_SAMPLING_DATA6         (INT_SAMPLING_DATA1+5)
#define   INT_SAMPLING_DATA7         (INT_SAMPLING_DATA1+6)
#define   INT_SAMPLING_DATA8         (INT_SAMPLING_DATA1+7)
#define   INT_SAMPLING_DATA9         (INT_SAMPLING_DATA1+8)
#define   INT_SAMPLING_DATA10        (INT_SAMPLING_DATA1+9)
#define   INT_SAMPLING_DATA11        (INT_SAMPLING_DATA1+10)
#define   INT_SAMPLING_DATA12        (INT_SAMPLING_DATA1+11)
#define   INT_SAMPLING_DATA13        (INT_SAMPLING_DATA1+12)
#define   INT_SAMPLING_DATA14        (INT_SAMPLING_DATA1+13)
#define   INT_SAMPLING_DATA15        (INT_SAMPLING_DATA1+14)
#define   INT_SAMPLING_DATA16        (INT_SAMPLING_DATA1+15)
#define   INT_SAMPLING_DATA17        (INT_SAMPLING_DATA1+16)
#define   INT_SAMPLING_DATA18        (INT_SAMPLING_DATA1+17)
#define   INT_SAMPLING_DATA19        (INT_SAMPLING_DATA1+18)
#define   INT_SAMPLING_DATA20        (INT_SAMPLING_DATA1+19)
#define   INT_SAMPLING_DATA21        (INT_SAMPLING_DATA1+20)
#define   INT_SAMPLING_DATA22        (INT_SAMPLING_DATA1+21)
#define   INT_SAMPLING_DATA23        (INT_SAMPLING_DATA1+22)
#define   INT_SAMPLING_DATA24        (INT_SAMPLING_DATA1+23)
#define   INT_SAMPLING_DATA25        (INT_SAMPLING_DATA1+24)
#define   INT_SAMPLING_DATA26        (INT_SAMPLING_DATA1+25)
#define   INT_SAMPLING_DATA27        (INT_SAMPLING_DATA1+26)
#define   INT_SAMPLING_DATA28        (INT_SAMPLING_DATA1+27)
#define   INT_SAMPLING_DATA29        (INT_SAMPLING_DATA1+28)
#define   INT_SAMPLING_DATA30        (INT_SAMPLING_DATA1+29)
#define   INT_SAMPLING_DATA31        (INT_SAMPLING_DATA1+30)
#define   INT_SAMPLING_DATA32        (INT_SAMPLING_DATA1+31)
#define   INT_SAMPLING_MAX            INT_SAMPLING_DATA32
#define   SAMPLING_MAX               (INT_SAMPLING_MAX - INT_SAMPLING_DATA1)

/*******************************************************************************/
// Variable Address                    0x8400   // flowrate
// system complier infomation
// For System work state
#define   INT_SYS_STATE                0x8400
#define   INT_SYS_MODE                 0x8401
#define   INT_HARD_STATE               0x8402
#define   INT_SWTICH_STATE             0x8403
#define   INT_SYSTEM_VOLTAGE           0x8404
#define   INT_PRODUCT_MODEL            0x8405// 06 07 08 09 0a // 0b 0c 0d 0e 0f
#define   INT_BUILD_DATE               0x840B
#define   INT_PGA_SCALE                0x8410   // PGA放大倍数
#define   INT_NC_8411                  0x8411   // 曲线标定时的环境温度
#define   INT_FR_PPM                   0x8412   // PPM
#define   INT_STD_TA                   0x8413   // 标准温度 STD 
#define   INT_CODE_COEFF               0x8414   // TR温度系数 内码归一化系数
#define   INT_TA_DELTA                 0x8415   // MCU温度零点差值
#define   INT_BL_FLOW                  0x8416 
#define   INT_DOP_VALUE                0x8417   // 数字电位器内码
#define   INT_BPS                      0x8419   // 校准时BPS

#define   INT_DAC_ADJUST_OUT1          0x841A  // 
#define   INT_DAC_ADJUST_OUT2          0x841B  // 
#define   INT_DAC_ADJUST_OUT3          0x841C  // 
#define   INT_DAC_ADJUST_OVER          0x841D  // 
#define   INT_ZERO_CALIB_COUNTER       0x841E  // 
//==============================================================================
// fixed Read Address
#define   INT_UPDATE_APP               0xDF00
#define   INT_CALIB_CURVE              0xE000

//==============================================================================
#define   WRITEKEY                   0xAA55
#define   INTCMD_NOP                 0  
#define   INTCMD_CPOT_ADJUST         (('C'<<8)+'P')
#define   INTCMD_APOT_ADJUST         (('A'<<8)+'P')
#define   INTCMD_CTYPE_CURVE         (('C'<<8)+'T')
#define   INTCMD_ATYPE_CURVE         (('A'<<8)+'T')
#define   INTCMD_ATYPEFR_CURVE       (('A'<<8)+'F')
#define   INTCMD_MICROFR_CURVE       (('M'<<8)+'F')
#define   INTCMD_DAC_CALIB           (('D'<<8)+'P')

#define   INTCMD_1ST_TABLE           (('N'<<8)+'1')
#define   INTCMD_2ND_TABLE           (('N'<<8)+'2')

#define   INTCMD_USER_MODE           (('U'<<8)+'R')
#define   INTCMD_CALIB_MODE          (('C'<<8)+'L')  // calibration mode      
#define   INTCMD_BATTERY_MODE        (('B'<<8)+'T')  //     
#define   INTCMD_GCF_TEST_MODE       (('G'<<8)+'T')  // 
#define   INTCMD_DEBUG_MODE          (('D'<<8)+'B')  // 

#define   INTCMD_SAVE_SETUP          (('S'<<8)+'F')  // Save the factory setting
#define   INTCMD_RESTORE             (('R'<<8)+'F')  // Restore factory settings
#define   INTCMD_RESET_CORR          (('R'<<8)+'C')  // Restore
#define   INTCMD_ZERO_CALIB_MODE     (('Z'<<8)+'C')  // 0x5A43-23107
   
#define   INTCMD_PRESET_OFFSET       (('P'<<8)+'W')  
#define   INTCMD_CALIB_HTEMP         (('H'<<8)+'T') // 0x4854-18516
#define   INTCMD_CALIB_LTEMP         (('L'<<8)+'T') // 0x4c54-19540
#define   INTCMD_PRESET_OFFSET_END   (('P'<<8)+'D')  
#define   INTCMD_CALIB_HTEMP_END     (('H'<<8)+'D') 
#define   INTCMD_CALIB_LTEMP_END     (('L'<<8)+'D') 

#define   INTCMD_RECOGNITION_TABLE    INTCMD_2ND_TABLE
#define   INTCMD_TA_TABLE             INTCMD_1ST_TABLE

#define   INTCMD_ZERO_CALIB_HEX      0xC1
/************************/
#endif
