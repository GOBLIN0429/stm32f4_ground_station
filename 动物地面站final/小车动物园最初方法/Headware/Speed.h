#ifndef __Speed_H
#define __Speed_H

//计算速度
#define ENCODER_PPR 13       // 编码器线数（精度）
#define INTERRUPT_PERIOD 0.01   // 中断周期，单位秒(TIM6)
#define WHEEL_CIRCUMFERENCE 0.15072 // 轮周长，单位米
#define REDUCTION_RATIO 20.409     // 减速比

float Speed_mps(float delta);//返回线速度
float Speed_rpm(float delta);//返回转速
float Caculate_distance(float delta);

#endif

