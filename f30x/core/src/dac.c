/*
 * @Author       : sansi
 * @Date         : 2022-08-25 13:39:29
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-29 10:11:07
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\f30x\core\src\dac.c
 * @brief        :
 */

#include "dac.h"

/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

/* DAC init function */
void MX_DAC_Init(void)
{
    /* enable the clock of peripherals */
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_DAC);

    /* once enabled the DAC, the corresponding GPIO pin is connected to the DAC converter automatically */
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_4);

    dac_deinit();
    /* configure the DAC0 */
    dac_trigger_disable(DAC0);
    dac_wave_mode_config(DAC0, DAC_WAVE_DISABLE);
    dac_output_buffer_enable(DAC0);

    dac_data_set(DAC0, DAC_ALIGN_12B_R, 0);//DAC_ALIGN_12B_L

    dac_enable(DAC0);
}

void MX_DAC1_Init(void)
{
    /* enable the clock of peripherals */
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_DAC);

    /* once enabled the DAC, the corresponding GPIO pin is connected to the DAC converter automatically */
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
    
//    dac_deinit();
    /* configure the DAC0 */
    dac_trigger_disable(DAC1);
    dac_wave_mode_config(DAC1, DAC_WAVE_DISABLE);
    dac_output_buffer_enable(DAC1);

    dac_data_set(DAC1, DAC_ALIGN_12B_R, 0);

    dac_enable(DAC1);
//    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
//    dac_trigger_disable(DAC0);
//    dac_wave_mode_config(DAC0, DAC_WAVE_DISABLE);
//    dac_output_buffer_enable(DAC0);

//    dac_data_set(DAC0, DAC_ALIGN_12B_R, 0);

//    dac_enable(DAC0);
}
