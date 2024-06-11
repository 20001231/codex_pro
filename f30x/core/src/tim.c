/*
 * @Author       : sansi
 * @Date         : 2022-08-25 13:39:29
 * @LastEditors  : sansi
 * @LastEditTime : 2024-06-07 09:51:57
 * @FilePath     : \BP177\f30x\core\src\tim.c
 * @brief        :
 */

#include "tim.h"
#include "cmsis_os2.h" // ::CMSIS:RTOS2
#include "EventRecorder.h" // Keil.ARM Compiler::Compiler:Event Recorder
#include "string.h"
#include "ss_def.h"
/* USER CODE BEGIN 0 */
static void SS_TIM_MspPostInit(uint32_t timer_periph);
/* USER CODE END 0 */
TIM_HandleTypeDef htim4;

void timer_dma_config(uint32_t timer_periph);
static uint16_t buffer[2][3 * 6] = {0};
static uint16_t buffer_cf[2][3 * 6] = {0};

void HAL_TIM_ConvCpltCallback(uint32_t tim_periph)
{
    extern osThreadId_t DSPThread_id;
    if (TIMER4 == tim_periph)
    {
        // timer_disable(TIMER4);
        // memcpy(buffer_cf, buffer, sizeof(buffer));
        osThreadFlagsSet(DSPThread_id, TIM4_UPIF);
        // timer_enable(TIMER4);
    }
}

/* TIM2 init function */
void MX_TIM3_Init(void)
{
    timer_oc_parameter_struct timer_ocintpara = {0};
    timer_parameter_struct timer_initpara = {0};

    rcu_periph_clock_enable(RCU_TIMER3);

    timer_deinit(TIMER3);

    // (9+1)*(119+1)/(119+1)=10us

    /* TIMER1 configuration */
    timer_initpara.prescaler = 9;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = 119;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER3, &timer_initpara);

    /*configuration in PWM mode */
    timer_ocintpara.outputstate = TIMER_CCX_ENABLE;
    timer_ocintpara.outputnstate = TIMER_CCXN_DISABLE;
    timer_ocintpara.ocpolarity = TIMER_OC_POLARITY_HIGH;
    timer_ocintpara.ocnpolarity = TIMER_OCN_POLARITY_HIGH;
    timer_ocintpara.ocidlestate = TIMER_OC_IDLE_STATE_LOW;
    timer_ocintpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;

    timer_channel_output_config(TIMER3, TIMER_CH_3, &timer_ocintpara);

    /* CH0 configuration in PWM mode0,duty cycle 25% */
    timer_channel_output_pulse_value_config(TIMER3, TIMER_CH_3, 60);
    timer_channel_output_mode_config(TIMER3, TIMER_CH_3, TIMER_OC_MODE_PWM0);
    timer_channel_output_shadow_config(TIMER3, TIMER_CH_3, TIMER_OC_SHADOW_DISABLE);

    /* auto-reload preload enable */
    timer_auto_reload_shadow_enable(TIMER3);
    /* auto-reload preload enable */
    timer_enable(TIMER3);

    SS_TIM_MspPostInit(TIMER3);
}

/* TIM2 init function */
void MX_TIM2_Init(void)
{
    timer_oc_parameter_struct timer_ocintpara = {0};
    timer_parameter_struct timer_initpara = {0};

    rcu_periph_clock_enable(RCU_TIMER2);

    timer_deinit(TIMER2);

    // 120M/(6*1000) = 20K

    /* TIMER1 configuration */
    timer_initpara.prescaler = 5;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = 999;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER2, &timer_initpara);

    /*configuration in PWM mode */
    timer_ocintpara.outputstate  = TIMER_CCX_ENABLE;
    timer_ocintpara.outputnstate = TIMER_CCXN_DISABLE;
    timer_ocintpara.ocpolarity   = TIMER_OC_POLARITY_HIGH;
    timer_ocintpara.ocnpolarity  = TIMER_OCN_POLARITY_HIGH;
    timer_ocintpara.ocidlestate  = TIMER_OC_IDLE_STATE_LOW;
    timer_ocintpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;

    timer_channel_output_config(TIMER2,TIMER_CH_2,&timer_ocintpara);

     /*configuration in PWM mode0,duty cycle */
    timer_channel_output_pulse_value_config(TIMER2,TIMER_CH_2,10);
    timer_channel_output_mode_config(TIMER2,TIMER_CH_2,TIMER_OC_MODE_PWM0);
    timer_channel_output_shadow_config(TIMER2,TIMER_CH_2,TIMER_OC_SHADOW_DISABLE);

    /* auto-reload preload enable */
    timer_auto_reload_shadow_enable(TIMER2);
    /* auto-reload preload enable */
    timer_enable(TIMER2);


    SS_TIM_MspPostInit(TIMER2);
}

