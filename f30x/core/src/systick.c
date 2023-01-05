/*
 * @Author       : sansi
 * @Date         : 2021-10-26 11:14:48
 * @LastEditors  : sansi
 * @LastEditTime : 2021-10-28 14:18:09
 * @FilePath     : \MDK-ARMd:\hqf\code\GD32\temp\f30x\core\src\systick.c
 * @brief        :  
 */

#include "gd32f30x.h"
#include "systick.h"

volatile static uint32_t delay;

volatile uint32_t uwTick = 0;


/*!
    \brief      configure systick
    \param[in]  none
    \param[out] none
    \retval     none
*/
void systick_config(void)
{
    /* setup systick timer for 1000Hz interrupts */
    if (SysTick_Config(SystemCoreClock / 1000U))
    {
        /* capture error */
        while (1)
        {
        }
    }
    /* configure the systick handler priority */
    NVIC_SetPriority(SysTick_IRQn, 10);
}

/*!
    \brief      delay a time in milliseconds
    \param[in]  count: count in milliseconds
    \param[out] none
    \retval     none
*/
void delay_1ms(uint32_t count)
{
    delay = count;

    while (0U != delay)
    {
    }
}

/*!
    \brief      delay decrement
    \param[in]  none
    \param[out] none
    \retval     none
*/
void delay_decrement(void)
{
    if (0U != delay)
    {
        delay--;
    }

    uwTick++;
}
