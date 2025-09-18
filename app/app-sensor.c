/**
 *  Barry Feng 07/2023
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <osa/rtos-task.h>
#include <processor/i2c-tegra-hw.h>
#include <misc/bitops.h>
#include <err-hook.h>
#include <i2c/i2c.h>
#include <i2c/i2c-tegra.h>
#include "config.h"
#include "app-sensor.h"
#include "ism330-driver.h"
#include "ring_buffer.h"

#define I2C_RETRY_COUNT_MAX 10
#define I2C_RETRY_DELAY_MS 1000
#define I2C_XFER_TIMEOUT 100000
#define I2C_SENSOR_INIT_DELAY_MS 10000
#define SENSOR_SAMPLE_PERIOD_MS 4
#define CONSUMER_BATCH_SIZE 16
#define CONSUMER_POP_TIMEOUT_MS 100
#define STATUS_REPORT_INTERVAL 2000

#define SENSOR_READER_PRIORITY (rtosIDLE_PRIORITY + 2)
#define SENSOR_CONSUMER_PRIORITY (rtosIDLE_PRIORITY + 1)

sensor_context_t g_sensor_context;

void delay_ms(uint32_t ms);
ism330_status_t i2c_read(void *ctx, uint8_t addr, uint8_t reg, uint8_t *data, size_t len);
ism330_status_t i2c_write(void *ctx, uint8_t addr, uint8_t reg, const uint8_t *data, size_t len);
static void app_sensor_reader_task(void *pvParameters);

void delay_ms(uint32_t ms)
{
	rtosTaskDelay(ms);
}

ism330_status_t i2c_read(void *ctx, uint8_t addr, uint8_t reg, uint8_t *data, size_t len)
{
	struct i2c_handle *hi2c = (struct i2c_handle *)ctx;
	int ret = i2c_reg_read_data(hi2c, addr, reg, 0, data, len, I2C_XFER_TIMEOUT);
	if (ret == E_SUCCESS)
	{
		return ISM330_OK;
	}
	return ISM330_ERROR_COMM;
}

ism330_status_t i2c_write(void *ctx, uint8_t addr, uint8_t reg,
						  const uint8_t *data, size_t len)
{
	struct i2c_handle *hi2c = (struct i2c_handle *)ctx;
	int ret = i2c_reg_write_data(hi2c, addr, reg, 0, data, len, I2C_XFER_TIMEOUT);
	if (ret == E_SUCCESS)
	{
		return ISM330_OK;
	}
	return ISM330_ERROR_COMM;
}

static void app_sensor_reader_task(void *pvParameters)
{
	printf("[Reader] Task starting...\n");

	struct i2c_handle hi2c;
	error_t ret = i2c_controller_init(I2C_AON_BUS_NUM, &hi2c);
	if (ret != E_SUCCESS)
	{
		error_hook("[Reader] Failed to initialize I2C\n");
		rtosTaskDelete(NULL);
		return;
	}

	ism330_config_t imu_config = {
		.accel_odr = ISM330_XL_ODR_208_HZ,
		.accel_fs = ISM330_XL_FS_4G,
		.gyro_odr = ISM330_GY_ODR_208_HZ,
		.gyro_fs = ISM330_GY_FS_500_DPS,
		.enable_fifo = true,
		.enable_temp = true,
		.fifo_threshold = 32,
	};

	ism330_handle_t himu = {
		.i2c_addr = ISM330_I2C_ADDR_PRIMARY,
		.user_ctx = (void *)(&hi2c),
		.i2c_write = i2c_write,
		.i2c_read = i2c_read,
		.delay_ms = delay_ms,
		.accel_sensitivity = 8192.0f,
		.gyro_sensitivity = 70.0f,
		.config = imu_config,
	};

	ism330_status_t status = ism330_init(&himu, &imu_config);
	if (status != ISM330_OK)
	{
		printf("[Reader] Failed to initialize ISM330: %d\n", status);
		rtosTaskDelete(NULL);
		return;
	}

	g_sensor_context.initialized = true;
	ism330_data_t imu_data = {0};
	rtosTick xLastWakeTime = rtosTaskGetTickCount();
	const rtosTick xPeriod = SENSOR_SAMPLE_PERIOD_MS / portTICK_PERIOD_MS;

	while (!g_sensor_context.shutdown_requested)
	{
		bool xl_ready = false;
		bool gy_ready = false;
		status = ism330_data_ready(&himu, &xl_ready, &gy_ready);
		if (xl_ready && gy_ready)
		{
			ism330_read_all(&himu, &imu_data);
			ring_buffer_push(&g_sensor_context.rb, imu_data);
		}

		rtosTaskDelayUntil(&xLastWakeTime, xPeriod);
	}

	rtosTaskDelete(NULL);
}

void app_sensor_init(void)
{
	rtosTaskDelay(I2C_SENSOR_INIT_DELAY_MS);

	ring_buffer_error_t rb_ret = ring_buffer_init(&g_sensor_context.rb, SENSOR_BUFFER_MAX_SAMPLES);
	if (rb_ret != RING_BUFFER_OK)
	{
		printf("[Init] Failed to initialize ring buffer: %d\n", rb_ret);
		return;
	}

	g_sensor_context.initialized = false;
	g_sensor_context.shutdown_requested = false;

	rtosTaskParameters app_sensor_read_params = {
		.pvTaskCode = &app_sensor_reader_task,
		.pcTaskName = (char *)"sensor_reader",
		.uxPriority = SENSOR_READER_PRIORITY,
		.pvParameters = NULL,
		.uxStackDepthBytes = 4096,
	};

	int ret = rtosTaskCreate(&app_sensor_read_params, &g_sensor_context.reader_handle);
	if (ret != rtosPASS)
	{
		error_hook("[Init] Failed to create reader task\n");
		ring_buffer_deinit(&g_sensor_context.rb);
		return;
	}
}

void app_sensor_shutdown(void)
{
	g_sensor_context.shutdown_requested = true;
	rtosTaskDelay(1000);
	ring_buffer_deinit(&g_sensor_context.rb);
}