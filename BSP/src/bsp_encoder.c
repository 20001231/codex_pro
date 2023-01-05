#include "bsp_encoder.h"


static void update(ec11_t *this)
{
  if (this->tim->CNT == 32768u)
  {
    return;
  }
  if(this->reverse_flag)
  {
    this->change = 32768 -this->tim->CNT + this->value;
  }
  else
  {
    this->change = this->tim->CNT - 32768 + this->value;
  }

  if (this->change <= this->min)
  {
    this->value = this->min;
  }
  else if (this->change > this->max)
  {
    this->value = this->max;
  }
  else
  {
    this->value = this->change;
  }
  this->rst_tim(this);
  if(this->cb!=NULL)
  {
    this->cb(this);
  }
}


static void rst_tim(ec11_t *this)
{
  this->tim->CNT = 32768u;
}

static ec11_t ec11_gain = {
    .reverse_flag = 0,
    .max = 300,
    .tim = TIM4,
    .rst_tim = rst_tim,
    .update = update,
    .cb = NULL
};

ec11_t* p_ec11_gain = &ec11_gain;