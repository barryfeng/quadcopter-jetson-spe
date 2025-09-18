/**
 *  Barry Feng 07/2023
 */

#ifndef __APP_SENSOR_H
#define __APP_SENSOR_H

#include "ring_buffer.h"

typedef struct
{
    ring_buffer_t rb;
    ism330_data_t buffer_storage[SENSOR_BUFFER_MAX_SAMPLES];
    volatile bool initialized;
    volatile bool shutdown_requested;
    rtosTaskHandle consumer_handle;
    rtosTaskHandle reader_handle;
} sensor_context_t;

void app_sensor_init(void);
void app_sensor_shutdown(void);

#endif