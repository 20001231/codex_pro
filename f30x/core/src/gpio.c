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


    //MAX3491 DE
    gpio_init(MAX3491_DE_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, MAX3491_DE_PIN);
    gpio_bit_set(MAX3491_DE_GPIO_PORT, MAX3491_DE_PIN);

    //SP485EEN-L RE
    gpio_init(SP485_RE_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, SP485_RE_Pin);
    gpio_bit_reset(SP485_RE_GPIO_Port, SP485_RE_Pin);

    //RS485 Addr
    gpio_init(RS485_ADD_A0_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, RS485_ADD_A0_PIN);
    gpio_init(RS485_ADD_A1_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, RS485_ADD_A1_PIN);
    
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
    
    gpio_init(VPROTEC0_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, VPROTEC0_PIN);
    
    gpio_init(VPROTEC1_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, VPROTEC1_PIN);
    
    gpio_init(VPROTEC2_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, VPROTEC2_PIN);
    
    gpio_init(VPROTEC3_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, VPROTEC3_PIN);
    
    //power err
    gpio_init(POWER_ERR_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, POWER_ERR_PIN);

    //width duty
    gpio_init(SOVER_WIDTH_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, SOVER_WIDTH_PIN);
    
    gpio_init(SOVER_DUTY_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, SOVER_DUTY_PIN);
    
    gpio_init(OVER_WIDTH_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, OVER_WIDTH_PIN);
    
    gpio_init(OVER_DUTY_GPIO_PORT, GPIO_MODE_IPD, GPIO_OSPEED_2MHZ, OVER_DUTY_PIN);
    
    //cpld rst en
//    gpio_init(CPLD_RST_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, CPLD_RST_PIN);
//    gpio_bit_reset(CPLD_RST_GPIO_PORT, CPLD_RST_PIN);
    
//    gpio_init(CPLD_EN_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, CPLD_EN_PIN);
//    gpio_bit_reset(CPLD_EN_GPIO_PORT, CPLD_EN_PIN);
    
    //LED
    gpio_init(ALARM_LED_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, ALARM_LED_Pin);
    gpio_bit_reset(ALARM_LED_GPIO_Port, ALARM_LED_Pin);
    
    gpio_init(VSWR_LED_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, VSWR_LED_Pin);
    gpio_bit_reset(VSWR_LED_GPIO_Port, VSWR_LED_Pin);
    
    gpio_init(DC_RUN_LED_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, DC_RUN_LED_Pin);
    gpio_bit_reset(DC_RUN_LED_GPIO_Port, DC_RUN_LED_Pin);
    
    gpio_init(TEMP_LED_GPIO_Port, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, TEMP_LED_Pin);
    gpio_bit_reset(TEMP_LED_GPIO_Port, TEMP_LED_Pin);
    
    gpio_init(STATE_BIT0_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, STATE_BIT0_PIN);
    gpio_bit_reset(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
    
    gpio_init(STATE_BIT1_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, STATE_BIT1_PIN);
    gpio_bit_reset(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
    
    gpio_init(STATE_BIT2_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_MAX, STATE_BIT2_PIN);
    gpio_bit_reset(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);

}

void SS_GPIO_TogglePin(uint32_t gpio_periph, uint32_t pin)
{
    uint32_t odr = (GPIO_ISTAT(gpio_periph) & (pin));

    GPIO_BOP(gpio_periph) = ((odr & pin) << 16) | (~odr & pin);
}