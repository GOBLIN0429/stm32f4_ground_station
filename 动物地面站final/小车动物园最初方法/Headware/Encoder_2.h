#ifndef __ENCODER_H
#define __ENCODER_H

void Encoder_Init(void);
//·µ»Ø±àÂëÆ÷¶ÁÊý
int Encoder1_Get(void);
int Encoder2_Get(void);
int Encoder3_Get(void);
int Encoder4_Get(void);
//PID
int CCR_FeedbackControlA(int TargetCCR, int CurrentCCR);
int CCR_FeedbackControlB(int TargetCCR, int CurrentCCR);
int CCR_FeedbackControlC(int TargetCCR, int CurrentCCR);
int CCR_FeedbackControlD(int TargetCCR, int CurrentCCR);
int angle(float Angle,float Gyroy,float Mechanical_Angle);
#endif

