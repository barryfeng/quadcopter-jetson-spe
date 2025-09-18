/**
 *  Barry Feng 07/2023
 */

#include "ism330-driver.h"

#define UPDATE_ALL_SIZE 14

static ism330_status_t ism330_write_reg(ism330_handle_t *handle,
                                        uint8_t reg,
                                        uint8_t value)
{
    return handle->i2c_write(handle->user_ctx, handle->i2c_addr, reg, &value, 1);
}

static ism330_status_t ism330_read_reg(ism330_handle_t *handle,
                                       uint8_t reg,
                                       uint8_t *value)
{
    return handle->i2c_read(handle->user_ctx, handle->i2c_addr, reg, value, 1);
}

static void ism330_update_sensitivity(ism330_handle_t *handle)
{
    switch (handle->config.accel_fs)
    {
    case ISM330_XL_FS_2G:
        handle->accel_sensitivity = 16384.0f;
        break;
    case ISM330_XL_FS_4G:
        handle->accel_sensitivity = 8192.0f;
        break;
    case ISM330_XL_FS_8G:
        handle->accel_sensitivity = 4096.0f;
        break;
    case ISM330_XL_FS_16G:
        handle->accel_sensitivity = 2048.0f;
        break;
    }

    switch (handle->config.gyro_fs)
    {
    case ISM330_GY_FS_125_DPS:
        handle->gyro_sensitivity = 262.144f;
        break;
    case ISM330_GY_FS_250_DPS:
        handle->gyro_sensitivity = 131.072f;
        break;
    case ISM330_GY_FS_500_DPS:
        handle->gyro_sensitivity = 65.536f;
        break;
    case ISM330_GY_FS_1000_DPS:
        handle->gyro_sensitivity = 32.768f;
        break;
    case ISM330_GY_FS_2000_DPS:
        handle->gyro_sensitivity = 16.384f;
        break;
    }
}

ism330_status_t ism330_init(ism330_handle_t *handle, const ism330_config_t *config)
{
    const uint8_t retry_count_max = 10;
    const uint32_t retry_delay_ms = 1000;
    ism330_status_t status;

    if (!handle || !handle->i2c_read || !handle->i2c_write)
    {
        return ISM330_ERROR_PARAM;
    }

    for (int retry_count = 0; retry_count < retry_count_max; retry_count++)
    {
        if ((status = ism330_who_am_i(handle)) == ISM330_OK)
        {
            break;
        }
        handle->delay_ms(retry_delay_ms);
    }
    if (status != ISM330_OK)
    {
        return status;
    }

    if (!config)
    {
        return ISM330_ERROR_CONFIG;
    }

    handle->config = *config;
    status = ism330_config_accel(handle,
                                 handle->config.accel_odr,
                                 handle->config.accel_fs);
    if (status != ISM330_OK)
    {
        return status;
    }

    status = ism330_config_gyro(handle,
                                handle->config.gyro_odr,
                                handle->config.gyro_fs);
    if (status != ISM330_OK)
    {
        return status;
    }

    ism330_update_sensitivity(handle);

    uint8_t ctrl3_c = ISM330_CTRL3_C_BDU | ISM330_CTRL3_C_SIM;
    status = ism330_write_reg(handle, ISM330_REG_CTRL3_C, ctrl3_c);

    return status;
}

ism330_status_t ism330_reset(ism330_handle_t *handle)
{
    const uint8_t reset_timeout_ms = 10;
    ism330_status_t status;
    uint8_t ctrl3_c;

    status = ism330_read_reg(handle, ISM330_REG_CTRL3_C, &ctrl3_c);
    if (status != ISM330_OK)
    {
        return status;
    }

    ctrl3_c |= ISM330_CTRL3_C_SW_RESET;
    status = ism330_write_reg(handle, ISM330_REG_CTRL3_C, ctrl3_c);
    if (status != ISM330_OK)
    {
        return status;
    }

    if (handle->delay_ms)
    {
        handle->delay_ms(reset_timeout_ms);
    }

    do
    {
        status = ism330_read_reg(handle, ISM330_REG_CTRL3_C, &ctrl3_c);
        if (status != ISM330_OK)
        {
            return status;
        }
    } while (ctrl3_c & ISM330_CTRL3_C_SW_RESET);

    return ISM330_OK;
}

