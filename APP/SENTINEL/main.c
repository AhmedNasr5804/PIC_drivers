/*
 * main.c — SENTINEL PIC16F877A entry point
 * SENTINEL project | APP/SENTINEL layer
 *
 * Build target: PIC16F877A, MikroC PRO for PIC v7.6, 20 MHz HS crystal.
 *
 * Configuration bits MUST be set in the MikroC IDE under
 * Project → Edit Project (Ctrl+Shift+E):
 *   Oscillator         : HS    (high-speed crystal, 20 MHz)
 *   Watchdog Timer     : OFF
 *   Power-up Timer     : ON
 *   Brown-out Detect   : ON
 *   Low-Voltage Program: OFF
 *   Code Protection    : OFF
 *   EEPROM Protection  : OFF
 *   Flash Write        : OFF
 *
 * MikroC does not support XC8's #pragma config syntax or <xc.h>, so
 * the previous pragma block has been removed.
 */

#include "SAFETY.h"

void main()
{
    SAFETY_Init();
    SAFETY_Run();   /* Does not return */
}
