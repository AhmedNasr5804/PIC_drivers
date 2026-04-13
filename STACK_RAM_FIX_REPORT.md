# PIC16F877A Call-Stack RAM Error Fix Report

## Summary
This report documents how error 433 was diagnosed and resolved:

- Error: Not enough RAM for call stack (__Lib_System.c)
- Target: PIC16F877A
- Toolchain: mikroC PRO for PIC
- Root constraint: very small RAM budget and conservative call-stack analysis in mikroC

The project now compiles successfully after stack-depth and call-graph simplification.

---

## Original Error (from build log)

- Available RAM: 352 bytes
- Final linker/compiler error:
  - 6 433 Not enough RAM for call stack __Lib_System.c

This error appears after all files compile, during final call-graph stack analysis.

---

## Root Cause Analysis

The issue was not a syntax problem, but a worst-case stack model overflow caused by:

1. Deep function nesting in runtime paths.
2. Potential cross-thread/callback paths that mikroC treats pessimistically.
3. Repeated delay and display operations inside loops.
4. LCD formatting/function chaining increasing worst-case stack depth.

On PIC16 devices, mikroC can over-approximate stack needs when call graphs include callback-like paths or many nested helper calls.

---

## Edits Applied

## 1) SAFETY runtime path flattened
File:
- APP/SENTINEL/SAFETY.c

Changes made:

- Added lightweight delay macros to reduce call overhead in hot loops:
  - DELAY_100MS, DELAY_300MS, DELAY_2S, DELAY_50MS
- Inlined sensor checks through macros:
  - BELT_IS_FASTENED, DOOR_IS_CLOSED, CAR_IS_RUNNING, FAULT_IS_PRESENT
- Simplified warning flow:
  - One warning display at entry
  - Countdown loop without LCD countdown updates each tick
  - Buzzer toggle cadence handled in the same loop
- Simplified stop flow:
  - Poll UART with minimal logic
  - Keep loop body compact
- Kept ISR-related behavior out of safety logic (polling approach retained)

Result:
- Shallower call depth in critical loops
- Less worst-case stack pressure

---

## 2) Emergency LCD-off compile mode
File:
- APP/SENTINEL/SAFETY.c

Added guard:

- SAFETY_ENABLE_LCD set to 0
- LCD calls are replaced with no-op macros when disabled:
  - LCD_Init, LCD_Clear, LCD_SetCursor, LCD_SendString

Why:
- LCD driver path is call-heavy (string/char/byte/nibble/GPIO layers)
- Disabling LCD at compile-time is a strong stack reduction lever on PIC16

Note:
- Safety logic still runs (inputs, UART, buzzer); only LCD output is suppressed.

---

## 3) LCD number formatting stack reduction
File:
- HAL/LCD/LCD.c

Function changed:
- LCD_SendNumber(u16 Num)

What changed:
- Removed local digit array approach.
- Replaced with direct place-value emission (10000, 1000, 100, 10, 1) using small scalar locals.

Why:
- Avoid extra local-array stack usage in LCD formatting path.

---

## 4) Build configuration adjustment
File:
- MyProject.mcppi

Confirmed setting:
- [BUILD_TYPE] Value=0 (Release)

Why:
- Release build reduces debug-related overhead and helps tight stack targets.

---

## Attempts and Iterations

Several incremental optimizations were attempted first (state simplification, fewer LCD updates, reduced locals). The final reliable compile came after combining:

1. Runtime path flattening in safety logic,
2. LCD disable guard for strict stack budget,
3. Release build settings,
4. LCD number routine stack-light rewrite.

---

## Final Working State (current)

Key files currently relevant to the fix:

- APP/SENTINEL/SAFETY.c
  - Contains stack-focused simplifications and LCD-off guard.
- HAL/LCD/LCD.c
  - Contains stack-light LCD_SendNumber implementation.
- MyProject.mcppi
  - Build type set to Release.

---

## How to Keep It Stable

1. Keep ISR handlers minimal and leaf-like.
2. Avoid function-pointer callback dispatch in interrupt paths.
3. Keep loop bodies shallow (especially when Delay_ms is used often).
4. Avoid local arrays in frequently-called functions on PIC16.
5. Prefer polling over ISR fan-out when RAM is critically limited.

---

## If You Want LCD Back Later

In APP/SENTINEL/SAFETY.c:

- Change:
  - #define SAFETY_ENABLE_LCD 0
- To:
  - #define SAFETY_ENABLE_LCD 1

Then rebuild and verify stack budget. If error 433 returns, keep LCD disabled or migrate to a larger MCU.

---

## Optional Hardware-Level Alternative

If feature scope grows (more UI, more modules, richer ISR behavior), consider moving to a PIC with deeper stack / larger RAM (for example, selected PIC18 variants) to reduce constant stack-budget pressure.
