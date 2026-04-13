#ifndef USART_INTERFACE_H
#define USART_INTERFACE_H

#include "../../SERVICES/STD_TYPES.h"

/* Initialization */
void UART_RX_Init(void);
void UART_TX_Init(void);

/* TX */
void UART_Write(u8 Data);
u8   UART_TX_Empty(void);

/* RX — polled from main only.
 * UART RX is intentionally not interrupt-driven on this build: MikroC PRO's
 * UART1 library shares internal helpers between UART1_Read and UART1_Write,
 * so reaching UART1_Read from an ISR while UART1_Write is reachable from
 * main makes MikroC duplicate those helpers' frames across threads and the
 * PIC16F877A RAM budget overflows. Call UART_DataAvailable() before
 * UART_Read(); UART_Read() will return 0 if no byte is ready. */
u8 UART_DataAvailable(void);
u8 UART_Read(void);

#endif
