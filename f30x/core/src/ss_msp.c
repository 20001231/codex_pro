/*
 * @Author       : sansi
 * @Date         : 2021-10-27 15:36:58
 * @LastEditors  : sansi
 * @LastEditTime : 2021-10-28 16:55:58
 * @FilePath     : \MDK-ARMd:\hqf\code\GD32\temp\f30x\core\src\ss_msp.c
 * @brief        :  
 */
#include "main.h"

void tick_timer_config(void);

/**
 * @brief    RTX need Priority
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
void SS_MspInit(void)
{
    /* Set Interrupt Group Priority */
    nvic_priority_group_set(NVIC_PRIGROUP_PRE4_SUB0);

    NVIC_SetPriority(SysTick_IRQn, 15);
    NVIC_SetPriority(PendSV_IRQn, 15);
    NVIC_SetPriority(SVCall_IRQn, 14);

    tick_timer_config();
}

/**
 * @brief    system tick ,period 1ms
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
void tick_timer_config(void)
{
    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable(RCU_TIMER5);

    timer_deinit(TIMER5);

    /* TIMER5 configuration */
    timer_initpara.prescaler = 600 - 1;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = 200 - 1;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER5, &timer_initpara);

    /* TIMER5 channel control update interrupt enable */
    timer_interrupt_enable(TIMER5, TIMER_INT_UP);

    /* TIMER5 counter enable */
    timer_enable(TIMER5);

    nvic_irq_enable(TIMER5_IRQn, 11, 0);
}