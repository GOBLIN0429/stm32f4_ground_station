#include "path_planner.h"
#include <string.h>
#include <stdio.h>
#include "stm32f4xx.h"

int path_points[MAX_PATH_LEN][2];  // 存放路径的二维坐标，运行完后就已经存放在里面了
u8 obstacles[3][2] = {{5,3},{6,3},{7,3}};
void USART_SendString(const char *str) {
    while (*str) {
        USART_SendData(USART1, *str++);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    }
}


int map[N_map][M_map] = {
	//此处为起点
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0},
   {0,0,0,0,0,0,0}
};

int visited[N_map][M_map] = {0};
int total_free = 0;

Point path[MAX_PATH_LEN];
int path_len = 0;

int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, 1, 0, -1};

// 坐标转换，未实现
void print_map(void)
{
    char buf[64];
    for (int i = 0; i < N_map; i++)
    {
        int len = 0;
        for (int j = 0; j < M_map; j++)
        {
            len += sprintf(buf + len, "%d ", map[i][j]);
        }
        sprintf(buf + len, "\r\n"); 
        USART_SendString(buf);
    }
}

void draw_obstacles(u8 obstacles[3][2])
{
	for(int i = 0; i<3; i++)
	{
		int x;
		int y;
		// 
		y = obstacles[i][0];
		x = obstacles[i][1];
		map[x][y] = 1;
	}
}

int is_valid(int x, int y) {
    return x >= 0 && x < N_map && y >= 0 && y < M_map;
}

int is_free(int x, int y) {
    return is_valid(x, y) && map[x][y] == 0;
}

void count_free_cells(void) {
    total_free = 0;
    for (int i = 0; i < N_map; i++)
        for (int j = 0; j < M_map; j++)
            if (map[i][j] == 0)
                total_free++;
}

int dfs(int x, int y, int visited_count) {
    if (visited_count == total_free) {
        return 1;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (!is_free(nx, ny)) continue;
        if (visited[nx][ny]) continue;

        visited[nx][ny] = 1;
        path[path_len++] = (Point){nx, ny};

        if (dfs(nx, ny, visited_count + 1)) return 1;

        path_len--;
        visited[nx][ny] = 0;
    }

    return 0;
}

void run_path_planner(void) {
    char buf[64];
		
		draw_obstacles(obstacles);
    count_free_cells();

    memset(visited, 0, sizeof(visited));
    path_len = 0;

		// 只保留路径输出
    if (!is_free(0, 0)) {
//        USART_SendString("起点被禁飞，无法起飞。\r\n");
        return;
    }

    visited[0][0] = 1;
    path[path_len++] = (Point){0, 0};

    if (!dfs(0, 0, 1)) {
//        USART_SendString("无法覆盖所有可飞区域！\r\n");
        return;
    }

//    sprintf(buf, "路径规划成功，总路径点数: %d\r\n", path_len);
//		USART_SendString(buf);

    for (int i = 0; i < path_len; i++) {
				// 存坐标
        path_points[i][0] = path[i].x;
        path_points[i][1] = path[i].y;			
        sprintf(buf, "P%d: (%d,%d)\r\n", i + 1, path_points[i][0], path_points[i][1]);
        USART_SendString(buf);
    }
}
