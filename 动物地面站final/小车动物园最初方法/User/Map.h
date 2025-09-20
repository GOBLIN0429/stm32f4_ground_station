#ifndef __MAP_H
#define __MAP_H

#include <stm32f4xx.h>

/******************************************************************************
 *状态机定义区
 ******************************************************************************/
 typedef enum {MAIN_PAGE, ONE_KEY_TAKE_OFF_PUSH, ONE_KEY_TAKE_OFF, MAP} PageState;
 
extern PageState page_state;

void lidar_data_receive(float *coordinate, u8 *receive_pack);
void Map_draw_x_y(float *coordinate);
void LCD_GUI_MAP(void);
void LCD_GUI_SETUP(void);
void page_task(void);
float caculate_distance(float cx, float cy);
u8 check_drone_state(void);
 
#endif

