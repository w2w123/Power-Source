#ifndef __TIMER_H
#define __TIMER_H
#include "sys.h"
#include "delay.h"

void TIM2_PWM_CH2_Init(u32 arr,u32 psc);
void TIM2_Int_Init(u32 arr,u32 psc);
#endif
