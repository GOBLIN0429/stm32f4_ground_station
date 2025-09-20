#ifndef __DELAY_MS_H
#define __DELAY_MS_H
#include "stm32f4xx.h"                  // Device header

volatile uint32_t ulTimesMS;    // 使用volatile声明，防止变量被编译器优化
static void delay_ms(uint16_t ms);
#endif