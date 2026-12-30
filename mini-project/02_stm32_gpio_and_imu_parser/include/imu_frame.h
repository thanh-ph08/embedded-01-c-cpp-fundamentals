#ifndef IMU_FRAME_H
#define IMU_FRAME_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Giải mã burst 14 byte kiểu MPU6050/IMU (Big-Endian) + kiểm tra CRC-8 (poly 0x07)
 * Frame layout (16 byte):
 *   [0]      Header = 0xAA
 *   [1..14]  14 byte Big-Endian: ax, ay, az, temp, gx, gy, gz (mỗi cái int16_t)
 *   [15]     CRC-8 tính trên bytes [0..14] với đa thức 0x07, init 0x00
 */
#define IMU_FRAME_SIZE   16u
#define IMU_FRAME_HEADER 0xAAu

typedef struct {
    int16_t ax;
    int16_t ay;
    int16_t az;
    int16_t temp_raw;
    int16_t gx;
    int16_t gy;
    int16_t gz;
} ImuSample_t;

/* Cài đặt các hàm sau trong src/imu_frame.c */
uint8_t imu_crc8(const uint8_t *data, size_t len);
bool    imu_parse_frame(const uint8_t raw[IMU_FRAME_SIZE], ImuSample_t *out_sample);

#endif /* IMU_FRAME_H */
