#ifndef LCD_PRIVATE_H
#define LCD_PRIVATE_H

/*
 * LCD_private.h — HD44780 command definitions
 * SENTINEL project | HAL layer
 *
 * The LCD is wired in 4-bit mode.
 * Data lines D4-D7 → PORTB pins 0-3
 * RS → PORTB pin 4
 * EN → PORTB pin 5
 * RW tied to GND (write-only)
 *
 * Pin assignments are defined in LCD_config.h.
 * This file only holds HD44780 command constants.
 */

/* HD44780 command set */
#define LCD_CMD_CLEAR_DISPLAY       0x01
#define LCD_CMD_RETURN_HOME         0x02
#define LCD_CMD_ENTRY_MODE          0x06    /* Increment cursor, no shift     */
#define LCD_CMD_DISPLAY_ON          0x0C    /* Display on, cursor off         */
#define LCD_CMD_DISPLAY_OFF         0x08
#define LCD_CMD_FUNCTION_4BIT_2LINE 0x28    /* 4-bit, 2 lines, 5x8 font       */
#define LCD_CMD_CURSOR_OFF          0x0C
#define LCD_CMD_CURSOR_ON           0x0E

/* DDRAM address bases */
#define LCD_ROW0_BASE               0x80
#define LCD_ROW1_BASE               0xC0

/* Timing (milliseconds — used with software delay loops) */
#define LCD_DELAY_POWER_ON_MS       20
#define LCD_DELAY_CMD_LONG_MS       2       /* Used after clear / home        */
#define LCD_DELAY_NIBBLE_US         50      /* After each nibble write        */

#endif /* LCD_PRIVATE_H */
