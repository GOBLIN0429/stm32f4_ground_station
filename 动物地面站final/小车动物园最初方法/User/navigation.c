#include <stm32F4xx.h>
#include <string.h>
#include <math.h>
#include "bsp_UART.h"
#include "navigation.h"
#include "global.h"
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    return *(int*)a - *(int*)b; 
}

void sort_three(int a, int b, int c, int *result) {
    int nums[3] = {a, b, c};
    qsort(nums, 3, sizeof(int), compare);
    result[0] = nums[0];
    result[1] = nums[1];
    result[2] = nums[2];
}

/************************
输入障碍坐标，输出目标点
************************/
void cal_target(u8 *target_x1, u8 *target_y1, u8 *target_x2, u8 *target_y2, u8 obstacles[3][2])
{
	//	坐标转换
	for(int i = 0; i<3; i++)
	{
		obstacles[i][0] = 9-obstacles[i][0]+1;
		obstacles[i][1] = 7-obstacles[i][1]+1;
	}
	// 先判断是行相等还是列相等 obstacles先x(列)后y(行)
	// 若x相等，即竖着的障碍
	if (obstacles[0][0] == obstacles[1][0] && obstacles[1][0] == obstacles[2][0])
	{
		int res[3];
		// 计算y，从小到大排序
		sort_three(obstacles[0][1], obstacles[1][1],obstacles[2][1],res);
		// 目标点赋值
		*target_x1 = obstacles[0][0];
		*target_x2 = obstacles[0][0];
		*target_y1 = res[0];
		*target_y2 = res[2];
		return;
	}
	// 若y相等，即横着的障碍
	if (obstacles[0][1] == obstacles[1][1] && obstacles[1][1] == obstacles[2][1])
	{
		int res[3];
		// 计算y，从小到大排序
		sort_three(obstacles[0][0], obstacles[1][0],obstacles[2][0],res);
		// 目标点赋值
		*target_y1 = obstacles[0][1];
		*target_y2 = obstacles[0][1];
		*target_x1 = res[0];
		*target_x2 = res[2];
		return;
	}
}
