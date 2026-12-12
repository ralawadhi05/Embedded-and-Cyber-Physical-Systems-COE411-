# COE411 Embedded Systems Labs 3 and 4

**American University of Sharjah · Fall 2026 · STM32 NUCLEO-L476RG**

This repository documents two embedded systems exercises using the STM32 Nucleo board. Lab 3 connects a matrix keypad and an I²C character LCD to make an access code interface. Lab 4 uses timer PWM channels, an RGB LED, a passive buzzer, and a push button to make a light and music sequence. The diagrams, configuration screenshots, and physical system photos are included below and stored in `images/` so that they display directly on GitHub.

## Contents

- [Overview](#overview)
- [Repository layout](#repository-layout)
- [Equipment and software](#equipment-and-software)
- [Lab 3: keypad and I²C LCD](#lab-3-keypad-and-ic-lcd)
- [Lab 3 configuration and operation](#lab-3-configuration-and-operation)
- [Lab 3 evidence](#lab-3-evidence)
- [Lab 4: timers and PWM](#lab-4-timers-and-pwm)
- [Lab 4 configuration and operation](#lab-4-configuration-and-operation)
- [Lab 4 evidence](#lab-4-evidence)
- [Build and demonstration](#build-and-demonstration)
- [Troubleshooting](#troubleshooting)
- [Function reference](#function-reference)
- [Submission checklist](#submission-checklist)
- [Handout notes](#handout-notes)

## Overview

| Exercise | Input | Output | Main peripheral concepts |
| --- | --- | --- | --- |
| Lab 3 | 4 × 4 keypad | 16 × 2 I²C LCD | GPIO row scanning, I²C, code comparison |
| Lab 4 | External push button | RGB LED and passive buzzer | GPIO input, TIM1/TIM3 PWM, duty cycle and frequency |

The two exercises share the same NUCLEO-L476RG development board.
They represent separate hardware setups.
Follow the corresponding circuit diagram when switching between exercises.

## Repository layout

```text
COE411_Labs_3_4/
├── README.md
└── images/
    ├── lab3/
    │   ├── circuit-diagram.png
    │   ├── gpio-configuration.png
    │   ├── i2c-gpio-configuration.png
    │   ├── i2c-parameters.png
    │   └── working-system.jpeg
    └── lab4/
        ├── circuit-diagram.png
        ├── gpio-configuration.png
        ├── tim1-configuration.png
        ├── tim3-configuration.png
        └── working-system.jpeg
```

When the source projects are available, add them in clearly named directories such as `lab3/` and `lab4/`.
Keep each `.ioc` file with its own generated project.
Commit the actual source and project configuration alongside this README.

## Equipment and software

- STM32 NUCLEO-L476RG development board.
- USB cable for board power and programming.
- Breadboard and jumper wires.
- STM32CubeIDE with the integrated STM32CubeMX pinout editor.
- Lab 3: 4 × 4 matrix keypad and 16 × 2 I²C LCD module.
- Lab 4: common-cathode RGB LED module, passive buzzer, and external button.
- Cirkit Designer for the circuit drawings.
- Lab 3 library files from iLearn: `lcd_i2c.c`, `lcd_i2c.h`, `keypad.c`, and `keypad.h`.

Check the voltage and current requirements of the physical modules before connecting them.
The diagrams document the supplied setups; module pin labels can vary between manufacturers.

# Lab 3: keypad and I²C LCD

## Purpose

Lab 3 combines keypad input with LCD feedback in an access code interface.
The user enters four digits on the keypad.
The LCD shows a mask character for every accepted digit.
The program compares the completed entry with a stored code.
It then displays either `ACCESS GRANTED` or `ACCESS DENIED`.
Pressing `#` clears the current attempt and returns to the prompt.

The handout labels the document “Lab #2” internally; the materials were supplied for the Lab 3 submission.
The README uses **Lab 3** to match the submission context.

## Hardware connections

### LCD interface

| LCD connection | NUCLEO-L476RG connection | Function |
| --- | --- | --- |
| GND | GND | Shared ground |
| VCC | 5V | LCD module supply per handout |
| SDA | PB9 / I2C1_SDA | Serial data |
| SCL | PB8 / I2C1_SCL | Serial clock |

The LCD backpack converts I²C messages into the parallel control signals required by its character display.
Only the data and clock lines are needed from the microcontroller for communication.
The handout lists `0x27` as a common 7-bit LCD address and `0x3F` as another possibility.
Confirm the address on the actual module if the display remains blank.

### Matrix keypad interface

| Keypad connection | NUCLEO-L476RG | STM32CubeMX mode |
| --- | --- | --- |
| Row 1 | PC0 | GPIO output |
| Row 2 | PC1 | GPIO output |
| Row 3 | PC2 | GPIO output |
| Row 4 | PC3 | GPIO output |
| Column 1 | PC4 | GPIO input, pull-down |
| Column 2 | PC5 | GPIO input, pull-down |
| Column 3 | PC6 | GPIO input, pull-down |
| Column 4 | PC7 | GPIO input, pull-down |

The scan routine drives a row and reads the columns to identify a pressed key.
The handout includes a short debounce delay to avoid counting one press multiple times.
Check the physical keypad's ribbon order against its pinout before wiring.

## Circuit diagram

[Lab 3 Cirkit Designer drawing showing the Nucleo, keypad, and I2C LCD — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab3/circuit-diagram.png)

*Figure 1. Complete Lab 3 keypad and LCD wiring diagram.*

## Lab 3 configuration and operation

### Configure I²C in STM32CubeIDE

1. Create or open a project for `NUCLEO-L476RG`.
2. Open the project `.ioc` file in STM32CubeIDE.
3. Enable `I2C1` in I²C mode.
4. Assign `PB8` to `I2C1_SCL`.
5. Assign `PB9` to `I2C1_SDA`.
6. Use the handout's standard-mode, 100 kHz bus setting.
7. Review the GPIO pull-up settings for the two I²C pins.
8. Under **Project Manager → Code Generator**, enable separate `.c/.h` peripheral initialization files if following the handout's project structure.
9. Save the `.ioc` file and generate code.

I²C is a two-wire bus.
The controller starts a transfer and provides the clock.
The LCD backpack responds at its configured address.
If the LCD does not respond, verify power, ground, SDA/SCL order, and address.

### Add the LCD driver

1. Copy `lcd_i2c.c` into `Core/Src`.
2. Copy `lcd_i2c.h` into `Core/Inc`.
3. Include `lcd_i2c.h` from `main.c`.
4. Initialize the display after the generated peripheral initialization.
5. Use `LCD_Clear()`, `LCD_SetCursor()`, and `LCD_Print()` to present status text.

The handout first tests the LCD with `Hello AUS!` and `COE411 Lab`.
This is an isolated display check before combining the keypad and LCD.

### Configure the keypad

1. Set `PC0` through `PC3` to GPIO outputs.
2. Set `PC4` through `PC7` to GPIO inputs with pull-down.
3. Copy `keypad.c` into `Core/Src`.
4. Copy `keypad.h` into `Core/Inc`.
5. Include `keypad.h` from `main.c`.
6. Call `Keypad_Init()` after GPIO initialization.
7. Poll `Keypad_Scan()` inside the main loop.

The handout's keypad test prints detected keys through `HAL_UART_Transmit()`.
The terminal echo helps verify row and column mapping before running the complete interface.

### Access code logic

The detailed Part C instructions specify a four-character code.
The storage array `attempt` has five bytes: four characters and the terminating `\0`.
Only digits are accepted as code characters.
The `#` key handles a reset before code completion.

```c
char attempt[5] = {0};
uint8_t index = 0;

/* Read one key from Keypad_Scan() inside the application loop. */
if (key == '#') {
    /* Clear the entered code and the LCD mask. */
    memset(attempt, 0, sizeof(attempt));
    index = 0;
    /* Display CLEARED for three seconds, then ACCESS CODE:. */
} else if (key >= '0' && key <= '9' && index < 4) {
    attempt[index++] = key;
    attempt[index] = '\0';
    /* Print one '*' at the next position of the second LCD row. */
    if (index == 4) {
        /* Compare attempt with correct_code using strcmp(). */
        /* Show the corresponding result and reset for the next entry. */
    }
}
```

This is an outline of the specified behavior, not a complete `main.c`.
The actual implementation must include the required headers, drivers, timer delays, LCD positions, and board initialization.
The stored code value should come from the actual project; the handout uses `1234` only as an example.

### User-visible behavior

| Action | LCD behavior |
| --- | --- |
| Board starts or an attempt finishes | First row shows `ACCESS CODE:` |
| A valid digit is entered | Second row gains one `*` |
| Four digits match the configured code | LCD shows `ACCESS GRANTED` |
| Four digits do not match | LCD shows `ACCESS DENIED` |
| `#` is pressed during entry | LCD shows `CLEARED` for three seconds, then resets |

The handout requests a flashing result message.
The driver cheat sheet calls the helper `LCD_FlashMessage()`.
After feedback, the input buffer and index must be reset so the next attempt begins cleanly.

## Lab 3 evidence

### GPIO settings

[Lab 3 STM32CubeMX keypad GPIO configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab3/gpio-configuration.png)

*Figure 2. Lab 3 GPIO setup for keypad rows and columns.*

### I²C pin configuration

[Lab 3 STM32CubeMX I2C GPIO configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab3/i2c-gpio-configuration.png)

*Figure 3. I²C pins used for the LCD connection.*

### I²C parameters

[Lab 3 STM32CubeMX I2C parameters — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab3/i2c-parameters.png)

*Figure 4. I2C1 peripheral settings in STM32CubeMX.*

### Physical assembly

[Lab 3 physical Nucleo board connected to keypad and LCD — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab3/working-system.jpeg)

*Figure 5. Lab 3 physical board, keypad, and display. 
# Lab 4: timers and PWM

## Purpose

Lab 4 explores hardware timers and pulse width modulation.
TIM1 provides three independent PWM outputs for the RGB LED.
TIM3 provides a PWM output for the passive buzzer.
An external button begins the combined light and sound sequence.

The full sequence waits for the button.
It shows red, green, and blue individually.
The light turns off before the buzzer melody begins.
The melody lasts about five seconds according to the demonstration specification.

## Hardware connections

### RGB LED

| RGB module connection | NUCLEO-L476RG | Timer channel | Purpose |
| --- | --- | --- | --- |
| R | PA8 | TIM1_CH1 | Red brightness |
| G | PA9 | TIM1_CH2 | Green brightness |
| B | PA10 | TIM1_CH3 | Blue brightness |
| Cathode | GND | — | Common ground |

The handout specifies a common-cathode LED.
Check whether the actual module contains current-limiting resistors.
For a bare LED, use suitable resistors on the color channels.

### Passive buzzer

| Buzzer connection | NUCLEO-L476RG | Purpose |
| --- | --- | --- |
| Signal / S | PA6 / TIM3_CH1 | PWM tone output |
| Negative / − | GND | Shared ground |

The buzzer must be passive for the frequency-controlled tone exercise.
An active buzzer may produce a fixed sound instead of following the PWM pitch.

### External button

| Button connection | NUCLEO-L476RG | Purpose |
| --- | --- | --- |
| One side | PB0 | GPIO input with internal pull-up |
| Other side | GND | Low level when pressed |

The button is active low.
With the pull-up enabled, an unpressed button reads high.
A press connects PB0 to ground and reads `GPIO_PIN_RESET`.

## Circuit diagram

[Lab 4 circuit drawing showing Nucleo RGB LED passive buzzer and button — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab4/circuit-diagram.png)

*Figure 6. Complete Lab 4 PWM light and sound hardware drawing.*

## Lab 4 configuration and operation

### Timer clock and PWM period

The handout uses an 80 MHz system clock and a prescaler value of 79.
Assuming an 80 MHz timer input clock, the timer counter then runs at 1 MHz:

```text
timer count rate = 80,000,000 / (79 + 1) = 1,000,000 counts/s
PWM frequency    = timer count rate / (ARR + 1)
for ARR = 999: PWM frequency = 1,000,000 / 1,000 = 1,000 Hz
```

The timer input clock depends on the configured clock tree.
Verify the timer clock in the actual `.ioc` configuration if the clock tree differs.

ARR controls how long each PWM cycle lasts.
The compare register controls how long the output remains active in that cycle.
The ratio between compare value and period sets the duty cycle.
Increasing an LED channel's duty cycle increases its perceived brightness.
Changing the buzzer PWM frequency changes its pitch.

### Configure TIM1 for the RGB LED

1. Open the Lab 4 project's `.ioc` file.
2. Configure `PA8` as `TIM1_CH1` with PWM generation.
3. Configure `PA9` as `TIM1_CH2` with PWM generation.
4. Configure `PA10` as `TIM1_CH3` with PWM generation.
5. Set the timer prescaler to `79` as specified in the handout.
6. Set the period to `999` for the 1 kHz example.
7. Generate the project code.
8. Start all three channels with `HAL_TIM_PWM_Start()` before changing their duty cycles.

| Color | STM32 signal | HAL channel |
| --- | --- | --- |
| Red | PA8 | `TIM_CHANNEL_1` |
| Green | PA9 | `TIM_CHANNEL_2` |
| Blue | PA10 | `TIM_CHANNEL_3` |

### Set the RGB brightness



```c
/* Illustration for 0–255 channel values, following the sample formula. */
void SetColor(uint8_t red, uint8_t green, uint8_t blue)
{
    uint32_t arr = __HAL_TIM_GET_AUTORELOAD(&htim1);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, (red   * arr) / 255);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, (green * arr) / 255);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, (blue  * arr) / 255);
}
```

To use true percentage inputs from 0 to 100, change the divisor to `100` and bound all inputs to that range.
Use `SetColor(0, 0, 0)` to switch off all three channels before the music starts.

### Configure TIM3 for the passive buzzer

1. Enable `TIM3_CH1` PWM generation on `PA6`.
2. Set prescaler `79` for the 1 MHz counter example.
3. Set the starting period to `999` for a 1 kHz test tone.
4. Generate code and start `TIM3_CH1` with `HAL_TIM_PWM_Start()`.
5. Change ARR to select each musical note frequency.
6. Change the compare value to produce a pulse, such as 25% duty cycle.
7. Set compare to zero between notes to silence the output.

The handout's tone helper follows this pattern:

```c
void play_tone(uint32_t freq, uint32_t duration_ms)
{
    uint32_t timer_clk = 1000000;
    uint32_t period = timer_clk / freq;
    __HAL_TIM_SET_AUTORELOAD(&htim3, period - 1);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, period / 4);
    HAL_Delay(duration_ms);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    HAL_Delay(30);
}
```

Call this helper only with a nonzero frequency.
Each note duration and 30 ms gap contributes to the complete melody length.
The handout's first tone test uses 440 Hz, 523 Hz, and 659 Hz.
The final piece can use a different melody chosen for the project.

### Button-controlled application flow

1. Initialize GPIO and both timer peripherals.
2. Start TIM1 channels 1–3 and TIM3 channel 1.
3. Set the LED channels and buzzer compare values to zero.
4. Wait until the external PB0 button reads low.
5. Show only the red channel for the chosen demonstration interval.
6. Show only the green channel for the same interval.
7. Show only the blue channel for the same interval.
8. Turn off the LED.
9. Play a melody lasting approximately five seconds.
10. Return to the waiting state.

For the final demonstration, the Lab 4 handout says **one second for each color**.
One implementation step says `500 ms`; choose the one-second demonstration requirement when checking the final behavior.
The program should avoid retriggering continuously while the button remains held; wait for release or debounce the next activation.

### Expected behavior

| System state | RGB LED | Passive buzzer |
| --- | --- | --- |
| Waiting for button | Off | Silent |
| Red phase | Red only | Silent |
| Green phase | Green only | Silent |
| Blue phase | Blue only | Silent |
| Melody phase | Off | Plays approximately five seconds |
| Return to idle | Off | Silent |

## Lab 4 evidence

### GPIO and pin selection

[Lab 4 STM32CubeMX GPIO and pinout configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab4/gpio-configuration.png)

*Figure 7. Lab 4 GPIO and peripheral pin selection.*

### TIM1 PWM configuration

[Lab 4 STM32CubeMX TIM1 PWM settings — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab4/tim1-configuration.png)

*Figure 8. TIM1 setup for the three RGB LED PWM channels.*

### TIM3 PWM configuration

[Lab 4 STM32CubeMX TIM3 PWM settings — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab4/tim3-configuration.png)

*Figure 9. TIM3 setup for the passive buzzer PWM channel.*

### Physical assembly

[Lab 4 physical STM32 setup with RGB LED buzzer and push button — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-2-group-8/blob/master/images/lab4/working-system.jpeg)

*Figure 10. Lab 4 assembled board, RGB module, buzzer, and button.*


## Function reference

### Lab 3 functions

| Function | Use in this exercise |
| --- | --- |
| `LCD_Init()` | Prepare the I²C LCD driver and display. |
| `LCD_Clear()` | Remove the previous prompt, mask, or result. |
| `LCD_SetCursor()` | Choose the row and column for LCD text. |
| `LCD_Print()` | Display the prompt, result, or masked input. |
| `Keypad_Init()` | Initialize keypad scanning. |
| `Keypad_Scan()` | Read the current keypad event. |
| `HAL_UART_Transmit()` | Send pressed keys to the terminal in the test stage. |
| `strcmp()` | Compare entered and configured codes. |
| `HAL_Delay()` | Time debounce and visible feedback. |

### Lab 4 functions and macros

| Function or macro | Use in this exercise |
| --- | --- |
| `HAL_TIM_PWM_Start()` | Enable each timer PWM output. |
| `HAL_TIM_PWM_Stop()` | Optionally stop PWM output. |
| `__HAL_TIM_SET_AUTORELOAD()` | Change the buzzer timer period and pitch. |
| `__HAL_TIM_SET_COMPARE()` | Set LED brightness or buzzer output duty. |
| `__HAL_TIM_GET_AUTORELOAD()` | Read the LED timer period for intensity scaling. |
| `HAL_GPIO_ReadPin()` | Detect the active-low PB0 button. |
| `HAL_Delay()` | Control color and musical note durations. |




---
Portfolio copy of the original group documentation. Student IDs and grading headers removed. Evidence links point to the original private classroom repository; access is required. Original report limitations remain applicable.
