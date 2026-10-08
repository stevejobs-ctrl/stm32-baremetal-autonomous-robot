//PIN CONNECTIONS
//--------------
//A0  ---> EN1
//A5  --->IN3
//A6  --->ECHO
//A7  --->IN4
//BO  --->TRIGGER
//B6  --->IN1
//B7 --->IN2

#include "speed.h"
#include <stdint.h>
#include "stm32f103xb.h"
#include "direction.h"
#include "ultrasonic.h"
#include "navigation.h"

int main(void)
{
	  gpioinit();
	  timerpwm();
	  pwm2();
	  __enable_irq();
	  state_run();          // never returns


}
