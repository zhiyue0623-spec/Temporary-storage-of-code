/********************************************************************************************************
**-------------------------------------------------------------------------------------------------------
********************************************************************************************************/
#ifndef __AccCompute_h__
#define __AccCompute_h__

//for Accumulation Flowrate define
#define   HIGHEST_INTEGER      0
#define   LOWEST_DECIMAL       5
#define   CRC_CHK              6
//#define   ACC_MAX              7
#define   MIN_BIT              7            // 最后小数位，不参与保存与CRC效验
#define   ACC_MAX              8

#define   ACC_INT1             0
#define   ACC_INT2             1
#define   ACC_INT3             2
#define   ACC_INT4             3
#define   ACC_INT5             4
#define   ACC_INT6             5
#define   ACC_INT7             6
#define   ACC_INT8             7
#define   ACC_DOT1             8              //total:12, 4Decimal
#define   ACC_DOT2             9              //total:12, 4Decimal
#define   ACC_DOT3             10             //total:12, 4Decimal
#define   ACC_DOT4             11             //total:12, 4Decimal
#define   ACC_DOT5             12             //total:12, 4Decimal
#define   ACC_DOT6             13             //total:12, 4Decimal
#define   ACC_END              14             //total:12, 4Decimal

#define   ACC_DOT              8              //total:12, 4Decimal
#define   ACC_DOT_END          12             //total:11, 4Decimal

#define   ACC_LED_DOT          7              //total:12, 4Decimal
#define   ACC_LED_DOT_END      10             //total:11, 4Decimal

#define   UART_ACC_DOT         8              //total:11, 3Decimal
#define   UART_ACC_DOT_END     11             //total:11, 3Decimal

//******************************************************************************
extern u8 Total[];
extern u16 MemoryPointer;
extern u64 flowTotalBuffer;
extern u32 lastRemaining;
extern u16 totalPulse, flowIntoAccDisUnit; 
//extern float flowAccumulationRemaining;
extern u16 flowAccumulationRemaining;
//******************************************************************************
void ReleaseTotalToDisArray(void);
void ReleaseToIntAndDecimalBuf(void);
void ReleaseToIntAndDecimalBufForUart(void);
void SendToTotalArray(void);
bool FRAMWriteTotal(void);
bool FRAMCheckSaveTotalFlow(u8 Pointer);
void RetrieveLastAccumulation(void);
void ComputeFlowRateToTotal(void);
void ReadACCFRByCom(void);
void SetupACCArray(void);
void WriteACCFRByCom(void);
void ClearACC(void);
#endif