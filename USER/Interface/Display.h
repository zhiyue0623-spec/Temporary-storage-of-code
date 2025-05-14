#ifndef __Display_h__
#define __Display_h__

#ifdef __cplusplus
extern "C" {
#endif

/* ENABLE_DISPLAY define start -------------------------------------------------*/
#ifndef ENABLE_DISPLAY
#define ENABLE_DISPLAY      0
#endif

#if(ENABLE_DISPLAY)
/* ---------------------------------------------------------------------------------*/



// 初始化显示
#define INIT_ALL          0  //全显示，检查显示
#define INIT_OFF          1  //关闭显示，检查显示
#define INIT_INFO         2  //显示本机地址，及版本信息
#define INIT_END          3  //显示本机地址，及版本信息
// for display mode
#define NO_DIS_UPDATE      0x00
#define NORMOL_UPDATE      0x01
#define INIT_UPDATE        0x02
#define FLASH_UPDATE       0x03

// 显示变量类型
#define DISPLAY_ACC        0
#define DISPLAY_PRESS      1
#define DISPLAY_TEMP       2
					 
//typedef enum
//{
//  INIT = 0,
//  SET = !RESET
//} DisplayStatus;

/* 显示状态状态定义 ----------------------------------------------------------------*/
// 预留8通道状态，以备不同模块使用
typedef struct
{
  u16 Init:          1;
  u16 ProductInfo:   1;
  u16 Type:          3;
} __DISPLAY_HandleBitTypeDef;

typedef enum{
	INIT_DISPLAY	,       
	NORMAL_DISPLAY ,  
	FLASH_DISPLAY ,    
}DISPLAY_CHOOSE;

typedef struct
{
  __DISPLAY_HandleBitTypeDef 		State;		//状态
	DISPLAY_CHOOSE 								Content;	//内容
  u16 HoldTime;
	u16 TimeCounter;	
} DISPLAY_HandleTypeDef;

/* 显示状态状态定义 ----------------------------------------------------------------*/

void NumericPrepForOutputAndDisplay(void);
void DisplayInit(void);
void AlarmFlashDisplay(void);
void ZeroFlowrateDisplay(void);

 /* --------------------------------------------------------------------------------- */
#endif   /* ENABLE_USE_PCF8576 define endif------------------------------------------*/

#ifdef __cplusplus
}
#endif

/* __PCF8576_H__ */
#endif 
