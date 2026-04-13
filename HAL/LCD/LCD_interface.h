#ifndef LCD_INTERFACE_H
#define LCD_INTERFACE_H

/*
 * LCD_interface.h — public API for HD44780 LCD driver
 * SENTINEL project | HAL layer
 *
 * 4-bit mode driver. All functions block until the operation
 * completes — no background buffering.
 */

#include "../../SERVICES/STD_TYPES.h"

/* Initialise GPIO pins and HD44780 startup sequence */
void LCD_Init(void);

/* Send a command byte (RS=0) */
void LCD_SendCommand(u8 Cmd);

/* Send a data byte / character (RS=1) */
void LCD_SendChar(u8 Ch);

/* Send a null-terminated string to the current cursor position
 * (char* — MikroC string literals are char*, not const u8*) */
void LCD_SendString(char *Str);

/* Move cursor: Row = 0 or 1, Col = 0..15 */
void LCD_SetCursor(u8 Row, u8 Col);

/* Clear display and return cursor to home */
void LCD_Clear(void);

/* Write a decimal number (0–65535) at the current cursor position */
void LCD_SendNumber(u16 Num);

#endif /* LCD_INTERFACE_H */
