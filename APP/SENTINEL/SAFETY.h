#ifndef SAFETY_H
#define SAFETY_H

/*
 * SAFETY.h — SENTINEL PIC16F877A safety subsystem
 * SENTINEL project | APP/SENTINEL layer
 *
 * Implements the three-state safety machine:
 *   IDLE    → car not running, no monitoring
 *   WARNING → fault detected, LCD alert, 10-second countdown, buzzer
 *   STOP    → countdown expired, send 0xFF to RPi4 over UART
 *
 * Pin map (configured in respective _config.h files):
 *   RA0  → Belt switch    (active HIGH = fastened)
 *   RA1  → Door sensor    (active HIGH = closed)
 *   RA2  → RPi4 run flag  (HIGH = car in motion)
 *   RB0-3 → LCD D4-D7
 *   RB4   → LCD RS
 *   RB5   → LCD EN
 *   RC2   → Buzzer
 *   RC6   → UART TX to RPi4
 *   RC7   → UART RX from RPi4
 *
 * UART protocol (single-byte opcodes):
 *   PIC → RPi4:  0xFF = STOP command
 *   RPi4 → PIC:  0xAA = RESUME acknowledgement
 */

#include "../../SERVICES/STD_TYPES.h"

/* UART opcodes */
#define SAFETY_UART_STOP_CMD    0xFF
#define SAFETY_UART_RESUME_ACK  0xAA

/* Sensor input pins */
#define SAFETY_BELT_PORT        GPIO_PORTA
#define SAFETY_BELT_PIN         GPIO_PIN0

#define SAFETY_DOOR_PORT        GPIO_PORTA
#define SAFETY_DOOR_PIN         GPIO_PIN1

#define SAFETY_RUN_PORT         GPIO_PORTA
#define SAFETY_RUN_PIN          GPIO_PIN2

/* Countdown duration in Timer0 ticks.
 * Timer0 @ 20 MHz, prescaler 1:256:
 *   Tick period = 4 * 256 / 20000000 = ~51.2 µs
 *   Preload for ~500 ms tick = 256 - (500000 / 51.2) ≈ 256 - 9765 → overflow
 *   Use preload 6 → period = 4*256*(256-6)/20e6 = 12.8 ms per overflow
 *   Ticks for 500 ms ≈ 39 overflows
 *   Ticks for 10 s   ≈ 780 overflows  → WARNING_TICKS = 780
 *   Buzzer toggles every 39 overflows  → BUZZER_TICKS  = 39
 */
#define SAFETY_WARNING_TICKS    780
#define SAFETY_BUZZER_TICKS     39
#define SAFETY_TIMER0_PRELOAD   6

/* Public interface */
void SAFETY_Init(void);
void SAFETY_Run(void);          /* Call once from main — does not return */

#endif /* SAFETY_H */
