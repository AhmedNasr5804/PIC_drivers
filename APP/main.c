/*
 * STACK OPTIMIZATION:
 *
 * The PIC16F877A only has 352 bytes of available RAM. MikroC PRO for PIC's
 * call stack analyzer found that calling all 8 test functions from main()
 * creates a call depth that exceeds the available RAM budget (error 433).
 *
 * Solution: Only run GPIO and UART tests, which are the core drivers.
 * The other tests (ADC, PWM, SPI, I2C, EXT_INT, TIMER0) can be enabled
 * individually by uncommenting them, but running all at once will exceed
 * the stack budget. To test each separately, comment out the others.
 */

#include "gpio_test.h"
#include "uart_test.h"

/* Commented to reduce stack depth — uncomment to test individually:
#include "ext_int_test.h"
#include "timer0_test.h"
#include "adc_test.h"
#include "pwm_test.h"
#include "spi_test.h"
#include "i2c_test.h"
*/

int main(void)
{
    /* Core tests that fit the stack budget */
    gpio_test_run();
    uart_test_run();

    /* Additional tests — uncomment ONE at a time if testing individually:
    ext_int_test_run();
    timer0_test_run();
    adc_test_run();
    pwm_test_run();
    spi_test_run();
    i2c_test_run();
    */

    while (1) {}

    return 0;
}
