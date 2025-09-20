#include "global.h"

ZIGBEE_DATA_SEND zigbee_data_send = {
	.obstacle_x1 = 0,
	.obstacle_y1 = 0,
	.obstacle_x2 = 0,
	.obstacle_y2 = 0,
	.is_receive = 0
};
ZIGBEE_DATA_RECEIVE zigbee_data_receive = {
	.monkey = 0,
	.tiger = 0,
	.wolf = 0,
	.peacock = 0,
	.elephant = 0,
	.target_x = 0,
	.target_y = 0,
	.is_finish = 0,
	.is_receive_flag = 0
};
MPU6050_DATA mpu6050_data;
MPU6050_DMP_DATA mpu6050_dmp_data;

void reset_animal()
{
	zigbee_data_receive.elephant = 0;
	zigbee_data_receive.monkey = 0;
	zigbee_data_receive.peacock = 0;
	zigbee_data_receive.tiger = 0;
	zigbee_data_receive.wolf = 0;
}
