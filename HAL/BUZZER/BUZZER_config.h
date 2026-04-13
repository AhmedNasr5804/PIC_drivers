#ifndef BUZZER_CONFIG_H
#define BUZZER_CONFIG_H

/*
 * BUZZER_config.h — pin assignment for active buzzer
 * SENTINEL project | HAL layer
 *
 * RC2 is used: this is separate from CCP1/PWM which is also on RC2.
 * Since SENTINEL does not use PWM on the PIC (motors are on ESP8266),
 * RC2 is available as a plain GPIO output for the buzzer.
 *
 * Buzzer is active-HIGH: GPIO_HIGH = buzzer on.
 */

#include "../../MCAL/GPIO/GPIO_interface.h"

#define BUZZER_PORT     GPIO_PORTC
#define BUZZER_PIN      GPIO_PIN2

#endif /* BUZZER_CONFIG_H */
