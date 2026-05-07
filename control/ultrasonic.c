/*
 * ultrasonic.c
 *
 *  Created on: ٠٢‏/١٠‏/٢٠٢٥
 *      Author: ahmed
 */
#include "ultrasonic.h"
volatile uint8 g_edgeCount = 0;   /*variable to store the numbers edges of the icu*/
volatile uint16 g_timeHigh = 0;	  /*the time which the signal is high in*/

ICU_ConfigType configs = {F_CPU_8,RAISING};  /*struct to set the settings of the icu*/

/*function which initiates the ultrasonic sensor and the icu*/

void Ultrasonic_init(void){
	ICU_init(&configs);
	ICU_setCallBack(Ultrasonic_edgeProcessing);
	GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT, ULTRASONIC_TRIGGER_PIN, PIN_OUTPUT);
}

/*function that sends the wave that we will capture it to calculate the distance */

void Ultrasonic_Trigger(void){
	GPIO_writePin(ULTRASONIC_TRIGGER_PORT, ULTRASONIC_TRIGGER_PIN, 1);
	_delay_us(15);
	GPIO_writePin(ULTRASONIC_TRIGGER_PORT, ULTRASONIC_TRIGGER_PIN, 0);
}

/*the function that do the calculations to give us the final distance in cm*/

uint16 Ultrasonic_readDistance(void){
    Ultrasonic_Trigger();

    // Wait until both edges are captured
    while (g_edgeCount < 2);

    uint16 distance = g_timeHigh / 58.8;
    g_edgeCount = 0;

    return distance;
}


/*the call back function of the icu that make it weather work on the raising edge or on the falling edge and
 * takes the timer value that we will use in the function of readDistance*/

void Ultrasonic_edgeProcessing(void){
	g_edgeCount++;
	if(g_edgeCount == 1)
	{
		/*
		 * Clear the timer counter register to start measurements from the
		 * first detected rising edge
		 */
		ICU_clearTimerValue();
		/* Detect falling edge */
		ICU_setEdgeDetectionType(FALLING);
	}
	else if(g_edgeCount == 2)
	{
		/* Store the High time value */
		g_timeHigh = ICU_getInputCaptureValue();
		/* Detect rising edge */
		ICU_setEdgeDetectionType(RAISING);
	}
}


