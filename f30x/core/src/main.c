/*
 * @Author       : sansi
 * @Date         : 2021-10-26 11:14:48
 * @LastEditors  : sansi
 * @LastEditTime : 2022-11-17 10:28:24
 * @FilePath     : \BP085_C1\slave_arm\f30x\core\src\main.c
 * @brief        :
 */

#include "gd32f30x.h"
#include "systick.h"
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "adc.h"
#include "usart.h"
#include "tim.h"
#include "dev_manage.h"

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

extern const bp_command_t dev_commands[];

//volatile float g_alc_att = ATT_PRESET;


extern volatile uint32_t uwTick;

uint8_t led_set_flag = 0;

int main(void)
{
#if defined(BP122)
    g_pid.Kp = 0.035f;
    g_pid.Ki = 0.01f;
    g_pid.Kd = 0.01f;

#elif defined(BP085_C1)
    g_pid.Kp = 0.035f;
    g_pid.Ki = 0.01f;
    g_pid.Kd = 0.01f;
#endif

    SS_MspInit();

    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_USART1_UART_Init();
    MX_TIM3_Init();
    MX_USART3_UART_Init();
    
    extern void Init_Thread(void);
    Init_Thread();

//    device_init();

//    init_ss_parser(dev_commands, NULL);
//    
//    set_att(g_alc_att+0.1F);

    while (1)
    {
//        if (usart_rx_flag == 0x01)
//        {
//            //数据处理
//            uint16_t RxSize = usart_get_dma_receive_cnt(&huart1);
//            lwrb_write(bp_paeser.p_frame_buff, (uint8_t *)huart1.pRxBuffPtr, RxSize);
//            SS_UARTEx_ReceiveToIdle_DMA(&huart1);
//            usart_rx_flag = 0;
//            void handle_data();
//            handle_data();
//        }
//        if (uwTick % 100 == 0)
//        {
//            if (led_set_flag == 0)
//            {
//                led_set_flag = 1;
//                SS_GPIO_TogglePin(RUN_LED_GPIO_Port, RUN_LED_Pin);
//            }
//        }
//        else
//        {
//            led_set_flag = 0;
//        }
    }
}

/**
 * @brief    ALC使能，采用外部中断
 * @return   {*}
 * @author   sansi
 */
void EXTI0_IRQHandler(void)
{
    if (RESET != exti_interrupt_flag_get(EXTI_0))
    {
//        device.enable_flag = (gpio_input_bit_get(GPIOC, GPIO_PIN_0)) ? 1 : 0;
//        exti_interrupt_flag_clear(EXTI_0);
//        if (g_alc_att <= ATT_PRESET)
//        {
//            g_alc_att = ATT_PRESET;
//        }
    }
}

//extern uint16_t adc_buffer1[ADC1_CH_NUM][SAMP_CNT];

void DMA0_Channel0_IRQHandler(void)
{
    if (RESET != dma_interrupt_flag_get(DMA0, DMA_CH0, DMA_INT_FLAG_FTF))
    {
        dma_interrupt_flag_clear(DMA0, DMA_CH0, DMA_INT_FLAG_FTF);

        gpio_bit_set(GPIOA, GPIO_PIN_6);
      
//        if(device.ctrl_code == CMD_ALC && adc_buffer1[0][0] < 64)
//        {
//            set_att(ATT_PRESET);
//            g_alc_att = ATT_PRESET;
//        }
//        else if ((device.enable_flag && (device.ctrl_code == CMD_ALC) && device.set_bin > 100) || (device.limit_flag == 1) )
//        {
//            g_alc_att -= PID_Inc(device.set_bin, adc_buffer1[0][0]);
//            if (g_alc_att <= 0)
//            {
//                g_alc_att = 0;
//            }
//            else if (g_alc_att > 127.0f)
//            {
//                g_alc_att = 127.0f;
//            }
//            set_att(g_alc_att);
//            
//            if(device.limit_flag == 1 && g_alc_att <= device.mgc)
//            {
//                device.limit_flag = 0;
//                set_att(device.mgc);
//            }
//        }
//        else if(device.ctrl_code == CMD_MGC)
//        {
//            if(  adc_buffer1[0][0] > DBM_2_BIN(MAX_POWER_LIMIT))
//            {
//                device.limit_flag = 1;
//                device.set_bin = DBM_2_BIN(MAX_POWER_LIMIT);
//            }
//        }

        gpio_bit_reset(GPIOA, GPIO_PIN_6);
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
    
//    if ((g_pid.Ek > -ERR_LIMIT) && (g_pid.Ek < ERR_LIMIT)) //误差范围内
//    {
//        return 0;
//    }

    return PIDInc;
}