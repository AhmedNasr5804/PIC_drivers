#ifndef BUZZER_INTERFACE_H
#define BUZZER_INTERFACE_H

/*
 * BUZZER_interface.h — public API for active buzzer
 * SENTINEL project | HAL layer
 */

#include "../../SERVICES/STD_TYPES.h"

void BUZZER_Init(void);
void BUZZER_On(void);
void BUZZER_Off(void);
void BUZZER_Toggle(void);

#endif /* BUZZER_INTERFACE_H */
