#ifndef TIMER_0_INTERFACE_H
#define TIMER_0_INTERFACE_H

#include "../../SERVICES/STD_TYPES.h"

void TIMER0_Init(void);
void TIMER0_Start(void);
void TIMER0_Stop(void);
void TIMER0_SetPreload(u8 Preload);
/* ISR dispatches directly to Safety_Timer0_Handler (APP/SENTINEL/SAFETY.c).
 * Function-pointer callbacks are intentionally not offered — they would
 * inflate MikroC PRO's worst-case call-stack estimate past the PIC16F877A
 * RAM budget. */
void TIMER0_ISR(void);

#endif
