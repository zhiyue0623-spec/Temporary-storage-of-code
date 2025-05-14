#include "../User/Main/HeaderFileList.h"
#include "../User/Drivers/SoftI2C.h"

/* ENABLE_USE_SOFTI2C define start-------------------------------------------------*/
#if(ENABLE_USE_SOFTI2C)
/* --------------------------------------------------------------------------------*/

  //GPIO_InitTypeDef GPIO_InitStruct = {0};

//void I2C_Delay(void)
//{
//   //__NOP();
//} 

void I2C_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
  GPIO_InitStruct.Pin = I2C_SCL | I2C_SDA;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(I2C_GPIO, &GPIO_InitStruct);
	
	HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET);
	HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET); 
}

void I2C_Start(void)
{
//  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
//  I2C_Delay();                
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET);   
  I2C_Delay();                
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET);   
  I2C_Delay();               
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_RESET); 
  I2C_Delay();                
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
  I2C_Delay(); 
}

void I2C_Stop(void)
{
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
  I2C_Delay();
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_RESET); 
  I2C_Delay();                
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET);   
  I2C_Delay();                
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET);   
  I2C_Delay();                
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
  I2C_Delay();   
}

void I2C_Ack(void)
{
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_RESET); 
  I2C_Delay();         
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET);   
  I2C_Delay();        
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
  I2C_Delay();           
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET);   
  I2C_Delay();   
}

void I2C_NoAck(void)
{
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET);   
  I2C_Delay();           
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET);   
  I2C_Delay();        
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
  I2C_Delay(); 
}

u8 I2C_TestAck(void)
{
  u8 ack;
 
  SDA_IN();
  
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET);   
  I2C_Delay(); 
  ack = HAL_GPIO_ReadPin(I2C_GPIO,I2C_SDA);  
  
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET);   
  I2C_Delay();
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
  I2C_Delay(); 
  HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET);   
  I2C_Delay(); 
  
  SDA_OUT();
  return ack;   
}

/******************************************************************************/
u8 I2C_Write(u8 writeData)
{
  u32 temp;
  
  for(temp=0; temp<8; temp++)
  {
    if((writeData & 0x80) == 0x80) HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_SET); 
    else                           HAL_GPIO_WritePin(I2C_GPIO,I2C_SDA,GPIO_PIN_RESET); 
    
    HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET); 
    I2C_Delay();
    writeData = writeData << 1;
    HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
    I2C_Delay();
  }   
  return 0;
  //return I2C_TestAck();
}

u8 I2C_Read(void)
{
  u8 readByte=0;
  u32 temp;

  SDA_IN();
  
  for(temp=0; temp<8; temp++)
  {
    HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_SET); 
    I2C_Delay();
    readByte = readByte << 1;
    
    if(HAL_GPIO_ReadPin(I2C_GPIO,I2C_SDA)) readByte |= 0x01;
    HAL_GPIO_WritePin(I2C_GPIO,I2C_SCL,GPIO_PIN_RESET); 
    I2C_Delay();
  }

  SDA_OUT();
  return(readByte);
}

																	 
u8 I2CReadByteAddrData(u8 address, u8 *wrtData, u32 dataLenth, u8 DevAddress)
{
   u16 I;

   I2C_Start();
   I2C_Write(0xa0 | DevAddress);
   I2C_Write(address);
   
   I2C_Start();
   I2C_Write(0xa1 | DevAddress);
   *wrtData = I2C_Read();
   for(I=1; I<dataLenth; I++) 
   {
      I2C_Ack();
      wrtData++;     
      *wrtData = I2C_Read();
   }
   I2C_Stop();
	 return 0;
}

u8 I2CReadTwoByteAddrData(u16 address, u8 *wrtData, u32 dataLenth, u8 DevAddress)
{
   u16 I;

   I2C_Start();
   I2C_Write(0xa0 | DevAddress);
   I2C_Write(address>>8);
   I2C_Write((u8)address);
   
   I2C_Start();
   I2C_Write(0xa1 | DevAddress);
	 
   *wrtData = I2C_Read();
   for(I=1; I<dataLenth; I++) 
   {
      I2C_Ack();
      wrtData++;     
      *wrtData = I2C_Read();
   }
   I2C_Stop();
	 return 0;
}

u8 I2CWriteTwoByteAddrData(u16 address, u8 *wrtData, u32 dataLenth, u8 DevAddress)
{
   u16 I;

   I2C_Start();
   I2C_Write(0xa0 | DevAddress);
   I2C_Write(address>>8);
   I2C_Write((u8)address);
   for(I=0; I<dataLenth; I++) 
   {
      I2C_Write(*wrtData); 
      wrtData++;
   }
   
   I2C_Stop();
	 return 0;
}

u8 I2CWriteByteAddrData(u8 address, u8 *wrtData, u32 dataLenth, u8 DevAddress)
{
   u16 I;

   I2C_Start();
   I2C_Write(0xa0 | DevAddress);
   I2C_Write(address);
   for(I=0; I<dataLenth; I++) 
   {
      I2C_Write(*wrtData); 
      wrtData++;
   }
   
   I2C_Stop();
	 return 0;
}

#endif
