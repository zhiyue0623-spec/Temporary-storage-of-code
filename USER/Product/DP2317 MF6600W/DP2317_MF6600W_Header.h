
/********************************************************************************************************/
#ifndef __DP2317_MF6600W_Header_h__
#define __DP2317_MF6600W_Header_h__

#define   PRODUCT_MOD   "MF6600W"
#define   VER_MV         3
#define   VER_SV         0
#define   VER_RV         0
#define   VER_BV         4
#define   BUILD_MV      "20250318"
#define   VERSION       "3004.250318"
/*******************************************************************************
*******************************************************************************/
//******************************************************************************
// Function selection
//******************************************************************************
// for design core

#define		FIDX													0
#define		RGIDX													1
#define		RRIDX													2
#define		LVDU													3
#define		NVDU													4
#define		NRR														5
#define		NIDX													6
#define		TPCB													7
#define		TGAS													8
#define		TRH														9
#define		BATT													10
#define		LVHH													11
#define		LVRH													12
#define		NVHH													13
#define		NVRH													14
#define		LVOL													15
#define		NVOL													16
#define		LRH														17
#define		NRH														18
#define		PORH													19
#define		PDRH													20
#define		CVHH													21
#define		DVHH													22
#define		VHPA													23
#define		PATO													24
#define		SDT														25
#define		NIRH													26
#define		TCOE													27
#define		RRVOL													28
#define		PRSS													29
#define		FR_H													30
#define		FR_L													31
#define		ANX														32
#define		ANX_MASK											ANX-1
/***************************************************/





#define TEMPRETURE_OFFSET								10000

#define VREF														2048
#define VREF_BIT												32768
#define VREF_VCM												0

#define VDD															3000


//******************************************************************************
// 硬件功能定义
#define ENABLE_USE_UART               	1
#define ENABLE_USE_UART1              	1

#define SAMPLE_LOOP_MAX									16
#define SAMPLE_LOOP_SHIELD							0x0f

#define NUMBER_OF_SAMPLING_ANX					64//32//64
#define SHIFT_OF_SAMPLING_ANX						6//5//6

// 采样通道
#define SAMPLE_MCU_VDD_CHN 							ADC_CHANNEL_VREFINT
#define SAMPLE_MCU_TEMP_CHN 						ADC_CHANNEL_TEMPSENSOR
#define SAMPLE_BATTERY_CHN 							ADC_CHANNEL_1									
//#define SAMPLE_VRH_CHN 									ADC_CHANNEL_1


// 系统循环采样顺序
#define SAMPLE_ANX1 										SAMPLE_MCU_VDD_CHN // VDD
#define SAMPLE_ANX2 										SAMPLE_MCU_TEMP_CHN
#define SAMPLE_ANX3 										SAMPLE_MCU_VDD_CHN
#define SAMPLE_ANX4 										SAMPLE_MCU_TEMP_CHN
#define SAMPLE_ANX5 										SAMPLE_MCU_VDD_CHN
#define SAMPLE_ANX6 										SAMPLE_MCU_TEMP_CHN
#define SAMPLE_ANX7 										SAMPLE_MCU_VDD_CHN
#define SAMPLE_ANX8 										SAMPLE_MCU_TEMP_CHN
#define SAMPLE_ANX9 										SAMPLE_MCU_VDD_CHN
#define SAMPLE_ANX10 										SAMPLE_MCU_TEMP_CHN
#define SAMPLE_ANX11 										SAMPLE_MCU_VDD_CHN
#define SAMPLE_ANX12 										SAMPLE_MCU_TEMP_CHN
#define SAMPLE_ANX13 										SAMPLE_MCU_VDD_CHN
#define SAMPLE_ANX14 										SAMPLE_MCU_TEMP_CHN
#define SAMPLE_ANX15 										SAMPLE_MCU_VDD_CHN
#define SAMPLE_ANX16 										SAMPLE_MCU_TEMP_CHN




//EEPROM内存划分
#define EEPROM_MEM_BASE									0x0A
#define SYSCLK_MEM_ADD									EEPROM_MEM_BASE+0									//存储系统时钟频率
#define SYSCLK_MEM_SIZE									2

#define RTCCLK_MEM_ADD									SYSCLK_MEM_ADD+SYSCLK_MEM_SIZE		//存储RTC唤醒周期
#define RTCCLK_MEM_SIZE									2

//for calibration
#define CODE1														FR_H
#define CODE2														FR_L
#define CODE3														FR_H
#define CODE4														FR_H
#define CODE5														FR_H
#define CODE6														FR_H
#define CODE7														FR_H
#define CODE8														FR_H
#define CODE9														FR_H
#define CODE10													FR_H
#define CODE11													FR_H
#define CODE12													FR_H
#define CODE13													FR_H
#define CODE14													FR_H
#define CODE15													FR_H
#define CODE16													FR_H

//----------------------------------------------------------------------
#define DATA_COMP_FAC										3														//压缩率
#define CALIB_WIDTH											EEPROM_PAGE_BYTE_SIZE				//一帧的字节数
#define CALIB_DEPTH											1125										
#define MAX_OPERATE_DEPTH								(CALIB_DEPTH/DATA_COMP_FAC)	//需要多少帧发完
#define MAX_INDEX												24000
#define EEPROM_BIT											(MAX_INDEX/DATA_COMP_FAC)


#endif
