/**
 *  Barry Feng 07/2023
 */

#include "ring_buffer.h"

#include <stdio.h>
#include "osa/osa-values.h"

ring_buffer_error_t ring_buffer_init(ring_buffer_t *rb, uint32_t size)
{
    if (rb == NULL)
    {
        return RING_BUFFER_ERROR_NULL_PTR;
    }

    if (size == 0)
    {
        return RING_BUFFER_ERROR_INVALID_SIZE;
    }

    memset(rb, 0, sizeof(ring_buffer_t));
    rb->size = size;

    rtosError ret = rtosMutexCreate(NULL, &rb->mutex);
    if (ret != rtosPASS)
    {
        printf("Ring buffer mutex creation failed!\n");
        return RING_BUFFER_ERROR_MEMORY;
    }

    ret = rtosSemaphoreCreateCounting(NULL, rb->size, 0, &rb->data_available);
    if (ret != rtosPASS)
    {
        printf("Ring buffer semaphore creation failed!\n");
        return RING_BUFFER_ERROR_MEMORY;
    }

    memset(rb->buffer, 0, rb->size * sizeof(ism330_data_t));

    return RING_BUFFER_OK;
}

void ring_buffer_deinit(ring_buffer_t *rb)
{
    if (rb != NULL)
    {
        rb->head = 0;
        rb->tail = 0;
        rb->count = 0;
    }
}

ring_buffer_error_t ring_buffer_push(ring_buffer_t *rb, ism330_data_t data)
{
    if (rb == NULL)
    {
        return RING_BUFFER_ERROR_NULL_PTR;
    }

    if (rtosMutexAcquire(rb->mutex, rtosMAX_DELAY) != rtosPASS)
    {
        printf("Failed to acquire mutex during buffer push!\n");
        return RING_BUFFER_ERROR_MUTEX;
    }

    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % rb->size;
    if (rb->count == rb->size)
    {
        rb->tail = (rb->tail + 1) % rb->size;
    }
    else
    {
        rb->count++;
    }

    if (rtosMutexRelease(rb->mutex) != rtosPASS)
    {
        printf("Failed to release mutex during buffer push!\n");
        return RING_BUFFER_ERROR_MUTEX;
    }

    rtosSemaphoreRelease(rb->data_available);

    return RING_BUFFER_OK;
}

ring_buffer_error_t ring_buffer_pop(ring_buffer_t *rb, ism330_data_t *data, rtosTick timeout)
{
    if (rb == NULL)
    {
        return RING_BUFFER_ERROR_NULL_PTR;
    }

    if (rtosSemaphoreAcquire(rb->data_available, timeout) != rtosPASS)
    {
        return RING_BUFFER_ERROR_TIMEOUT;
    }

    if (rtosMutexAcquire(rb->mutex, rtosMAX_DELAY) != rtosPASS)
    {
        rtosSemaphoreRelease(rb->data_available);
        return RING_BUFFER_ERROR_MUTEX;
    }

    if (rb->count <= 0)
    {
        rtosMutexRelease(rb->mutex);
        return RING_BUFFER_ERROR_EMPTY;
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % rb->size;
    rb->count--;

    rtosMutexRelease(rb->mutex);

    return RING_BUFFER_OK;
}

ring_buffer_error_t ring_buffer_peek(ring_buffer_t *rb, ism330_data_t *data)
{
    if (rb == NULL)
    {
        return RING_BUFFER_ERROR_NULL_PTR;
    }

    if (rtosMutexAcquire(rb->mutex, rtosMAX_DELAY) != rtosPASS)
    {
        return RING_BUFFER_ERROR_MUTEX;
    }

    if (rb->count <= 0)
    {
        rtosMutexRelease(rb->mutex);
        return RING_BUFFER_ERROR_EMPTY;
    }

    *data = rb->buffer[rb->tail];

    rtosMutexRelease(rb->mutex);

    return RING_BUFFER_OK;
}

ring_buffer_error_t ring_buffer_clear(ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return RING_BUFFER_ERROR_NULL_PTR;
    }

    if (rtosMutexAcquire(rb->mutex, rtosMAX_DELAY) != rtosPASS)
    {
        return RING_BUFFER_ERROR_MUTEX;
    }

    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;

    while (rtosSemaphoreAcquire(rb->data_available, 0) == rtosPASS)
    {
    }

    memset(rb->buffer, 0, rb->size * sizeof(ism330_data_t));
    rtosMutexRelease(rb->mutex);

    return RING_BUFFER_OK;
}

bool ring_buffer_is_full(ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return false;
    }

    return (rb->count == rb->size);
}

bool ring_buffer_is_empty(ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return true;
    }

    return (rb->count == 0);
}