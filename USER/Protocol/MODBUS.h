
#ifndef  __MODBUS_h__
#define  __MODBUS_h__

/* Includes ------------------------------------------------------------------*/
typedef struct
{
  u16 StartAddr;
  u16 EndAddr;
  u16 ByteNumber;
  u16 Index;
  u16 DataByte;
  u16 TxdLen;
  u16 RxdLen;
	u8  *RxPointer;
	u8  *TxPointer;
  u8 BusError;
} MODBUS_HandleTypeDef;

//******************************************************************************
//error code
#define MUBUS_OK     			0
#define ILLEGAL_FUNCTION		1 		                //未识别的功能代码
#define ILLEGAL_DATA_ADDRESS 		2		                //未识别或者非法的寄存器地址
#define ILLEGAL_DATA_VALUE 		3		                //非法的数据域，产生此错误的原因：获取点数不正确，发送数据不正确等。
#define SLAVE_DEVICE_FAILURE		4 		                //从机执行任务失败
#define ACKNOWLEDGE 			5		                //从机收到命令 并在处理中 
#define SLAVE_DEVICE_BUSY		6		                //从机正在忙 稍后再尝试查询信息
//******************************************************************************
#define MODBUS_PROTOCOL                 1
#define MODBUS_MAX_DATA                 110
//******************************************************************************
#define MAX_BUS_FRAME_ERROR             32
#define MAX_BUS_ADR_ERROR               255

#define SLAVER_ADDR_MAX           247
#define SLAVER_ADDR_MIN           1

//******************************************************************************
#define SLAVER_ID                 0
#define FUNCTION_CODE             1

//******************************************************************************
// MODBUS COMMAND
// Fixed universal function code
//******************************************************************************
//#define UNMATCHED_CONTINUE_NEXT 0
//#define COMPLETE_CONTINUE_NEXT  1

#define READ_HOLDING_REGISTERS          0x03
#define PRESET_SINGLE_REGISTER          0x06
#define PRESET_MULTIPLE_REGISTERS       0x10
#define MASK_WRITE_REGISTER             0x16
#define ERROR_TEST                      0x08

// Custom function code
#define SKEP_READ_REGISTERS             0x41
#define READ_REALTIME_REGISTERS         0x42
#define READ_SETUP_REGISTERS            0x43
//******************************************************************************
#define ENABLE_REG_MAX                  50
//******************************************************************************
extern MODBUS_HandleTypeDef MBBuf;
extern u16 localAddress;
extern u8 isOldProtocol; 
extern TypeLong tempL;

u16 ModBusCRC(u8  *Data_Array , u8 DataLength) ;
void ModBusErrorInfo(u8 ErrorCode);
u8 ModbusVariablePointerDec(void);
void CopyDataAndJudgeComplete(void);
void ModBusReadMultiByte(void);
void ModBusWriteMultiByte(void);
void ComputeTxdDataCRC(void);
void ModBusDataProcessing(void);
u8 ModBusProtocolDetection(void);

//自己测试使用
void Test_ModBusDataRead(void);
void Test_ModBusDataWrite(void);

//仅供工程初期，测试使用，正式使用需要重新定义函数
__weak void UserReadDataProtocol(void);
__weak void InternalReadParameterProtocol(void);
__weak void UserWriteDataProtocol(void);
__weak void InternalWriteParameterProtocol(void);
#endif
