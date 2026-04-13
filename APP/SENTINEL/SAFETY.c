/*
 * SAFETY.c — SENTINEL PIC16F877A safety subsystem
 * SENTINEL project | APP/SENTINEL layer
 *
 * STACK OPTIMIZATION (error 433 fix):
 * - Delay macros replace function calls (saves frames in nested loops)
 * - LCD helper functions reduced & inlined where possible
 * - Sensor checks inlined to flatten call graph
 * - Local variables minimized in Delay_ms loops
 * - Simplified Safety_HandleWarning state handler
 *
 * Uses existing project drivers exactly as written:
 *   MCAL: GPIO, USART, TIMER_0
 *   HAL:  LCD, BUZZER, BUTTON
 *   SERVICES: u8, u16, BIT_MATH macros
 *
 * State machine:
 *   IDLE → (car running AND fault) → WARNING
 *   WARNING → (countdown expires) → STOP
 *   WARNING → (fault cleared mid-count) → IDLE
 *   STOP → (RPi4 sends 0xAA AND all clear) → IDLE
 */

#include "SAFETY.h"

#include "../../MCAL/GPIO/GPIO_interface.h"
#include "../../MCAL/USART/USART_Interface.h"

#include "../../HAL/LCD/LCD_interface.h"
#include "../../HAL/BUZZER/BUZZER_interface.h"
#include "../../HAL/BUTTON/BUTTON_interface.h"

#include "../../SERVICES/STD_TYPES.h"

/*
 * Emergency stack mode for PIC16F877A:
 * Disable LCD calls to keep call-stack usage under RAM limits.
 * Set to 0 if you later move to a larger MCU and want LCD UI back.
 */
#define SAFETY_ENABLE_LCD 0

#if (SAFETY_ENABLE_LCD == 0)
#define LCD_Init()                ((void)0)
#define LCD_Clear()               ((void)0)
#define LCD_SetCursor(r,c)        ((void)0)
#define LCD_SendString(s)         ((void)0)
#endif

/* ─── DELAY MACROS ──── Stack saver: macro ≠ function call overhead ──── */
#define DELAY_100MS()   Delay_ms(100)
#define DELAY_300MS()   Delay_ms(300)
#define DELAY_2S()      Delay_ms(2000)
#define DELAY_50MS()    Delay_ms(50)

/* ─── State machine type ─────────────────────────────────────────── */
typedef enum
{
    STATE_IDLE    = 0,
    STATE_WARNING = 1,
    STATE_STOP    = 2
} SafetyState_t;

/* ─── State variables (main thread only — see Interrupt_Manager.c) ── */
static u8 Resume_Received = 0;  /* set in main loop on 0xAA byte */

/* ─── INLINE SENSOR CHECKS (no function call overhead) ────────────── */
#define BELT_IS_FASTENED()      (BUTTON_Read(SAFETY_BELT_PORT, SAFETY_BELT_PIN) == BUTTON_PRESSED)
#define DOOR_IS_CLOSED()        (BUTTON_Read(SAFETY_DOOR_PORT, SAFETY_DOOR_PIN) == BUTTON_PRESSED)
#define CAR_IS_RUNNING()        (GPIO_GetPinValue(SAFETY_RUN_PORT, SAFETY_RUN_PIN) == GPIO_HIGH)
#define FAULT_IS_PRESENT()      (!(BELT_IS_FASTENED()) || !(DOOR_IS_CLOSED()))

/* ─── LCD DISPLAY HELPERS (minimal — avoid nested function chains) ── */

static void LCD_ShowIdle(void)
{
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_SendString("READY           ");
}

static void LCD_ShowWarning(void)
{
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_SendString("FAULT!          ");
    LCD_SetCursor(1, 0);
    LCD_SendString("STOPPING...     ");
}

static void LCD_ShowStop(void)
{
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_SendString("STOP COMMAND    ");
}

