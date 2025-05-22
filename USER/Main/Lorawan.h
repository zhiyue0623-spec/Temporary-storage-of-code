#ifndef __LORAWAN_H__
#define __LORAWAN_H__


#define LORAWAN_UART 					WIRELESS_UART
#define LORAWAN_TIMEOUT 			WIRELESS_TIMEOUT

#define LORAWAN_MIN_SIZE					4

#define LORAWAN_RST_PIN           GPIO_PIN_2
#define LORAWAN_RST_GPIO          GPIOA



extern u8 lorawan_status;



void LORAWAN_status_set(u8 data);
void LORAWAN_reset(void);
void LORAWAN_status_set(u8 data);
u8 LORAWAN_status_get(void);
void LORAWAN_done(u8 *pdata, u8 size);





#endif

