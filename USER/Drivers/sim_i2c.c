#include "../User/Main/HeaderFileList.h"
#include "../User/Drivers/sim_i2c.h"
//IIC初始化
SIM_I2C_INIT_HandleTypeDef sim_i2c1 = {0};
void SIM_I2C_init(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
    GPIO_InitTypeDef GPIO_Initure;

    //I2C_GPIO初始化设置
    GPIO_Initure.Pin=sim_i2c->SDA_pin;
    GPIO_Initure.Mode=GPIO_MODE_OUTPUT_OD;  //推挽输出
    GPIO_Initure.Pull=GPIO_PULLUP;          //上拉
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_HIGH;     //快速
    HAL_GPIO_Init(sim_i2c->SDA_GPIO,&GPIO_Initure);

    GPIO_Initure.Pin=sim_i2c->SCL_pin;
    GPIO_Initure.Mode=GPIO_MODE_OUTPUT_OD;  //推挽输出
    GPIO_Initure.Pull=GPIO_PULLUP;          //上拉
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_HIGH;     //快速
    HAL_GPIO_Init(sim_i2c->SCL_GPIO,&GPIO_Initure);

    I2C_WRITE_SCL(GPIO_PIN_SET);
    I2C_WRITE_SDA(GPIO_PIN_SET);

}

void SIM_I2C_lpwr(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
    GPIO_InitTypeDef GPIO_Initure;

    //I2C_GPIO初始化设置
    GPIO_Initure.Pin=sim_i2c->SDA_pin;
    GPIO_Initure.Mode=GPIO_MODE_ANALOG;  //推挽输出
    GPIO_Initure.Pull=GPIO_NOPULL;          //上拉
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_LOW;     //快速
    HAL_GPIO_Init(sim_i2c->SDA_GPIO,&GPIO_Initure);

    GPIO_Initure.Pin=sim_i2c->SCL_pin;
    GPIO_Initure.Mode=GPIO_MODE_ANALOG;  //推挽输出
    GPIO_Initure.Pull=GPIO_NOPULL;          //上拉
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_LOW;     //快速
    HAL_GPIO_Init(sim_i2c->SCL_GPIO,&GPIO_Initure);

}

void SIM_I2C_SDA_out_set(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
    GPIO_InitTypeDef GPIO_Initure;

    //I2C_GPIO初始化设置
    GPIO_Initure.Pin=sim_i2c->SDA_pin;
    GPIO_Initure.Mode=GPIO_MODE_OUTPUT_OD;  //推挽输出
    GPIO_Initure.Pull=GPIO_PULLUP;          //上拉
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_HIGH;     //快速
    HAL_GPIO_Init(sim_i2c->SDA_GPIO,&GPIO_Initure);
}

void SIM_I2C_SDA_in_set(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
    GPIO_InitTypeDef GPIO_Initure;

    //I2C_GPIO初始化设置
    GPIO_Initure.Pin=sim_i2c->SDA_pin;
    GPIO_Initure.Mode=GPIO_MODE_INPUT;      //输入
    GPIO_Initure.Pull=GPIO_PULLUP;          //上拉
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_HIGH;     //快速
    HAL_GPIO_Init(sim_i2c->SDA_GPIO,&GPIO_Initure);
}

