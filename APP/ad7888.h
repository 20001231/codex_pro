#ifndef __AD7888_H
#define __AD7888_H

#include "main.h"
#include "bsp_cpu_adc.h"

#ifdef  HAL_SPI_MODULE_ENABLED   
#include "spi.h"
#define USE_AD7888
#endif

#ifdef USE_AD7888

#define ENABLE_AD7888_1 HAL_GPIO_WritePin(AD7888_CS_GPIO_Port, AD7888_CS_Pin, GPIO_PIN_RESET);
#define DISABLE_AD7888_1 HAL_GPIO_WritePin(AD7888_CS_GPIO_Port, AD7888_CS_Pin, GPIO_PIN_SET);

#define ENABLE_AD7888_2 ;
#define DISABLE_AD7888_2 ;

#define USED_REF_IN 0

typedef struct __AD7888_T
{
  uint16_t *p_TxData;
  __IO uint8_t dev_id ;
  CpuAdc_T adc1;
  CpuAdc_T adc2;

  void (*start_ad_0)(void);
  void (*start_ad_1)(void);

}AD7888_T;


void AD7888_Init(void);


#endif

#endif

