/* SENTINEL build: no interrupt sources are dispatched.
 *
 * MikroC PRO for PIC cannot generate reentrant code on PIC16. Any function
 * reachable from BOTH the main thread and the interrupt thread has its
 * local frame duplicated in RAM. The PIC16F877A only has 368 bytes of RAM,
 * so even small amounts of cross-thread sharing blow the budget. The
 * SENTINEL safety subsystem therefore runs entirely on the main thread:
 *   - UART RX is polled via UART_DataAvailable() (not RCIE).
 *   - The 10-second warning countdown is implemented with Delay_ms()
 *     chunks, not Timer0 + ISR.
 *   - Buzzer cadence is driven from the same Delay_ms loop.
 *
 * This stub stays in place so MikroC links correctly and so future builds
 * can re-add interrupt sources here — but each new ISR must be a true leaf
 * (no function-pointer callbacks, no calls to functions also reachable
 * from main) or the call-stack analyzer will overflow again.
 *
 * Notes on what was removed and why:
 *  - UART_ISR: UART1_Read shares internal helpers with UART1_Write in
 *    MikroC's UART1 library; reaching it from an ISR duplicated those
 *    helpers' frames.
 *  - EXT_INT_ISR: invokes a runtime function pointer (EXT_INT_Callback),
 *    which MikroC's static analyzer cannot resolve — it pessimistically
 *    assumes the pointer may reach any function and poisons the entire
 *    call graph as cross-thread.
 *  - TIMER0_ISR: SAFETY's countdown does not need a hardware timer; the
 *    Delay_ms-based loop avoids the volatile u16 sharing that would
 *    otherwise be needed between ISR and main. */
void interrupt()
{
}
