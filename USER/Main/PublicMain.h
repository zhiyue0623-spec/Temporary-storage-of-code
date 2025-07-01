/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PublicMain_h__
#define __PublicMain_h__
#ifdef __cplusplus
 extern "C" {
#endif

#define SYS_SERIRS_SIZE 				12	 			//序列号长度
#define SYS_VERSION	  					0x1003		//版本信息

extern const u16 Timing[];           // 系统主定时
extern const u16 FilterMax[];                        // for 系统主定时




/* ----------------------------------------------------------------------------------------------------*/

void Restart_init(void);
STAFeedback SYS_serirs_set(u8 addr, u16 *pdata, u8 size);
void SYS_serirs_get(u8 addr, u16 *pdata, u8 size);
void SYS_serirs_init(void);
u8 SYS_app_status_set(u16 *pdata);
void set_i2c_addr_to_flash(u16 *addr);
void SYS_app_status_get(u16 *pdata);

/* ----------------------------------------------------------------------------------------------------*/
/* 主定时器 ----------------------------------------------------------------*/ 
#define startMainTimer(time)                        StartRtcTimer(time)    
#define stopMainTimer(time)                         StopRtcTimer()   
#define GetMainTimerCounter()
#define GetMainTimerTarget()


typedef struct
{
	u8 serirs[SYS_SERIRS_SIZE];
} SYS_STO_HandleTypeDef;
typedef struct
{
  u16  modbus_addr;
  u32  modbus_bps;
  u32  status;  
} APP_STO_HandleTypeDef;
/*--------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif
