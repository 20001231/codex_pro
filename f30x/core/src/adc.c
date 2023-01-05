/*
 * @Author       : sansi
 * @Date         : 2021-10-27 14:23:56
 * @LastEditors  : sansi
 * @LastEditTime : 2022-08-26 09:38:37
 * @FilePath     : \MDK-ARMd:\hqf\code\8compound1\slave_arm\f30x\core\src\adc.c
 * @brief        :  
 */
#include "adc.h"
#include "systick.h"

void SS_ADC_MspInit(uint32_t adc_periph);

/* ADC1 init function */
void MX_ADC1_Init(void)
{

    SS_ADC_MspInit(ADC0);

    /* enable GPIOA clock */
    rcu_periph_clock_enable(RCU_GPIOA);
    /* enable ADC clock */
    rcu_periph_clock_enable(RCU_ADC0);

    /* config ADC clock */
    rcu_adc_clock_config(RCU_CKADC_CKAPB2_DIV4);

    /* config the GPIO as analog mode */
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_MAX, 0x03);
    

    adc_special_function_config(ADC0, ADC_CONTINUOUS_MODE, DISABLE);
    adc_special_function_config(ADC0, ADC_SCAN_MODE, DISABLE);


    /* ADC trigger config */
    adc_external_trigger_source_config(ADC0, ADC_REGULAR_CHANNEL, ADC0_1_EXTTRIG_REGULAR_EXTI_11);

   
    /* ADC data alignment config */
    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);

    /* ADC mode config */
    adc_mode_config(ADC_MODE_FREE); 

    /* ADC channel length config */
    adc_channel_length_config(ADC0, ADC_REGULAR_CHANNEL, 1);


    /* ADC regular channel config */
    adc_regular_channel_config(ADC0, 0, ADC_CHANNEL_1, ADC_SAMPLETIME_13POINT5);


    /* ADC trigger config */
    adc_external_trigger_config(ADC0, ADC_REGULAR_CHANNEL, ENABLE);


    /* enable ADC interface */
    adc_enable(ADC0);  
    delay_1ms(1);
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC0);
    /* enable ADC interface */

    /* ADC calibration and reset calibration */

    /* ADC DMA function enable */
    adc_dma_mode_enable(ADC0);

    /* connect key EXTI line to key GPIO pin */
    gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOB, GPIO_PIN_SOURCE_11);

    /* configure key EXTI line */
//    exti_init(EXTI_11, EXTI_INTERRUPT, EXTI_TRIG_RISING);
//    exti_interrupt_flag_clear(EXTI_11);
}

void SS_ADC_MspInit(uint32_t adc_periph)
{

    extern CpuAdc_T tadc1;
    
    if (adc_periph == ADC0)
    {
        /* enable DMA0 clock */
        rcu_periph_clock_enable(RCU_DMA0);
        /* ADC_DMA_channel configuration */
        dma_parameter_struct dma_data_parameter;

        /* ADC DMA_channel configuration */
        dma_deinit(DMA0, DMA_CH0);

        /* initialize DMA single data mode */
        dma_data_parameter.periph_addr = (uint32_t)(&ADC_RDATA(ADC0));
        dma_data_parameter.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
        dma_data_parameter.memory_addr = (uint32_t)tadc1.buffer;
        dma_data_parameter.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
        dma_data_parameter.periph_width = DMA_PERIPHERAL_WIDTH_16BIT;
        dma_data_parameter.memory_width = DMA_MEMORY_WIDTH_16BIT;
        dma_data_parameter.direction = DMA_PERIPHERAL_TO_MEMORY;
        dma_data_parameter.number = tadc1.size;
        dma_data_parameter.priority = DMA_PRIORITY_HIGH;
        dma_init(DMA0, DMA_CH0, &dma_data_parameter);

        dma_circulation_enable(DMA0, DMA_CH0);

        /* enable DMA channel */
        dma_channel_enable(DMA0, DMA_CH0);

        dma_interrupt_enable(DMA0, DMA_CH0, DMA_INT_FTF);

        nvic_irq_enable(DMA0_Channel0_IRQn, 4, 0);
    }
    else if (adc_periph == ADC1)
    {
        
    }
}