//产生IIC起始信号
void SIM_I2C_start(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
	SIM_I2C_SDA_out_set(sim_i2c);     //sda线输出
	I2C_WRITE_SDA(GPIO_PIN_SET);
	I2C_WRITE_SCL(GPIO_PIN_SET);
	delay_us(1);
	I2C_WRITE_SDA(GPIO_PIN_RESET);//START:when CLK is high,DATA change form high to low
	delay_us(1);
	I2C_WRITE_SCL(GPIO_PIN_RESET);//钳住I2C总线，准备发送或接收数据
}
//产生IIC停止信号
void SIM_I2C_stop(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
	SIM_I2C_SDA_out_set(sim_i2c);//sda线输出
	I2C_WRITE_SCL(GPIO_PIN_RESET);
	I2C_WRITE_SDA(GPIO_PIN_RESET);//STOP:when CLK is high DATA change form low to high
 	delay_us(1);
 	I2C_WRITE_SCL(GPIO_PIN_SET);
	I2C_WRITE_SDA(GPIO_PIN_SET);//发送I2C总线结束信号
	delay_us(1);
}
//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
u8 SIM_I2C_wait_ack(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u32 time_out)
{
	u32 ucErrTime=0;
	SIM_I2C_SDA_in_set(sim_i2c);      //SDA设置为输入
	I2C_WRITE_SDA(GPIO_PIN_SET);delay_us(1);
	I2C_WRITE_SCL(GPIO_PIN_SET);delay_us(1);
	while(I2C_READ_SDA())
	{
		ucErrTime++;
		if(ucErrTime>time_out)
		{
			SIM_I2C_stop(sim_i2c);
			return 0;
		}
                delay_us(1);
	}
	I2C_WRITE_SCL(GPIO_PIN_RESET);//时钟输出0
	return 0;
}
//产生ACK应答
void SIM_I2C_ack(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
	I2C_WRITE_SCL(GPIO_PIN_RESET);
	SIM_I2C_SDA_out_set(sim_i2c);
	I2C_WRITE_SDA(GPIO_PIN_RESET);
	delay_us(1);
	I2C_WRITE_SCL(GPIO_PIN_SET);
	delay_us(1);
	I2C_WRITE_SCL(GPIO_PIN_RESET);
}
//不产生ACK应答
void SIM_I2C_nack(SIM_I2C_INIT_HandleTypeDef *sim_i2c)
{
	I2C_WRITE_SCL(GPIO_PIN_RESET);
	SIM_I2C_SDA_out_set(sim_i2c);
	I2C_WRITE_SDA(GPIO_PIN_SET);
	delay_us(1);
	I2C_WRITE_SCL(GPIO_PIN_SET);
	delay_us(1);
	I2C_WRITE_SCL(GPIO_PIN_RESET);
}
//IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答
void SIM_I2C_byte_send(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u8 txd)
{
    u8 t;
    SIM_I2C_SDA_out_set(sim_i2c);
	I2C_WRITE_SCL(GPIO_PIN_RESET);//拉低时钟开始数据传输
    for(t=0;t<8;t++)
    {
    	I2C_WRITE_SDA((txd&0x80)>>7);
        txd<<=1;
		delay_us(1);
		I2C_WRITE_SCL(GPIO_PIN_SET);
		delay_us(1);
		I2C_WRITE_SCL(GPIO_PIN_RESET);
		delay_us(1);
    }
}
//读1个字节，ack=1时，发送ACK，ack=0，发送nACK
u8 SIM_I2C_byte_read(SIM_I2C_INIT_HandleTypeDef *sim_i2c, unsigned char ack)
{
	unsigned char i,receive=0;
	SIM_I2C_SDA_in_set(sim_i2c);//SDA设置为输入
    for(i=0;i<8;i++ )
	{
    	I2C_WRITE_SCL(GPIO_PIN_RESET);
        delay_us(1);
        I2C_WRITE_SCL(GPIO_PIN_SET);
        receive<<=1;
        if(I2C_READ_SDA())receive++;
		delay_us(1);
    }
    if (ack)
    	SIM_I2C_ack(sim_i2c); //发送ACK
    else
    	SIM_I2C_nack(sim_i2c);//发送nACK
    return receive;
}

