/*
 * @Author       : sansi
 * @Date         : 2021-09-27 15:08:55
 * @LastEditors  : sansi
 * @LastEditTime : 2022-03-23 16:11:16
 * @FilePath     : \BP107_SPA\Thread\debug_thread.c
 * @brief        :
 */
#define LOG_TAG "debug"

#include "includes.h"
#include "..\config\config.h"

CCMRAM Shell shell = {0};
SRAM1 static char shellBuffer[SHELL_PRINT_BUFFER] = {0};

// fifo
CCMRAM static uint8_t shell_rx_buf[USART_RXSIZE] = {0};
CCMRAM lwrb_t shell_fifo;

#ifdef ELOG_ASYNC_OUTPUT_ENABLE

#define ELOG_ASYNC_POLL_GET_LOG_BUF_SIZE (ELOG_LINE_BUF_SIZE - 4)

#endif

signed short userShellWrite(char *data, unsigned short len)
{
//    uart_send_string((uint8_t *)data, len);
    SEGGER_RTT_Write(0, data, len);
    return (signed short)len;
}

void osRtxIdleThread(void *argument)
{
    SRAM1 static char poll_get_buf[ELOG_ASYNC_POLL_GET_LOG_BUF_SIZE] = {0};
    uint8_t shell_data[2] = {0};
    size_t get_log_size = 0;

    lwrb_init(&shell_fifo, shell_rx_buf, sizeof(shell_rx_buf));

    shell.write = userShellWrite;
    shellInit(&shell, shellBuffer, SHELL_PRINT_BUFFER);

    for (;;)
    {
        p_device->interface->update_times(p_device->run_times, osKernelGetTickCount());

        if (lwrb_get_full(&shell_fifo) != 0)
        {
            lwrb_read(&shell_fifo, &shell_data[0], 1);
            shellHandler(&shell, shell_data[0]);
        }
        else if (SEGGER_RTT_HasKey())
        {
            shell_data[0] = SEGGER_RTT_GetKey();
            shellHandler(&shell, shell_data[0]);
        }

        while (1)
        {
            get_log_size = elog_async_get_line_log(poll_get_buf, ELOG_ASYNC_POLL_GET_LOG_BUF_SIZE);
            if (get_log_size)
            {
                shellWriteEndLine(&shell, poll_get_buf, get_log_size);
            }
            else
            {
                break;
            }
        }
    }
}