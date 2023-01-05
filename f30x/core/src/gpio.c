/*
 * @Author       : sansi
 * @Date         : 2021-10-26 13:05:06
 * @LastEditors  : sansi
 * @LastEditTime : 2022-10-31 16:33:25
 * @FilePath     : \BP085_C1\slave_arm\f30x\core\src\gpio.c
 * @brief        :
 */

#include "gpio.h"

void MX_GPIO_Init(void)
{
    // enable all clock
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);
    rcu_periph_clock_enable(RCU_AF);
    
    //swd
    gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);

    // GPIO LED
    gpio_init(RUN_LED_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, RUN_LED_Pin);
    gpio_bit_reset(RUN_LED_GPIO_Port,RUN_LED_Pin);

}

void SS_GPIO_TogglePin(uint32_t gpio_periph, uint32_t pin)
{
    uint32_t odr = (GPIO_ISTAT(gpio_periph) & (pin));

    GPIO_BOP(gpio_periph) = ((odr & pin) << 16) | (~odr & pin);
}