#ifndef __sim_i2c_H
#define __sim_i2c_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
//#include "GlobeDef.h"

#define SIM_I2C_MEMADD_SIZE_8BIT            (0x00000001U)
#define SIM_I2C_MEMADD_SIZE_16BIT           (0x00000002U)

//IO操作
#define I2C_WRITE_SCL(PinState)  			HAL_GPIO_WritePin(sim_i2c->SCL_GPIO, sim_i2c->SCL_pin, PinState)	//SCL
#define I2C_WRITE_SDA(PinState)  			HAL_GPIO_WritePin(sim_i2c->SDA_GPIO, sim_i2c->SDA_pin, PinState)	//SDA
#define I2C_READ_SDA()			  				HAL_GPIO_ReadPin(sim_i2c->SDA_GPIO, sim_i2c->SDA_pin)  //输入SDA

typedef struct{
	GPIO_TypeDef  *SDA_GPIO;
	u16 SDA_pin;
	GPIO_TypeDef  *SCL_GPIO;
	u16 SCL_pin;
} SIM_I2C_INIT_HandleTypeDef;

//IIC所有操作函数
void SIM_I2C_init(SIM_I2C_INIT_HandleTypeDef *sim_i2c);
void SIM_I2C_SDA_out_set(SIM_I2C_INIT_HandleTypeDef *sim_i2c);
void SIM_I2C_SDA_in_set(SIM_I2C_INIT_HandleTypeDef *sim_i2c);
void SIM_I2C_start(SIM_I2C_INIT_HandleTypeDef *sim_i2c);
void SIM_I2C_stop(SIM_I2C_INIT_HandleTypeDef *sim_i2c);
u8 SIM_I2C_wait_ack(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u32 time_out);
void SIM_I2C_ack(SIM_I2C_INIT_HandleTypeDef *sim_i2c);
void SIM_I2C_nack(SIM_I2C_INIT_HandleTypeDef *sim_i2c);
void SIM_I2C_byte_send(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u8 txd);
u8 SIM_I2C_byte_read(SIM_I2C_INIT_HandleTypeDef *sim_i2c, unsigned char ack);
u8 SIM_I2C_mem_write(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u16 DevAddress, u16 MemAddress, u16 MemAddSize, u8 *pData, u16 Size, u32 Timeout);
u8 SIM_I2C_mem_read(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u16 DevAddress, u16 MemAddress, u16 MemAddSize, u8 *pData, u16 Size, u32 Timeout);
u8 SIM_I2C_master_read(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u16 DevAddress, u8 *pData, u16 Size, u32 Timeout);
u8 SIM_I2C_master_write(SIM_I2C_INIT_HandleTypeDef *sim_i2c, u16 DevAddress, u8 *pData, u16 Size, u32 Timeout);
void SIM_I2C_lpwr(SIM_I2C_INIT_HandleTypeDef *sim_i2c);


void MX_SIM_I2C1_Init(void);

extern SIM_I2C_INIT_HandleTypeDef sim_i2c1;
#ifdef __cplusplus
}
#endif
#endif /*__ sim_i2c_H */
