/*
 * @Author       : sansi
 * @Date         : 2021-09-27 15:08:46
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-06 11:38:46
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\config\config.h
 * @brief        :  
 */
#ifndef __CONFIG_H
#define __CONFIG_H

//-------- <<< Use Configuration Wizard in Context Menu >>> --------------------

/*****************************USART*****************************/

//   <o>USART RX BUFFER SIZE <256-4096>
//   <i> USART rx buffer size ,bytes
//   <i> Default: 512
#define USART_RXSIZE 512

#define DEBUG_UART huart3

#define COM_UART huart1

//#define SLAVE_UART huart6

//#define GUI_UART huart2

/*****************************USART*****************************/

// <h>System ADC Configuration
// =======================

//#define USE_TIM_TRIGGER   1

#define USE_CPU_ADC1
//   <o>ADC1 CH NUM <0-16>
//   <i> Defines the ADC1 channel num.
//   <i> Default: 0
#define ADC1_CH_NUM 2

//   <o>ADC2 CH NUM <0-16>
//   <i> Defines the ADC2 channel num.
//   <i> Default: 0
#define ADC2_CH_NUM 4

#if ADC2_CH_NUM > 0
#define USE_CPU_ADC2
#endif

//#define   USE_CPU_ADC3      1

// </h>

/******************* DEV DEFINED *******************/

#define DEV_CODE "BP122"
#define DEV_NUM 0x0deb


//------------- <<< end of configuration section >>> ---------------------------

/******************* DEV DEFINED *******************/

#define POWER_CONVERSION_K 1
#define POWER_CONVERSION_B 1

#ifndef NO_GUI

#define USE_TFT_GUI

#endif


#define SET_FAN_DUTY(pulse)   TIMER_CH0CV(TIMER1) = (pulse)


//预衰减
#define ATT_PRESET (22*2)

// 转换公式  k = k/10 , b = b
#define DBM_2_BIN(dBm)  (((2.8811*(dBm))-503.71)*4096/3333)

//误差限制
#define ERR_LIMIT ((20 * 4096) / 3300)

//最大功率限制
#define MAX_POWER_LIMIT 530



#endif
