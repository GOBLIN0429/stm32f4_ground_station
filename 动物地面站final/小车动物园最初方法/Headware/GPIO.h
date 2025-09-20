#ifndef __GPIO_H
#define __GPIO_H

void XINx_Init(void);
//各个电机正反转。正Z反F
void Z1_rotating(void);
void F1_rotating(void);
void Z2_rotating(void);
void F2_rotating(void);
void Z3_rotating(void);
void F3_rotating(void);
void Z4_rotating(void);
void F4_rotating(void);
void car_forward(float target_distance);
void car_turn(int16_t angle);

#endif

