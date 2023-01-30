/*
 * @Author       : sansi
 * @Date         : 2021-10-26 11:14:48
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-29 09:39:18
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\f30x\core\src\main.c
 * @brief        :
 */

#include "gd32f30x.h"
#include "systick.h"
#include <stdio.h>
#include "gpio.h"
#include "adc.h"
#include "usart.h"
#include "tim.h"
#include "dev_manage.h"
#include "dac.h"
#include "..\config\config.h"

extern bp_paeser_t bp_paeser; 

struct PID_IncTypeDef
{
    float Kp; // Proportional
    float Ki; // Integral
    float Kd; // Derivative

    float Ek;  //
    float Ek1; // e(k-1)
    float Ek2; // e(k-2)
} g_pid = {0};

float PID_Inc(float SetValue, float ActualValue);

volatile float g_alc_att = ATT_PRESET;

pid_dev_manage_t pid_device={
    
    .ctrl_code = SET_ATT,
    .mgc = 0,

    };

int main(void)
{
    
    g_pid.Kp = 0.035f;
    g_pid.Ki = 0.01f;
    g_pid.Kd = 0.01f;

    SS_MspInit();

    MX_GPIO_Init();

    MX_DAC_Init();

    MX_ADC1_Init();
    MX_ADC3_Init();
    MX_USART1_UART_Init();
    MX_TIM3_Init();
    MX_TIM2_Init();
    MX_USART3_UART_Init();



    
    extern void Init_Thread(void);
    Init_Thread();

    
    while (1)
    {
        
    }
}

/**
 * @brief    ALC使能，采用外部中断
 * @return   {*}
 * @author   sansi
 */
void EXTI0_IRQHandler(void)
{
    // if (RESET != exti_interrupt_flag_get(EXTI_0))
    // {
    //    device.enable_flag = (gpio_input_bit_get(GPIOC, GPIO_PIN_0)) ? 1 : 0;
    //    exti_interrupt_flag_clear(EXTI_0);
    //    if (g_alc_att <= ATT_PRESET)
    //    {
    //        g_alc_att = ATT_PRESET;
    //    }
    // }
}

extern uint16_t adc_buffer1[SAMP_CNT][ADC1_CH_NUM];

extern void set_att(uint16_t att_0_25);

void DMA0_Channel0_IRQHandler(void)
{
    if (RESET != dma_interrupt_flag_get(DMA0, DMA_CH0, DMA_INT_FLAG_FTF))
    {
        dma_interrupt_flag_clear(DMA0, DMA_CH0, DMA_INT_FLAG_FTF);

       if(pid_device.ctrl_code == SET_ALC_VALUE && adc_buffer1[0][0] < 64)
       {
           set_att(ATT_PRESET);
           g_alc_att = ATT_PRESET;
       }
       else if ((pid_device.enable_flag && (pid_device.ctrl_code == SET_ALC_VALUE) && pid_device.set_bin > 100) || (pid_device.limit_flag == 1) )
       {
           g_alc_att -= PID_Inc(pid_device.set_bin, adc_buffer1[0][1]);
           if (g_alc_att <= 0)
           {
               g_alc_att = 0;
           }
           else if (g_alc_att > 40.0f)
           {
               g_alc_att = 40.0f;
           }
           set_att(g_alc_att);
           
           if(pid_device.limit_flag == 1 && g_alc_att <= pid_device.mgc)
           {
               pid_device.limit_flag = 0;
               set_att(pid_device.mgc);
           }
       }
       else if(pid_device.ctrl_code == SET_ALC_VALUE)
       {
           if(  adc_buffer1[0][0] > DBM_2_BIN(MAX_POWER_LIMIT))
           {
               pid_device.limit_flag = 1;
               pid_device.set_bin = DBM_2_BIN(MAX_POWER_LIMIT);
           }
       }

    }
}

float PID_Inc(float SetValue, float ActualValue)
{
    float PIDInc; //??

    g_pid.Ek = SetValue - ActualValue;


    if (g_pid.Ek > 100)
    {
        g_pid.Ek = 100;
    }
    else if (g_pid.Ek < -100)
    {
        g_pid.Ek = -100;
    }

    PIDInc = (g_pid.Kp * g_pid.Ek) - (g_pid.Ki * g_pid.Ek1) + (g_pid.Kd * g_pid.Ek2);

    g_pid.Ek2 = g_pid.Ek1;
    g_pid.Ek1 = g_pid.Ek;
    
   if ((g_pid.Ek > -ERR_LIMIT) && (g_pid.Ek < ERR_LIMIT)) //误差范围内
   {
       return 0;
   }

    return PIDInc;
}