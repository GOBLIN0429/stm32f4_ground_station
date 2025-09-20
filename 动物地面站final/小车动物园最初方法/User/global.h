#ifndef __GLOBAl_H
#define __GLOBAl_H

#include <stm32f4xx.h>

// 定义结构体类型
typedef struct {
		u8 obstacle_x1;
		u8 obstacle_y1;
		u8 obstacle_x2;
		u8 obstacle_y2;
		u8 is_receive;
    // 其他成员...
} ZIGBEE_DATA_SEND;

// 定义结构体类型
typedef struct {
		u8 tiger;	
		u8 wolf;	
		u8 peacock;
		u8 elephant;
		u8 monkey;
		u8 target_x;
		u8 target_y;
		u8 is_finish;
		u8 is_receive_flag;
    // 其他成员...
} ZIGBEE_DATA_RECEIVE;

// 定义结构体类型
typedef struct {
		int16_t AccX;	
		int16_t AccY;	
		int16_t AccZ;
		int16_t GyroX;
		int16_t GyroY;
		int16_t GyroZ;
} MPU6050_DATA;

// 定义结构体类型
typedef struct {
		float Pitch;	
		float Roll;	
		float Yaw;
} MPU6050_DMP_DATA;

extern ZIGBEE_DATA_SEND zigbee_data_send;
extern ZIGBEE_DATA_RECEIVE zigbee_data_receive;
extern MPU6050_DATA mpu6050_data;
extern MPU6050_DMP_DATA mpu6050_dmp_data;
void reset_animal();

#endif