u8 SIM_I2C_mem_write(SIM_I2C_INIT_HandleTypeDef *sim_i2c, uint16_t DevAddress, u16 MemAddress, u16 MemAddSize, u8 *pData, u16 Size, u32 Timeout)
{
  u16 i = 0;
  SIM_I2C_start(sim_i2c);  
	if(MemAddSize == SIM_I2C_MEMADD_SIZE_16BIT)
	{
		SIM_I2C_byte_send(sim_i2c, DevAddress&(~0x01));	    //发送写命令
		if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
			SIM_I2C_stop(sim_i2c);//产生一个停止条件
			return 1;
		}
		SIM_I2C_byte_send(sim_i2c, MemAddress>>8);//发送高地址	  
	}
  else 
    SIM_I2C_byte_send(sim_i2c, DevAddress&(~0x01));   //发送器件地址 写数据 	 
  if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
	SIM_I2C_stop(sim_i2c);//产生一个停止条件
	return 1;
  }
  SIM_I2C_byte_send(sim_i2c, MemAddress%256);   //发送低地址
  if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
  	SIM_I2C_stop(sim_i2c);//产生一个停止条件
  	return 1;
  }
  for(i = 0; i < Size; i++){
    SIM_I2C_byte_send(sim_i2c, *(pData+i));     //发送字节							   
    if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
    	SIM_I2C_stop(sim_i2c);//产生一个停止条件
    	return 1;
    }
  }  
  SIM_I2C_stop(sim_i2c);//产生一个停止条件 
  return 0;
}
u8 SIM_I2C_mem_read(SIM_I2C_INIT_HandleTypeDef *sim_i2c, uint16_t DevAddress, u16 MemAddress, u16 MemAddSize, u8 *pData, u16 Size, u32 Timeout)
{
  u16 i = 0;
  SIM_I2C_start(sim_i2c);  
	if(MemAddSize == SIM_I2C_MEMADD_SIZE_16BIT)
	{
		SIM_I2C_byte_send(sim_i2c, DevAddress);	    //发送写命令
		if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
			SIM_I2C_stop(sim_i2c);//产生一个停止条件
			return 1;
		}
		SIM_I2C_byte_send(sim_i2c, MemAddress>>8);//发送高地址	  
	}
  else 
    SIM_I2C_byte_send(sim_i2c, DevAddress);   //发送器件地址 写数据 	 
	if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
	    SIM_I2C_stop(sim_i2c);//产生一个停止条件
	    return 1;
	}
  SIM_I2C_byte_send(sim_i2c, MemAddress%256);   //发送低地址
  if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
      SIM_I2C_stop(sim_i2c);//产生一个停止条件
      return 1;
  }
  return SIM_I2C_master_read(sim_i2c, DevAddress, pData, Size, Timeout);   
}

u8 SIM_I2C_master_read(SIM_I2C_INIT_HandleTypeDef *sim_i2c, uint16_t DevAddress, u8 *pData, u16 Size, u32 Timeout)
{
  u16 i = 0;
  SIM_I2C_start(sim_i2c);  
	SIM_I2C_byte_send(sim_i2c, DevAddress|(0x01));   //发送器件地址 写数据 	 
	if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
	    SIM_I2C_stop(sim_i2c);//产生一个停止条件
	    return 1;
	}
  for(i = 0; i < Size; i++){
    *(pData + i) = SIM_I2C_byte_read(sim_i2c, Size-i-1);     //接收字节							   
  }
  SIM_I2C_stop(sim_i2c);//产生一个停止条件 
  return 0;
}

u8 SIM_I2C_master_write(SIM_I2C_INIT_HandleTypeDef *sim_i2c, uint16_t DevAddress, u8 *pData, u16 Size, u32 Timeout)
{
  u16 i = 0;
  SIM_I2C_start(sim_i2c);  
	SIM_I2C_byte_send(sim_i2c, DevAddress);   //发送器件地址 写数据 	 
	if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
	    SIM_I2C_stop(sim_i2c);//产生一个停止条件
	    return 1;
	}
  for(i = 0; i < Size; i++){
    SIM_I2C_byte_send(sim_i2c, *(pData+i));     //发送字节							   
    if(SIM_I2C_wait_ack(sim_i2c, Timeout)){
    	SIM_I2C_stop(sim_i2c);//产生一个停止条件
    	return 1;
    }
  }
  SIM_I2C_stop(sim_i2c);//产生一个停止条件 
  return 0;
}

void MX_SIM_I2C1_Init(void)
{
  sim_i2c1.SCL_GPIO = I2C_GPIO;
  sim_i2c1.SDA_GPIO = I2C_GPIO;
  sim_i2c1.SCL_pin = I2C_SCL;
  sim_i2c1.SDA_pin = I2C_SDA;
  
  SIM_I2C_init(&sim_i2c1);
}