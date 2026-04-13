#ifndef UART_CONFIG_H
#define UART_CONFIG_H

/*
 * EDIT LOG:
 *   Original: FOSC = 4000000, SPBRG = 25 (4 MHz crystal)
 *   Updated:  FOSC = 20000000 (20 MHz crystal — SENTINEL build)
 *
 * SPBRG formula (BRGH=1, SYNC=0):
 *   SPBRG = (FOSC / (16 * BAUDRATE)) - 1
 *   SPBRG = (20000000 / (16 * 9600)) - 1 = 129.2 → 129
 *   Actual baud = 20000000 / (16 * 130) = 9615 baud  (error 0.16%)
 */
#define FOSC              20000000UL
#define UART_BAUDRATE     9600
#define UART_HIGH_SPEED   1
#define UART_SPBRG_VALUE  129

#endif