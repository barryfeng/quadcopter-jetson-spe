/**
 *  Barry Feng 07/2023
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define ISM330_I2C_ADDR_PRIMARY 0x6A
#define ISM330_I2C_ADDR_SECONDARY 0x6B

/* -------------------- Register Map -------------------- */
#define ISM330_REG_FUNC_CFG_ACCESS 0x01
#define ISM330_REG_PIN_CTRL 0x02
#define ISM330_REG_FIFO_CTRL1 0x07
#define ISM330_REG_FIFO_CTRL2 0x08
#define ISM330_REG_FIFO_CTRL3 0x09
#define ISM330_REG_FIFO_CTRL4 0x0A
#define ISM330_REG_FIFO_CTRL5 0x0B
#define ISM330_REG_ORIENT_CFG_G 0x0C
#define ISM330_REG_INT1_CTRL 0x0D
#define ISM330_REG_INT2_CTRL 0x0E
#define ISM330_REG_WHO_AM_I 0x0F
#define ISM330_REG_CTRL1_XL 0x10
#define ISM330_REG_CTRL2_G 0x11
#define ISM330_REG_CTRL3_C 0x12
#define ISM330_REG_CTRL4_C 0x13
#define ISM330_REG_CTRL5_C 0x14
#define ISM330_REG_CTRL6_C 0x15
#define ISM330_REG_CTRL7_G 0x16
#define ISM330_REG_CTRL8_XL 0x17
#define ISM330_REG_CTRL9_XL 0x18
#define ISM330_REG_CTRL10_C 0x19

#define ISM330_REG_STATUS_REG 0x1E
#define ISM330_REG_STATUS_MASTER 0x39
#define ISM330_REG_FIFO_STATUS1 0x3A
#define ISM330_REG_FIFO_STATUS2 0x3B

#define ISM330_REG_OUT_TEMP_L 0x20
#define ISM330_REG_OUT_TEMP_H 0x21

#define ISM330_REG_OUTX_L_G 0x22
#define ISM330_REG_OUTX_H_G 0x23
#define ISM330_REG_OUTY_L_G 0x24
#define ISM330_REG_OUTY_H_G 0x25
#define ISM330_REG_OUTZ_L_G 0x26
#define ISM330_REG_OUTZ_H_G 0x27

#define ISM330_REG_OUTX_L_XL 0x28
#define ISM330_REG_OUTX_H_XL 0x29
#define ISM330_REG_OUTY_L_XL 0x2A
#define ISM330_REG_OUTY_H_XL 0x2B
#define ISM330_REG_OUTZ_L_XL 0x2C
#define ISM330_REG_OUTZ_H_XL 0x2D

#define ISM330_REG_FIFO_DATA_OUT_L 0x3E
#define ISM330_REG_FIFO_DATA_OUT_H 0x3F

#define ISM330_REG_TIMESTAMP0 0x40
#define ISM330_REG_TIMESTAMP1 0x41
#define ISM330_REG_TIMESTAMP2 0x42
#define ISM330_REG_TIMESTAMP3 0x43

/* -------------------- Data Values -------------------- */
#define ISM330_WHO_AM_I_VALUE 0x6B
#define ISM330_CTRL3_C_SW_RESET 0x01
#define ISM330_CTRL3_C_BDU 0x40
#define ISM330_CTRL3_C_SIM 0x04
#define ISM330_CTRL3_C_IF_INC 0x02

/* -------------------- Data Types -------------------- */
typedef enum
{
    ISM330_XL_ODR_POWERDOWN = 0,
    ISM330_XL_ODR_1_6_HZ = 0x0B,
    ISM330_XL_ODR_12_5_HZ = 0x01,
    ISM330_XL_ODR_26_HZ = 0x02,
    ISM330_XL_ODR_52_HZ = 0x03,
    ISM330_XL_ODR_104_HZ = 0x04,
    ISM330_XL_ODR_208_HZ = 0x05,
    ISM330_XL_ODR_416_HZ = 0x06,
    ISM330_XL_ODR_833_HZ = 0x07,
    ISM330_XL_ODR_1666_HZ = 0x08,
    ISM330_XL_ODR_3333_HZ = 0x09,
    ISM330_XL_ODR_6666_HZ = 0x0A
} ism330_xl_odr_t;

typedef enum
{
    ISM330_XL_FS_2G = 0x00,
    ISM330_XL_FS_4G = 0x02,
    ISM330_XL_FS_8G = 0x03,
    ISM330_XL_FS_16G = 0x01
} ism330_xl_fs_t;

