/*
 * @Author       : sansi
 * @Date         : 2021-10-26 13:05:06
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-05 17:42:33
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\f30x\core\src\gpio.c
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

    //Vprotect-ARM
    gpio_init(ALARM_ARM_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, ALARM_ARM_PIN);
    gpio_bit_reset(ALARM_ARM_GPIO_PORT, ALARM_ARM_PIN);

    //MAX3491 DE
    gpio_init(MAX3491_DE_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, MAX3491_DE_PIN);
    gpio_bit_set(MAX3491_DE_GPIO_PORT, MAX3491_DE_PIN);

    //SP485EEN-L RE
    gpio_init(SP485_RE_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, SP485_RE_Pin);
    gpio_bit_reset(SP485_RE_GPIO_Port, SP485_RE_Pin);

    //enable arm
    gpio_init(Enable_PA_ALL_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, Enable_PA_ALL_Pin);
    gpio_bit_reset(Enable_PA_ALL_GPIO_Port, Enable_PA_ALL_Pin);

    //enable acdc
    gpio_init(dc_pwr_en_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, dc_pwr_en_Pin);
    gpio_bit_reset(dc_pwr_en_GPIO_Port, dc_pwr_en_Pin);

    //switch_acdc
    gpio_init(DC_SWITCH_IN_GPIO_Port, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, DC_SWITCH_IN_Pin);

    //Vprotect-current
    gpio_init(VPROTEC_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, VPROTEC_PIN);
    
    gpio_init(i_alarm_pa1_GPIO_Port, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, i_alarm_pa1_Pin);
    gpio_init(i_alarm_pa2_GPIO_Port, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, i_alarm_pa2_Pin);
    gpio_init(i_alarm_pa3_GPIO_Port, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, i_alarm_pa3_Pin);

}

void SS_GPIO_TogglePin(uint32_t gpio_periph, uint32_t pin)
{
    uint32_t odr = (GPIO_ISTAT(gpio_periph) & (pin));

    GPIO_BOP(gpio_periph) = ((odr & pin) << 16) | (~odr & pin);
}