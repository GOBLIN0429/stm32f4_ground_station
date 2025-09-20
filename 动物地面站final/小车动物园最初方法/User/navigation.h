#ifndef __NAVIGATION_H
#define __NAVIGATION_H

#include <stm32f4xx.h>

int compare(const void *a, const void *b);
void sort_three(int a, int b, int c, int *result);
void cal_target(u8 *target_x1, u8 *target_y1, u8 *target_x2, u8 *target_y2, u8 obstacles[3][2]);
 
#endif

