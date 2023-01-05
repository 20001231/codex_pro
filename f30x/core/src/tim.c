/*
 * @Author       : sansi
 * @Date         : 2022-08-25 13:39:29
 * @LastEditors  : sansi
 * @LastEditTime : 2022-08-25 17:03:18
 * @FilePath     : \MDK-ARMd:\hqf\code\8compound1\slave_arm\f30x\core\src\tim.c
 * @brief        :
 */

#include "tim.h"

/* USER CODE BEGIN 0 */
static void SS_TIM_MspPostInit(uint32_t timer_periph);
/* USER CODE END 0 */

/* TIM2 init function */
void MX_TIM3_Init(void)
{
    timer_oc_parameter_struct timer_ocintpara = {0};
    timer_parameter_struct timer_initpara = {0};

    rcu_periph_clock_enable(RCU_TIMER3);

    timer_deinit(TIMER3);

    /* TIMER1 configuration */
    timer_initpara.prescaler = 2;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = 119;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER3, &timer_initpara);

    /*configuration in PWM mode */
    timer_ocintpara.outputstate  = TIMER_CCX_ENABLE;
    timer_ocintpara.outputnstate = TIMER_CCXN_DISABLE;
    timer_ocintpara.ocpolarity   = TIMER_OC_POLARITY_HIGH;
    timer_ocintpara.ocnpolarity  = TIMER_OCN_POLARITY_HIGH;
    timer_ocintpara.ocidlestate  = TIMER_OC_IDLE_STATE_LOW;
    timer_ocintpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;

    timer_channel_output_config(TIMER3,TIMER_CH_3,&timer_ocintpara);

     /* CH0 configuration in PWM mode0,duty cycle 25% */
    timer_channel_output_pulse_value_config(TIMER3,TIMER_CH_3,60);
    timer_channel_output_mode_config(TIMER3,TIMER_CH_3,TIMER_OC_MODE_PWM0);
    timer_channel_output_shadow_config(TIMER3,TIMER_CH_3,TIMER_OC_SHADOW_DISABLE);

    /* auto-reload preload enable */
    timer_auto_reload_shadow_enable(TIMER3);
    /* auto-reload preload enable */
    timer_enable(TIMER3);


    SS_TIM_MspPostInit(TIMER3);
}

static void SS_TIM_MspPostInit(uint32_t timer_periph)
{

    rcu_periph_clock_enable(RCU_AF);
    switch (timer_periph)
    {
    case TIMER3:
        rcu_periph_clock_enable(RCU_GPIOB);
        gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
        break;
    default:
        break;
    }

}
