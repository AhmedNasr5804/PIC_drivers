/*
 * LCD.c — HD44780 LCD driver in 4-bit mode
 * SENTINEL project | HAL layer
 *
 * Uses:
 *   MCAL/GPIO  — GPIO_SetPinDirection, GPIO_SetPinValue, GPIO_GetPinValue
 *   SERVICES   — u8, u16, SET_BIT, CLR_BIT (via GPIO layer)
 *
 * 4-bit wiring:
 *   D4-D7 → RB0-RB3 | RS → RB4 | EN → RB5 | RW → GND
 */

#include "LCD_interface.h"
#include "LCD_private.h"
#include "LCD_config.h"
#include "../../MCAL/GPIO/GPIO_interface.h"
#include "../../SERVICES/STD_TYPES.h"

/* ─── Internal delay helpers ─────────────────────────────────────────
 * The project has no shared delay driver, so we use counted loops.
 * Calibrated for 20 MHz (5 MIPS): 1 loop iteration ≈ 4 cycles = 0.8 µs
 * For ms delays: 1250 iterations ≈ 1 ms
 * For µs delays: 1.25 iterations ≈ 1 µs  → use 2 per µs to be safe
 * ──────────────────────────────────────────────────────────────────── */
static void LCD_DelayMs(u16 ms)
{
    volatile u16 i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 1250; j++) {}
}

static void LCD_DelayUs(u8 us)
{
    volatile u8 i;
    for (i = 0; i < (u8)(us * 2); i++) {}
}

/* ─── Write one nibble (4 bits) to D4-D7 ────────────────────────────
 * Nibble: lower 4 bits are placed on LCD_D4..LCD_D7
 * RS:     0 = command, 1 = data
 * Pulses EN high→low after placing data.
 * ──────────────────────────────────────────────────────────────────── */
static void LCD_WriteNibble(u8 Nibble, u8 Rs)
{
    /* Set RS */
    GPIO_SetPinValue(LCD_RS_PORT, LCD_RS_PIN,
                     (Rs == 1) ? GPIO_HIGH : GPIO_LOW);

    /* Place nibble on data lines */
    GPIO_SetPinValue(LCD_DATA_PORT, LCD_D4_PIN,
                     (u8)((Nibble >> 0) & 0x01) ? GPIO_HIGH : GPIO_LOW);
    GPIO_SetPinValue(LCD_DATA_PORT, LCD_D5_PIN,
                     (u8)((Nibble >> 1) & 0x01) ? GPIO_HIGH : GPIO_LOW);
    GPIO_SetPinValue(LCD_DATA_PORT, LCD_D6_PIN,
                     (u8)((Nibble >> 2) & 0x01) ? GPIO_HIGH : GPIO_LOW);
    GPIO_SetPinValue(LCD_DATA_PORT, LCD_D7_PIN,
                     (u8)((Nibble >> 3) & 0x01) ? GPIO_HIGH : GPIO_LOW);

    /* Pulse EN */
    GPIO_SetPinValue(LCD_EN_PORT, LCD_EN_PIN, GPIO_HIGH);
    LCD_DelayUs(1);
    GPIO_SetPinValue(LCD_EN_PORT, LCD_EN_PIN, GPIO_LOW);
    LCD_DelayUs(LCD_DELAY_NIBBLE_US);
}

/* ─── Write full byte as two nibbles (high nibble first) ─────────── */
static void LCD_WriteByte(u8 Byte, u8 Rs)
{
    LCD_WriteNibble((u8)(Byte >> 4), Rs);   /* High nibble */
    LCD_WriteNibble((u8)(Byte & 0x0F), Rs); /* Low  nibble */
}

/* ─── Public API ─────────────────────────────────────────────────── */

void LCD_SendCommand(u8 Cmd)
{
    LCD_WriteByte(Cmd, 0);          /* RS = 0: command register */
    LCD_DelayMs(LCD_DELAY_CMD_LONG_MS);
}

