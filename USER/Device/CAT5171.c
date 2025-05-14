#include "../User/Main/HeaderFileList.h"
#include "../User/Device/CAT5171.h"

/* ENABLE_USE_CAT5171 define start--------------------------------------------------*/
#if(ENABLE_USE_CAT5171)
/* ---------------------------------------------------------------------------------*/

//==============================================================================
void DigitalPotOutput(u16 PotCHN, u16 PotData)
{      
//   u8 Pot[2];
//   
//   Pot[0] = 0;
//   Pot[1] = PotData; 
//   I2C_Master_Transmit(CAT5171_ADDR | PotCHN, &Pot[0], I2C_MEMADD_SIZE_16BIT);
   
//   I2C2_Stop();      
   
   I2C_Start();
   I2C_Write(WR | CAT5171_ADDR | PotCHN);
   I2C_Write(0);
   I2C_Write(PotData);
   I2C_Stop();
}

//==============================================================================
u8 ReadDigitalPotWiper(u16 PotCHN)
{  
   u8 PotData;
    
   I2C_Start();
   I2C_Write(RD | CAT5171_ADDR | PotCHN);
   PotData = I2C_Read();
   I2C_Stop();
   
   return PotData;
}

//==============================================================================
void DigitalPotLowPower(u16 PotCHN)
{  
//   u8 Pot[2];
//   
//   Pot[0] = SHOT_DOWN;
//   Pot[1] = 0; 
//   I2C_Master_Transmit(CAT5171_ADDR | PotCHN, &Pot[0], I2C_MEMADD_SIZE_16BIT);
}

//==============================================================================


/* ENABLE_USE_CAT5171 define endif-----------------------------------------------------------*/
#endif