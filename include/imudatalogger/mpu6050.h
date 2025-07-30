#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>
#include <stdbool.h>
#include "hardware/i2c.h"

#define TO_UINT8T(value) (uint8_t)(value)

#define MPU6050_PWR_MGMT_1_REG     TO_UINT8T(0x6B)
#define MPU6050_GYRO_CONFIG_REG    TO_UINT8T(0x1B)
#define MPU6050_ACCEL_CONFIG_REG   TO_UINT8T(0x1C)
#define MPU6050_SMPRT_DIV_REG      TO_UINT8T(0x19)
#define MPU6050_LOWPASS_CONFIG_REG TO_UINT8T(0x1A)
#define MPU6050_WHO_AM_I_REG       TO_UINT8T(0x75)
#define MPU6050_ACCEL_XOUT_REG     TO_UINT8T(0x3B)

#define TEMP_SCALE_FACTOR  340.0f
#define TEMP_OFFSET_FACTOR 36.53f

typedef enum
{
    ACCEL_RANGE_2G =  0x00,
    ACCEL_RANGE_4G =  0x01,
    ACCEL_RANGE_8G =  0x02,
    ACCEL_RANGE_16G = 0x03
} mpu6050_accel_range_t;

typedef enum
{
    GYRO_RANGE_250DEG =  0x00,
    GYRO_RANGE_500DEG =  0x01,
    GYRO_RANGE_1000DEG = 0x02,
    GYRO_RANGE_2000DEG = 0x03
} mpu6050_gyro_range_t;
typedef struct
{
    i2c_inst_t *i2c_port;
    uint8_t address;
    mpu6050_gyro_range_t gyro_range;
    mpu6050_accel_range_t accel_range;
} mpu6050_t;

typedef struct
{
    float accel_x;
    float accel_y;
    float accel_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
    float temperature;
} mpu6050_data_t;

typedef struct
{
    int16_t accel_x_raw;
    int16_t accel_y_raw;
    int16_t accel_z_raw;
    int16_t gyro_x_raw;
    int16_t gyro_y_raw;
    int16_t gyro_z_raw;
    int16_t temperature_raw;
} mpu6050_raw_data_t;

void mpu6050_reset_and_wake(const mpu6050_t *restrict mpu);
void mpu6050_set_gyro_range(mpu6050_t *restrict mpu, mpu6050_gyro_range_t range_val);
void mpu6050_set_accel_range(mpu6050_t *restrict mpu, mpu6050_accel_range_t range_val);
void mpu6050_set_sample_rate_divider();
void mpu6050_set_dlpf();
void mpu6050_init(
    mpu6050_t *restrict mpu,
    uint8_t mpu6050_addr,
    i2c_inst_t *i2c_port,
    mpu6050_accel_range_t accel_range_param,
    mpu6050_gyro_range_t gyro_range_param
    );
bool mpu6050_check_connection(const mpu6050_t *restrict mpu);
void mpu6050_read_data(const mpu6050_t *restrict mpu, mpu6050_data_t *restrict output_data);
void mpu6050_read_raw_data(const mpu6050_t *restrict mpu, mpu6050_raw_data_t *restrict output_raw_data);

#endif // MPU6050_H