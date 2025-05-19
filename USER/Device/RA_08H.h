#ifndef __RA_08H_H__
#define __RA_08H_H__







u8 E78_DRIVE_data_send(UART_HandleTypeDef *huart, u8 *pData, u8 Size, u32 Timeout);
u8 E78_DRIVE_join(UART_HandleTypeDef *huart, u32 Timeout);
void E78_DRIVE_data_get(u8 *input_pData, u8 *input_str_len, u8 *output_pData, u8 *output_str_len);



#endif

