#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

#define MPU6050_PWR_MGMT_1_REG     0x6B
#define MPU6050_GYRO_CONFIG_REG    0x1B
#define MPU6050_ACCEL_CONFIG_REG   0x1C
#define MPU6050_SMPRT_DIV_REG      0x19
#define MPU6050_LOWPASS_CONFIG_REG 0x1A
#define MPU6050_WHO_AM_I_REG       0x75

void mpu6050_reset_and_wake(uint8_t mpu_addr);
void mpu6050_set_gyro_range();
void mpu6050_set_accel_range();
void mpu6050_set_sample_rate_divider();
void mpu6050_set_dlpf();
void mpu6050_init();
void mpu6050_check_connection();


#endif // MPU6050_H