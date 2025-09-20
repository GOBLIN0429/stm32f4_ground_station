#ifndef __GLOBAl_H
#define __GLOBAl_H

#include <stm32f4xx.h>

// 定义结构体类型
typedef struct {
		u8 one_key_take_off;	// one_key_take_off: 无人机起飞允许，0不允许，1允许
		u8 is_receive;	//	is_receive:小车接收到数据标志位，0没接收，1接收
    // 其他成员...
} ZIGBEE_DATA;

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

extern ZIGBEE_DATA zigbee_data;
extern MPU6050_DATA mpu6050_data;
extern MPU6050_DMP_DATA mpu6050_dmp_data;

#endif

