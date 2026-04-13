# Proteus Testing Guide — PIC16F877A Driver Library
### Complete Beginner's Guide — MikroC + Proteus ISIS

This guide assumes you have **never used Proteus or MikroC before**.
Read every step carefully. Do not skip ahead.

---

## Table of Contents

1. [Part 1 — Building the HEX File with MikroC](#part-1--building-the-hex-file-with-mikroc)
2. [Part 2 — Proteus ISIS Basics](#part-2--proteus-isis-basics)
3. [Part 3 — Base Circuit (Build Once, Reuse Always)](#part-3--base-circuit-build-once-reuse-always)
4. [Part 4 — How to Swap Tests (Editing main.c)](#part-4--how-to-swap-tests)
5. [Test 1 — GPIO](#test-1--gpio)
6. [Test 2 — EXT_INT (External Interrupt)](#test-2--ext_int-external-interrupt)
7. [Test 3 — TIMER_0](#test-3--timer_0)
8. [Test 4 — USART (UART)](#test-4--usart-uart)
9. [Test 5 — ADC](#test-5--adc)
10. [Test 6 — PWM](#test-6--pwm)
11. [Test 7 — SPI](#test-7--spi)
12. [Test 8 — I2C](#test-8--i2c)
13. [Quick Troubleshooting Reference](#quick-troubleshooting-reference)

---

## Part 1 — Building the HEX File with MikroC

MikroC Pro for PIC is a C compiler for PIC microcontrollers. It takes your `.c` source
files and produces a `.hex` file that Proteus (or a real programmer) can use.

### Step 1 — Install MikroC Pro for PIC

If you have not installed it yet:
1. Download **MikroC Pro for PIC** from the MikroElektronika website.
2. Run the installer, click Next through all steps, and let it finish.
3. Launch MikroC Pro for PIC from the Start menu or desktop shortcut.

---

### Step 2 — Create a New Project

1. Open MikroC Pro for PIC.
2. Go to **Project → New Project** (or press `Ctrl+N` → choose "New Project Wizard").
3. The **New Project Wizard** opens. Fill in:
   - **Project Name:** `PIC_Drivers` (or any name you like)
   - **Project Folder:** Choose a folder where you want to save the project.
     Example: `C:\MikroC_Projects\PIC_Drivers`
   - Click **Next**.
4. **Device Settings** page:
   - **Device:** Click the dropdown and type `PIC16F877A` → select it.
   - **Clock:** Type `4.000000` (this means 4 MHz).
   - Click **Next**.
5. **Add Files** page — skip for now, click **Next**.
6. Click **Finish**.

You now have a blank project. MikroC created a folder with a `.mcppi` project file and
a default `main.c` file.

---

### Step 3 — Add All Driver Source Files to the Project

Your driver library has this folder structure:

```
PIC_drivers/
├── APP/
│   ├── main.c
│   ├── gpio_test.c / gpio_test.h
│   ├── ext_int_test.c / ext_int_test.h
│   ├── timer0_test.c / timer0_test.h
│   ├── uart_test.c / uart_test.h
│   ├── adc_test.c / adc_test.h
│   ├── pwm_test.c / pwm_test.h
│   ├── spi_test.c / spi_test.h
│   └── i2c_test.c / i2c_test.h
├── MCAL/
│   ├── GPIO/GPIO.c
│   ├── EXT_INT/EXT_INT.c
│   ├── TIMER_0/TIMER_0.c
│   ├── USART/USART.c
│   ├── ADC/ADC.c
│   ├── PWM/PWM.c
│   ├── SPI/SPI.c
│   ├── I2C/I2C.c
│   └── INTERRUPT_MANAGER/Interrupt_Manager.c
├── HAL/
│   ├── LED/LED.c
│   ├── BUTTON/BUTTON.c
│   ├── MOTOR/MOTOR.c
│   └── SENSOR/SENSOR.c
└── SERVICES/
    ├── STD_TYPES.h
    └── BIT_MATH.h
```

**You need to add every `.c` file to the project.** Here is how:

**Method A — Add files one by one:**
1. In MikroC, look at the **Project Manager** panel on the left side.
   If it is not visible, go to **View → Project Manager**.
2. Right-click on **Sources** → click **Add File to Project...**.
3. Navigate to your driver folder and select a `.c` file. Click **Open**.
4. Repeat for every `.c` file in the list below.

**Method B — Copy all files to MikroC project folder (simpler):**
1. Copy the entire `PIC_drivers` folder into your MikroC project folder.
2. In Project Manager, right-click **Sources** → **Add File to Project...** → add each `.c`.

**All `.c` files you must add:**

| File | Path |
|------|------|
| `main.c` | `APP/main.c` |
| `gpio_test.c` | `APP/gpio_test.c` |
| `ext_int_test.c` | `APP/ext_int_test.c` |
| `timer0_test.c` | `APP/timer0_test.c` |
| `uart_test.c` | `APP/uart_test.c` |
| `adc_test.c` | `APP/adc_test.c` |
| `pwm_test.c` | `APP/pwm_test.c` |
| `spi_test.c` | `APP/spi_test.c` |
| `i2c_test.c` | `APP/i2c_test.c` |
| `GPIO.c` | `MCAL/GPIO/GPIO.c` |
| `EXT_INT.c` | `MCAL/EXT_INT/EXT_INT.c` |
| `TIMER_0.c` | `MCAL/TIMER_0/TIMER_0.c` |
| `USART.c` | `MCAL/USART/USART.c` |
| `ADC.c` | `MCAL/ADC/ADC.c` |
| `PWM.c` | `MCAL/PWM/PWM.c` |
| `SPI.c` | `MCAL/SPI/SPI.c` |
| `I2C.c` | `MCAL/I2C/I2C.c` |
| `Interrupt_Manager.c` | `MCAL/INTERRUPT_MANAGER/Interrupt_Manager.c` |
| `LED.c` | `HAL/LED/LED.c` |
| `BUTTON.c` | `HAL/BUTTON/BUTTON.c` |
| `MOTOR.c` | `HAL/MOTOR/MOTOR.c` |
| `SENSOR.c` | `HAL/SENSOR/SENSOR.c` |

> **Note:** You do NOT add `.h` files to the project manually — they are included
> automatically via `#include` in the `.c` files.

---

### Step 4 — Set Include Paths (Very Important)

MikroC needs to know where to find your `.h` header files.

1. Go to **Project → Edit Project** (or press `Alt+F7`).
2. Look for the **Include Dirs** or **Additional Include Directories** section.
3. Add the following paths (adjust the base path to where YOUR PIC_drivers folder is):
   ```
   C:\path\to\PIC_drivers
   C:\path\to\PIC_drivers\APP
   C:\path\to\PIC_drivers\MCAL
   C:\path\to\PIC_drivers\MCAL\GPIO
   C:\path\to\PIC_drivers\MCAL\EXT_INT
   C:\path\to\PIC_drivers\MCAL\TIMER_0
   C:\path\to\PIC_drivers\MCAL\USART
   C:\path\to\PIC_drivers\MCAL\ADC
   C:\path\to\PIC_drivers\MCAL\PWM
   C:\path\to\PIC_drivers\MCAL\SPI
   C:\path\to\PIC_drivers\MCAL\I2C
   C:\path\to\PIC_drivers\MCAL\INTERRUPT_MANAGER
   C:\path\to\PIC_drivers\HAL\LED
   C:\path\to\PIC_drivers\HAL\BUTTON
   C:\path\to\PIC_drivers\HAL\MOTOR
   C:\path\to\PIC_drivers\HAL\SENSOR
   C:\path\to\PIC_drivers\SERVICES
   ```
4. Click **OK**.

---

### Step 5 — Disable MikroC Built-in Peripherals (Critical)

MikroC has its own built-in SFR (Special Function Register) definitions. These will
**conflict** with our own register macros. You must tell MikroC not to use them.

1. Go to **Project → Edit Project**.
2. Find a tab or section called **Preprocessor** or **Defines**.
3. You may need to tell MikroC to compile for PIC16F877A without SFR header injection.
   In some versions this is automatic — if you get compile errors about "redefinition of
   register" or "already defined", try adding this define:
   ```
   _LEGACY_HEADERS
   ```
   or look for a checkbox that says **"Use legacy header files"** and tick it.

> **If you still get redefinition errors:** Open `MCAL/GPIO/GPIO_private.h` (or whichever
> file causes the error) and remove the conflicting `#define` for that specific register
> since MikroC already provides it.

---

### Step 6 — Build and Get the HEX File

1. Before building, make sure `main.c` only calls **one test function** at a time
   (see [Part 4](#part-4--how-to-swap-tests) for details).
2. Press **F7** or go to **Build → Build** to compile.
3. Look at the **Output** panel at the bottom.
   - If it says `Done!` — success.
   - If it shows red errors — read the error message and fix it before continuing.
4. After a successful build, MikroC puts the `.hex` file in your project folder.
   Look for a file named `PIC_Drivers.hex` (same name as your project).
   - It is usually in: `C:\MikroC_Projects\PIC_Drivers\`
   - The full path might be something like `C:\MikroC_Projects\PIC_Drivers\PIC_Drivers.hex`
5. Write down or copy this path — you will need it in Proteus.

---

## Part 2 — Proteus ISIS Basics

### What is Proteus ISIS?

Proteus ISIS is a circuit simulation tool. You draw a schematic (circuit diagram) in it,
load a HEX file into the microcontroller, and press Play. Proteus simulates the hardware
running your code — LEDs light up, UART terminals show text, and so on.

---

### Opening Proteus and Creating a Project

1. Open **Proteus Design Suite** from the Start menu.
2. Click **ISIS** (the schematic editor). You will see the main window with a large white
   canvas in the center.
3. Go to **File → New Project**.
4. A wizard opens. Give it a name like `PIC_Test`. Choose a folder. Click **Next**.
5. On the "Schematic Design" page, select **"Create a schematic from the selected template"**
   → choose **DEFAULT**. Click **Next**.
6. On "PCB Layout" page, select **"Do not create a PCB layout"**. Click **Next**.
7. On "Firmware" page, select **"No Firmware Project"**. Click **Next → Finish**.
8. A blank white schematic canvas appears. You are ready.

---

### Understanding the Proteus Window Layout

```
┌─────────────────────────────────────────────────────────────────────┐
│  Menu Bar: File  View  Edit  Library  Tools  Debug  System  Help    │
├──────────┬──────────────────────────────────────┬───────────────────┤
│          │                                      │                   │
│  Left    │                                      │  Object           │
│  Toolbar │         SCHEMATIC CANVAS             │  Selector Panel   │
│  (mode   │       (white drawing area)           │  (shows parts     │
│  buttons)│                                      │   you have added) │
│          │                                      │                   │
├──────────┴──────────────────────────────────────┴───────────────────┤
│  Bottom Toolbar: ▶ Play  ‖ Pause  ■ Stop                            │
└─────────────────────────────────────────────────────────────────────┘
```

**Left toolbar important buttons:**

| Button | Name | Shortcut | What it does |
|--------|------|----------|--------------|
| Arrow | Selection Mode | `ESC` | Click/move/select components |
| Chip icon | Component Mode | `P` (pick) | Add components from library |
| Wire icon | Wire Mode | `W` | Draw wires between pins |
| Power icon | Power Terminal | — | Add VCC/GND power symbols |
| Text | Text Mode | — | Add labels |

---

### How to Add a Component

1. Click the **Component Mode** button (small IC chip icon) on the left toolbar.
   OR press **P** to open the "Pick Devices" library search window.
2. In the search box at the top, type the component name (e.g., `PIC16F877A`).
3. Results appear in the list below. When you see the right part, **double-click** it.
   It moves into the "Devices" panel on the left side of the canvas.
4. Click once in the canvas to place the component. Right-click to stop placing.
5. To place another copy, click again in a different spot.

---

### How to Move a Component

1. Press `ESC` to enter Selection Mode.
2. Click on a component to select it (it turns red or highlighted).
3. Drag it to a new position.

---

### How to Delete a Component

1. Press `ESC` → click the component to select it.
2. Press **Delete** key.

---

### How to Draw Wires

1. Hover your mouse near a pin of a component. A small green dot appears at the pin end.
2. **Left-click** on the green dot to start drawing a wire.
3. Move your mouse to another pin and **left-click** on its green dot to finish.
4. Wires snap to 45° angles automatically. To place a corner point, left-click anywhere
   along the route.
5. Right-click to cancel a wire in progress.

> **Tip:** You can tell a pin is correctly connected when the dot disappears (wire touches pin).
> If the dot stays, the wire missed the pin — zoom in and try again.

---

### How to Zoom In and Out

- **Mouse wheel up** = zoom in
- **Mouse wheel down** = zoom out
- **Ctrl+Z** = undo
- **F8** = fit everything on screen

---

### How to Add Power Terminals (VCC and GND)

Power terminals are special symbols. They connect to each other globally without drawing
wires. Every pin labeled VCC connects to every other VCC automatically.

1. Click the **Power Terminal** button on the left toolbar (looks like a `+` or lightning
   bolt symbol). OR press **P** and search for `POWER`.
2. Search for `VCC` → double-click → place it on the canvas near the pin that needs power.
3. Search for `GND` → double-click → place near ground pins.
4. To connect: draw a short wire from the component pin to the VCC/GND terminal.
   Or place the terminal directly touching the pin.

---

### How to Rotate a Component

- Select the component, then press **R** to rotate 90° clockwise.
- Or right-click the component → **Rotate Clockwise** / **Rotate Anticlockwise**.

---

### How to Edit a Component's Properties

- **Double-click** on the component.
- A properties window opens where you can change values, load HEX files, set parameters.
- Click **OK** when done.

---

### How to Load the HEX File into the PIC

1. Double-click the PIC16F877A chip on the schematic.
2. The properties window opens. Look for:
   - **Program File:** Click the folder icon (📁) → navigate to your `.hex` file → click Open.
   - **Clock Frequency:** Type `4MHz` or `4000000`.
3. Click **OK**.

---

### How to Run the Simulation

At the very bottom of the Proteus window:
- **▶ (Play)** — starts the simulation
- **‖ (Pause)** — freezes the simulation at the current state
- **■ (Stop)** — ends the simulation and resets everything

Press **Play** to start. Press **Stop** when done. Press **Play** again to restart from zero.

---

### How to Use Virtual Instruments

Proteus has instruments that simulate real test equipment.

**To open an instrument:**
- Go to **Debug** menu in the top menu bar → choose the instrument.
- Or, for the Virtual Terminal, you must place it on the schematic (it is a component).

| Instrument | How to open | Use for |
|-----------|------------|---------|
| Virtual Terminal | Add as component (search `VIRTUAL TERMINAL`) | UART text |
| Oscilloscope | Debug → Digital Oscilloscope | PWM waveforms |
| Logic Analyser | Debug → Logic Analyser | SPI / digital signals |
| I2C Debugger | Debug → I2C Debugger | I2C transactions |

---

## Part 3 — Base Circuit (Build Once, Reuse Always)

Every test requires the same base circuit. **Build this first, save it, and do not
change it.** You will only ADD components on top for each test.

### Why Each Part is Needed

| Component | Why it is needed |
|-----------|-----------------|
| PIC16F877A | The microcontroller that runs your code |
| 4 MHz Crystal | Provides the clock — without it the PIC does not run |
| 2× 22 pF capacitors | Required by the crystal to oscillate — the circuit will not work without them |
| 10 kΩ resistor | Holds MCLR (Master Clear / Reset) pin HIGH so the PIC runs — if MCLR is LOW the PIC stays in reset forever |
| VCC / GND | Power supply |

---

### Step-by-Step: Building the Base Circuit

#### Step 1 — Add the PIC16F877A

1. Press **P** to open the Pick Devices window.
2. Search for `PIC16F877A`.
3. In the results list, look for the entry under **Microchip Technology**.
   It should say **PIC16F877A** (sometimes listed as PICs > PIC 16xx family).
4. Double-click it.
5. Close the Pick Devices window.
6. Click somewhere in the **center** of the canvas to place it. Right-click to stop.

The PIC16F877A symbol is a large rectangle with many labeled pins around it.

---

#### Step 2 — Add the Crystal

1. Press **P**, search for `CRYSTAL`.
2. Double-click the **CRYSTAL** result.
3. Place it to the right of the PIC near the OSC1/OSC2 pins area.
4. After placing: double-click the crystal → set its **Frequency** to `4MHz` → OK.

---

#### Step 3 — Add the Capacitors

1. Press **P**, search for `CAP`.
2. Double-click **CAP** (basic capacitor, no polarity).
3. Place **two** capacitors near the crystal. Right-click to stop placing.
4. Double-click each capacitor → set **Capacitance** to `22p` (22 picofarads) → OK.

---

#### Step 4 — Add the MCLR Pull-up Resistor

1. Press **P**, search for `RES`.
2. Double-click **RES**.
3. Place one resistor near the top of the PIC near the MCLR pin.
4. Double-click it → set **Resistance** to `10k` → OK.

---

#### Step 5 — Add Power Terminals

You need several VCC and GND terminals. Here is the list of all pins that need power:

**VCC pins (connect to VCC terminal):**
- VDD (pin 11) — labeled on the PIC symbol
- VDD (pin 32) — the PIC has two VDD pins, both need VCC
- One end of the MCLR pull-up resistor (the other end goes to MCLR)

**GND pins (connect to GND terminal):**
- VSS (pin 12)
- VSS (pin 31)
- Both capacitor pins that are NOT connected to the crystal

**How to add terminals:**
1. Click the **Power Terminal** button on the left toolbar.
2. You should see a list with options like POWER, VCC, GND etc.
   - If you see the list: click VCC, place it; click GND, place it.
   - If not: press **P**, search `VCC`, double-click; then search `GND`, double-click.

---

#### Step 6 — Wire the Crystal Circuit

The crystal and capacitors form this circuit:

```
PIC OSC1 pin ──────┬────── Crystal ──────┬────── PIC OSC2 pin
                   │                     │
                  22pF                  22pF
                   │                     │
                  GND                   GND
```

Wiring steps:
1. Draw a wire from PIC pin **OSC1** to the LEFT pin of the crystal.
2. Place one 22pF capacitor below the left crystal pin.
   - Connect its TOP pin to the wire between OSC1 and the crystal.
   - Connect its BOTTOM pin to GND.
3. Draw a wire from PIC pin **OSC2** to the RIGHT pin of the crystal.
4. Place the second 22pF capacitor below the right crystal pin.
   - Connect its TOP pin to the wire between OSC2 and the crystal.
   - Connect its BOTTOM pin to GND.

---

#### Step 7 — Wire MCLR

```
VCC ────── 10kΩ resistor ────── MCLR pin of PIC
```

Wiring steps:
1. Place the 10kΩ resistor near the MCLR pin (top-left of PIC).
2. Connect one end of the resistor to a VCC terminal.
3. Connect the other end to the PIC's **MCLR** pin.

---

#### Step 8 — Wire VDD and VSS

1. Connect **VDD** (appears on the PIC twice) to VCC terminals.
2. Connect **VSS** (appears on the PIC twice) to GND terminals.

> In Proteus, you do not need to draw a long wire from pin to terminal. Just place the
> VCC/GND terminal symbol right next to the pin and draw a very short wire (or even just
> touch them together).

---

#### Step 9 — Save the Base Circuit

Go to **File → Save** (or `Ctrl+S`). Name it `base_circuit.pdsprj` or similar.
This is your starting point for every test.

---

#### Final Base Circuit Diagram

```
                        VCC
                         │
               10kΩ      │
VCC ──────────/\/\/──────┤ MCLR (PIC pin)
                         │
                ┌────────┴────────────────────────────────┐
                │              PIC16F877A                 │
                │                                         │
  OSC1 ─────── ┤                                         ├ ─── VDD ──── VCC
  OSC2 ─────── ┤                                         ├ ─── VDD ──── VCC
                │                                         ├ ─── VSS ──── GND
                │                                         ├ ─── VSS ──── GND
                └─────────────────────────────────────────┘
   │                  │
  22pF               22pF
   │                  │
  GND               GND
   │                  │
   └──── CRYSTAL ─────┘
```

---

## Part 4 — How to Swap Tests

The `main.c` file calls all test functions one after another. For Proteus testing,
you need to run **one test at a time** — comment out all the others.

### Current main.c

```c
int main(void)
{
    gpio_test_run();
    ext_int_test_run();
    timer0_test_run();
    uart_test_run();
    adc_test_run();
    pwm_test_run();
    spi_test_run();
    i2c_test_run();

    while (1) {}

    return 0;
}
```

### How to Select One Test

Open `APP/main.c` in MikroC (double-click it in the Project Manager).
Comment out everything except the test you want. Example for GPIO test only:

```c
int main(void)
{
    gpio_test_run();
    // ext_int_test_run();
    // timer0_test_run();
    // uart_test_run();
    // adc_test_run();
    // pwm_test_run();
    // spi_test_run();
    // i2c_test_run();

    while (1) {}

    return 0;
}
```

> In MikroC, `//` comments out a single line.
> To comment a line: click at the start of the line → type `//`
> To uncomment: delete the `//`

After editing `main.c`:
1. Press **F7** to rebuild.
2. Open Proteus, double-click the PIC → reload the same `.hex` file path (it
   overwrites the old file automatically, just click OK).
3. Press **Stop** then **Play** to restart the simulation.

---

## Test 1 — GPIO

### What the Code Does

File: `APP/gpio_test.c`

```
1. Sets RB0 (PORTB pin 0) as OUTPUT and drives it HIGH  →  LED should turn ON
2. Sets RB1 (PORTB pin 1) as OUTPUT and drives it LOW   →  LED should stay OFF
3. Sets RA0 (PORTA pin 0) as INPUT and reads it         →  observes external signal
4. Briefly drives RB0 LOW then back HIGH                →  quick blink (very fast)
```

### Components to Add (on top of base circuit)

| Component | Search term in Proteus | Quantity | Purpose |
|-----------|----------------------|----------|---------|
| Red LED | `LED-RED` | 2 | Show output on RB0 and RB1 |
| Resistor | `RES` | 2 | 330Ω current limiting (protect the LEDs) |
| Logic State | `LOGICSTATE` | 1 | Drive RA0 as a digital input source |

---

### Step-by-Step Wiring

#### LED on RB0

The LED needs a resistor in series so it does not burn.

```
PIC RB0 pin ────── 330Ω resistor ────── LED anode (+) ────── LED cathode (−) ────── GND
```

1. Find the **RB0** pin on the PIC symbol (PORTB, pin 0).
2. Draw a wire from RB0 to one end of a 330Ω resistor.
3. Draw a wire from the other end of the resistor to the **anode (+)** of LED-RED.
   - The anode is the longer leg / the flat side of the LED symbol.
4. Draw a wire from the **cathode (−)** of the LED to GND.

Double-click the resistor → set Resistance to `330R` or `330`.

#### LED on RB1

Same wiring, but use **RB1** instead of RB0:

```
PIC RB1 pin ────── 330Ω resistor ────── LED anode (+) ────── LED cathode (−) ────── GND
```

#### LOGICSTATE on RA0

A LOGICSTATE is a simple component that you can click during simulation to force a pin HIGH or LOW.

1. Press **P**, search `LOGICSTATE`.
2. Place it near the RA0 pin of the PIC.
3. Draw a wire from the LOGICSTATE output to **RA0**.

---

### Setting Up the LOGICSTATE

- During simulation: **left-click** the LOGICSTATE symbol to toggle it between 0 and 1.
- Before simulation: double-click it → set initial value to `0` → OK.

---

### Loading the HEX and Running

1. In `main.c`, comment out everything except `gpio_test_run();`. Rebuild (F7).
2. In Proteus: double-click the PIC → set Program File to your `.hex` → OK.
3. Press **Play** (▶).

---

### What You Should See

| Signal | Expected behaviour | Why |
|--------|-------------------|-----|
| LED on RB0 | Turns ON immediately | Code drives RB0 HIGH |
| LED on RB1 | Stays OFF | Code drives RB1 LOW |
| LOGICSTATE | No visible effect here | The read value is not used further in this test |

> The very fast toggle at the end (LOW then HIGH) happens in microseconds — you cannot
> see it blink in real time. It is just exercising the API.

---

## Test 2 — EXT_INT (External Interrupt)

### What the Code Does

File: `APP/ext_int_test.c`

```
1. Sets RD0 (PORTD pin 0) as OUTPUT, starts LOW.
2. Configures External Interrupt on RB0 for FALLING EDGE (HIGH→LOW).
3. Every time RB0 goes from HIGH to LOW → interrupt fires → RD0 TOGGLES.
```

### Components to Add

| Component | Search term | Quantity | Purpose |
|-----------|-------------|----------|---------|
| Green LED | `LED-GREEN` | 1 | Shows RD0 state |
| Resistor | `RES` | 1 | 330Ω for LED |
| Push Button | `BUTTON` | 1 | Creates falling edge on RB0 when pressed |
| Resistor | `RES` | 1 | 10kΩ pull-up on RB0 |

---

### Step-by-Step Wiring

#### Pull-up and Button on RB0

When the button is NOT pressed, RB0 must be HIGH (that is what the pull-up does).
When the button IS pressed, RB0 is pulled to GND (falling edge → triggers interrupt).

```
VCC ────── 10kΩ resistor ────── RB0 ────── one side of BUTTON
                                            other side of BUTTON ────── GND
```

Steps:
1. Place the 10kΩ resistor near RB0.
2. Connect one end of the resistor to VCC.
3. Connect the other end to **RB0** of the PIC.
4. Place a BUTTON on the canvas.
5. Draw a wire from **RB0** to one side of the BUTTON.
6. Connect the other side of the BUTTON to GND.

#### LED on RD0

```
PIC RD0 pin ────── 330Ω ────── LED anode (+) ────── LED cathode (−) ────── GND
```

---

### Running the Test

1. In `main.c`, keep only `ext_int_test_run();` uncommented. Rebuild.
2. Load HEX in Proteus, press **Play** (▶).

---

### How to Use the Button During Simulation

- In Proteus during simulation, the BUTTON component shows as a small switch symbol.
- **Left-click** the button to press it (simulates connecting RB0 to GND).
- **Release the click** to release the button.
- Each press = one falling edge = one interrupt = one toggle of RD0.

---

### What You Should See

| Action | Expected |
|--------|----------|
| Simulation starts | LED on RD0 is OFF |
| Click button once | LED turns ON (first toggle) |
| Click button again | LED turns OFF (second toggle) |
| Click button again | LED turns ON again |
| Each click | Toggles the LED |

---

## Test 3 — TIMER_0

### What the Code Does

File: `APP/timer0_test.c`

```
1. Sets RD1 (PORTD pin 1) as OUTPUT, starts LOW.
2. Initialises Timer0 with:
   - Internal clock (Fosc/4 = 1 MHz at 4 MHz crystal)
   - Prescaler 1:256
   - Preload 0x00 (counts from 0 to 255)
3. Timer0 overflows every ~65 milliseconds.
4. Each overflow fires an interrupt → callback toggles RD1.
```

> Timing math: Timer period = 256 counts × 256 prescaler / 1,000,000 Hz = 65.536 ms

### Components to Add

| Component | Search term | Quantity | Purpose |
|-----------|-------------|----------|---------|
| Yellow LED | `LED-YELLOW` | 1 | Blinks on RD1 |
| Resistor | `RES` | 1 | 330Ω |

---

### Wiring

```
PIC RD1 ────── 330Ω ────── LED anode (+) ────── LED cathode (−) ────── GND
```

Same as previous LED wiring, just on RD1.

---

### Running the Test

1. Keep only `timer0_test_run();` in main. Rebuild.
2. Load HEX, press **Play**.
3. Watch the LED — it should blink on and off automatically.

---

### What You Should See

- The LED on RD1 **blinks automatically** with no user input.
- Blink rate: roughly **every 65 ms** (about 7–8 blinks per second).
- In Proteus simulation, the blinking may appear as a fast flicker — that is normal.

> If the LED blinks too fast to see clearly in simulation, this is expected because
> Proteus runs simulation time, not real time. The logic is still correct.

---

## Test 4 — USART (UART)

### What the Code Does

File: `APP/uart_test.c`

```
1. Initialises UART TX and RX at 9600 baud, 8N1, on RC6 (TX) and RC7 (RX).
2. Sends the string "UART:OK" followed by CR+LF (new line).
3. Sets up interrupt-driven RX: any byte received is immediately echoed back.
```

### Components to Add

| Component | Search term | Quantity | Purpose |
|-----------|-------------|----------|---------|
| Virtual Terminal | `VIRTUAL TERMINAL` | 1 | Serial console — shows TX and lets you type for RX |

---

### Step-by-Step: Adding the Virtual Terminal

1. Press **P**, search for `VIRTUAL TERMINAL`.
2. Double-click to add it to your parts list.
3. Place it somewhere to the right of the PIC on the canvas.
4. **Configure it:** double-click the Virtual Terminal → set:
   - **Baud Rate:** `9600`
   - **Data Bits:** `8`
   - **Parity:** `None`
   - **Stop Bits:** `1`
   - Click **OK**.

---

### Wiring

UART cross-connects: PIC TX → Terminal RX, PIC RX → Terminal TX.

```
PIC RC6 (TX) ────── RXD of Virtual Terminal
PIC RC7 (RX) ────── TXD of Virtual Terminal
```

Steps:
1. Find **RC6** on the PIC (this is the TX pin for USART).
2. Find the **RXD** pin on the Virtual Terminal.
3. Draw a wire connecting them.
4. Find **RC7** on the PIC (this is the RX pin).
5. Find **TXD** on the Virtual Terminal.
6. Draw a wire connecting them.

> Do NOT connect TX to TX. Always cross-connect: PIC TX → Terminal RXD, PIC RX → Terminal TXD.

---

### Running the Test

1. Keep only `uart_test_run();` in main. Rebuild.
2. Load HEX, press **Play** (▶).

---

### Using the Virtual Terminal During Simulation

When simulation starts:
1. The Virtual Terminal window opens automatically (or double-click it to open).
2. You should see `UART:OK` appear in the terminal window almost immediately.

To test the echo:
1. Click inside the Virtual Terminal window to focus it.
2. Type any character on your keyboard (e.g., press `A`).
3. The character is sent to the PIC's RX pin → the interrupt fires → the PIC echoes it back.
4. You should see the character appear in the terminal.

---

### What You Should See

| Event | Expected |
|-------|----------|
| Simulation starts | `UART:OK` appears in Virtual Terminal |
| You type `A` | `A` appears in terminal (echo) |
| You type `Hello` | `Hello` appears in terminal |

---

### What to Do If You See Garbage Text

If you see random symbols instead of `UART:OK`:
- The baud rate is wrong. Open Virtual Terminal properties → confirm 9600.
- Confirm PIC clock is set to 4 MHz in PIC properties.

---

## Test 5 — ADC

### What the Code Does

File: `APP/adc_test.c`

```
1. Initialises ADC: Fosc/8 clock, right-justified, all analog channels active.
2. Reads channel 0 (AN0 = RA0 pin). Result is 0–1023.
3. If result > 512: drives RD2 HIGH (LED ON).
   If result ≤ 512: drives RD2 LOW (LED OFF).
4. Also reads channel 1 (AN1 = RA1) once — result ignored, just exercises the API.
```

> ADC reads only once and then stays — it does not loop continuously.
> To see a different result you need to change the POT BEFORE or AT THE START of simulation.

### Components to Add

| Component | Search term | Quantity | Purpose |
|-----------|-------------|----------|---------|
| Potentiometer | `POT-HG` | 1 | Variable voltage on RA0 (0 V to 5 V) |
| Blue LED | `LED-BLUE` | 1 | Shows ADC threshold result on RD2 |
| Resistor | `RES` | 1 | 330Ω for LED |

---

### Step-by-Step: Adding and Wiring the Potentiometer

A potentiometer (POT-HG) has 3 terminals:
- **Left terminal (pin 1):** Connect to VCC (5V)
- **Right terminal (pin 3):** Connect to GND
- **Wiper / middle terminal (pin 2):** This is the output voltage — connect to RA0

```
VCC ────── POT left ────  [POT]  ──── POT right ────── GND
                              │
                           POT wiper
                              │
                            RA0 (PIC)
```

Steps:
1. Place the POT-HG on the canvas.
2. Connect its **left pin** to VCC.
3. Connect its **right pin** to GND.
4. Connect its **wiper (middle)** pin to **RA0** of the PIC.

#### LED on RD2

```
PIC RD2 ────── 330Ω ────── LED anode (+) ────── LED cathode (−) ────── GND
```

---

### How to Use the Potentiometer During Simulation

During simulation, the potentiometer shows arrows or a slider:
- Click the **▲ up arrow** to increase the voltage (wiper moves toward VCC).
- Click the **▼ down arrow** to decrease the voltage (wiper moves toward GND).
- The percentage shown is how far the wiper is from GND.

**Important:** Because the ADC test reads only once (not in a loop), you need to
**set the POT position before starting the simulation** or restart after changing it.

To see both states:
- Set POT to **below 50%** → press Play → LED should be OFF.
- Press Stop → set POT to **above 50%** → press Play → LED should be ON.

---

### What You Should See

| POT position | Voltage on RA0 | ADC result | LED on RD2 |
|-------------|---------------|------------|-----------|
| 0–49% | 0–2.49 V | 0–511 | OFF |
| 50–100% | 2.5–5 V | 512–1023 | ON |

---

## Test 6 — PWM

### What the Code Does

File: `APP/pwm_test.c`

```
1. Initialises PWM on CCP1 (RC2 pin):
   - Frequency: 4 kHz (period = 250 µs)
   - Using Timer2, PR2=249, Prescaler 1:1
2. Sets duty cycle to 25% → waits ~100 ms
3. Sets duty cycle to 50% → waits ~100 ms
4. Sets duty cycle to 75% → waits ~100 ms
5. Stops PWM (duty = 0%, output goes LOW)
```

### Components to Add

| Component | Search term | Quantity | Purpose |
|-----------|-------------|----------|---------|
| Oscilloscope | *(instrument, not a placed component)* | 1 | View PWM waveform |

> The Oscilloscope in Proteus is accessed via **Debug → Digital Oscilloscope**.
> You DO need to place a probe on RC2 to connect it to the oscilloscope channel.

---

### Wiring

1. Find **RC2** on the PIC (also labeled CCP1).
2. You need to connect RC2 to an oscilloscope probe.
3. In Proteus, add a **Voltage Probe**: press **P** and search `PROBE` → place on the wire
   connected to RC2. OR simply wire RC2 to the oscilloscope Channel A input.

To add an explicit oscilloscope component:
- Press **P**, search for `OSCILLOSCOPE`.
- Place it on the canvas.
- Connect **RC2** to **Channel A** of the oscilloscope.
- Connect **GND** to the oscilloscope GND.

---

### Running the Test

1. Keep only `pwm_test_run();` in main. Rebuild.
2. Load HEX, press **Play**.

---

### Using the Oscilloscope

1. Go to **Debug → Digital Oscilloscope** (or it may open automatically).
2. Set **Time/Div** to approximately **100 µs** to see individual PWM cycles.
   - At 4 kHz the period is 250 µs — at 100 µs/div you will see 2–3 cycles per screen.
3. Set **Volts/Div** to `2V`.
4. Press **Pause** on the simulation to freeze the waveform and examine it.

---

### What You Should See

The PWM waveform cycles through three duty cycles then goes flat:

| Phase | Duty Cycle | Period (250 µs total) | HIGH time | LOW time |
|-------|-----------|----------------------|-----------|---------|
| Step 1 | 25% | 250 µs | ~62.5 µs | ~187.5 µs |
| Step 2 | 50% | 250 µs | ~125 µs | ~125 µs |
| Step 3 | 75% | 250 µs | ~187.5 µs | ~62.5 µs |
| Step 4 | Stopped | — | 0 µs | flat LOW |

The ~100 ms delay between steps is a counted loop delay. In simulation speed, steps
may happen faster than expected — use **Pause** to catch each step.

---

## Test 7 — SPI

### Before You Start — Set MSSP Mode to SPI

The SPI and I2C drivers share the same hardware peripheral (MSSP). You must tell the
compiler which one to compile. Open `MCAL/MSSP_config.h`:

```c
#define MSSP_ACTIVE_MODE   MSSP_MODE_SPI   /* ← must be this for SPI test */
```

Save the file and rebuild (F7) before running this test.

---

### What the Code Does

File: `APP/spi_test.c`

```
1. Initialises SPI Master: Fosc/4 = 1 MHz clock, SCK=RC3, SDO=RC5, SDI=RC4.
2. Uses RA1 as software SS (Slave Select / Chip Enable).
3. Asserts SS (RA1 LOW).
4. Transmits 0xA5.
5. Receives one dummy byte.
6. Full-duplex exchange: sends 0x3C, receives simultaneously.
7. Deasserts SS (RA1 HIGH).
```

### Components to Add

| Component | Search term | Quantity | Purpose |
|-----------|-------------|----------|---------|
| Logic State | `LOGICSTATE` | 1 | Drives SDI (RC4) with a test value |
| Logic Analyser | *(instrument)* | 1 | Captures SCK, SDO, SDI, SS signals |

---

### Wiring

```
PIC RC3 (SCK) ────── Logic Analyser Channel 0
PIC RC5 (SDO) ────── Logic Analyser Channel 1
PIC RC4 (SDI) ────── Logic Analyser Channel 2 + LOGICSTATE output
PIC RA1 (SS)  ────── Logic Analyser Channel 3
```

Steps:
1. Find pins **RC3, RC4, RC5** and **RA1** on the PIC symbol.
2. Place a LOGICSTATE near RC4. Draw a wire from LOGICSTATE to RC4.
   Set LOGICSTATE to `0` (you can change it during simulation).
3. To connect Logic Analyser:
   - Go to **Debug → Logic Analyser** to open the instrument.
   - Place **voltage probes** on RC3, RC5, RC4, RA1.
   - Label the probes (right-click → Edit properties → give a name like SCK, SDO, SDI, SS).
   - The Logic Analyser will automatically pick up named probes.

---

### Running the Test

1. Keep only `spi_test_run();` in main. Rebuild (with MSSP_MODE = SPI).
2. Load HEX, press **Play**.
3. Open Debug → Logic Analyser.

---

### Using the Logic Analyser

1. Open **Debug → Logic Analyser**.
2. Set **Time/Div** to `5 µs` to see individual clock pulses.
3. You should see the signals captured.
4. Use **Pause** to stop and measure.

---

### What You Should See

| Signal | Expected |
|--------|---------|
| SS (RA1) | Starts HIGH → goes LOW → returns HIGH after transaction |
| SCK | 8 clock pulses per byte (3 bytes total = 24 pulses) |
| SDO | `10100101` (0xA5), then `11111111` (dummy 0xFF), then `00111100` (0x3C) |
| SDI | Whatever LOGICSTATE is set to (0 or 1, same bit repeated) |

> Bit order is MSB first. So 0xA5 = binary `10100101` with the leftmost bit sent first.

---

## Test 8 — I2C

### Before You Start — Set MSSP Mode to I2C

Open `MCAL/MSSP_config.h`:

```c
#define MSSP_ACTIVE_MODE   MSSP_MODE_I2C   /* ← must be this for I2C test */
```

Rebuild (F7) before running this test.

---

### What the Code Does

File: `APP/i2c_test.c`

```
1. Initialises I2C Master at 100 kHz (SCL=RC3, SDA=RC4).
2. Write transaction to slave address 0x50 (EEPROM):
   - START
   - Address byte 0xA0 (0x50 << 1 | WRITE bit=0)
   - Data: 0x00 (memory address high)
   - Data: 0x00 (memory address low)
   - Data: 0xAB (byte to write)
   - STOP
3. Read transaction from same address:
   - START → address 0xA0 → send two address bytes
   - REPEATED START
   - Address byte 0xA1 (0x50 << 1 | READ bit=1)
   - Read one byte with NACK
   - STOP
```

### Components to Add

| Component | Search term | Quantity | Purpose |
|-----------|-------------|----------|---------|
| I2C EEPROM | `24LC256` (or `24C02`) | 1 | I2C slave device at address 0x50 |
| Resistor | `RES` | 2 | 4.7kΩ pull-ups on SDA and SCL |

> I2C requires pull-up resistors on both SDA and SCL lines. Without them, the lines
> will not pull HIGH between transmissions and I2C will not work.

---

### Step-by-Step Wiring

#### Pull-up Resistors

```
VCC ────── 4.7kΩ ────── RC3 (SCL)
VCC ────── 4.7kΩ ────── RC4 (SDA)
```

1. Place two 4.7kΩ resistors.
2. Connect one end of each to VCC.
3. Connect one resistor's other end to **RC3 (SCL)**.
4. Connect the other resistor's other end to **RC4 (SDA)**.

#### 24LC256 EEPROM

The 24LC256 has these pins:

| EEPROM pin | Connect to |
|-----------|-----------|
| SCL | RC3 of PIC (same wire as SCL pull-up) |
| SDA | RC4 of PIC (same wire as SDA pull-up) |
| A0 | GND |
| A1 | GND |
| A2 | GND |
| WP | GND (write protect disabled) |
| VCC | VCC |
| GND | GND |

> Connecting A0, A1, A2 all to GND sets the I2C address to 0x50.
> If you connect them differently, the address changes and the test will fail.

---

### Running the Test

1. Keep only `i2c_test_run();` in main. Rebuild (with MSSP_MODE = I2C).
2. Load HEX, press **Play**.

---

### Using the I2C Debugger

1. Go to **Debug → I2C Debugger** (Proteus has a built-in I2C bus monitor).
2. The I2C Debugger window opens and logs all I2C transactions.
3. You should see the write and read transactions appear in the log.

---

### What You Should See in the I2C Debugger

**Write transaction:**
```
START
ADDR 0xA0 (write)  →  ACK
DATA 0x00           →  ACK
DATA 0x00           →  ACK
DATA 0xAB           →  ACK
STOP
```

**Read transaction:**
```
START
ADDR 0xA0 (write)  →  ACK
DATA 0x00           →  ACK
DATA 0x00           →  ACK
REPEATED START
ADDR 0xA1 (read)   →  ACK
DATA (byte read)    →  NACK
STOP
```

> If you see NACK on the address byte instead of ACK, check:
> - A0/A1/A2 are connected to GND (not floating)
> - The pull-up resistors are present on SDA and SCL
> - MSSP_ACTIVE_MODE is set to I2C and you rebuilt before loading the HEX

---

## Quick Troubleshooting Reference

### Simulation Does Not Start / PIC Does Nothing

| Symptom | Most likely cause | How to fix |
|---------|------------------|-----------|
| PIC completely unresponsive | HEX file not loaded | Double-click PIC → set Program File → OK |
| PIC completely unresponsive | Wrong clock frequency | Set Clock Frequency to `4MHz` in PIC properties |
| PIC completely unresponsive | MCLR floating | Confirm 10kΩ resistor from MCLR to VCC is wired |
| PIC completely unresponsive | Wrong test compiled | Check `main.c` — is the right `_test_run()` uncommented? |

### LED Issues

| Symptom | Cause | Fix |
|---------|-------|-----|
| LED never turns on | LED reversed | Anode (+, longer leg) toward resistor; cathode (−, shorter leg) toward GND |
| LED never turns on | No current-limiting resistor | Add 330Ω between pin and LED anode |
| LED never turns on | Wrong pin wired | Recheck which PIC pin the test uses |
| LED always on regardless | Pin stuck HIGH | Check for wire short to VCC |

### UART Issues

| Symptom | Cause | Fix |
|---------|-------|-----|
| Virtual Terminal shows nothing | TX/RX swapped at terminal | Connect PIC TX → Terminal RXD, PIC RX → Terminal TXD |
| Shows garbage text | Baud rate mismatch | Set Virtual Terminal to 9600, 8N1 |
| Shows garbage text | Wrong clock | PIC must run at 4 MHz (SPBRG=25 is calculated for 4 MHz) |
| Typing characters does not echo | RX not wired | Connect PIC RC7 → Virtual Terminal TXD |

### ADC Issues

| Symptom | Cause | Fix |
|---------|-------|-----|
| LED always OFF regardless of POT | POT wiper not connected to RA0 | Confirm middle POT pin goes to RA0 |
| LED always ON | POT voltage always above 2.5V | Reduce POT position before starting |
| No change when moving POT | ADC reads only once (test design) | Stop simulation → adjust POT → Play again |

### PWM Issues

| Symptom | Cause | Fix |
|---------|-------|-----|
| Flat line on oscilloscope | RC2 not connected to scope | Add probe on RC2 wire |
| Cannot see waveform | Wrong time scale | Set Time/Div to 100 µs |
| Waveform looks wrong | Wrong test compiled | Confirm only `pwm_test_run()` is active in main |

### SPI Issues

| Symptom | Cause | Fix |
|---------|-------|-----|
| No clock pulses | MSSP mode not SPI | Set `MSSP_ACTIVE_MODE = MSSP_MODE_SPI` in MSSP_config.h and rebuild |
| Data looks wrong | Logic analyser time scale too wide | Set Time/Div to 5 µs |

### I2C Issues

| Symptom | Cause | Fix |
|---------|-------|-----|
| NACK on every address | MSSP mode not I2C | Set `MSSP_ACTIVE_MODE = MSSP_MODE_I2C` in MSSP_config.h and rebuild |
| NACK on every address | Missing pull-ups | Add 4.7kΩ from SDA to VCC and SCL to VCC |
| NACK on every address | Wrong EEPROM address | Confirm A0/A1/A2 all grounded on 24LC256 |
| I2C Debugger shows nothing | Wiring issue | Check SCL=RC3, SDA=RC4 |

---

## Appendix — PIC16F877A Pin Reference

These are the pin names used on the **Proteus symbol** (Proteus shows names, not numbers):

| Proteus Pin Name | Port.Bit | Notes |
|-----------------|----------|-------|
| RA0 / AN0 | PORTA.0 | ADC channel 0 |
| RA1 / AN1 | PORTA.1 | ADC channel 1; used as SS in SPI test |
| RA2–RA5 | PORTA.2–5 | ADC channels 2–5 |
| RB0 / INT | PORTB.0 | External interrupt input |
| RB1–RB7 | PORTB.1–7 | General GPIO |
| RC0–RC1 | PORTC.0–1 | Motor direction pins (MOTOR HAL test) |
| RC2 / CCP1 | PORTC.2 | PWM output (CCP1) |
| RC3 / SCK / SCL | PORTC.3 | SPI clock / I2C clock (shared) |
| RC4 / SDI / SDA | PORTC.4 | SPI data in / I2C data (shared) |
| RC5 / SDO | PORTC.5 | SPI data out |
| RC6 / TX | PORTC.6 | UART transmit |
| RC7 / RX | PORTC.7 | UART receive |
| RD0–RD7 | PORTD.0–7 | General GPIO (used in most tests) |
| MCLR | — | Reset — must be pulled HIGH via 10kΩ to VCC |
| OSC1 | — | Crystal connection |
| OSC2 | — | Crystal connection |
| VDD | — | Power (+5V) — TWO pins, both need VCC |
| VSS | — | Ground — TWO pins, both need GND |

---

*End of Guide — all 8 driver tests covered.*
