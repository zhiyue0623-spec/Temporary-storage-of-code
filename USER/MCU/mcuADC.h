#ifndef __mcuADC_h__
#define __mcuADC_h__


u16 ADC_Read(u32 channel);

void InternalADCInit(u32 adcCHN);
u16 ReadExtADCData(u16 adcType);



#endif

