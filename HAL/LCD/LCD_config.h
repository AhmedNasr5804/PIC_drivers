#ifndef LCD_CONFIG_H
#define LCD_CONFIG_H

/*
 * LCD_config.h — pin assignment for HD44780 in 4-bit mode
 * SENTINEL project | HAL layer
 *
 * Edit this file to remap pins without touching driver logic.
 *
 * PORTB assignments:
 *   RB0 → D4   (LCD data bit 4)
 *   RB1 → D5   (LCD data bit 5)
 *   RB2 → D6   (LCD data bit 6)
 *   RB3 → D7   (LCD data bit 7)
 *   RB4 → RS   (Register Select: 0=command, 1=data)
 *   RB5 → EN   (Enable pulse)
 *   RW  → GND  (always write — no read-back needed)
 */

#include "../../MCAL/GPIO/GPIO_interface.h"

/* Data port — all 4 data pins must be on the same port */
#define LCD_DATA_PORT       GPIO_PORTB
#define LCD_D4_PIN          GPIO_PIN0
#define LCD_D5_PIN          GPIO_PIN1
#define LCD_D6_PIN          GPIO_PIN2
#define LCD_D7_PIN          GPIO_PIN3

/* Control pins — can be any GPIO */
#define LCD_RS_PORT         GPIO_PORTB
#define LCD_RS_PIN          GPIO_PIN4

#define LCD_EN_PORT         GPIO_PORTB
#define LCD_EN_PIN          GPIO_PIN5

/* Display geometry */
#define LCD_ROWS            2
#define LCD_COLS            16

#endif /* LCD_CONFIG_H */
