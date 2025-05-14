#include "../User/Main/HeaderFileList.h"
#include "../User/Utility/delay.h"

/* Function ------------------------------------------------------------------*/
/** delay_ms()
  * @brief  设置外设为接收状态
  * @param  ms
  * @retval none
  */
__weak void delay_ms(u16 ms)
{
   u16 temp;
   
   for (; ms > 0; ms--)
   {
#if LOOP_1000US < 65535
      for (temp = (u16)LOOP_1000US; temp > 0; temp--); 
   #if DELTA_1000US > 0
      __NOP();
   #endif  
      
   #if DELTA_1000US > 1
      __NOP();
   #endif  
      
   #if DELTA_1000US > 2
      __NOP();
   #endif  
      
   #if DELTA_1000US > 3
      _NOP();
   #endif  

   #if DELTA_1000US > 4
      _NOP();
   #endif  

   #if DELTA_1000US > 5
      _NOP();
   #endif     

#else     
      // Clear_WDT();
      delay_10us(100);
#endif          
   }   
}

/* Function ------------------------------------------------------------------*/
/** delay_us()
  * @brief  设置外设为接收状态
  * @param  us
  * @retval none
  */
__weak void delay_10us(u16 us)
{
   u16 temp;
   
   for (; us > 0; us--)
   {
      for (temp = (u16)LOOP_10US; temp > 0; temp--);
            
#if DELTA_10US > 0
      __NOP();
#endif  
      
#if DELTA_10US > 1
      __NOP();
#endif  
      
#if DELTA_10US > 2
      __NOP();
#endif  
      
#if DELTA_10US > 3
      _NOP();
#endif  

#if DELTA_10US > 4
      _NOP();
#endif  

#if DELTA_10US > 5
      _NOP();
#endif        
   }
}