void SS_TIM4_Init(void)
{

    htim4.buffer_ch0 = (uint32_t *)&buffer[0];
    htim4.buffer_ch1 = (uint32_t *)&buffer[1];

    htim4.len_ch0 = (sizeof(buffer[0]) / sizeof(buffer[0][0]));
    htim4.len_ch1 = (sizeof(buffer[1]) / sizeof(buffer[1][0]));

    htim4.buffer_cf = (uint32_t *)&buffer_cf[0];

    timer_ic_parameter_struct timer_icinitpara;
    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable(RCU_TIMER4);

    timer_deinit(TIMER4);

    /* TIMER4 configuration */
    extern __IO uint16_t g_pulse_width_th;

    timer_initpara.prescaler = 120 * 8 - 1; //
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = g_pulse_width_th / 10.0 - .5;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV4;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER4, &timer_initpara);

    /* TIMER4 configuration */
    /* TIMER4 CH0 PWM input capture configuration */
    timer_icinitpara.icpolarity = TIMER_IC_POLARITY_FALLING;//TIMER_IC_POLARITY_FALLING    TIMER_IC_POLARITY_RISING
    timer_icinitpara.icselection = TIMER_IC_SELECTION_DIRECTTI;
    timer_icinitpara.icprescaler = TIMER_IC_PSC_DIV8;
    timer_icinitpara.icfilter = 16 - 1;
    timer_input_pwm_capture_config(TIMER4, TIMER_CH_0, &timer_icinitpara);

    /* slave mode selection: TIMER4 */
    timer_input_trigger_source_select(TIMER4, TIMER_SMCFG_TRGSEL_CI0FE0);
    timer_slave_mode_select(TIMER4, TIMER_SLAVE_MODE_PAUSE);

    /* select the master slave mode */
    timer_master_slave_mode_config(TIMER4, TIMER_MASTER_SLAVE_MODE_ENABLE);

    /* auto-reload preload enable */
    timer_auto_reload_shadow_enable(TIMER4);

    SS_TIM_MspPostInit(TIMER4);

    /* TIMER4 counter enable */
    timer_enable(TIMER4);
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
    case TIMER2:
        rcu_periph_clock_enable(RCU_GPIOB);
        gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
    case TIMER4:
        gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_0);

        timer_interrupt_enable(timer_periph, TIMER_INT_CH1);
        timer_interrupt_flag_clear(timer_periph, TIMER_INT_UP);
        timer_interrupt_enable(timer_periph, TIMER_INT_UP);

        nvic_irq_enable(TIMER4_IRQn,5,0);
    default:
        break;
    }

}
void timer_dma_config(uint32_t timer_periph)
{
    dma_parameter_struct dma_init_struct;

    /* enable DMA clock */
    rcu_periph_clock_enable(RCU_DMA1);

    if (TIMER4 == timer_periph)
    {
        /* initialize DMA channel5 */
        dma_deinit(DMA1, DMA_CH4);
        dma_deinit(DMA1, DMA_CH3);  

        /* DMA channel5 initialize */
        dma_init_struct.periph_addr = (uint32_t)&TIMER_CH0CV(TIMER4);
        dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
        dma_init_struct.memory_addr = (uint32_t)htim4.buffer_ch0;
        dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
        dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_16BIT;
        dma_init_struct.memory_width = DMA_MEMORY_WIDTH_16BIT;
        dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
        dma_init_struct.number = htim4.len_ch0;
        dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
        dma_init(DMA1, DMA_CH4, &dma_init_struct);

        // link dma to timer
        timer_dma_enable(TIMER4, TIMER_DMA_CH0D);
        timer_dma_enable(TIMER4, TIMER_DMA_CH1D);

        /* enable DMA transfer complete interrupt */
        dma_interrupt_enable(DMA1, DMA_CH4, DMA_INT_FTF);

        /* enable DMA channel5 */
        dma_channel_enable(DMA1, DMA_CH4);
        dma_circulation_enable(DMA1, DMA_CH4);

        // dma1 ch3
        dma_init_struct.periph_addr = (uint32_t)&TIMER_CH1CV(TIMER4);
        dma_init_struct.memory_addr = (uint32_t)htim4.buffer_ch1;
        dma_init(DMA1, DMA_CH3, &dma_init_struct);
        dma_circulation_enable(DMA1, DMA_CH3);
        dma_channel_enable(DMA1, DMA_CH3);

        nvic_irq_enable(DMA1_Channel3_Channel4_IRQn, 5, 0);
    }
}