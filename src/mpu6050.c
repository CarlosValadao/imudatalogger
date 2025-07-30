#include "imudatalogger/mpu6050.h"

static const float ACCEL_SCALE_FACTORS[] = {
    16384.0f, // ACCEL_RANGE_2G
    8192.0f,  // ACCEL_RANGE_4G
    4096.0f,  // ACCEL_RANGE_8G
    2048.0f,  // ACCEL_RANGE_16G
};

static const float GYRO_SCALE_FACTORS[] = {
    131.0f,  // GYRO_RANGE_250DEG
    65.5f, // GYRO_RANGE_500DEG
    32.8f, // GYRO_RANGE_1000DEG
    16.4f  // GYRO_RANGE_2000DEG
};

void mpu6050_reset_and_wake(const mpu6050_t *mpu)
{
    uint8_t data[] = { MPU6050_PWR_MGMT_1_REG, 0b10000000};
    i2c_write_blocking(mpu->i2c_port, mpu->address, data, 2, false);
    sleep_ms(100);
    data[1] = 0x00;
    i2c_write_blocking(mpu->i2c_port, mpu->address, data, 2, false);
    sleep_ms(10);
}

void mpu6050_set_gyro_range(mpu6050_t *restrict mpu, mpu6050_gyro_range_t range_val)
{
    //TODO
}

void mpu6050_set_accel_range(mpu6050_t *restrict mpu, mpu6050_accel_range_t range_val)
{
    //TODO
}

void mpu6050_set_sample_rate_divider()
{
    //TODO
}

void mpu6050_set_dlpf()
{
    //TODO
}

void mpu6050_init(
    mpu6050_t *restrict mpu,
    uint8_t mpu6050_addr,
    i2c_inst_t *i2c_port,
    mpu6050_accel_range_t accel_range_param,
    mpu6050_gyro_range_t gyro_range_param
    )
{
    mpu->address = mpu6050_addr;
    mpu->i2c_port = i2c_port;
    mpu->accel_range = accel_range_param;
    mpu->gyro_range = gyro_range_param;
    
    mpu6050_reset_and_wake(mpu);

    uint8_t accel_config_data[2] = {MPU6050_ACCEL_CONFIG_REG, (uint8_t) accel_range_param << 3};
    i2c_write_blocking(mpu->i2c_port, mpu->address, accel_config_data, 2, false);

    uint8_t gyro_config_data[2] = {MPU6050_GYRO_CONFIG_REG, (uint8_t) gyro_range_param << 3};
    i2c_write_blocking(mpu->i2c_port, mpu->address, gyro_config_data, 2, false);
}

bool mpu6050_check_connection(const mpu6050_t *mpu)
{
    uint8_t data;
    uint8_t mpu_who_am_i = MPU6050_WHO_AM_I_REG;
    i2c_write_blocking(mpu->i2c_port, mpu->address, &mpu_who_am_i, (uint8_t) 1, true);
    i2c_read_blocking(mpu->i2c_port, mpu->address, &data, (uint8_t) 1, false);
    return (data == mpu->address);
}

void mpu6050_read_raw_data(const mpu6050_t *restrict mpu, mpu6050_raw_data_t *restrict output_raw_data)
{
    uint8_t raw_data[14];
    uint8_t reg_out_start_addr = MPU6050_ACCEL_XOUT_REG;

    i2c_write_blocking(mpu->i2c_port, mpu->address, &reg_out_start_addr, 1, true);
    i2c_read_blocking(mpu->i2c_port, mpu->address, raw_data, 14, false);

    output_raw_data->accel_x_raw = (raw_data[0] << 8 | raw_data[1]);
    output_raw_data->accel_y_raw = (raw_data[2] << 8 | raw_data[3]);
    output_raw_data->accel_z_raw = (raw_data[4] << 8 | raw_data[5]);
    output_raw_data->temperature_raw = (raw_data[6] << 8 | raw_data[7]);
    output_raw_data->gyro_x_raw = (raw_data[8] << 8 | raw_data[9]);
    output_raw_data->gyro_y_raw = (raw_data[10] << 8  | raw_data[11]);
    output_raw_data->gyro_z_raw = (raw_data[12] << 8 | raw_data[13]);
}

void mpu6050_read_data(const mpu6050_t *restrict mpu, mpu6050_data_t *restrict output_data)
{
    mpu6050_raw_data_t raw_data;
    mpu6050_read_raw_data(mpu, &raw_data);
    float accel_scale = ACCEL_SCALE_FACTORS[mpu->accel_range];
    float gyro_scale = GYRO_SCALE_FACTORS[mpu->gyro_range];

    output_data->accel_x = raw_data.accel_x_raw / accel_scale;
    output_data->accel_y = raw_data.accel_y_raw / accel_scale;
    output_data->accel_z = raw_data.accel_z_raw / accel_scale;

    output_data->gyro_x  = raw_data.gyro_x_raw  / gyro_scale;
    output_data->gyro_y  = raw_data.gyro_y_raw  / gyro_scale;
    output_data->gyro_z  = raw_data.gyro_z_raw  / gyro_scale;

    output_data->temperature = (raw_data.temperature_raw / TEMP_SCALE_FACTOR) + TEMP_OFFSET_FACTOR;
}
