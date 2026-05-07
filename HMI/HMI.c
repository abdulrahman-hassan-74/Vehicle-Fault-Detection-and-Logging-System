/* ===============================================
 * MCU 1 - HMI (Receiver with LCD and Keypad)
 * =============================================== */

#include "uart.h"
#include <util/delay.h>
#include "lcd.h"
#include "keypad.h"
#include "std_types.h"
#include "timer.h"
#include <avr/io.h>

#define HMI_READY 0x10
void Start_Operatiion(void);
void Display_Values(void);
void Retrieve_Faults(void);
void Stop_Monitoring(void);
void display_disable (void);
char display = 0;
char tick = 0;
uint8 data;

Timer_ConfigType tiemrConfigs = {0,7600,timer_1,CLK_prescaler_1024,compare};
uint8 distance[50];
uint8 fault[5];
uint8 fault2[7];


int main(void)
{
	uint8 key;
	SREG |= (1<<7);

	/* Initialize LCD and UART */
	LCD_init();

	UART_ConfigType configs = {eight_bit, off, one_bit, 9600};
	UART_init(&configs);
	/* Send ready signal to Control MCU */
	UART_sendByte(HMI_READY);

	/* Wait for acknowledgment from Control MCU */
	while(UART_receiveByte() != HMI_READY){}

	while(1)
	{
		LCD_clearScreen();
		LCD_displayString("1.Start");
		LCD_moveCursor(1,0);
		LCD_displayString("2.Display Values");
		LCD_moveCursor(2,0);
		LCD_displayString("3.Faults");
		LCD_moveCursor(3,0);
		LCD_displayString("4.Stop");


		key = KEYPAD_getPressedKey();
		_delay_ms(100);
		switch(key){
		case 1:
			Start_Operatiion();
			break;
		case 2:
			Display_Values();
			break;
		case 3:
			Retrieve_Faults();
			break;
		case 4:
			Stop_Monitoring();
			break;

		}
	}
}



void Start_Operatiion(void){
	UART_sendByte(1);
	while(UART_receiveByte() != '*'){}
	LCD_clearScreen();
	LCD_displayString("Oper. Started!");
	LCD_moveCursor(1,0);
	LCD_displayString("Monitoring");
	LCD_moveCursor(2,0);
	LCD_displayString("Active ...");
	for (uint16_t i = 0; i < 100; i++)
	{
		_delay_ms(100); // 100 * 100 = 10,000 ms = 10 s
	}
}

void Display_Values(void){
	display = 1;
	LCD_clearScreen();
	Timer_init(&tiemrConfigs);
	Timer_setCallBack(display_disable , timer_1);
	while(display){

		UART_sendByte(2);

		while(UART_receiveByte() != '&'){}
		uint8 temp = UART_receiveByte();
		while(UART_receiveByte() != '&'){}
		UART_receiveString(distance);
		while(UART_receiveByte() != '&'){}
		uint8 W1 = UART_receiveByte();
		while(UART_receiveByte() != '&'){}
		uint8 W2 = UART_receiveByte();


		LCD_moveCursor(0,0);
		LCD_displayString("Temp : ");
		LCD_intgerToString(temp);
		LCD_displayString("      ");
		LCD_moveCursor(1,0);
		LCD_displayString(distance);
		LCD_moveCursor(2,0);
		if(W1 == 1){
			LCD_displayString("W1 opened");
		}
		else{
			LCD_displayString("W1 closed");
		}
		LCD_moveCursor(3,0);
		if(W2 == 1){
			LCD_displayString("W2 opened");
		}
		else{
			LCD_displayString("W2 closed");
		}
	}
	Timer_deInit(timer_1);
		LCD_clearScreen();
	while(1){
		LCD_moveCursor(0,0);
		LCD_displayString("Display Again?");
		LCD_moveCursor(1,0);
		LCD_displayString("Press 2 if yes");
		LCD_moveCursor(2,0);
		LCD_displayString("Other if no");
		if(KEYPAD_getPressedKey() == 2){
			Display_Values();
		}
		else if(KEYPAD_getPressedKey() >= 0){
			break;
		}
		}


}

void Stop_Monitoring(void){
	UART_sendByte(4);
	while(UART_receiveByte() != '&'){}
	LCD_clearScreen();
	LCD_displayString("Monitoring");
	LCD_moveCursor(1,0);
	LCD_displayString("Stopped");

	for (uint16_t i = 0; i < 100; i++)
	{
		_delay_ms(100); // 100 * 100 = 10,000 ms = 10 s
	}
}


void display_disable (void){
	tick++;
	if(tick >= 9){
		display = 0;
		tick = 0;
	}
}

void Retrieve_Faults(void){
	LCD_clearScreen();
	LCD_displayString("P001 means");
	LCD_moveCursor(1,0);
	LCD_displayString("Dist. so close");
	LCD_moveCursor(2,0);
	LCD_displayString("P002 means");
	LCD_moveCursor(3,0);
	LCD_displayString("Over heat");
	_delay_ms(2000);
	LCD_clearScreen();
	UART_sendByte(3);
	while(UART_receiveByte() != '&'){}
	uint8 errors = UART_receiveByte();
	for(int j = 0; j < errors ; j++){
	for(int i = 0; i < 5; i++){
		while(UART_receiveByte() != '&'){}
		data = UART_receiveByte();
		fault[i] = data;
	}
	if(j%4 == 0){
		LCD_clearScreen();
	}
	LCD_moveCursor(j%4,0);
	LCD_displayString(fault);
	_delay_ms(200);
	UART_sendByte('&');
	}
	_delay_ms(3000);
	LCD_clearScreen();
	while(1){
		LCD_moveCursor(0,0);
		LCD_displayString("Display Again?");
		LCD_moveCursor(1,0);
		LCD_displayString("Press 3 if yes");
		LCD_moveCursor(2,0);
		LCD_displayString("Other if no");
		if(KEYPAD_getPressedKey() == 3){
			Retrieve_Faults();
		}
		else if(KEYPAD_getPressedKey() >= 0){
			break;
		}
		}

}
