#ifndef UART_PRIVATE_H
#define UART_PRIVATE_H

/*
 * USART_Private.h — intentionally empty for the MikroC PRO build.
 *
 * The driver no longer touches USART registers directly. It calls MikroC
 * PRO's built-in UART1 library (UART1_Init / UART1_Write / UART1_Read /
 * UART1_Tx_Idle / UART1_Data_Ready) and uses MikroC's dotted SFR-bit
 * access for the interrupt enables (PIE1.RCIE, INTCON.PEIE, INTCON.GIE,
 * PIR1.RCIF). All of those names come from MikroC's PIC16F877A device
 * header — no project-side register defines are needed.
 *
 * Original raw-register macros (kept here as historical reference only):
 *   #define TXSTA   (*(volatile u8*)0x98)
 *   #define RCSTA   (*(volatile u8*)0x18)
 *   #define SPBRG   (*(volatile u8*)0x99)
 *   #define TXREG   (*(volatile u8*)0x19)
 *   #define RCREG   (*(volatile u8*)0x1A)
 *   #define PIR1    (*(volatile u8*)0x0C)
 *   #define PIE1    (*(volatile u8*)0x8C)
 *   #define INTCON  (*(volatile u8*)0x0B)
 *
 * They are commented out because MikroC PRO's device header already
 * declares all of those SFRs and rejects plain-`u8` redefinitions, and
 * because the v7 `sfr <name> at <addr>;` aliasing form is not supported
 * the way the older docs implied.
 */

#endif
