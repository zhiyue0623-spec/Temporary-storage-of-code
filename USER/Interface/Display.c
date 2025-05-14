#include "../User/Main/HeaderFileList.h"
#include "../User/Interface/Display.h"



/* ENABLE_DISPLAY define start--------------------------------------------------*/
#if(ENABLE_DISPLAY)
/* --------------------------------------------------------------------------------*/
__TIMER_HandleBitTypeDef 		displaytimer;
DISPLAY_HandleTypeDef 			display;
/* --------------------------------------------------------------------------------*/
/**
  * mainTimer.DisTimedEnd 在主定时中置位，DisplayProcessing中复位，等待下一个定时周期
  * 在主程序中调用如下：
  * if( mainTimer.DisTimedEnd ) DisplayProcessing();
  */
	
/******************************************************************************/
/* Function ------------------------------------------------------------------*/
/**
  * @brief  DisplayProcessing() 显示处理函数
  * @param  none
  * @retval none
  */
void DisplayProcessing(void)
{    
   displaytimer.TimedEnd = 0;
	 
	 // 判断显示时间
   display.TimeCounter += Timing[0];
   if(display.TimeCounter < display.HoldTime) return;
	 
	 // 显示流程
   switch(display.Content)
	 {
	    // 初始化显示
	    case INIT_DISPLAY:    
         switch(display.State.Type)
				 {
	         case INIT_ALL:  
					    DisplayAll(SHOW_ALL);      
							display.HoldTime = 1500; 
							break;
							
	         case INIT_OFF:  
					    DisplayAll(CLEAR_DISPLAY); 
							display.HoldTime =  500; 
							break;
							
	         case INIT_INFO: 
					    MeterInfoDisplay();        
							display.HoldTime = 1500; 
							break;
							
		       case INIT_END:  
					    DisplayAll(CLEAR_DISPLAY); 
							display.HoldTime = 500;  
							display.State = NORMAL_DISPLAY; 
							display.Type  = DISPLAY_TYPE_DEFAULT;  // 上电显示默认类型
							break;
							
					 default: 
					    display.Type = NO_INIT;
							DisplayProcessing();
							break;
		     }
				 break;

      // 正常显示流程
	    case NORMAL_DISPLAY:  
			   display.HoldTime = 1000;
         switch(display.Type)
				 {
	         case DISPLAY_ACC:   TotalFlowRateDisplay(AccDisUnit); break;
	         case DISPLAY_PRESS: PressDisplay(GASPressure);        break;
           else DISPLAY_TEMP:  TemperatureDisplay(voltageDetected[TPCB]); display.HoldTime   
					 default:
					    display.Type = DISPLAY_ACC;
				      TotalFlowRateDisplay(AccDisUnit); 
              break;
		     }
				 break;

	    case FLASH_DISPLAY:  
			   display.HoldTime = 1000;
         break;
				 
      default:
			   display.State = INIT_DISPLAY;
				 DisplayProcessing();
				 break;
 }
   //-----------------------------------------------------------------------------
	 display.LastCounter = GetMainTimerCounter();
}

/******************************************************************************/
void AlarmFlashDisplay(void)  
{ 
  //ClearACCDisplay();
  ClearErrorDisplay(alarmState);
  LcdWriteDisplay();
}

/******************************************************************************/
//void ZeroFlowrateDisplay(void)
//{
//   SetFlowDisplayToZero();   
//   TotalFlowRateDisplay();
//   BatteryGridDisplay(batteryGrid);   
//   TemperatureDisplay(voltageDetected[TPCB]);   
//   ErrorDisplay(alarmState); 
//   
//   if((alarmState & HARD_ALARM) == HARD_ALARM) HardWareAlarmInfo(alarmState);
//   else if(isCurrentGas) GasChangeDisplay();
//   else                  CommAddrDisplay(localAddress);   
//
//   LcdModeInit();
//   LcdWriteDisplay();
//}

/* ENABLE_DISPLAY define endif--------------------------------------------------*/
#endif