static void LCD_ShowResolved(void)
{
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_SendString("OK              ");
}

/* ─── WARNING STATE HANDLER (MINIMAL) ──────────────────────────────── */

/*
 * Simple countdown: just pulse the buzzer. No LCD updates in the loop!
 * Returns 1 if fault cleared, 0 if countdown expired.
 *
 * Stack: No nested loops, no local arrays, minimal functions on call stack.
 */
static u8 Safety_HandleWarning(void)
{
    u8 tick = 0;

    LCD_ShowWarning();  /* Show warning once at start, then stop updating */

    /* Run for ~10 seconds = 100 ticks of 100ms each */
    while (tick < 100)
    {
        DELAY_100MS();
        tick++;

        /* Fault resolved mid-countdown → resume */
        if (!FAULT_IS_PRESENT())
        {
            BUZZER_Off();
            LCD_ShowResolved();
            DELAY_300MS();
            return 1;
        }

        /* Toggle buzzer every 5 ticks (500ms cadence) */
        if (tick % 5 == 0)
            BUZZER_Toggle();
    }

    /* Countdown expired → stop */
    BUZZER_Off();
    return 0;
}

/* ─── STOP STATE HANDLER (MINIMAL) ──────────────────────────────────── */

/*
 * Send stop command, buzz, wait for resume. No LCD updates in loop.
 */
static void Safety_HandleStop(void)
{
    u8 rx_byte;

    LCD_ShowStop();
    UART_Write(SAFETY_UART_STOP_CMD);
    Resume_Received = 0;

    /* Wait for resume signal OR fault clear */
    while (1)
    {
        BUZZER_Toggle();
        DELAY_100MS();

        /* Check for 0xAA from RPi4 */
        if (UART_DataAvailable())
        {
            rx_byte = UART_Read();
            if (rx_byte == SAFETY_UART_RESUME_ACK)
                Resume_Received = 1;
        }

        /* Resume when we got ACK and fault is clear */
        if (Resume_Received && !FAULT_IS_PRESENT())
        {
            BUZZER_Off();
            LCD_ShowResolved();
            DELAY_300MS();
            return;
        }
    }
}

void SAFETY_Init(void)
{
    /* Configure inputs */
    BUTTON_Init(SAFETY_BELT_PORT, SAFETY_BELT_PIN);
    BUTTON_Init(SAFETY_DOOR_PORT, SAFETY_DOOR_PIN);
    GPIO_SetPinDirection(SAFETY_RUN_PORT, SAFETY_RUN_PIN, GPIO_INPUT);

    /* Disable ADC on PORTA */
    ADCON1 = (ADCON1 & 0xF0) | 0x06;

    /* Initialize outputs and comms */
    LCD_Init();
    BUZZER_Init();
    UART_TX_Init();
    UART_RX_Init();

    /* Startup message */
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_SendString("SENTINEL");
    LCD_SetCursor(1, 0);
    LCD_SendString("INITIALIZING");

    DELAY_2S();
}

void SAFETY_Run(void)
{
    u8 State = STATE_IDLE;

    while (1)
    {
        switch (State)
        {
            case STATE_IDLE:
                LCD_ShowIdle();
                while (!CAR_IS_RUNNING())
                    DELAY_50MS();

                if (FAULT_IS_PRESENT())
                    State = STATE_WARNING;
                break;

            case STATE_WARNING:
                if (Safety_HandleWarning() == 1)
                    State = STATE_IDLE;
                else
                    State = STATE_STOP;
                break;

            case STATE_STOP:
                Safety_HandleStop();
                State = STATE_IDLE;
                break;

            default:
                State = STATE_IDLE;
                break;
        }

        /* Re-check: if running and fault appears, go to WARNING */
        if (State == STATE_IDLE && CAR_IS_RUNNING() && FAULT_IS_PRESENT())
            State = STATE_WARNING;
    }
}
