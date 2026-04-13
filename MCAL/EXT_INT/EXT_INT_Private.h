#ifndef EXT_INT_PRIVATE_H
#define EXT_INT_PRIVATE_H

#include "../../SERVICES/STD_TYPES.h"

/* NOTE: MikroC PRO for PIC v7.6 declares INTCON and OPTION_REG in its
 * device header. The original volatile pointer macros are kept here as
 * documentation only — the driver uses the SFR names directly.
 */
/*
#define INTCON      (*((volatile u8*)0x0B))
#define OPTION_REG  (*((volatile u8*)0x81))
*/

#endif