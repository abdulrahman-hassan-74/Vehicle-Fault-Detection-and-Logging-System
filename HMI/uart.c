/******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.c
 *
 * Description: Source file for the UART AVR driver
 *
 * Author: Mohamed Tarek
 *
 *******************************************************************************/

#include "uart.h"
#include "avr/io.h" /* To use the UART Registers */
#include "common_macros.h" /* To use the macros like SET_BIT */

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the UART device by:
 * 1. Setup the Frame format like number of data bits, parity bit type and number of stop bits.
 * 2. Enable the UART.
 * 3. Setup the UART baud rate.
 */
void UART_init(const UART_ConfigType * Config_Ptr)
{
	uint16 ubrr_value = 0;

	/* U2X = 1 for double transmission speed */
	UCSRA = (1<<U2X);

	/************************** UCSRB Description **************************
	 * RXCIE = 0 Disable USART RX Complete Interrupt Enable
	 * TXCIE = 0 Disable USART Tx Complete Interrupt Enable
	 * UDRIE = 0 Disable USART Data Register Empty Interrupt Enable
	 * RXEN  = 1 Receiver Enable
	 * TXEN  = 1 Transmitter Enable
	 * UCSZ2 = 0 For 8-bit data mode (will be set for 9-bit mode)
	 * RXB8 & TXB8 not used for 8-bit data mode
	 ***********************************************************************/ 
	UCSRB = (1<<RXEN) | (1<<TXEN);
	
	/************************** UCSRC Description **************************
	 * URSEL   = 1 The URSEL must be one when writing the UCSRC
	 * UMSEL   = 0 Asynchronous Operation
	 * UPM1:0  = 00 Disable parity bit
	 * USBS    = 0 One stop bit
	 * UCSZ1:0 = 11 For 8-bit data mode
	 * UCPOL   = 0 Used with the Synchronous operation only
	 ***********************************************************************/ 	
	UCSRC = (1<<URSEL);

	/* Configure data bits */
	switch(Config_Ptr->bit_data){
	case five_bit: /* 5-bit: UCSZ2=0, UCSZ1=0, UCSZ0=0 */
		UCSRC &= ~((1<<UCSZ1) | (1<<UCSZ0));
		UCSRB &= ~(1<<UCSZ2);
		break;
	case six_bit: /* 6-bit: UCSZ2=0, UCSZ1=0, UCSZ0=1 */
		UCSRC = (UCSRC & ~(1<<UCSZ1)) | (1<<UCSZ0) | (1<<URSEL);
		UCSRB &= ~(1<<UCSZ2);
		break;
	case seven_bit: /* 7-bit: UCSZ2=0, UCSZ1=1, UCSZ0=0 */
		UCSRC = (UCSRC & ~(1<<UCSZ0)) | (1<<UCSZ1) | (1<<URSEL);
		UCSRB &= ~(1<<UCSZ2);
		break;
	case eight_bit: /* 8-bit: UCSZ2=0, UCSZ1=1, UCSZ0=1 */
		UCSRC |= (1<<UCSZ1) | (1<<UCSZ0) | (1<<URSEL);
		UCSRB &= ~(1<<UCSZ2);
		break;
	case nine_bit: /* 9-bit: UCSZ2=1, UCSZ1=1, UCSZ0=1 */
		UCSRC |= (1<<UCSZ1) | (1<<UCSZ0) | (1<<URSEL);
		UCSRB |= (1<<UCSZ2);
		break;
	default:
		/* Default to 8-bit mode */
		UCSRC |= (1<<UCSZ1) | (1<<UCSZ0) | (1<<URSEL);
		UCSRB &= ~(1<<UCSZ2);
		break;
	}

	/* Configure parity */
	switch(Config_Ptr->parity){
	case even: /* Even parity: UPM1=1, UPM0=0 */
		UCSRC = (UCSRC & ~(1<<UPM0)) | (1<<UPM1) | (1<<URSEL);
		break;
	case odd: /* Odd parity: UPM1=1, UPM0=1 */
		UCSRC |= (1<<UPM1) | (1<<UPM0) | (1<<URSEL);
		break;
	case off: /* No parity: UPM1=0, UPM0=0 */
		UCSRC &= ~((1<<UPM1) | (1<<UPM0));
		UCSRC |= (1<<URSEL);
		break;
	default:
		/* Default to no parity */
		UCSRC &= ~((1<<UPM1) | (1<<UPM0));
		UCSRC |= (1<<URSEL);
		break;
	}

	/* Configure stop bits */
	switch(Config_Ptr->stop_bit){
	case one_bit: /* 1 stop bit: USBS=0 */
		UCSRC &= ~(1<<USBS);
		UCSRC |= (1<<URSEL);
		break;
	case two_bit: /* 2 stop bits: USBS=1 */
		UCSRC |= (1<<USBS) | (1<<URSEL);
		break;
	default:
		/* Default to 1 stop bit */
		UCSRC &= ~(1<<USBS);
		UCSRC |= (1<<URSEL);
		break;
	}
	
	/* Calculate the UBRR register value */
	ubrr_value = (uint16)(((F_CPU / (Config_Ptr->baud_rate * 8UL))) - 1);

	/* First 8 bits from the BAUD_PRESCALE inside UBRRL and last 4 bits in UBRRH*/
	UBRRH = ubrr_value>>8;
	UBRRL = ubrr_value;
}

/*
 * Description :
 * Functional responsible for send byte to another UART device.
 */
void UART_sendByte(const uint8 data)
{
	/*
	 * UDRE flag is set when the Tx buffer (UDR) is empty and ready for
	 * transmitting a new byte so wait until this flag is set to one
	 */
	while(BIT_IS_CLEAR(UCSRA,UDRE)){}

	/*
	 * Put the required data in the UDR register and it also clear the UDRE flag as
	 * the UDR register is not empty now
	 */
	UDR = data;

	/************************* Another Method *************************
	UDR = data;
	while(BIT_IS_CLEAR(UCSRA,TXC)){} // Wait until the transmission is complete TXC = 1
	SET_BIT(UCSRA,TXC); // Clear the TXC flag
	*******************************************************************/
}

/*
 * Description :
 * Functional responsible for receive byte from another UART device.
 */
uint8 UART_receiveByte(void)
{
	/* RXC flag is set when the UART receive data so wait until this flag is set to one */
	while(BIT_IS_CLEAR(UCSRA,RXC)){}

	/*
	 * Read the received data from the Rx buffer (UDR)
	 * The RXC flag will be cleared after read the data
	 */
    return UDR;		
}

/*
 * Description :
 * Send the required string through UART to the other UART device.
 */
void UART_sendString(const uint8 *Str)
{
	uint8 i = 0;

	/* Send the whole string */
	while(Str[i] != '\0')
	{
		UART_sendByte(Str[i]);
		i++;
	}
	/************************* Another Method *************************
	while(*Str != '\0')
	{
		UART_sendByte(*Str);
		Str++;
	}		
	*******************************************************************/
}

/*
 * Description :
 * Receive the required string until the '#' symbol through UART from the other UART device.
 */
void UART_receiveString(uint8 *Str)
{
	uint8 i = 0;

	/* Receive the first byte */
	Str[i] = UART_receiveByte();

	/* Receive the whole string until the '#' */
	while(Str[i] != '#')
	{
		i++;
		Str[i] = UART_receiveByte();
	}

	/* After receiving the whole string plus the '#', replace the '#' with '\0' */
	Str[i] = '\0';
}



uint8 UART_isDataAvailable(void)
{
    return (UCSRA & (1<<RXC));  // Check RXC bit
}
