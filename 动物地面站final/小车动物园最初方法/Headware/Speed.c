#include "stm32f4xx.h"                  // Device header

//计算速度
#define ENCODER_PPR 13       // 编码器线数（精度）
#define INTERRUPT_PERIOD 0.01   // 中断周期，单位秒(TIM6)
#define WHEEL_CIRCUMFERENCE 0.15072 // 轮周长，单位米
#define REDUCTION_RATIO 20.409     // 减速比

float speed_mps; // 线速度，单位 m/s
float speed_rpm; // 转速，单位 RPM
float distance;

//计算速度
float Speed_mps(float delta)
{
   speed_mps = (float)(delta * WHEEL_CIRCUMFERENCE)/ (ENCODER_PPR * 4 * REDUCTION_RATIO * INTERRUPT_PERIOD);
   return speed_mps;
}

float Speed_rpm(float delta)
{
	speed_rpm = (float)(delta * 60.0f)/ (ENCODER_PPR * 4 * REDUCTION_RATIO * INTERRUPT_PERIOD);
   return speed_rpm;
}

float Caculate_distance(float delta)
{
	distance = (float)(delta * WHEEL_CIRCUMFERENCE)/ (ENCODER_PPR * 4 * REDUCTION_RATIO);
	return distance;
}