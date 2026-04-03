/*
 * @Author       : sansi
 * @Date         : 2021-09-15 09:47:29
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-11 14:17:32
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\APP\dev_manage.h
 * @brief        :
 */
#ifndef __DEV_MANGE_H__
#define __DEV_MANGE_H__

#include "ss_parser.h"
#include "bsp_cpu_adc.h"
#include "my_math.h"



/*  macro -------------------------------------------------------------*/
void device_init(dev_manage_t *dev, dev_interface_t *interface);

extern dev_manage_t *p_device;

void all_modules_sr_update();

void soft_reset_mcu(void);

uint8_t set_led_gpio(uint8_t led, uint8_t en);
uint8_t set_elc_gpio(uint8_t bin);
uint8_t set_att_gpio(uint8_t bin);
uint8_t amp_protect_gpio(uint8_t en);

uint8_t dc_pwr_en_gpio(uint8_t en);
uint8_t set_amp_en_gpio(uint8_t en);

uint8_t update_power_att(void);

uint8_t set_elc_base_band(uint8_t band);

void update_th_info(void);

__STATIC_FORCEINLINE uint8_t get_dev_protect_status(void)
{
    return p_device->dev_param->sr.bits.PROTECTED;
}

void set_att(uint16_t att_0_25);
void CPLD_RST(uint8_t en);
void Get_Count_k_b(const uint32_t *data,float *rec);
uint8_t Get_RS485_addr();
void Dac_output(uint8_t chal, int dac);
float Set_ALC_Value(float data);
void clear_alarm_flags();
void Set_Alc_bin(float amp_set);
void Set_DAC_Value(uint32_t data);
#endif
