#ifndef __HeaderFileList_h__
#define __HeaderFileList_h__




/* 计算功能 Define -------------------------------------------------------------*/




/* MCU原始头文件 -------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "rtc.h"
//#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "iwdg.h"

#include <stdbool.h>
#include <string.h>
#include <stdio.h>


/* 通用 Define -------------------------------------------------------------*/
#include "../User/Main/GlobeTypeDef.h"
#include "../User/Main/ConstDefine.h"
#include "../User/Main/StorageType.h"
#include "../User/Protocol/InternalModbusDefine.h"
#include "../User/Protocol/UserModbusDefine.h"
#include "../User/Compute/UnitConverterDefine.h"
#include "../User/Main/PublicMain.h"
#include "../User/Main/reg.h"
#include "../User/Main/wireless.h"
#include "../User/Main/autosend.h"
#include "../User/Main/Lorawan.h"
#include "../User/Main/store.h"
#include "../User/Main/flash.h"
/* MCU Driver Define -------------------------------------------------------------*/
#include "../User/Utility/user_math.h"

//---------------------------------------------------------------------------------
/* 产品头文件定义 ----------------------------------------------------------------*/
#ifdef DP2317_MF6600

#include "../User/Product/DP2317 MF6600W/DP2317_MF6600W_Header.h"
#include "../User/Product/DP2317 MF6600W/DP2317_WCON_V0100_APP.h"
#include "../User/Product/DP2317 MF6600W/DP2317_WCON_V0100_IO.h"
#include "../User/Product/DP2317 MF6600W/DP2317_WCON_V0100_FR.h"

#endif
//---------------------------------------------------------------------------------
#ifdef DP2502_AM34101

#include "../User/Product/DP2502_AM34100/DP2502_AM34100_Header.h"
#include "../User/Product/DP2502_AM34100/DP2502_AM34100.h"
#include "../User/Product/DP2502_AM34100/DP2502_AM34100_IO.h"


#endif


/* MCU Driver Define -------------------------------------------------------------*/
#include "main.h"
#include "../User/MCU/mcuSystemClock.h"
//#include "../User/MCU/mcuSystemDelay.h"
#include "../User/MCU/mcuSystemInit.h"
#include "../User/MCU/mcuSystemInterrput.h"
#include "../User/MCU/mcuUart1.h"
#include "../User/MCU/mcuTimer.h"
#include "../User/MCU/mcuLowPower.h"
#include "../User/MCU/mcuDelay.h"
#include "../User/MCU/mcuRTC.h"
#include "../User/MCU/mcuADC.h"
#include "../User/MCU/mcuTempreture.h"
#include "../User/MCU/mcuSPI.h"


/* SOFT Driver Define -------------------------------------------------------------*/
#include "../User/Drivers/SoftI2C.h"
#include "../User/Drivers/UserSPI.h"
#include "../User/Drivers/SlaverI2C.h"
#include "../User/Drivers/sim_i2c.h"

/* Device Define ---------------------------------------------------------------*/
#include "../User/Device/AD5420.h"
#include "../User/Device/AIP1629.h"
#include "../User/Device/CAT24C512.h"
#include "../User/Device/CAT5171.h"
#include "../User/Device/CH453.h"
#include "../User/Device/CMS1610.h"
#include "../User/Device/DAC8551.h"
#include "../User/Device/DAC8760.h"
#include "../User/Device/HY3106.h"
#include "../User/Device/LHA7928.h"
#include "../User/Device/PCF8576.h"
#include "../User/Device/MCP9808.h"
#include "../User/Device/24CL256.h"
#include "../User/Device/ACC0001.h"


/* 通讯协议 Define -------------------------------------------------------------*/
#include "../User/Protocol/Commprocess.h"
#include "../User/Protocol/MODBUS.h"
#include "../User/Protocol/ATProtocol.h"
#include "../User/Protocol/ReadWriteDataByCom.h"
#include "../User/Protocol/UserModbus.h"
#include "../User/Protocol/InternalModbus.h"

/* 计算功能 Define -------------------------------------------------------------*/
#include "../User/Compute/AccCompute.h"
#include "../User/Compute/AdjustOffset.h"
//#include "../User/Compute/ATypeFlowRate.h"
#include "../User/Compute/Correct.h"
#include "../User/Compute/FlowRateCompute.h"
//#include "../User/Compute/GasAnalysis.h"
//#include "../User/Compute/PipeFlowRate.h"
//#include "../User/Compute/StaticTemperature.h"
#include "../User/Compute/TemperatureCorrect.h"
#include "../User/Compute/UnitConverter.h"






#endif

