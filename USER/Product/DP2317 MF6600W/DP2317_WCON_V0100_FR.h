#ifndef __DP2317_WCON_V0100_FR_h__
#define __DP2317_WCON_V0100_FR_h__

typedef struct
{
u16 AType;
u32 ANXType;
u16 ANXIndex;
u16 Index;
u16 Group;
u32 IntADCSum;
u16 IntADCResult;
u32 ExtADCSumCS;
u32 ExtADCSumCSB;
u16 ExtADCResultCS;
u16 ExtADCResultCSB;
//test
u16 ExtADCResultCS_code;
u16 V_IRH;
u16 V_VRH;
u16 V_IRH_code;
u16 V_VRH_code;
} __SAMPLE_HandleTypeDef;


typedef struct
{
	u16 SystemVoltage;
	s16 PCBtemperature;
	
}__VoltageDetected_HandleTypeDef;




extern __SYS_HandleBitTypeDef		workState;
extern __SAMPLE_HandleTypeDef		sample;
extern __VoltageDetected_HandleTypeDef			voltagedetected;
extern u32 adctempbuff[50];

void SetSystemForADCSample(void);
void MeasurementProcessing(void);
void ReadSamplingData(void);
void DisableSampleProcessInterrupt(void);
void ComputeFlowRateIndexAndFlowRate(void);
u16 ComputeExtADCTestVoltage(u16 VrefCode ,u16 Gain);
void ReadADCSampleProcessing(void); 
void ReadADCSampleEnd(void);

#endif

