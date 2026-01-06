#include "control.h"

void Final_Control(void)
{
	Calculate();
	printf("temp_V0 = %.2fV\r\n",Adc1.Classify);
}
