/*
 * timer.h
 *
 *  Created on: ١٨‏/١٠‏/٢٠٢٥
 *      Author: ahmed
 */

#ifndef TIMER_H_
#define TIMER_H_

#include <avr/io.h>
#include "common_macros.h"
#include "std_types.h"
#include <avr/interrupt.h>

typedef enum{timer_0,timer_1,timer_2} Timer_ID_Type;
typedef enum{CLK_prescaler_1,CLK_prescaler_8,CLK_prescaler_64,
				CLK_prescaler_256,CLK_prescaler_1024} Timer_ClockType;
typedef enum{normal,compare} Timer_ModeType;

typedef struct
{
uint16 timer_InitialValue;
uint16 timer_compare_MatchValue; /*it will be used in compare mode only*/
Timer_ID_Type timer_ID;
Timer_ClockType timer_clock;
Timer_ModeType timer_mode;
}Timer_ConfigType;

void Timer_init(const Timer_ConfigType * Config_Ptr);
void Timer_deInit(Timer_ID_Type timer_type);
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID );




#endif /* TIMER_H_ */
