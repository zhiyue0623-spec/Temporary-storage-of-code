#include "../Main/HeaderFileList.h"
#include "../Main/PublicMain.h"

	/******************************************************************************/
// 定时主采样间隔
// 时钟源: 32768Hz，分频比 2
// 定时 125ms、250ms、500ms、1000ms、2000ms、4000ms 

const u16 Timing[]          = {125,  250,  500,  1000,  2000,  4000};           // 系统主定时
const u16 FilterMax[]       = {1, 2, 4,  8,   16,   32};                        // for 系统主定时

//const u16 TimeVaule[]       = {2044, 4092, 8188, 16380, 32764, 65532};          // for clock=32768/2
//const u16 TimeHSIVaule[]    = {3906, 7812, 15625, 31250, 62500, 62500};         // for clock=31250

//const u16 FRUnitForHour[]   = {28800, 14400, 7200,  3600,   1800,   900};       // time/3600  for x/h
//const u16 FRUnitForMinute[] = {480, 240, 120, 60, 30, 15};
                  // filter depth

static SYS_STO_HandleTypeDef 				sys_sto;


void Restart_init(void)
{
	#if EEPROM_EN
	if(EEPROM_ReadHalfWord(SYSCLK_MEM_ADD) != 0xFFFF)
	{
		if(EEPROM_ReadHalfWord(RTCCLK_MEM_ADD) != 0xFFFF)
		clocktype.rtcclk = EEPROM_ReadHalfWord(RTCCLK_MEM_ADD);
		delay_ms(5);
		clocktype.sysclk = EEPROM_ReadHalfWord(SYSCLK_MEM_ADD);
		SystemClock_Reconfig(clocktype.sysclk);
	}
	delay_ms(5);
	delay_init(clocktype.sysclk);
	EEPROM_Clean(EEPROM_MEM_BASE,SYSCLK_MEM_SIZE+RTCCLK_MEM_SIZE);
	delay_ms(10);
	#endif
}





/*设置序列号*/
STAFeedback SYS_serirs_set(u8 addr, u16 *pdata, u8 size)
{
	u32 i;
	for(i = 0; i < size; i++){
		sys_sto.serirs[addr + i*2] 		 = SPLIT_16_TO_8(pdata, SPLIT_B2H);
		sys_sto.serirs[addr + i*2 + 1] = SPLIT_16_TO_8(pdata, SPLIT_B2L);
		pdata++;
	}
	if(STO_ERROR_OK != STO_data_save(STO_DATA_SYS_ADDR, (u8 *)&sys_sto, STO_DATA_SYS_SIZE))
		return FALSE;
	return OK;
}
/*读取序列号*/
void SYS_serirs_get(u8 addr, u16 *pdata, u8 size)
{
	u32 i;
	for(i = 0; i < size; i++){
		SPLIT_16_TO_8(pdata, SPLIT_B2H) = sys_sto.serirs[addr + i*2];
		SPLIT_16_TO_8(pdata, SPLIT_B2L) = sys_sto.serirs[addr + i*2 + 1];
		pdata++;
	}
}

void SYS_serirs_init(void)
{
	for(u16 i = 0; i < SYS_SERIRS_SIZE; i++){
		sys_sto.serirs[i] = '*';
	}
	STO_data_save(STO_DATA_SYS_ADDR, (u8 *)&sys_sto, STO_DATA_SYS_SIZE);
}


#if 0

SYS_HandleTypeDef systemHandle;
u16 voltageDetected[32];

/* Function ------------------------------------------------------------------*/
/**
  * @brief  Check sensor error() 判断传感器故障
  * @param  none
  * @retval none
  */
void ClearVoltageBuffer(void)
{
  u32 I;
  for(I=0; I<32; I++) voltageDetected[I] = 0;   
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  MainTimerProcess()
  * @param  Data_Array：待效验的数组地址
	*         DataLength：效应字节长度
  * @retval CRCTemp：16bit效验值
  */
void MainTimerProcess(void)   //获取CRC
{
	
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  GetMainTimerCounter
  * @param  
  * @retval 
  */
u16 GetMainTimerCounter(void)
{
	// 单位ms
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  GetMainTimerCounter
  * @param  
  * @retval 
  */
u16 GetMainTimerTarget(void)
{
	// 单位ms
}


/* Function ------------------------------------------------------------------*/
/**
  * @brief  .
  * @param  hrtc RTC handle
  * @retval None
  */
u16 ComputeMainTimerTimedTime(u16 lastCnt)
{
	 u16 timerCnt, timerTarget;
	
   timerCnt    = GetMainTimerCounter();
	 timerTarget = GetMainTimerTarget();
	
	 // 判断是否跨周期
	 if(timerCnt < lastCnt){
		 // 判断是否改变过定时周期
		 if(lastCnt >= timerTarget) lastCnt = 0;
     else                       lastCnt = timerTarget - lastCnt;
		 timerCnt += lastCnt; 
	 }
	 else {
		 timerCnt -= lastCnt;
	 }
	
	 return timerCnt;
}

/* Function ------------------------------------------------------------------*/
/**
  * @brief  .
  * @param  hrtc RTC handle
  * @retval None
  */
u16 JudgeResponseTimeProcess(u16 lastCnt)
{
	if(responseTime > RESPONSE_125MS){
		
	}
	else if(systemState.ExtpowerMode){
		
		systemState.FastMode = 1;                // 设置外电快速模式
		if(systemState.CircuitInitEnd) return;   // 判定是否完成电路初始化，若初始化完成将不在进行初始化，只进行一次。
		else systemState.CircuitInitEnd = 1;
	}
	
}
#endif
