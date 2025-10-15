/*
 * @Author       : sansi
 * @Date         : 2021-10-26 11:14:48
 * @LastEditors  : sansi
 * @LastEditTime : 2023-09-07 09:25:01
 * @FilePath     : \bp130\f30x\core\src\main.c
 * @brief        :
 */

#include "gd32f30x.h"
#include "systick.h"
#include "cmsis_os2.h"
#include <stdio.h>
#include "gpio.h"
#include "adc.h"
#include "usart.h"
#include "tim.h"
#include "dev_manage.h"
#include "dac.h"
#include "..\config\config.h"

#include "includes.h"
void myPrintf(const char* format, ...)
{
    char str[100];
    uint32_t len;
    va_list args; 
    
    va_start(args, format); 
    len = vsprintf(str,format,args);
    va_end(args);

    uart_send_string(str, len);
}

int main(void)
{

    SS_MspInit();

    MX_GPIO_Init();

    MX_DAC_Init();

    MX_ADC1_Init();
    MX_ADC3_Init();
    MX_USART1_UART_Init();
//    MX_TIM3_Init();
//    MX_TIM2_Init();
//    SS_TIM4_Init();
    MX_USART3_UART_Init();

    extern void Init_Thread(void);
    Init_Thread();

    
    while (1)
    {
        
    }
}




