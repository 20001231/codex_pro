/*
 * @Author       : sansi
 * @Date         : 2021-10-26 11:14:48
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-06 11:34:49
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\f30x\core\src\gd32f30x_it.c
 * @brief        :  
 */

#include "gd32f30x_it.h"
#include "main.h"
#include "systick.h"
#include "usart.h"
//#include "EventRecorder.h"              // Keil.ARM Compiler::Compiler:Event Recorder

/*!
    \brief      this function handles NMI exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void NMI_Handler(void)
{
}

/*!
    \brief      this function handles HardFault exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void HardFault_Handler(void)
{
    /* if Hard Fault exception occurs, go to infinite loop */
    while (1)
    {
    }
}

/*!
    \brief      this function handles MemManage exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void MemManage_Handler(void)
{
    /* if Memory Manage exception occurs, go to infinite loop */
    while (1)
    {
    }
}

/*!
    \brief      this function handles BusFault exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void BusFault_Handler(void)
{
    /* if Bus Fault exception occurs, go to infinite loop */
    while (1)
    {
    }
}

/*!
    \brief      this function handles UsageFault exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void UsageFault_Handler(void)
{
    /* if Usage Fault exception occurs, go to infinite loop */
    while (1)
    {
    }
}

/*!
    \brief      this function handles SVC exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
//void SVC_Handler(void)
//{
//}

/*!
    \brief      this function handles DebugMon exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void DebugMon_Handler(void)
{
}

/*!
    \brief      this function handles PendSV exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
//void PendSV_Handler(void)
//{
//}

/*!
    \brief      this function handles SysTick exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
// void SysTick_Handler(void)
// {
//     delay_decrement();
// }

void TIMER5_IRQHandler(void)
{
    if (RESET != timer_flag_get(TIMER5, TIMER_FLAG_UP))
    {
        timer_flag_clear(TIMER5, TIMER_FLAG_UP);
        delay_decrement();
    }
}

extern void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size);

void USART0_IRQHandler(void)
{
    if (RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_IDLE))
    {
        usart_flag_clear(USART0, USART_FLAG_IDLE);
        usart_data_receive(USART0);
        HAL_UARTEx_RxEventCallback(&huart1, 0);
    }
}

void USART2_IRQHandler(void)
{
    if (RESET != usart_interrupt_flag_get(USART2, USART_INT_FLAG_IDLE))
    {
        usart_flag_clear(USART2, USART_FLAG_IDLE);
        usart_data_receive(USART2);
        HAL_UARTEx_RxEventCallback(&huart3, 0);
    }
}

extern void HAL_ADC_ConvCpltCallback(uint32_t adc_periph);

void DMA0_Channel0_IRQHandler(void)
{
    if (RESET != dma_interrupt_flag_get(DMA0, DMA_CH0, DMA_INT_FLAG_FTF))
    {
        dma_interrupt_flag_clear(DMA0, DMA_CH0, DMA_INT_FLAG_FTF);

        HAL_ADC_ConvCpltCallback(ADC0);
    }
}

extern void HAL_TIM_ConvCpltCallback(uint32_t adc_periph);

void DMA1_Channel3_4_IRQHandler(void)
{
    if (dma_interrupt_flag_get(DMA1, DMA_CH4, DMA_INT_FLAG_FTF))
    {
        dma_interrupt_flag_clear(DMA1, DMA_CH4, DMA_INT_FLAG_FTF);//DMA_INT_FLAG_G
        HAL_ADC_ConvCpltCallback(ADC2);
//        HAL_TIM_ConvCpltCallback(TIMER4);
    }
}

void TIMER4_IRQHandler(void)
{
    // gpio_bit_set(GPIOC, GPIO_PIN_7);

    if (timer_interrupt_flag_get(TIMER4, TIMER_INT_FLAG_CH1))
    {
        timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_CH1);
        timer_counter_value_config(TIMER4, 0);
    }

    if (timer_interrupt_flag_get(TIMER4, TIMER_INT_FLAG_UP))
    {
        timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_UP);
        HAL_TIM_ConvCpltCallback(TIMER4);
    }

    // gpio_bit_reset(GPIOC, GPIO_PIN_7);
}




