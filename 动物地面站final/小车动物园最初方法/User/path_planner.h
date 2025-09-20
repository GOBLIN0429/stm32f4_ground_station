#ifndef __PATH_PLANNER_H
#define __PATH_PLANNER_H

#include "stm32f4xx.h"

#define N_map 9
#define M_map 7
#define MAX_PATH_LEN (N_map * M_map)

typedef struct {
    int x;
    int y;
} Point;

void run_path_planner(void);
void print_map(void);
void draw_obstacles(u8 obstacles[3][2]);
extern int path_points[MAX_PATH_LEN][2];  // 存放路径的二维坐标
extern u8 obstacles[3][2];

#endif
