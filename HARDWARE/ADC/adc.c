#include "adc.h"
double Float = 0.06;
SensorADC  Adc1; SensorADC  Adc2; SensorADC  Adc3; SensorADC  Adc4;

void ADC_Init(void)
{
 	RCC->APB2ENR|=1<<10;    //使能ADC3时钟
	RCC->AHB1ENR|=1<<2;    	//使能PORTC时钟
	GPIO_Set(GPIOC,PIN0|PIN1|PIN2|PIN3,GPIO_MODE_AIN,0,0,GPIO_PUPD_PU);	//PC0|PC1|PC2|PC3,模拟输入,下拉   

	RCC->APB2RSTR|=1<<8;   	//ADCs复位
	RCC->APB2RSTR&=~(1<<8);	//复位结束	 
	ADC->CCR=3<<16;			//ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz
 	
	ADC3->CR1=0;   			//CR1设置清零
	ADC3->CR2=0;   			//CR2设置清零
	ADC3->CR1|=0<<24;      	//12位模式
	ADC3->CR1|=0<<8;    	//非扫描模式	
	
	ADC3->CR2&=~(1<<1);    	//单次转换模式
 	ADC3->CR2&=~(1<<11);   	//右对齐	
	ADC3->CR2|=0<<28;    	//软件触发
	
	ADC3->SQR1&=~(0XF<<20);
	ADC3->SQR1|=0<<20;     	//1个转换在规则序列中 也就是只转换规则序列1 			   
	//设置通道5的采样时间
	ADC3->SMPR2&=~(7<<(3*5));//通道5采样时间清空	  
 	ADC3->SMPR2|=7<<(3*5); 	//通道5  480个周期,提高采样时间可以提高精确度	 
 	ADC3->CR2|=1<<0;	   	//开启AD转换器	  
}

u16 Get_Adc(u8 ch)   
{
	//设置转换序列	  		 
	ADC3->SQR3&=0XFFFFFFE0;//规则序列1 通道ch
	ADC3->SQR3|=ch;		  			    
	ADC3->CR2|=1<<30;       //启动规则转换通道 
	while(!(ADC3->SR&1<<1));//等待转换结束	 	   
	return ADC3->DR;		//返回adc值	
}

u16 Get_Adc_Average(u8 ch,u8 times)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		temp_val+=Get_Adc(ch);
		delay_ms(1);
	}
	return temp_val/times;
}


void Calculate(void) 
{
	Adc1.primary=Get_Adc_Average(10,20);
	Adc2.primary=Get_Adc_Average(11,20);
	Adc3.primary=Get_Adc_Average(12,20);
	Adc4.primary=Get_Adc_Average(13,20);
	
	Adc1.Classify=Adc1.primary*3.3/(4096)+0.06;
	Adc2.Classify=Adc2.primary*3.3/(4096)+0.06;
	Adc3.Classify=Adc3.primary*3.3/(4096)+0.06;
	Adc4.Classify=Adc4.primary*3.3/(4096)+0.06;
	
	Adc1.Finally=10*Adc1.Classify;
	Adc2.Finally=10*Adc2.Classify;
	Adc3.Finally=10*Adc3.Classify;
	Adc4.Finally=10*Adc4.Classify;
}

