#ifndef ADC_H
#define ADC_H
#include "sys.h"
#include "delay.h"
#include "control.h"

typedef struct
{
	double primary;
	double Classify;
	double Finally;
}SensorADC;

extern SensorADC Adc1, Adc2, Adc3, Adc4;

void ADC_Init(void);	//ADC 初始化
u16 Get_Adc(u8 ch); //获得某个通道值
u16 Get_Adc_Average(u8 ch,u8 times);//得到某个通道给定次数采样的平均值
float Final_ADC(float ch);
void Calculate(void);

#endif

