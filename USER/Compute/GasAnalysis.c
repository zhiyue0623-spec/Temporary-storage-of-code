#include "../main/SystemInclude.h"

// for calibration temperature
unsigned short VHHHigh, VHHRoom, VHHLow, VHHDelta;
unsigned short NRHHigh, NRHRoom, NRHLow;
unsigned short RatioRoom;

bool isCurrentGas;
/******************************************************************************/
void GasAnalysisParameterInit(void)
{
   VHHHigh = ReadShortParameterFromEEPROM(VHH_HIGH, VHH_HIGH_WIDTH, 32768);
   VHHRoom = ReadShortParameterFromEEPROM(VHH_ROOM, VHH_ROOM_WIDTH, 32768);
   VHHLow = ReadShortParameterFromEEPROM(VHH_LOW, VHH_LOW_WIDTH, 32768);
     
   NRHHigh = ReadShortParameterFromEEPROM(NRH_HIGH, NRH_HIGH_WIDTH, 32768);
   NRHRoom = ReadShortParameterFromEEPROM(NRH_ROOM, NRH_ROOM_WIDTH, 32768);
   NRHLow = ReadShortParameterFromEEPROM(NRH_LOW, NRH_LOW_WIDTH, 32768);
     
   VHHParameterAir = ReadShortParameterFromEEPROM(VHH_AIR_PARA, VHH_AIR_PARA_WIDTH, 32768);
   VHHParameterScale = ReadShortParameterFromEEPROM(VHH_PARA_SCALE, VHH_PARA_SCALE_WIDTH, 1000);
}

/******************************************************************************/
unsigned short ComputeZeroVHH(void)
{ 
   tmpSLA  = (unsigned long int)voltageDetected[NRH];
   tmpSLA -= (unsigned long int)NRHRoom;
   
   tmpSLB  = (unsigned long int)VHHHigh;
   tmpSLB -= (unsigned long int)VHHLow;
   tmpSLA *= tmpSLB;   
   
   tmpSLB  = (unsigned long int)NRHHigh;
   tmpSLB -= (unsigned long int)NRHLow;
   tmpSLA /= tmpSLB;
   
   tmpSLA += (unsigned long int)VHHRoom;
   
   return (unsigned short)tmpSLA; 
   
//   if(voltageDetected[NRH] >= NRHRoom)
//   {
//      if(NRHHigh == NRHRoom) return VHHRoom;
//      
//      tmpSLA  = (unsigned long int)VHHHigh-(unsigned long int)VHHRoom;
//      tmpSLB  = (unsigned long int)voltageDetected[NRH]-(unsigned long int)NRHRoom;
//      tmpSLA *= tmpSLB;
//      tmpSLB  = (unsigned long int)NRHHigh-(unsigned long int)NRHRoom;
//      tmpSLA /= tmpSLB;
//      tmpSLA += (unsigned long int)VHHRoom;
//   }
//   else
//   {
//      if(NRHRoom == NRHLow) return VHHRoom;
//      tmpSLA  = (unsigned long int)VHHLow-(unsigned long int)VHHRoom;
//      tmpSLB  = (unsigned long int)NRHRoom-(unsigned long int)voltageDetected[NRH];
//      tmpSLA *= tmpSLB;
//      tmpSLB  = (unsigned long int)NRHRoom-(unsigned long int)NRHLow;
//      tmpSLA /= tmpSLB;
//      tmpSLA += (unsigned long int)VHHRoom;
//   }
//     
//   return (unsigned short)tmpSLA;   
}

/******************************************************************************/
void GasAnasisCompute(void)
{
   //===========================================================================
   voltageDetected[CVHH] = ComputeZeroVHH();
   voltageDetected[DVHH] = WordSubFunction(voltageDetected[NVHH], voltageDetected[CVHH]);    
   
   //===========================================================================
   voltageDetected[VHPA] = GetFlowRate(flowRateIndex[CTYPE_FR], ATYPE_VH);
   voltageDetected[VHPA] = WordSubFunction(voltageDetected[DVHH], voltageDetected[VHPA]);
   voltageDetected[VHPA] = MovingAverage(voltageDetected[VHPA], 5, VHPA);
   VHHParameter = voltageDetected[VHPA];   
   
   //===========================================================================
   if(currentFlowRate > maxAlarmFlowRate) return;
     
   //===========================================================================
   signed short valueTemp;
   valueTemp = (signed short)(voltageDetected[VHPA] - VHHParameterAir);
   if(abs(valueTemp) < VHHParameterScale) 
   {
      alarmState &= ~IS_GAS_CH4;
      isCurrentGas = 0;
   }
   else
   {
      isCurrentGas = 1;
      alarmState |= IS_GAS_CH4;
   }
}
/******************************************************************************/
