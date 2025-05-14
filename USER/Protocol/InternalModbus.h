#ifndef  __InternalModbus_h__
#define  __InternalModbus_h__

//==============================================================================
void ReadMeterSystemData(void);
void ReadMeterInfo(void);
void ReadMeterSamplingData(void);

void ReadMeterBasicData(void);

void ReadMeterParameter(void);
void InternalReadParameterProtocol(void);
void InternalWriteParameterProtocol(void);

/************************/
#endif