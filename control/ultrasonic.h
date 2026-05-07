/*
 * ultrasonic.h
 *
 *  Created on: ٠٢‏/١٠‏/٢٠٢٥
 *      Author: ahmed
 */

#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "gpio.h"
#include "std_types.h"
#include "icu.h"
#include <util/delay.h>

#define ULTRASONIC_TRIGGER_PORT  PORTD_ID
#define ULTRASONIC_TRIGGER_PIN 	 PIN7_ID



void Ultrasonic_init(void);
void Ultrasonic_Trigger(void);
void Ultrasonic_edgeProcessing(void);
uint16 Ultrasonic_readDistance(void);



#endif /* ULTRASONIC_H_ */
