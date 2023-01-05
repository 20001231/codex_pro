#ifndef __BSP_ENCODER_H
#define __BSP_ENCODER_H

#include "main.h"



#include "tim.h"


typedef struct
{
  uint8_t reverse_flag:1;
  uint8_t change_flag:1;
  int16_t change;
  uint16_t max;
  uint16_t min;
  uint16_t value;
//  TIM_TypeDef *tim;
  //reset encode value
  void (*rst_tim)(void *);
  //update encode value
  void (*update)(void *);
  //callback
  void (*cb)(void *);
} ec11_t;

extern ec11_t* p_ec11_gain ;

#endif


