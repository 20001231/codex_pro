/*
 * @Author       : sansi
 * @Date         : 2021-09-15 09:47:30
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-05 15:54:49
 * @FilePath     : \bp130\BSP\inc\bsp_usart.h
 * @brief        :  
 */
#ifndef __BSP_USART_H
#define __BSP_USART_H

//#include "main.h"
//#include "usart.h"
#include "usart.h"
#define DEBUG_UART huart3
#ifdef DEBUG_UART
#endif

#define COM_UART huart1



void uart_send_string(uint8_t *buf_str, uint16_t size);

void m_mutex_printf_init(void);
void user_usartInit(void);



#endif
