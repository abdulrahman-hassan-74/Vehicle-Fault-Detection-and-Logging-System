/*
 * pwm.c
 *
 *  Created on: ٢٥‏/٠٩‏/٢٠٢٥
 *      Author: abdelrahman hassan
 */
#include "pwm.h"

void PWM_Timer0_Start(uint8 duty_cycle){
	DDRB |= (1<<3);
	TCCR0 = (1<<WGM01) | (1<<WGM00) | (1<<COM01) | (1<<CS02) | (1<<CS00);
	uint16 value = ((uint16)duty_cycle * 255) / 100;
	uint8 val = value;
	OCR0 = val;
}
