/*
 * @Author       : sansi
 * @Date         : 2021-10-27 14:23:56
 * @LastEditors  : sansi
 * @LastEditTime : 2023-09-07 09:25:03
 * @FilePath     : \bp130\f30x\core\src\adc.c
 * @brief        :  
 */
#include "adc.h"
#include "systick.h"
#include "config.h"
void SS_ADC_MspInit(uint32_t adc_periph);

/* ADC0 init function */
void MX_ADC1_Init(void)
{

    /* enable GPIOA clock */
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    /* enable ADC clock */
    rcu_periph_clock_enable(RCU_ADC0);
    /* config ADC clock */
    rcu_adc_clock_config(RCU_CKADC_CKAPB2_DIV4);

    /* config the GPIO as analog mode */
    // gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_MAX, (uint32_t)(0xfc));
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_MAX, GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7);
    gpio_init(GPIOB, GPIO_MODE_AIN, GPIO_OSPEED_MAX, GPIO_PIN_0|GPIO_PIN_1);
    gpio_init(GPIOC, GPIO_MODE_AIN, GPIO_OSPEED_MAX, GPIO_PIN_0|GPIO_PIN_4|GPIO_PIN_5);  

    /* ADC mode config */
    adc_mode_config(ADC_MODE_FREE);
    /* ADC continuous function enable */
    adc_special_function_config(ADC0, ADC_CONTINUOUS_MODE, ENABLE);
    /* ADC scan function enable */
    adc_special_function_config(ADC0, ADC_SCAN_MODE, ENABLE);
    /* ADC data alignment config */
    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);

    /* ADC channel length config */
    adc_channel_length_config(ADC0, ADC_REGULAR_CHANNEL, 10);

    /* ADC regular channel config */
    
    adc_regular_channel_config(ADC0, 0, ADC_CHANNEL_2, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 1, ADC_CHANNEL_3, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 2, ADC_CHANNEL_5, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 3, ADC_CHANNEL_6, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 4, ADC_CHANNEL_7, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 5, ADC_CHANNEL_8, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 6, ADC_CHANNEL_9, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 7, ADC_CHANNEL_10, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 8, ADC_CHANNEL_14, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC0, 9, ADC_CHANNEL_15, ADC_SAMPLETIME_71POINT5);
    
    /* ADC trigger config */
    adc_external_trigger_source_config(ADC0, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE);
    adc_external_trigger_config(ADC0, ADC_REGULAR_CHANNEL, ENABLE);

    adc_oversample_mode_config(ADC0, ADC_OVERSAMPLING_ALL_CONVERT, ADC_OVERSAMPLING_SHIFT_5B, ADC_OVERSAMPLING_RATIO_MUL32);
    adc_oversample_mode_enable(ADC0);

    /* ADC DMA function enable */
    adc_dma_mode_enable(ADC0);
    /* enable ADC interface */
    adc_enable(ADC0);
    delay_1ms(1);
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC0);

    /* ADC software trigger enable */
    adc_software_trigger_enable(ADC0, ADC_REGULAR_CHANNEL);

    SS_ADC_MspInit(ADC0);
}

/* ADC2 init function */
void MX_ADC3_Init(void)
{

    SS_ADC_MspInit(ADC2);

    /* enable GPIOA clock */
    rcu_periph_clock_enable(RCU_GPIOC);
    
    rcu_periph_clock_enable(RCU_GPIOA);
    /* enable ADC clock */
    rcu_periph_clock_enable(RCU_ADC2);

    /* config ADC clock */
    rcu_adc_clock_config(RCU_CKADC_CKAPB2_DIV4);

    /* config the GPIO as analog mode */
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_MAX, GPIO_PIN_0|GPIO_PIN_1);
    
    gpio_init(GPIOC, GPIO_MODE_AIN, GPIO_OSPEED_MAX,GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3);

    adc_special_function_config(ADC2, ADC_CONTINUOUS_MODE, ENABLE);
    adc_special_function_config(ADC2, ADC_SCAN_MODE, ENABLE);


    /* ADC trigger config */
    adc_external_trigger_source_config(ADC2, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE);
    adc_external_trigger_config(ADC2, ADC_REGULAR_CHANNEL, ENABLE);

    adc_oversample_mode_config(ADC2, ADC_OVERSAMPLING_ALL_CONVERT, ADC_OVERSAMPLING_SHIFT_5B, ADC_OVERSAMPLING_RATIO_MUL32);
    adc_oversample_mode_enable(ADC2);

   
    /* ADC data alignment config */
    adc_data_alignment_config(ADC2, ADC_DATAALIGN_RIGHT);

    /* ADC channel length config */
    adc_channel_length_config(ADC2, ADC_REGULAR_CHANNEL, 5);


    /* ADC regular channel config */
    adc_regular_channel_config(ADC2, 0, ADC_CHANNEL_0, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC2, 1, ADC_CHANNEL_1, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC2, 2, ADC_CHANNEL_11, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC2, 3, ADC_CHANNEL_12, ADC_SAMPLETIME_71POINT5);
    adc_regular_channel_config(ADC2, 4, ADC_CHANNEL_13, ADC_SAMPLETIME_71POINT5);
    
    
    
    /* ADC trigger config */
    adc_external_trigger_config(ADC2, ADC_REGULAR_CHANNEL, ENABLE);


    /* enable ADC interface */
    adc_enable(ADC2);  
    delay_1ms(1);
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC2);
    /* enable ADC interface */

    /* ADC calibration and reset calibration */

    /* ADC DMA function enable */
    adc_dma_mode_enable(ADC2);

    adc_software_trigger_enable(ADC2, ADC_REGULAR_CHANNEL);
    SS_ADC_MspInit(ADC2);

}

void SS_ADC_MspInit(uint32_t adc_periph)
{

    extern CpuAdc_T tadc1;
    #if defined USE_CPU_ADC2
    extern CpuAdc_T tadc2;
    #endif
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

        nvic_irq_enable(DMA0_Channel0_IRQn, 9, 0);
    }
    else if (adc_periph == ADC2)
    {
        #if defined USE_CPU_ADC2
    
      /* enable DMA0 clock */
        rcu_periph_clock_enable(RCU_DMA1);
        /* ADC_DMA_channel configuration */
        dma_parameter_struct dma_data_parameter;

        /* ADC DMA_channel configuration */
        dma_deinit(DMA1, DMA_CH4);

        /* initialize DMA single data mode */
        dma_data_parameter.periph_addr = (uint32_t)(&ADC_RDATA(ADC2));
        dma_data_parameter.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
        dma_data_parameter.memory_addr = (uint32_t)tadc2.buffer;
        dma_data_parameter.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
        dma_data_parameter.periph_width = DMA_PERIPHERAL_WIDTH_16BIT;
        dma_data_parameter.memory_width = DMA_MEMORY_WIDTH_16BIT;
        dma_data_parameter.direction = DMA_PERIPHERAL_TO_MEMORY;
        dma_data_parameter.number = tadc2.size;
        dma_data_parameter.priority = DMA_PRIORITY_HIGH;
        dma_init(DMA1, DMA_CH4, &dma_data_parameter);

        dma_circulation_enable(DMA1, DMA_CH4);

        /* enable DMA channel */
        dma_channel_enable(DMA1, DMA_CH4);

        dma_interrupt_enable(DMA1, DMA_CH4, DMA_INT_FTF);

        nvic_irq_enable(DMA1_Channel3_Channel4_IRQn, 10, 0);
        #endif
    }

}
