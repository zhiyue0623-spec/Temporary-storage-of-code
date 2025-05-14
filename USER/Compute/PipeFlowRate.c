#include "../User/Main/HeaderFileList.h"
#include "../User/Compute/PipeFlowRate.h"

u16 calibDiameter, workDiameter;

//******************************************************************************
u32 CorrectTubeFlowrate(u32 correctFlowRate)
{
   float tempF;
   
   tempF  = (float)workDiameter;
   tempF /= (float)calibDiameter;
   tempF *= tempF;
   tempF *= correctFlowRate;
   
   return (u32)tempF;
}

//******************************************************************************
void PipeFlowRateComputeInit(void)
{
   calibDiameter = ReadShortParameterFromEEPROM(CALIB_DIAMETER, CALIB_DIAMETER_WIDTH, CALIB_DIAMETER_DEFAULT);
   workDiameter = ReadShortParameterFromEEPROM(WORK_DIAMETER, WORK_DIAMETER_WIDTH, CALIB_DIAMETER_DEFAULT);
}