typedef enum
{
    ISM330_GY_ODR_POWERDOWN = 0,
    ISM330_GY_ODR_12_5_HZ = 0x01,
    ISM330_GY_ODR_26_HZ = 0x02,
    ISM330_GY_ODR_52_HZ = 0x03,
    ISM330_GY_ODR_104_HZ = 0x04,
    ISM330_GY_ODR_208_HZ = 0x05,
    ISM330_GY_ODR_416_HZ = 0x06,
    ISM330_GY_ODR_833_HZ = 0x07,
    ISM330_GY_ODR_1666_HZ = 0x08,
    ISM330_GY_ODR_3333_HZ = 0x09,
    ISM330_GY_ODR_6666_HZ = 0x0A
} ism330_gy_odr_t;

typedef enum
{
    ISM330_GY_FS_125_DPS = 0x01,
    ISM330_GY_FS_250_DPS = 0x00,
    ISM330_GY_FS_500_DPS = 0x02,
    ISM330_GY_FS_1000_DPS = 0x04,
    ISM330_GY_FS_2000_DPS = 0x06
} ism330_gy_fs_t;

typedef enum
{
    ISM330_OK = 0,
    ISM330_ERROR_COMM,
    ISM330_ERROR_PARAM,
    ISM330_ERROR_TIMEOUT,
    ISM330_ERROR_NOT_FOUND,
    ISM330_ERROR_CONFIG
} ism330_status_t;

typedef struct
{
    int16_t x;
    int16_t y;
    int16_t z;
} ism330_axis3_t;

typedef struct
{
    ism330_axis3_t accel_raw;
    ism330_axis3_t gyro_raw;
    int16_t temperature_raw;
    float temperature_c;
} ism330_data_t;

typedef struct
{
    ism330_xl_odr_t accel_odr;
    ism330_xl_fs_t accel_fs;
    ism330_gy_odr_t gyro_odr;
    ism330_gy_fs_t gyro_fs;
    bool enable_temp;
    bool enable_fifo;
    uint16_t fifo_threshold;
} ism330_config_t;

typedef struct
{
    uint8_t i2c_addr;
    void *user_ctx;
    ism330_status_t (*i2c_write)(void *ctx, uint8_t addr, uint8_t reg,
                                 const uint8_t *data, size_t len);
    ism330_status_t (*i2c_read)(void *ctx, uint8_t addr, uint8_t reg,
                                uint8_t *data, size_t len);

    void (*delay_ms)(uint32_t ms);

    ism330_config_t config;
    float accel_sensitivity;
    float gyro_sensitivity;
} ism330_handle_t;

/* -------------------- Function Prototypes -------------------- */
ism330_status_t ism330_init(ism330_handle_t *handle, const ism330_config_t *config);
ism330_status_t ism330_reset(ism330_handle_t *handle);
ism330_status_t ism330_who_am_i(ism330_handle_t *handle);
ism330_status_t ism330_config_accel(ism330_handle_t *handle,
                                    ism330_xl_odr_t odr,
                                    ism330_xl_fs_t fs);
ism330_status_t ism330_config_gyro(ism330_handle_t *handle,
                                   ism330_gy_odr_t odr,
                                   ism330_gy_fs_t fs);
ism330_status_t ism330_read_all(ism330_handle_t *handle, ism330_data_t *data);
ism330_status_t ism330_read_accel(ism330_handle_t *handle, ism330_axis3_t *accel);
ism330_status_t ism330_read_gyro(ism330_handle_t *handle, ism330_axis3_t *gyro);
ism330_status_t ism330_read_temp(ism330_handle_t *handle, float *temp_c);
ism330_status_t ism330_data_ready(ism330_handle_t *handle,
                                  bool *xl_ready,
                                  bool *gy_ready);
ism330_status_t ism330_enable(ism330_handle_t *handle,
                              bool enable_xl,
                              bool enable_gy);
ism330_status_t ism330_config_interrupt(ism330_handle_t *handle,
                                        uint8_t int_pin,
                                        bool data_rdy,
                                        bool fifo_th,
                                        bool fifo_ovr);

ism330_status_t ism330_self_test(ism330_handle_t *handle,
                                 bool *xl_pass,
                                 bool *gy_pass);

static inline float ism330_accel_to_g(ism330_handle_t *handle, int16_t raw)
{
    return (float)raw / handle->accel_sensitivity;
}

static inline float ism330_gyro_to_dps(ism330_handle_t *handle, int16_t raw)
{
    return (float)raw / handle->gyro_sensitivity;
}

static inline float ism330_temp_to_celsius(int16_t raw)
{
    return (float)raw / 256.0f + 25.0f;
}

ism330_status_t ism330_config_fifo(ism330_handle_t *handle,
                                   bool enable,
                                   uint16_t threshold,
                                   uint8_t mode);
ism330_status_t ism330_fifo_status(ism330_handle_t *handle,
                                   uint16_t *level,
                                   bool *overrun);
ism330_status_t ism330_fifo_read(ism330_handle_t *handle,
                                 ism330_data_t *data,
                                 size_t count);
