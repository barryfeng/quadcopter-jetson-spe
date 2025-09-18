/**
 *  Barry Feng 07/2023
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "osa/rtos-task.h"
#include "osa/osa-semaphore.h"
#include "osa/osa-mutex.h"

#include "ism330-driver.h"

#define SENSOR_BUFFER_MAX_SAMPLES 8

typedef enum
{
    RING_BUFFER_OK = 0,
    RING_BUFFER_ERROR_NULL_PTR,
    RING_BUFFER_ERROR_MEMORY,
    RING_BUFFER_ERROR_TIMEOUT,
    RING_BUFFER_ERROR_EMPTY,
    RING_BUFFER_ERROR_MUTEX,
    RING_BUFFER_ERROR_INVALID_SIZE
} ring_buffer_error_t;

typedef struct
{
    ism330_data_t buffer[SENSOR_BUFFER_MAX_SAMPLES];
    uint32_t head;
    uint32_t size;

    uint32_t tail;
    uint32_t count;

    rtosMutexHandle mutex;
    rtosSemaphoreHandle data_available;
} ring_buffer_t;

ring_buffer_error_t ring_buffer_init(ring_buffer_t *rb, uint32_t size);
void ring_buffer_deinit(ring_buffer_t *rb);

ring_buffer_error_t ring_buffer_push(ring_buffer_t *rb, ism330_data_t data);
ring_buffer_error_t ring_buffer_pop(ring_buffer_t *rb, ism330_data_t *data, rtosTick timeout);
ring_buffer_error_t ring_buffer_peek(ring_buffer_t *rb, ism330_data_t *data);

bool ring_buffer_is_full(ring_buffer_t *rb);
bool ring_buffer_is_empty(ring_buffer_t *rb);
ring_buffer_error_t ring_buffer_clear(ring_buffer_t *rb);