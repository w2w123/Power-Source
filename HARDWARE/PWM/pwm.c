#include "pwm.h"

void TIM2_PWM_CH2_Init(u32 arr, u32 psc)
{
    // 时钟使能
    RCC->APB1ENR |= 1<<0;     // TIM2时钟使能
    RCC->AHB1ENR |= 1<<0;     // 使能PORTA时钟
    
    // 配置PA1, PA2, PA3为PWM输出
    GPIO_Set(GPIOA, PIN1, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_SPEED_100M, GPIO_PUPD_PD);  // TIM2_CH2
    GPIO_Set(GPIOA, PIN2, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_SPEED_100M, GPIO_PUPD_PD);  // TIM2_CH3
    GPIO_Set(GPIOA, PIN3, GPIO_MODE_AF, GPIO_OTYPE_PP, GPIO_SPEED_100M, GPIO_PUPD_PD);  // TIM2_CH4

    // 设置复用功能
    GPIO_AF_Set(GPIOA, 1, 1);  // PA1, AF1 (TIM2_CH2)
    GPIO_AF_Set(GPIOA, 2, 1);  // PA2, AF1 (TIM2_CH3)
    GPIO_AF_Set(GPIOA, 3, 1);  // PA3, AF1 (TIM2_CH4)

    TIM2->ARR = arr;    // 自动重装载值
    TIM2->PSC = psc;    // 预分频器
    
    // 通道2配置 (PA1) - CCMR1[15:8]
    TIM2->CCMR1 |= 6<<12;   // CH2 PWM1模式 (OC2M=110)
    TIM2->CCMR1 |= 1<<11;   // CH2 预装载使能 (OC2PE)
    
    // 通道3配置 (PA2) - CCMR2[7:0]  
    TIM2->CCMR2 |= 6<<4;    // CH3 PWM1模式 (OC3M=110)
    TIM2->CCMR2 |= 1<<3;    // CH3 预装载使能 (OC3PE)
    
    // 通道4配置 (PA3) - CCMR2[15:8]
    TIM2->CCMR2 |= 6<<12;   // CH4 PWM1模式 (OC4M=110)
    TIM2->CCMR2 |= 1<<11;   // CH4 预装载使能 (OC4PE)
    
    // 使能通道2、3、4输出
    TIM2->CCER |= (1<<4) | (1<<8) | (1<<12);  // OC2, OC3, OC4 输出使能
    TIM2->CCER |= (1<<5) | (1<<9) | (1<<13);  // OC2, OC3, OC4 低电平有效
    
    TIM2->CR1 |= 1<<7;      // ARPE使能 
    TIM2->CR1 |= 1<<0;      // 使能定时器2
}

//定时器2中断服务程序
void TIM2_IRQHandler(void)
{ 	
	
	if(TIM2->SR&0X0001)//溢出中断
	{
		
	}
	TIM2->SR&=~(1<<0);//清除中断标志位 	    
}

void TIM2_Int_Init(u32 arr,u32 psc)
{
	RCC->APB1ENR|=1<<0;	//TIM2时钟使能    
 	TIM2->ARR=arr;  	//设定计数器自动重装值 
	TIM2->PSC=psc;  	//预分频器	  
	TIM2->DIER|=1<<0;   //允许更新中断	  
	TIM2->CR1|=0x01;    //使能定时器2
	MY_NVIC_Init(1,3,TIM2_IRQn,2);	//抢占1，子优先级3，组2									 
}
