#ifndef __Commprocess_h__
#define __Commprocess_h__

#ifdef __cplusplus
extern "C" {
#endif
	
/* ENABLE_LED_DAC8551 define start -------------------------------------------------*/
#ifndef ENABLE_USE_UART
#define ENABLE_USE_UART      1
#endif
#if(ENABLE_USE_UART)
/* ---------------------------------------------------------------------------------*/
void RS485_GPIO_Init(void);	
void StartRxd(void);
void StartTxd(void);	
void ModBusCommProcessing(void);
void StartReceivingUserData( void );
void StartSendingUserData( void );
void ReceivedDataProcessing(void);
void SensorsCommProcessing(void);

//__weak void TurnOffUserComm(void);
//__weak u8 ModBusProtocolDetection(void);
//__weak u8 ModBusDataProcessing(void);
//__weak u8 ATCommandDetection(void);
//__weak void ATCommandProcessing(void);
//__weak u8 OtherProtocolDetection(void);
//__weak void OtherProtocolProcessing(void);

 /* ----------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_UART */

#ifdef __cplusplus
}
#endif

#endif /* __Commprocess_h__ */

