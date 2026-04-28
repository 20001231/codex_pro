/*
 * @Author       : sansi
 * @Date         : 2021-09-15 09:47:30
 * @LastEditors  : sansi
 * @LastEditTime : 2023-09-05 10:42:12
 * @FilePath     : \bp175\BSP\src\bsp_usart.c
 * @brief        :
 */
#include "includes.h"
#include "bsp_usart.h"

// SRAM1 static uint8_t debug_rx_buf[USART_RXSIZE] = {0};
// SRAM1 static uint8_t com_rx_buf[USART_RXSIZE] = {0};
// SRAM1 static uint8_t gui_rx_buf[USART_RXSIZE] = {0};

void uart_send_string(uint8_t *buf_str, uint16_t size)
{
//     SS_UART_Transmit(DEBUG_UART.usart_periph, (uint8_t *)buf_str, size);
//   SS_UART_Transmit(COM_UART.usart_periph, (uint8_t *)buf_str, size);
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
#ifdef DEBUG_UART
    if (huart == (&DEBUG_UART))
    {
        osThreadFlagsSet(MsgProThread_id, MSG_DEBUG);
    }
#endif
#ifdef COM_UART
    else if (huart == (&COM_UART))
    {
        osThreadFlagsSet(MsgProThread_id, MSG_COM);
    }
#endif
}

void user_usartInit(void)
{
    //enable 422 phy send data
    gpio_bit_set(MAX3491_DE_GPIO_PORT, MAX3491_DE_PIN);
}
