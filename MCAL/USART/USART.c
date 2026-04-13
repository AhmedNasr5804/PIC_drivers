/*
 * USART.c — UART driver wrapper around MikroC PRO's built-in UART1 library
 * SENTINEL project | MCAL layer
 *
 * Why this is built on UART1_*:
 *   MikroC PRO for PIC v7.6 declares SPBRG / TXREG / RCREG inside its device
 *   header as SFR types that cannot be assigned from a plain `u8` and cannot
 *   be aliased through the v7 `sfr <name> at <addr>;` form. The supported
 *   path is to call the built-in MikroC UART1 library, which sets
 *   SPBRG/BRGH/SPEN/CREN/TXEN internally based on the project clock.
 *
 * Why RX is polled, not interrupt-driven:
 *   MikroC PRO for PIC cannot generate reentrant code on PIC16. Any function
 *   reachable from both the main thread and the interrupt thread has its
 *   local frame duplicated in RAM. The MikroC UART1 library's internal
 *   helpers are shared between UART1_Read, UART1_Write, UART1_Init and
 *   UART1_Tx_Idle, so calling UART1_Read from an ISR while the rest are
 *   called from main blows the PIC16F877A RAM budget (368 bytes). To avoid
 *   that, UART RX is polled from the main loop via UART_DataAvailable() /
 *   UART_Read(); the UART RX interrupt is never enabled.
 */

#include "USART_Interface.h"
#include "USART_Config.h"

/* =================================
   TX Initialization
================================= */
void UART_TX_Init(void)
{
    UART1_Init(UART_BAUDRATE);   /* configures SPBRG, BRGH, SPEN, TXEN     */
    Delay_ms(100);               /* let module stabilise per MikroC docs   */
}

/* =================================
   RX Initialization (polled)
================================= */
void UART_RX_Init(void)
{
    UART1_Init(UART_BAUDRATE);   /* CREN is set by UART1_Init as well      */
    Delay_ms(100);
    /* RCIE / PEIE / GIE intentionally NOT enabled — see file header. */
}

/* =================================
   Send Byte
================================= */
void UART_Write(u8 Data)
{
    while (UART1_Tx_Idle() == 0); /* wait until TX shift register empty    */
    UART1_Write(Data);
}

/* =================================
   TX Buffer Status
================================= */
u8 UART_TX_Empty(void)
{
    return (u8)UART1_Tx_Idle();
}

/* =================================
   RX (polled, main thread only)
================================= */
u8 UART_DataAvailable(void)
{
    return (u8)UART1_Data_Ready();
}

u8 UART_Read(void)
{
    if (UART1_Data_Ready() == 0)
        return 0;
    return (u8)UART1_Read();
}
