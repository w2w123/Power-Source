#include"pid.h"

float Error0,Error1,Errorint,Out,Actual;
float KP = 0.10;
float KI = 0.10;
float KD = 0.00;


u32 PID_Control(float adc,float target)
{

			Actual=adc;
			//误差获取
			Error1=Error0;
			Error0=target-Actual;
			Errorint+=Error0;
			//输出计算
			Out=KP*Error0+KI*Errorint+KD*(Error0-Error1);
			
			if(Out>168){Out=168;}
			if(Out<0){Out=0;} 
			
			return Out;
}

void ReturnVALUE(void)
{
	u32 PWM=PID_Control(Adc1.Finally,12);
	printf("temp_V0 = %.2fV   PWM = %d\r\n",Adc1.Finally,PWM);
}