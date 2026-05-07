#include "uart.h"
#include <util/delay.h>
#include "std_types.h"
#include "lm35_sensor.h"
#include "adc.h"
#include "ultrasonic.h"
#include <stdio.h>
#include "icu.h"
#include "pwm.h"
#include "gpio.h"
#include "avr/io.h"
#include "common_macros.h"
#include "external_eeprom.h"
#include "twi.h"


#define CONTROL_READY 0x10
char W1 = 0;
char W2 = 0;
char DTC_flag = 0;
char OVH_flag = 0;
uint8 errors = 0;
uint16 adr = 0x0000;
uint16 adrraed = 0x0000;
char DTC_code[] = "P001";
char OVH_code[] = "P002";
uint8 data;

int main(void)
{
	ADC_init();
	Ultrasonic_init();
	TWI_init();
	GPIO_setupPinDirection(PORTC_ID,PIN4_ID,PIN_INPUT);
	GPIO_setupPinDirection(PORTC_ID,PIN5_ID,PIN_INPUT);
	GPIO_setupPinDirection(PORTC_ID,PIN6_ID,PIN_INPUT);
	GPIO_setupPinDirection(PORTC_ID,PIN7_ID,PIN_INPUT);
	GPIO_setupPinDirection(PORTB_ID,PIN0_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(PORTB_ID,PIN1_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(PORTC_ID,PIN2_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(PORTC_ID,PIN3_ID,PIN_OUTPUT);
	PWM_Timer0_Start(100);

	uint8 received_data;
	uint8 startFlag = 0;
	uint8 temp = 25;  /* Default/last value */
	uint16 distance = 0;
	uint8 distancestr[50] = "Distance = 0 #";
	uint16 sensor_counter = 0;
	char faults[6];

	SREG |= (1<<7);

	/* Initialize UART */
	UART_ConfigType configs = {eight_bit, off, one_bit, 9600};
	UART_init(&configs);

	/* Small delay to ensure UART is stable */
	_delay_ms(100);

	/* Wait for HMI to be ready */
	while(UART_receiveByte() != CONTROL_READY){}

	/* Send acknowledgment back to HMI */
	UART_sendByte(CONTROL_READY);

	while(1)
	{
		/* ====== HIGHEST PRIORITY: CHECK FOR UART DATA ====== */
		if(BIT_IS_SET(UCSRA, RXC)){
			received_data = UDR;  /* Read directly from register */

			if(received_data == 1){
				/* Start monitoring */
				startFlag = 1;
				UART_sendByte('*');
			}
			else if(received_data == 2){
				/* IMMEDIATELY respond with last known values */
				/* DO NOT read sensors here - use cached values */
				UART_sendByte('&');
				UART_sendByte(temp);
				UART_sendByte('&');
				UART_sendString(distancestr);
				UART_sendByte('&');
				UART_sendByte(W1);
				UART_sendByte('&');
				UART_sendByte(W2);
			}
			else if(received_data == 3){
				UART_sendByte('&');
				UART_sendByte(errors);
				for(int j = 0 ; j < errors ; j++){
				for(int i = 0; i < 5 ; i++){
					UART_sendByte('&');
					EEPROM_readByte(++adrraed , &data);
					UART_sendByte(data);
				}
				while(UART_receiveByte() != '&'){}
				}
				adrraed = 0x000;

			}
			else if(received_data == 4){
				/* Stop monitoring */
				UART_sendByte('&');
				startFlag = 0;
			}
		}

		/* ====== BACKGROUND: UPDATE SENSORS ONLY WHEN NO UART ACTIVITY ====== */
		/* Only update sensors periodically to avoid blocking UART */
		if(startFlag && BIT_IS_CLEAR(UCSRA, RXC)){
			sensor_counter++;

			/* Update temperature more frequently (every 50 loops) */
			if(sensor_counter % 50 == 0){
				temp = LM35_getTemperature();
				if(temp > 90){
					if(OVH_flag == 0){
						/* Write overheat fault to EEPROM */
						for(uint8 i = 0; i < 5; i++){
							adr++;
							EEPROM_writeByte(adr, OVH_code[i]);
							_delay_ms(10);  /* EEPROM write delay */
						}
						errors++;
						OVH_flag = 1;
					}
				}
				else{
					OVH_flag = 0;
				}
			}

			/* Update distance LESS frequently (every 200 loops) to avoid blocking */
			if(sensor_counter >= 200){
				distance = Ultrasonic_readDistance();
				sprintf(distancestr, "Distance = %d #", distance);
				sensor_counter = 0;

				if(distance <= 10){
					if(DTC_flag == 0){
						/* Write distance fault to EEPROM */
						for(uint8 i = 0; i < 5; i++){
							adr++;
							EEPROM_writeByte(adr, DTC_code[i]);
							_delay_ms(10);
						}
						errors++;
						DTC_flag = 1;
					}
				}
				else{
					DTC_flag = 0;
				}
			}
		}

		/* ====== BUTTON HANDLING: Quick and non-blocking ====== */
		/* Only check buttons when no UART activity */
		if(BIT_IS_CLEAR(UCSRA, RXC)){
			if(GPIO_readPin(PORTC_ID,PIN4_ID)){
				GPIO_writePin(PORTB_ID,PIN0_ID,1);
				W1 = 1;
				_delay_ms(20);
				while(GPIO_readPin(PORTC_ID,PIN4_ID));
				GPIO_writePin(PORTB_ID,PIN0_ID,0);
				_delay_ms(20);
			}

			if(GPIO_readPin(PORTC_ID,PIN5_ID)){
				GPIO_writePin(PORTB_ID,PIN1_ID,1);
				W1 = 0;
				_delay_ms(20);
				while(GPIO_readPin(PORTC_ID,PIN5_ID));
				GPIO_writePin(PORTB_ID,PIN1_ID,0);
				_delay_ms(20);
			}

			if(GPIO_readPin(PORTC_ID,PIN6_ID)){
				GPIO_writePin(PORTC_ID,PIN2_ID,1);
				W2 = 1;
				_delay_ms(20);
				while(GPIO_readPin(PORTC_ID,PIN6_ID));
				GPIO_writePin(PORTC_ID,PIN2_ID,0);
				_delay_ms(20);
			}

			if(GPIO_readPin(PORTC_ID,PIN7_ID)){
				GPIO_writePin(PORTC_ID,PIN3_ID,1);
				W2 = 0;
				_delay_ms(20);
				while(GPIO_readPin(PORTC_ID,PIN7_ID));
				GPIO_writePin(PORTC_ID,PIN3_ID,0);
				_delay_ms(20);
			}
		}

		/* Very small delay to prevent CPU hogging */
		_delay_ms(1);
	}
}
