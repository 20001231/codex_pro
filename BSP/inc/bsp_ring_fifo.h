#ifndef __BSP_RING_FIFO_H
#define __BSP_RING_FIFO_H

#include "main.h"
#include "stdint.h"
#include "string.h"

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#define IS_POWER_OF_2(x) ((x) != 0 && (((x) & ((x)-1)) == 0))

    //环形fifo结构体
    typedef struct _ring_fifo_t
    {
        uint32_t in;
        uint32_t out;
        uint32_t mask;
        uint8_t *data;
    } ring_fifo_t;

    __STATIC_FORCEINLINE uint32_t fifo_unused(ring_fifo_t *fifo)
    {
        return (fifo->mask + 1) - (fifo->in - fifo->out);
    }

    __STATIC_FORCEINLINE uint32_t fifo_used(ring_fifo_t *fifo)
    {
        return (fifo->in - fifo->out);
    }

    __STATIC_FORCEINLINE void fifo_copy_in(ring_fifo_t *fifo, uint8_t *src, uint32_t len, uint32_t off)
    {
        uint32_t size = fifo->mask + 1;
        uint32_t l;

        off &= fifo->mask;

        l = MIN(len, size - off);

        memcpy(fifo->data + off, src, l);
        memcpy(fifo->data, src + l, len - l);
    }

    __STATIC_FORCEINLINE void fifo_copy_out(ring_fifo_t *fifo, uint8_t *dst, uint32_t len, uint32_t off)
    {
        uint32_t size = fifo->mask + 1;
        uint32_t l;

        off &= fifo->mask;
        l = MIN(len, size - off);

        memcpy(dst, fifo->data + off, l);
        memcpy(dst + l, fifo->data, len - l);
    }

    __STATIC_FORCEINLINE uint32_t fifo_out_peek(ring_fifo_t *fifo, uint8_t *buf, uint32_t len)
    {
        uint32_t l;

        l = fifo->in - fifo->out;
        if (len > l)
            len = l;

        fifo_copy_out(fifo, buf, len, fifo->out);
        return len;
    }

    int fifo_init(ring_fifo_t *fifo, uint8_t *buffer, uint32_t size);

    __STATIC_FORCEINLINE uint32_t fifo_in(ring_fifo_t *fifo, uint8_t *buf, uint32_t len)
    {
        uint32_t l;

        l = fifo_unused(fifo);
        if (len > l)
            len = l;

        fifo_copy_in(fifo, buf, len, fifo->in);
        fifo->in += len;

        return len;
    }
    __STATIC_FORCEINLINE uint32_t fifo_out(ring_fifo_t *fifo, uint8_t *buf, uint32_t len)
    {
        len = fifo_out_peek(fifo, buf, len);
        fifo->out += len;
        return len;
    }

#ifdef __cplusplus
}
#endif

#endif
