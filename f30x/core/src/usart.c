/*
 * @Author       : sansi
 * @Date         : 2021-10-26 13:25:01
 * @LastEditors  : sansi
 * @LastEditTime : 2021-11-11 10:55:23
 * @FilePath     : \bp101\f30x\core\src\usart.c
 * @brief        :  
 */
#include "usart.h"
#include "..\config\config.h"
#include "includes.h"

#define USART0_DATA_ADDRESS ((uint32_t)&USART_DATA(USART0))
#define USART2_DATA_ADDRESS ((uint32_t)&USART_DATA(USART2))

uint8_t usart0_rx_buf[255] = {0};
uint8_t usart2_rx_buf[255] = {0};

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart3;

void SS_UART_MspInit(UART_HandleTypeDef *uartHandle);

void MX_USART1_UART_Init(void)
{

    rcu_periph_clock_enable(RCU_USART0);

    /* connect port to USARTx_Tx */
    gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
    /* connect port to USARTx_Rx */
    gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_10);

    /* USART configure */
    usart_deinit(USART0);
    usart_baudrate_set(USART0, 115200U);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_enable(USART0);

    huart1.usart_periph = USART0;
    huart1.dma_periph = DMA0;
    huart1.pRxBuffPtr = usart0_rx_buf;
    huart1.RxXferSize = sizeof(usart0_rx_buf);

    
    huart1.channelx = DMA_CH4;

    SS_UART_MspInit(&huart1);
}

void MX_USART3_UART_Init(void)
{

    rcu_periph_clock_enable(RCU_AF);
    rcu_periph_clock_enable(RCU_USART2);

    /* connect port to USARTx_Tx */
    gpio_init(GPIOC, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);
    /* connect port to USARTx_Rx */
    gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_11);

    gpio_pin_remap_config(GPIO_USART2_PARTIAL_REMAP, ENABLE);

    /* USART configure */
    usart_deinit(USART2);
    usart_baudrate_set(USART2, 115200U);
    usart_parity_config(USART2, USART_PM_NONE);
    usart_word_length_set(USART2, USART_WL_8BIT);
    usart_stop_bit_set(USART2, USART_STB_1BIT);
    usart_receive_config(USART2, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART2, USART_TRANSMIT_ENABLE);
    usart_enable(USART2);

    huart3.usart_periph = USART2;
    huart3.dma_periph = DMA0;
    huart3.pRxBuffPtr = usart2_rx_buf;
    huart3.RxXferSize = sizeof(usart2_rx_buf);

    huart3.channelx = DMA_CH2;

    SS_UART_MspInit(&huart3);
}

void SS_UART_MspInit(UART_HandleTypeDef *uartHandle)
{
    dma_parameter_struct dma_init_struct;
    if (USART0 == uartHandle->usart_periph)
    {
        /* enable DMA0 */
        rcu_periph_clock_enable(RCU_DMA0);
        /* deinitialize DMA channel4 (USART0 rx) */
        dma_deinit(uartHandle->dma_periph, uartHandle->channelx);
        dma_struct_para_init(&dma_init_struct);
        dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
        dma_init_struct.memory_addr = (uint32_t)uartHandle->pRxBuffPtr;
        dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
        dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
        dma_init_struct.number = uartHandle->RxXferSize;
        dma_init_struct.periph_addr = USART0_DATA_ADDRESS;
        dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
        dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
        dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
        dma_init(uartHandle->dma_periph, uartHandle->channelx, &dma_init_struct);
        /* configure DMA mode */
        dma_circulation_disable(uartHandle->dma_periph, uartHandle->channelx);
        /* enable DMA channel4 */
        dma_channel_enable(uartHandle->dma_periph, uartHandle->channelx);

        usart_dma_receive_config(USART0, USART_DENR_ENABLE);

        usart_interrupt_enable(USART0, USART_INT_IDLE);

        nvic_irq_enable(USART0_IRQn, 5, 0);
    }
    else if (USART2 == uartHandle->usart_periph)
    {
        /* enable DMA0 */
        rcu_periph_clock_enable(RCU_DMA0);

        dma_deinit(uartHandle->dma_periph, uartHandle->channelx);
        dma_struct_para_init(&dma_init_struct);
        dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
        dma_init_struct.memory_addr = (uint32_t)uartHandle->pRxBuffPtr;
        dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
        dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
        dma_init_struct.number = uartHandle->RxXferSize;
        dma_init_struct.periph_addr = USART2_DATA_ADDRESS;
        dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
        dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
        dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
        dma_init(uartHandle->dma_periph, uartHandle->channelx, &dma_init_struct);
        /* configure DMA mode */
        dma_circulation_disable(uartHandle->dma_periph, uartHandle->channelx);
        /* enable DMA channel4 */
        dma_channel_enable(uartHandle->dma_periph, uartHandle->channelx);

        usart_dma_receive_config(USART2, USART_DENR_ENABLE);

        usart_interrupt_enable(USART2, USART_INT_IDLE);

        nvic_irq_enable(USART2_IRQn, 11, 0);
    }
}

void SS_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *uartHandle)
{

    dma_channel_disable(uartHandle->dma_periph, uartHandle->channelx);
    dma_transfer_number_config(uartHandle->dma_periph, uartHandle->channelx, huart3.RxXferSize);
    dma_channel_enable(uartHandle->dma_periph, uartHandle->channelx);
}

uint16_t usart_get_dma_receive_cnt(UART_HandleTypeDef *uartHandle)
{
    uint16_t len = 0;

    len = uartHandle->RxXferSize - dma_transfer_number_get(uartHandle->dma_periph, uartHandle->channelx);

    return len;
}

void SS_UART_Transmit(uint32_t usart_periph, uint8_t *pData, uint16_t Size)
{
    for (uint16_t i = 0; i < Size; i++)
    {
        while (RESET == usart_flag_get(usart_periph, USART_FLAG_TBE))
            ;
        usart_data_transmit(usart_periph, *(pData + i));
    }
}

void myPrintf(const char* format, ...)
{
    char str[100];
    uint32_t len;
    va_list args; 
    
    #if PRINT_DEBUG == 0
        return;
    #endif
    
    va_start(args, format); 
    len = vsprintf(str,format,args);
    va_end(args);

    uart_send_string(str, len);
}

