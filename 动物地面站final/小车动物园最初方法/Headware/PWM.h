#ifndef __PWM_H
#define __PWM_H

void PWM_Init(void);

//设置占空比控速
void PWMA_SetCompare(int compare);
void PWMB_SetCompare(int compare);
void PWMC_SetCompare(int compare);
void PWMD_SetCompare(int compare);
void Set_PWM(int compareA,int compareB,int compareC,int compareD);

#endif

