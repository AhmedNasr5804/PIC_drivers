# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

> The parent directory has its own `CLAUDE.md` covering the overall SENTINEL architecture, task ownership, and cross-MCU invariants. Read that first — this file only covers what's specific to `PIC_drivers/`.

## Build / run

There is **no `make`, no CLI compiler, and no host test runner**. Build is IDE-driven:

1. Open `MyProject.mcppi` in **MikroC PRO for PIC** (v7.6).
2. Rebuild → produces `MyProject.hex`.
3. Load the `.hex` into **Proteus ISIS** and run the schematic for the test you want. Per-test circuits are documented in `PROTEUS_TESTING_GUIDE.md`.

Key project-file facts:
- `[BUILD_TYPE] Value=0` (Release) in `MyProject.mcppi` — **must stay Release**; Debug inflates the call graph and re-triggers error 433 (see below).
- MikroC does **not** understand `xc.h`, `#pragma config`, or XC8 SFR names. Configuration bits are set in the IDE under `Project → Edit Project` (Ctrl+Shift+E), not in source.
- All register access uses `(*((volatile u8*)0xADDR))` macros in `MCAL/*/*_private.h`. Do not introduce compiler intrinsics.

## Single active entry point: `APP/SENTINEL/main.c`

The old per-driver test runner (`APP/main.c`, which called `gpio_test_run()` / `uart_test_run()` etc.) has been **removed from the build**. The only `main()` now is `APP/SENTINEL/main.c`, which calls `SAFETY_Init()` → `SAFETY_Run()` and does not return. Do not reintroduce a second `main()` — the linker will reject two, and the driver-test harness files (`gpio_test.c`, `uart_test.c`, …) referenced by the old runner were never checked into this tree.

If you need to exercise a single MCAL/HAL module in isolation for a Proteus sim, **temporarily** replace the body of `APP/SENTINEL/main.c` with a focused test routine — don't create a second main. Revert before committing.

`APP/SENTINEL/main.c` declares the crystal as **20 MHz HS**, while the driver library README and `USART_Config.h` assume **4 MHz (`FOSC`)**. If you build the SENTINEL app against the 4 MHz defaults, UART baud and PWM frequency will be off by 5×. Update `USART_Config.h` / `PWM_config.h` (and the MikroC IDE's project-level clock setting) to match the actual oscillator before flashing the real hardware *or* running Proteus — Proteus uses the clock you configure on the PIC component, and mismatched MikroC `FOSC` will make UART unreadable in the virtual terminal.

## Stack-RAM budget is the dominant constraint

The PIC16F877A has **352 bytes of RAM total** and MikroC PRO does a pessimistic worst-case call-graph analysis. Exceeding it produces:

```
6 433 Not enough RAM for call stack __Lib_System.c
```

Error 433 is a **call-stack depth / worst-case RAM overflow**, not a syntax error. Full diagnosis and history is in `STACK_RAM_FIX_REPORT.md` — read it before making changes that add function calls to hot paths.

Current mitigations that are live in the code and **must not be reverted casually**:

1. **Only `APP/SENTINEL/main.c` is in the build.** The deleted `APP/main.c` was the test runner for individual MCAL drivers; it was only ever safe to enable one or two `xxx_test_run()` calls at a time, and running all eight at once re-broke the build. Do not recreate a multi-driver test runner.
2. **`APP/SENTINEL/SAFETY.c` has `#define SAFETY_ENABLE_LCD 0`.** When 0, `LCD_Init/Clear/SetCursor/SendString` are compiled out to `((void)0)` macros. The LCD driver's call chain (string → char → byte → nibble → GPIO) is the biggest single stack-depth contributor. Flipping it back to 1 without other compensations will re-break the build.
3. **Delay calls in `SAFETY.c` are macros** (`DELAY_100MS()` etc.) and sensor checks are inlined via `BELT_IS_FASTENED()` / `DOOR_IS_CLOSED()` / `FAULT_IS_PRESENT()` macros — all to flatten the call graph inside safety loops.
4. **`HAL/LCD/LCD.c::LCD_SendNumber`** was rewritten to emit digits via direct place-value (10000/1000/100/10/1) with scalar locals — **do not** re-introduce a local digit array.

Rules for anything you add in this repo:
- Keep ISR handlers leaf-like. No function-pointer dispatch from inside `interrupt()`.
- Avoid local arrays in functions called from deep loops.
- Prefer polling over ISR fan-out when adding a new always-on feature.
- If you add a call-heavy path (new HAL module, new formatting helper), rebuild immediately and watch for error 433. If it returns, the fix is to flatten — not to suppress.
- If feature scope genuinely outgrows the stack budget, the documented escape hatch is migrating to a deeper-stack PIC18 variant (per `STACK_RAM_FIX_REPORT.md` §Optional Hardware-Level Alternative) — flag this to the user, don't do it silently.

## Architecture quick reference

Four-layer hierarchy enforced by convention (upper includes lower, never the reverse):

```
APP → HAL → MCAL → SERVICES
```

- Register access lives **only** in MCAL `.c` files. HAL/APP never touch registers.
- Each MCAL driver follows the 4-file pattern: `DRIVER_private.h` (registers, `.c`-only), `DRIVER_config.h`, `DRIVER_interface.h` (the **only** public header), `DRIVER.c`.
- All bit ops go through `SERVICES/BIT_MATH.h` (`SET_BIT` / `CLR_BIT` / `TOG_BIT` / `GET_BIT`) — no raw `|=` / `&=` in driver code.
- All types come from `SERVICES/STD_TYPES.h` (`u8`, `u16`, `u32`, `s8`, `s16`, `s32`, `f32`, `NULL_PTR`) — no `unsigned char`, `int`, etc.
- **MSSP mode guard:** SPI and I2C share RC3/RC4. Pick one in `MCAL/MSSP_config.h` via `MSSP_ACTIVE_MODE = MSSP_MODE_SPI` or `MSSP_MODE_I2C`. The inactive driver compiles as empty stubs; both `.c` files must stay in the build.
- **Interrupts:** a single `interrupt()` in `MCAL/INTERRUPT_MANAGER/Interrupt_Manager.c` calls each driver's `XXX_ISR()` unconditionally. Every ISR self-checks its own flag register before acting. To add a new interrupt source: implement `NEWDRV_ISR` in the driver, declare it in `_interface.h`, add one call line in `Interrupt_Manager.c`.

Full driver API reference, pin assignments, register map, baud/prescaler/PWM formulas, and per-driver examples live in `README.md`. Per-test Proteus wiring lives in `PROTEUS_TESTING_GUIDE.md`. Both are authoritative.

## Adding a new driver

1. Create `MCAL/NEWDRV/` with the 4-file pattern.
2. Define register addresses **only** in `NEWDRV_private.h` as `(*((volatile u8*)0xADDR))` macros.
3. Expose only the public API in `NEWDRV_interface.h` — no register names, no private includes.
4. Use `BIT_MATH.h` macros for every bit op in `.c`.
5. If it uses an interrupt: declare `NEWDRV_ISR(void)` in `_interface.h`, self-check the flag inside, add one call in `Interrupt_Manager.c`.
6. To exercise it in Proteus, temporarily edit `APP/SENTINEL/main.c` to call a focused routine that uses only the new driver (plus GPIO if needed). Revert afterwards — **do not** create a second `main()` or a test-runner file.
