/*
 * BUZZER.c — active buzzer driver
 * SENTINEL project | HAL layer
 *
 * Wraps GPIO — no timer logic here.
 * Timing (beep patterns) is controlled by the safety application
 * via the Timer0 callback.
 */

#include "BUZZER_interface.h"
#include "BUZZER_config.h"
#include "BUZZER_private.h"
#include "../../MCAL/GPIO/GPIO_interface.h"

void BUZZER_Init(void)
{
    GPIO_SetPinDirection(BUZZER_PORT, BUZZER_PIN, GPIO_OUTPUT);
    GPIO_SetPinValue(BUZZER_PORT, BUZZER_PIN, GPIO_LOW);
}

void BUZZER_On(void)
{
    GPIO_SetPinValue(BUZZER_PORT, BUZZER_PIN, GPIO_HIGH);
}

void BUZZER_Off(void)
{
    GPIO_SetPinValue(BUZZER_PORT, BUZZER_PIN, GPIO_LOW);
}

void BUZZER_Toggle(void)
{
    u8 state = GPIO_GetPinValue(BUZZER_PORT, BUZZER_PIN);
    GPIO_SetPinValue(BUZZER_PORT, BUZZER_PIN,
                     (state == GPIO_HIGH) ? GPIO_LOW : GPIO_HIGH);
}
