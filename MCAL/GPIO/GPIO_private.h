#ifndef GPIO_PRIVATE_H
#define GPIO_PRIVATE_H

/* Register Definitions for PIC16F877A
 *
 * NOTE: MikroC PRO for PIC v7.6 already declares all PORT/TRIS SFRs in its
 * device header. Redefining them here as volatile pointer macros causes
 * type collisions, so the original macros are kept commented out for
 * documentation only. The driver uses the SFR names directly.
 */

/*
#define TRISA   (*((volatile u8*)0x85))
#define TRISB   (*((volatile u8*)0x86))
#define TRISC   (*((volatile u8*)0x87))
#define TRISD   (*((volatile u8*)0x88))
#define TRISE   (*((volatile u8*)0x89))

#define PORTA   (*((volatile u8*)0x05))
#define PORTB   (*((volatile u8*)0x06))
#define PORTC   (*((volatile u8*)0x07))
#define PORTD   (*((volatile u8*)0x08))
#define PORTE   (*((volatile u8*)0x09))
*/

#endif
