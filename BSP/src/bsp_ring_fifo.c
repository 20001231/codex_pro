/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  version: 1.0.0
  author: sansi
  ******************************************************************************
  */
/* USER CODE END Header */

#include "includes.h"


int a = sizeof(ring_fifo_t);

int32_t fifo_init(ring_fifo_t *fifo, uint8_t *buffer, uint32_t size)
{
    if (!IS_POWER_OF_2(size))
        return -1;

    fifo->in = 0;
    fifo->out = 0;
    fifo->data = buffer;

    if (size < 2)
    {
        fifo->mask = 0;
        return -1;
    }
    fifo->mask = size - 1;

    return 0;
}
