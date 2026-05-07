/*
 * timer.c
 *
 *  Created on: ١٨‏/١٠‏/٢٠٢٥
 *      Author: ahmed
 */
#include "timer.h"



void(*g_Timer0_CallbackPtr)(void);
void(*g_Timer1_CallbackPtr)(void);
void(*g_Timer2_CallbackPtr)(void);

void Timer_init(const Timer_ConfigType * Config_Ptr){
	if(Config_Ptr->timer_ID == 0 ){
		if(Config_Ptr->timer_mode == 0){
			TCCR0 = (1 << FOC0);              // Normal mode, no prescaler bits yet
			TCNT0 = Config_Ptr->timer_InitialValue;                        // Start counting from 0
			TIMSK |= (1 << TOIE0);            // Enable overflow interrupt
		}
		else if(Config_Ptr->timer_mode == 1){
			TCCR0 = (1 << FOC0) | (1 << WGM01);   // CTC mode, non-PWM
			TCNT0 = Config_Ptr->timer_InitialValue;   // Start counting from 0
			OCR0  = Config_Ptr->timer_compare_MatchValue;   // Compare match value
			TIMSK |= (1 << OCIE0);                // Enable compare match interrupt
		}
		switch(Config_Ptr->timer_clock){
		case 0:
			TCCR0 |=(1 << CS00);
			TCCR0 &= ~(1 << CS01) & ~(1 << CS02);
			break;
		case 1:
			TCCR0 |=(1 << CS01);
			TCCR0 &= ~(1 << CS02) & ~(1 << CS00);
			break;
		case 2:
			TCCR0 |=(1 << CS00) | (1<<CS01);
			TCCR0 &= ~(1 << CS02);
			break;
		case 3:
			TCCR0 |=(1 << CS02);
			TCCR0 &= ~(1 << CS01) & ~(1 << CS00);
			break;
		case 4:
			TCCR0 |=(1 << CS00) | (1<<CS02);
			TCCR0 &= ~(1 << CS01);
			break;

		}
	}
	else if (Config_Ptr->timer_ID == 1){
		if(Config_Ptr->timer_mode == 0){
			TCCR1A = (1 << FOC1A) | (1 << FOC1B);   // Non-PWM, Normal mode
			TCCR1B = 0;                             // Clear mode and prescaler bits
			TCNT1 = Config_Ptr->timer_InitialValue; // Start counting from 0
			TIMSK |= (1 << TOIE1); 					// Enable overflow interrupt
		}
		else if(Config_Ptr->timer_mode == 1){
			TCCR1A = (1 << FOC1A);          // Non-PWM mode (Force Output Compare for Channel A)
			TCCR1B = (1 << WGM12);          // CTC mode (Clear Timer on Compare Match)
			TCNT1  = Config_Ptr->timer_InitialValue;                     // Start counting from 0
			OCR1A  = Config_Ptr->timer_compare_MatchValue;                 // Compare match value (example for 1s @ 1MHz with prescaler=64)
			TIMSK |= (1 << OCIE1A);         // Enable Compare Match A interrupt
		}
		switch(Config_Ptr->timer_clock){
		case 0:
			TCCR1B |=(1 << CS10);
			TCCR1B &= ~(1 << CS11) & ~(1 << CS12);
			break;
		case 1:
			TCCR1B |=(1 << CS11);
			TCCR1B &= ~(1 << CS10) & ~(1 << CS12);
			break;
		case 2:
			TCCR1B |=(1 << CS10) | (1 << CS11);
			TCCR1B &= ~(1 << CS12);
			break;
		case 3:
			TCCR1B |=(1 << CS12);
			TCCR1B &= ~(1 << CS10) & ~(1 << CS11);
			break;
		case 4:
			TCCR1B |= (1 << CS10)  | (1 << CS12);
			TCCR1B &= ~(1 << CS11);
			break;
		}
	}
	else if (Config_Ptr->timer_ID == 2){
		if(Config_Ptr->timer_mode == 0){
			TCCR2 = (1 << FOC2);                    // Normal mode (non-PWM)
			TCNT2 = Config_Ptr->timer_InitialValue; // Initial value
			TIMSK |= (1 << TOIE2);                  // Enable overflow interrupt
		}
		else if(Config_Ptr->timer_mode == 1){
			TCCR2 = (1 << FOC2) | (1 << WGM21);     // CTC mode
			TCNT2 = Config_Ptr->timer_InitialValue; // Initial value
			OCR2  = Config_Ptr->timer_compare_MatchValue; // Compare value
			TIMSK |= (1 << OCIE2);                  // Enable compare match interrupt
		}

		switch(Config_Ptr->timer_clock){
		case 0:
			TCCR2 |= (1 << CS20);
			TCCR2 &= ~(1 << CS21) & ~(1 << CS22);
			break;
		case 1:
			TCCR2 |= (1 << CS21);
			TCCR2 &= ~(1 << CS20) & ~(1 << CS22);
			break;
		case 2:
			TCCR2 |= (1 << CS21) | (1 << CS20);
			TCCR2 &= ~(1 << CS22);
			break;
		case 3:
			TCCR2 |= (1 << CS22);
			TCCR2 &= ~(1 << CS21) & ~(1 << CS20);
			break;
		case 4:
			TCCR2 |= (1 << CS22) | (1 << CS20);
			TCCR2 &= ~(1 << CS21);
			break;
		}
	}

}



void Timer_deInit(uint8 timer_ID)
{
	switch(timer_ID)
	{
	case 0:
		TCCR0 = 0;             // Clear control register
		TCNT0 = 0;             // Reset counter
		OCR0  = 0;             // Reset compare value
		TIMSK &= ~((1 << TOIE0) | (1 << OCIE0)); // Disable Timer0 interrupts
		break;

	case 1:
		TCCR1A = 0;            // Clear control registers
		TCCR1B = 0;
		TCNT1  = 0;            // Reset counter
		OCR1A  = 0;            // Reset compare A
		OCR1B  = 0;            // Reset compare B
		TIMSK &= ~((1 << TOIE1) | (1 << OCIE1A) | (1 << OCIE1B)); // Disable Timer1 interrupts
		break;

	case 2:
		TCCR2 = 0;             // Clear control register
		TCNT2 = 0;             // Reset counter
		OCR2  = 0;             // Reset compare value
		TIMSK &= ~((1 << TOIE2) | (1 << OCIE2)); // Disable Timer2 interrupts
		break;
	}
}



void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID ){
	switch(a_timer_ID){
	case 0:
		g_Timer0_CallbackPtr = a_ptr;
		break;
	case 1:
		g_Timer1_CallbackPtr = a_ptr;
		break;
	case 2:
		g_Timer2_CallbackPtr = a_ptr;
		break;

	}
}


ISR(TIMER0_OVF_vect){
	(*g_Timer0_CallbackPtr)();
}



ISR(TIMER0_COMP_vect){
	(*g_Timer0_CallbackPtr)();
}


ISR(TIMER1_OVF_vect){
	(*g_Timer1_CallbackPtr)();
}


ISR(TIMER1_COMPA_vect){
	(*g_Timer1_CallbackPtr)();
}



ISR(TIMER2_OVF_vect){
	(*g_Timer2_CallbackPtr)();
}



ISR(TIMER2_COMP_vect){
	(*g_Timer2_CallbackPtr)();
}

