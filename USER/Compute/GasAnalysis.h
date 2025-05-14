/********************************************************************************************************
**                                        HY3106常数与子程序定义头文件
**
**                                      Copyright (c) Siargo, Ltd. 2011
**                                            All Rights Reserved.
**
********************************************************************************************************/
#ifndef __GasAnalysis_h__
#define __GasAnalysis_h__

//******************************************************************************
// for memory WIDTH
#define   VHH_HIGH_WIDTH              3                                         // 3byte
#define   VHH_ROOM_WIDTH              3                                         // 3byte
#define   VHH_LOW_WIDTH               3                                         // 3byte

#define   NRH_HIGH_WIDTH              3                                         // 3byte
#define   NRH_ROOM_WIDTH              3                                         // 3byte
#define   NRH_LOW_WIDTH               3                                         // 3byte

#define   VHH_AIR_PARA_WIDTH          3 
#define   VHH_PARA_SCALE_WIDTH        3

#define   RATO_ROOM_WIDTH             3

#define   GASANALYSIS_BASE_WIDTH      27
//******************************************************************************
// for memory CRC
#define   VHH_HIGH_CRC         (VHH_HIGH_WIDTH-1)                        
#define   VHH_ROOM_CRC         (VHH_ROOM_WIDTH-1)                                       
#define   VHH_LOW_CRC          (VHH_LOW_WIDTH-1)    

#define   NRH_HIGH_CRC         (NRH_HIGH_WIDTH-1)                                          
#define   NRH_ROOM_CRC         (NRH_ROOM_WIDTH-1)                                         
#define   NRH_LOW_CRC          (NRH_LOW_WIDTH-1)  

#define   VHH_AIR_PARA_CRC     (VHH_AIR_PARA_WIDTH-1)
#define   VHH_PARA_SCALE_CRC   (VHH_PARA_SCALE_WIDTH-1)

#define   RATO_ROOM_CRC        (RATO_ROOM_WIDTH-1)
//******************************************************************************
// for high tempreture and low tempreture calib
// for memory address
//******************************************************************************
#define   VHH_HIGH             GASANALYSIS_BASE
#define   VHH_ROOM             (VHH_HIGH + VHH_HIGH_WIDTH)
#define   VHH_LOW              (VHH_ROOM + VHH_ROOM_WIDTH)

#define   NRH_HIGH             (VHH_LOW + VHH_LOW_WIDTH)
#define   NRH_ROOM             (NRH_HIGH + NRH_HIGH_WIDTH)
#define   NRH_LOW              (NRH_ROOM + NRH_ROOM_WIDTH)
//------------------------------------------------------------------------------
#define   VHH_AIR_PARA         (NRH_LOW + NRH_LOW_WIDTH)
#define   VHH_PARA_SCALE       (VHH_AIR_PARA + VHH_AIR_PARA_WIDTH)
//------------------------------------------------------------------------------
#define   RATO_ROOM            (VHH_PARA_SCALE + VHH_PARA_SCALE_WIDTH)
//******************************************************************************
extern unsigned short VHHHigh, VHHRoom, VHHLow, VHHDelta;
extern unsigned short NRHHigh, NRHRoom, NRHLow;
extern unsigned short RatioRoom;
extern bool isCurrentGas;
//******************************************************************************
void GasAnalysisParameterInit(void);
unsigned short ComputeZeroVHH(void);
unsigned long int GetVHHFactor(unsigned short flowIndex);
void GasAnasisCompute(void);

#endif