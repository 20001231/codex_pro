/*
 * @Author       : sansi
 * @Date         : 2021-09-27 15:08:55
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-05 17:04:05
 * @FilePath     : \bp130\Thread\msg_pro_thread.c
 * @brief        :
 */
#define LOG_TAG "message"
#include "includes.h"
#include "..\config\config.h"

extern osThreadId_t DebugThread_id;
extern osThreadId_t MsgProThread_id;
extern bp_interface_t m_interface;

extern const bp_command_t bp_commands[];

void MsgProThread(void const *argument)
{
    user_usartInit();
    init_ss_parser(bp_commands, &m_interface);

    int32_t xResult;

    for (;;)
    {
        xResult = osThreadFlagsWait(0x7fffffff, osFlagsWaitAny, osWaitForever);

        if (xResult < 0)
        {
            log_e("MsgProThread osThreadFlagsWait error.\r\n");
        }
        else
        {

            if (xResult & MSG_UART_ERR)
            {
                // extern osTimerId_t uart_err_timout_id;
                // log_e("uart err.");
                // osTimerStart(uart_err_timout_id, 1000U);
            }

#ifdef COM_UART
            if (xResult & MSG_COM)
            {
                // SCB_InvalidateDCache_by_Addr((uint32_t *)(uint32_t *)COM_UART.pRxBuffPtr, USART_RXSIZE);
//                Get_RS485_addr();
                uint16_t RxSize = usart_get_dma_receive_cnt(&COM_UART);
                p_bp_paeser->interface->read((const uint8_t *)COM_UART.pRxBuffPtr, RxSize);
                SS_UARTEx_ReceiveToIdle_DMA(&COM_UART);
                handle_data();
            }
#endif

#ifdef SLAVE_UART
            if (xResult & MSG_SLAVE)
            {
                // SCB_InvalidateDCache_by_Addr((uint32_t *)(uint32_t *)SLAVE_UART.pRxBuffPtr, USART_RXSIZE);
                uint16_t RxSize = USART_RXSIZE - SLAVE_UART.RxXferCount;
                p_slave_paeser->interface->read((const uint8_t *)SLAVE_UART.pRxBuffPtr, RxSize);
                HAL_UARTEx_ReceiveToIdle_DMA(&SLAVE_UART, SLAVE_UART.pRxBuffPtr, SLAVE_UART.RxXferSize);
                slave_handle_data();
            }
#endif

#ifdef DEBUG_UART
            if (xResult & MSG_DEBUG)
            {
                // SCB_InvalidateDCache_by_Addr((uint32_t *)DEBUG_UART.pRxBuffPtr, USART_RXSIZE);
//                extern lwrb_t shell_fifo;
                uint16_t RxSize = usart_get_dma_receive_cnt(&DEBUG_UART);
                p_bp_paeser->interface->read((const uint8_t *)DEBUG_UART.pRxBuffPtr, RxSize);
                SS_UARTEx_ReceiveToIdle_DMA(&DEBUG_UART);
                handle_data();
            }
#endif

#ifdef GUI_UART
            if (xResult & MSG_UART_GUI)
            {
                // SCB_InvalidateDCache_by_Addr((uint32_t *)DEBUG_UART.pRxBuffPtr, USART_RXSIZE);
                // extern lwrb_t shell_fifo;
                uint16_t RxSize = USART_RXSIZE - GUI_UART.RxXferCount;
                // lwrb_write(&shell_fifo, DEBUG_UART.pRxBuffPtr, RxSize);

                for (uint8_t i = 0; i < RxSize; i++)
                {
                    p_uart_gui->queue_push(GUI_UART.pRxBuffPtr[i]);
                }
                HAL_UARTEx_ReceiveToIdle_DMA(&GUI_UART, GUI_UART.pRxBuffPtr, GUI_UART.RxXferSize);
            }
#endif

        }
    }
}
