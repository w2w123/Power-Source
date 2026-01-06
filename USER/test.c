#include "sys.h"
#include "usart.h" 
#include "delay.h" 
#include "control.h"

int main(void)
{
	Stm32_Clock_Init(336,8,2,7);//设置时钟,168Mhz
	uart_init(84,115200);
	delay_init(168);			      //延时初始化
	ADC_Init();
	TIM2_PWM_CH2_Init(168-1,10-1); 	//Khz的PWM 1ms的定时时间
	TIM2->CCR3=42;  // PA2: 50%占空比 (TIM2_CH2)
	TIM2->CCR4=0;  // PA3: 50%占空比 (TIM2_CH3)
	printf("ABC\r\n");
	while(1)
	{
		Final_Control();
	}
}
