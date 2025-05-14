#ifndef __mcuSystemClock_h__
#define __mcuSystemClock_h__


typedef enum{
	SYSCLK_4M 		= 4,
	SYSCLK_32M 		= 32,
	RTCCLK_125MS	= 125,
	RTCCLK_250MS	= 250,
	RTCCLK_500MS	= 500,
	RTCCLK_1000MS	= 1000,
	RTCCLK_2000MS	= 2000,
	RTCCLK_4000MS	= 4000,
	#if SPI_EN
	SPICLK_4M 		= SPI_BAUDRATEPRESCALER_4,
	SPICLK_32M		= SPI_BAUDRATEPRESCALER_32,
	#endif
}CLKType;

typedef struct
{
  u16 sysclk_flag:      1;
  u16 rtcclk_flag:    	1;
} __CLKType_HandleBitTypeDef;

typedef struct{
  u16 sysclk;
  u16 spiclk;
	u16 rtcclk;
	__CLKType_HandleBitTypeDef	state;
}__CLKType_HandleTypeDef;




extern __CLKType_HandleTypeDef clocktype;



//void SystemClock_Reconfig(u32 sysHSIDiv);
void SystemClock_Reconfig(CLKType SysFrequency);
void SoftReset(void);
void DeviceInit(void);
	
#endif

