#ifndef __AUTOSEND_H__
#define __AUTOSEND_H__



#define AUTOSEND_TIME_MAX						120*60//500msµ•Œª£¨60∑÷÷”

typedef struct
{  
  u16 modbus:1; 
  u16 lorawan:1;
	u16 :14;  
} __AUTOSEND_FLAG_BIT_TypeDef;

typedef union
{  
  u16 all;                   
	__AUTOSEND_FLAG_BIT_TypeDef bit;                                                
} __AUTOSEND_FLAG_TypeDef;

typedef struct
{
  __AUTOSEND_FLAG_TypeDef flag;
	u16 start_reg;
	u16 reg_len;
	u16 time;     
	u16 accflow;
	u16 time_flag; 
} AUTOSEND_STO_HandleTypeDef;

typedef struct
{
	s32 time_count;  
	u64 accflow_count;
} AUTOSEND_CUL_HandleTypeDef;




void AUTOSEND_flag_get(u16 *pdata);
u8 AUTOSEND_flag_set(u16 *pdata);
void AUTOSEND_start_reg_get(u16 *pdata);
u8 AUTOSEND_start_reg_set(u16 *pdata);
void AUTOSEND_reg_len_get(u16 *pdata);
u8 AUTOSEND_reg_len_set(u16 *pdata);
void AUTOSEND_time_get(u16 *pdata);
u8 AUTOSEND_time_set(u16 *pdata);
void AUTOSEND_Processing(void);
void AUTOSEND_Init(void);











#endif