ism330_status_t ism330_who_am_i(ism330_handle_t *handle)
{
    uint8_t who_am_i;
    ism330_status_t status;

    status = ism330_read_reg(handle, ISM330_REG_WHO_AM_I, &who_am_i);
    if (status != ISM330_OK)
    {
        return status;
    }

    if (who_am_i != ISM330_WHO_AM_I_VALUE)
    {
        return ISM330_ERROR_NOT_FOUND;
    }

    return ISM330_OK;
}

ism330_status_t ism330_config_accel(ism330_handle_t *handle,
                                    ism330_xl_odr_t odr,
                                    ism330_xl_fs_t fs)
{
    uint8_t accel_odr = ((uint8_t)odr << 4) | ((uint8_t)fs << 2);

    handle->config.accel_odr = odr;
    handle->config.accel_fs = fs;
    ism330_update_sensitivity(handle);

    return ism330_write_reg(handle, ISM330_REG_CTRL1_XL, accel_odr);
}

ism330_status_t ism330_config_gyro(ism330_handle_t *handle,
                                   ism330_gy_odr_t odr,
                                   ism330_gy_fs_t fs)
{
    uint8_t gyro_odr = ((uint8_t)odr << 4) | ((uint8_t)fs << 1);
    handle->config.gyro_odr = odr;
    handle->config.gyro_fs = fs;
    ism330_update_sensitivity(handle);

    return ism330_write_reg(handle, ISM330_REG_CTRL2_G, gyro_odr);
}

ism330_status_t ism330_read_all(ism330_handle_t *handle, ism330_data_t *data)
{
    uint8_t buffer[UPDATE_ALL_SIZE];
    ism330_status_t status;
    status = handle->i2c_read(handle->user_ctx, handle->i2c_addr,
                              ISM330_REG_OUT_TEMP_L, buffer, sizeof(buffer));
    if (status != ISM330_OK)
    {
        return status;
    }

    data->temperature_raw = (int16_t)(buffer[1] << 8) | buffer[0];
    data->temperature_c = ism330_temp_to_celsius(data->temperature_raw);

    data->gyro_raw.x = (int16_t)(buffer[3] << 8) | buffer[2];
    data->gyro_raw.y = (int16_t)(buffer[5] << 8) | buffer[4];
    data->gyro_raw.z = (int16_t)(buffer[7] << 8) | buffer[6];

    data->accel_raw.x = (int16_t)(buffer[9] << 8) | buffer[8];
    data->accel_raw.y = (int16_t)(buffer[11] << 8) | buffer[10];
    data->accel_raw.z = (int16_t)(buffer[13] << 8) | buffer[12];

    return ISM330_OK;
}

ism330_status_t ism330_read_accel(ism330_handle_t *handle, ism330_axis3_t *accel)
{
    uint8_t buffer[6];
    ism330_status_t status;

    status = handle->i2c_read(handle->user_ctx, handle->i2c_addr,
                              ISM330_REG_OUTX_L_XL, buffer, 6);
    if (status != ISM330_OK)
    {
        return status;
    }

    accel->x = (int16_t)(buffer[1] << 8) | buffer[0];
    accel->y = (int16_t)(buffer[3] << 8) | buffer[2];
    accel->z = (int16_t)(buffer[5] << 8) | buffer[4];

    return ISM330_OK;
}

ism330_status_t ism330_read_gyro(ism330_handle_t *handle, ism330_axis3_t *gyro)
{
    uint8_t buffer[6];
    ism330_status_t status;

    status = handle->i2c_read(handle->user_ctx, handle->i2c_addr,
                              ISM330_REG_OUTX_L_G, buffer, 6);
    if (status != ISM330_OK)
    {
        return status;
    }

    gyro->x = (int16_t)(buffer[1] << 8) | buffer[0];
    gyro->y = (int16_t)(buffer[3] << 8) | buffer[2];
    gyro->z = (int16_t)(buffer[5] << 8) | buffer[4];

    return ISM330_OK;
}

ism330_status_t ism330_data_ready(ism330_handle_t *handle,
                                  bool *xl_ready,
                                  bool *gy_ready)
{
    uint8_t status_reg;
    ism330_status_t status;

    status = ism330_read_reg(handle, ISM330_REG_STATUS_REG, &status_reg);
    if (status != ISM330_OK)
    {
        return status;
    }

    if (xl_ready)
    {
        *xl_ready = (status_reg & 0x01) != 0;
    }

    if (gy_ready)
    {
        *gy_ready = (status_reg & 0x02) != 0;
    }

    return ISM330_OK;
}