void LCD_SendChar(u8 Ch)
{
    LCD_WriteByte(Ch, 1);           /* RS = 1: data register    */
    LCD_DelayUs(LCD_DELAY_NIBBLE_US);
}

void LCD_Clear(void)
{
    LCD_SendCommand(LCD_CMD_CLEAR_DISPLAY);
    LCD_DelayMs(LCD_DELAY_CMD_LONG_MS);
}

void LCD_SetCursor(u8 Row, u8 Col)
{
    u8 addr;
    if (Row == 0)
        addr = (u8)(LCD_ROW0_BASE + Col);
    else
        addr = (u8)(LCD_ROW1_BASE + Col);

    LCD_SendCommand(addr);
}

void LCD_SendString(char *Str)
{
    while (*Str != '\0')
    {
        LCD_SendChar((u8)(*Str));
        Str++;
    }
}

void LCD_SendNumber(u16 Num)
{
    u8 started = 0;
    u16 q;

    if (Num == 0)
    {
        LCD_SendChar('0');
        return;
    }

    q = (u16)(Num / 10000U);
    if (q > 0U)
    {
        LCD_SendChar((u8)('0' + q));
        started = 1;
    }
    Num = (u16)(Num % 10000U);

    q = (u16)(Num / 1000U);
    if (started || q > 0U)
    {
        LCD_SendChar((u8)('0' + q));
        started = 1;
    }
    Num = (u16)(Num % 1000U);

    q = (u16)(Num / 100U);
    if (started || q > 0U)
    {
        LCD_SendChar((u8)('0' + q));
        started = 1;
    }
    Num = (u16)(Num % 100U);

    q = (u16)(Num / 10U);
    if (started || q > 0U)
        LCD_SendChar((u8)('0' + q));

    LCD_SendChar((u8)('0' + (Num % 10U)));
}

void LCD_Init(void)
{
    /* Set all LCD pins as outputs */
    GPIO_SetPinDirection(LCD_DATA_PORT, LCD_D4_PIN, GPIO_OUTPUT);
    GPIO_SetPinDirection(LCD_DATA_PORT, LCD_D5_PIN, GPIO_OUTPUT);
    GPIO_SetPinDirection(LCD_DATA_PORT, LCD_D6_PIN, GPIO_OUTPUT);
    GPIO_SetPinDirection(LCD_DATA_PORT, LCD_D7_PIN, GPIO_OUTPUT);
    GPIO_SetPinDirection(LCD_RS_PORT,   LCD_RS_PIN, GPIO_OUTPUT);
    GPIO_SetPinDirection(LCD_EN_PORT,   LCD_EN_PIN, GPIO_OUTPUT);

    /* Ensure EN is low before starting */
    GPIO_SetPinValue(LCD_EN_PORT, LCD_EN_PIN, GPIO_LOW);
    GPIO_SetPinValue(LCD_RS_PORT, LCD_RS_PIN, GPIO_LOW);

    /* HD44780 power-on sequence:
     * Must send 0x03 three times in 8-bit mode before switching to 4-bit.
     * This recovers the LCD from any undefined power-on state.
     */
    LCD_DelayMs(LCD_DELAY_POWER_ON_MS);

    LCD_WriteNibble(0x03, 0); LCD_DelayMs(5);
    LCD_WriteNibble(0x03, 0); LCD_DelayUs(150);
    LCD_WriteNibble(0x03, 0); LCD_DelayUs(150);

    /* Switch to 4-bit mode */
    LCD_WriteNibble(0x02, 0); LCD_DelayUs(150);

    /* Function set: 4-bit bus, 2 lines, 5x8 font */
    LCD_SendCommand(LCD_CMD_FUNCTION_4BIT_2LINE);

    /* Display ON, cursor OFF, blink OFF */
    LCD_SendCommand(LCD_CMD_DISPLAY_ON);

    /* Entry mode: cursor increments right, display does not shift */
    LCD_SendCommand(LCD_CMD_ENTRY_MODE);

    /* Clear display */
    LCD_Clear();
}
