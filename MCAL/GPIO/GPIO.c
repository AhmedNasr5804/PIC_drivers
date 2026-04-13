/*
 * GPIO.c — PIC16F877A GPIO driver
 *
 * Why this is implemented with a lookup table instead of a switch:
 *   The original 5-case switch (PORTA..PORTE) generated per-case stack
 *   temporaries that MikroC PRO for PIC's frame allocator could not fit
 *   into a single 80-byte RAM bank on the PIC16F877A, tripping error 433
 *   "Not enough RAM for call stack GPIO.c". Collapsing the dispatch into a
 *   pointer-indexed lookup leaves only one set of temporaries per
 *   function and brings the frame back inside the bank budget.
 */

#include "GPIO_interface.h"
#include "GPIO_private.h"
#include "GPIO_config.h"

#include "../../SERVICES/BIT_MATH.h"

/* Indexed register tables — must follow GPIO_PORTA..GPIO_PORTE order. */
static volatile unsigned char * const GPIO_PortRegs[5] =
{
    &PORTA, &PORTB, &PORTC, &PORTD, &PORTE
};

static volatile unsigned char * const GPIO_TrisRegs[5] =
{
    &TRISA, &TRISB, &TRISC, &TRISD, &TRISE
};

void GPIO_SetPinDirection(u8 Port, u8 Pin, u8 Direction)
{
    if (Port > GPIO_PORTE) return;

    if (Direction == GPIO_OUTPUT)
        CLR_BIT(*GPIO_TrisRegs[Port], Pin);
    else
        SET_BIT(*GPIO_TrisRegs[Port], Pin);
}

void GPIO_SetPinValue(u8 Port, u8 Pin, u8 Value)
{
    if (Port > GPIO_PORTE) return;

    if (Value == GPIO_HIGH)
        SET_BIT(*GPIO_PortRegs[Port], Pin);
    else
        CLR_BIT(*GPIO_PortRegs[Port], Pin);
}

u8 GPIO_GetPinValue(u8 Port, u8 Pin)
{
    if (Port > GPIO_PORTE) return 0;
    return (u8)GET_BIT(*GPIO_PortRegs[Port], Pin);
}

void GPIO_Init(void)
{
    TRISA = GPIO_PORTA_DIR;
    TRISB = GPIO_PORTB_DIR;

    PORTA = GPIO_PORTA_INIT_VAL;
    PORTB = GPIO_PORTB_INIT_VAL;
}
