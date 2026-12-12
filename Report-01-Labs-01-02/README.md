# COE411L-01 Report 1

**Group: Rouda, Mariam, Joory — Fall 2026**  


## Overview

The report documents two laboratory activities completed with the STM32 NUCLEO-L476RG development board. The first laboratory introduces digital output, digital input, and serial communication. The second laboratory adds analog sensors, analog-to-digital conversion, and an interactive light-monitor demonstration. The sections below follow the same order as the reference group's report: introduction, description, circuit diagram, configuration evidence, key code, photographs, measurements, and observations.

The board is programmed through STM32CubeIDE. STM32CubeMX provides the peripheral and pin configuration, while the STM32 HAL functions provide a convenient interface for controlling the board and communicating with a computer. The photographs and serial-terminal captures included in this report are from our group's work. Each image is embedded directly in the README using a relative path to a file in the `images` folder.

Lab 1 uses components already present on the development board. The onboard LED provides a visible output, the user pushbutton provides an input, and the virtual COM port allows messages to appear in Tera Term. Lab 2 connects a joystick and a photoresistor module to the board using a breadboard and jumper wires. The ADC converts the sensors' analog voltages into numerical readings that can be displayed on the computer and used in the monitor logic.

The measured values in the Lab 2 table are the values supplied by our group, not idealized replacement values. Where an exact code file or screenshot was not supplied, the report identifies the missing evidence rather than presenting another group's implementation as our own.


**Lab 1.** We used STM32CubeIDE and the NUCLEO-L476RG board to control its onboard LED, read the onboard pushbutton, and transmit our names to a PC over USART2.

**Lab 2.** We connected a joystick and photoresistor to the NUCLEO board, read their analog signals using ADC1, and demonstrated an interactive light-monitor system with an LED and serial output.

### Repository Layout

```text
.
├── README.md                     <- this report
├── images/
│   ├── lab1/                     <- Lab 1 photographs and UART output
│   └── lab2/                     <- Lab 2 circuit, configurations, measurements and photos
├── Lab1/                         <- upload your actual Lab 1 STM32CubeIDE files
└── Lab2/                         <- upload your actual Lab 2 STM32CubeIDE files
```

> **Submission note:** This package contains the README and its real image files. Add your original STM32CubeIDE projects and the missing source-code sections before submitting; those files were not present in the materials used to prepare this report.

---

## Lab 1 — Introduction to the STM32 Nucleo-L476RG

This laboratory focuses on the transition from basic microcontroller output to input-driven behavior and then to communication with a host computer. Each experiment introduces a new peripheral or programming concept while using the same development board.

The NUCLEO-L476RG board contains an STM32L476RG microcontroller and the supporting circuitry needed for development. It has a user LED, a user pushbutton, an ST-LINK interface, and expansion headers. This makes it possible to complete the introductory experiments without adding external sensors or a separate programmer.

The program begins with the HAL initialization and system clock configuration. Peripheral initialization then sets up the pins and communication hardware used by the experiment. The application-specific instructions run inside the main loop, where the board repeatedly checks inputs or updates outputs.

The laboratory also introduces the distinction between a physical signal and its software representation. An LED is controlled by setting an output pin to a logic level. A button is read by sampling an input pin. A UART message is represented as bytes transmitted serially to the host computer.

For the report, the three experiments are described separately so that the configuration, code, and observed result of each activity can be understood without confusing the different stages of the laboratory.


### Introduction
The lab introduces the onboard LED, the user pushbutton, and USART communication using the STM32 Nucleo-L476RG board.

### Description

The first experiment concerns a digital output. The microcontroller drives the onboard LED using a GPIO output. A program can alternate between the high and low output states and insert a delay so that the LED's behavior is visible. The LED photograph below documents a state of the board; the original Experiment 1 source code was not supplied with the materials for this README, so the exact delay used by our group is not claimed here.

The second experiment introduces the onboard user button as an input. The program can read the button's logic state and use that result to determine the LED output. Our photograph shows the physical button being pressed. The exact condition used in our group's Experiment 2 program should be checked against the original project before the code section is finalized.

The third experiment uses USART2 to transmit a text message. Unlike the LED experiments, this experiment produces a result that is observed on the computer rather than only on the board. Our supplied `main.c` initializes USART2 and repeatedly sends the string `Mariam, Rouda, Joory` to Tera Term. The terminal screenshot shows the message repeated on separate lines.

The program uses the UART transmit function in blocking mode and waits one second between messages. The terminal must be connected to the correct virtual COM port and configured to use the same serial parameters as the microcontroller. In our supplied code, those parameters are 115200 baud, eight data bits, no parity, and one stop bit.

The three activities illustrate output control, input observation, and data transmission. Together they prepare the board and software environment for the sensor-based work in Lab 2.

**Experiment 1 — Blinking LED.** The onboard LED is switched on and off using GPIO and a delay.

**Experiment 2 — Pushbutton-controlled LED.** The onboard pushbutton is used to control the LED. Our photos show the board with the button released and pressed.

**Experiment 3 — USART2 transmission.** Our program sends `Mariam, Rouda, Joory` once per second over USART2. The Tera Term capture shows the repeated message.

### Circuit Diagram

Lab 1 does not require a separate breadboard circuit for the onboard LED, user button, or virtual COM port. These functions are connected through the Nucleo board itself. The diagram below summarizes the relevant signal paths and is not a photograph of an external wiring arrangement.

```text
                         NUCLEO-L476RG
                   +-------------------------+
  STM32 PA5 -------| onboard LD2 (green LED)|
  STM32 PC13 <------| onboard B1 (user button)|
  STM32 PA2 -------| USART2 TX -> ST-LINK VCP|---- USB ---- Host PC
  STM32 PA3 <------| USART2 RX <- ST-LINK VCP|---- USB ---- Tera Term
                   +-------------------------+
```

The onboard LED is connected to PA5. The onboard button is connected to PC13. USART2 uses PA2 and PA3 for its transmit and receive signals. The ST-LINK virtual COM interface bridges the board's serial connection to the USB-connected computer. These connections explain why no external UART adapter is needed for the serial demonstration.

The board photographs in the System Photo section document the actual hardware used by our group. The serial-terminal screenshot documents the communication result.

No external wiring was required for the Lab 1 onboard LED, pushbutton, or ST-LINK virtual COM port.

### CubeMX (.ioc file) screenshots showing all relevant configurations

The supplied Lab 1 source file provides the USART2 settings used for Experiment 3. The UART instance is `USART2`, and the handle is `huart2`. The generated initialization routine sets the baud rate, word length, parity, stop bits, operating direction, and oversampling. The GPIO initialization also prepares the onboard LED output and button pin.

The provided Lab 1 source initializes the LED pin as a push-pull output and configures the button pin for a falling-edge interrupt. The exact configuration used in the earlier button experiment may differ because that earlier `.ioc` file was not provided. We therefore do not substitute the Experiment 3 configuration screenshot for evidence of Experiment 2.

The Lab 1 CubeMX configuration screenshot is not among the verified images supplied for this report. Add an actual screenshot from our group's Lab 1 `.ioc` project here if the submission checklist requires it. The source-derived parameter table below records the settings that can be verified from the supplied `main.c`.

| Setting | Value in supplied Lab 1 source |
|---|---|
| Peripheral | USART2 |
| Baud rate | 115200 bits/s |
| Word length | 8 bits |
| Parity | None |
| Stop bits | 1 |
| Mode | Transmit and receive |
| Hardware flow control | None |
| Oversampling | 16 |
| LED output | `LD2_GPIO_Port`, `LD2_Pin` |
| Button pin | `B1_GPIO_Port`, `B1_Pin` |

The terminal must use matching communication settings to display the transmitted characters correctly. A mismatch between the UART configuration and the terminal configuration can produce unreadable output or prevent the expected message from appearing.

The provided Lab 1 source configures USART2 at 115200 baud, 8-bit word length, no parity, one stop bit, transmit/receive mode, and 16x oversampling. The Lab 1 CubeMX screenshot was not separately supplied for this README.

### Key Code Segments

The code sections below separate code that was actually supplied by our group from explanations of the intended behavior. Experiment 3 is grounded in the `main.c` pasted into this conversation. The source files for Experiments 1 and 2 were not included in the available materials; inserting a generic example would make the report appear to document code that we have not verified.

In STM32CubeIDE projects generated by CubeMX, application code is normally placed inside the `USER CODE BEGIN` and `USER CODE END` regions. This helps preserve custom logic when the peripheral configuration is regenerated. The peripheral initialization routines themselves are generated from the `.ioc` configuration.

The `while (1)` loop is the main execution loop. It continues running while the board is powered and the program is operating normally. The contents of that loop determine whether the current experiment blinks an LED, reacts to a button, or transmits a serial message.


#### Experiment 1 — Blinking the LED
**Source-code evidence to insert: our group’s actual Experiment 1 `main.c` (not supplied).** The board photograph below documents the LED-off state, but it does not establish the exact blink timing or source code.

#### Experiment 2 — Pushbutton-controlled LED
**Source-code evidence to insert: our group’s actual Experiment 2 `main.c` (not supplied).** The supplied photograph documents the button being pressed; the exact program logic is not available in the provided materials.

#### Source-derived GPIO initialization for the Lab 1 board

The supplied Experiment 3 `main.c` also initializes the board's LED and button pins. The following lines are from that source and document the pin modes in that version of the project:

```c
HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
GPIO_InitStruct.Pin = B1_Pin;
GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
GPIO_InitStruct.Pull = GPIO_NOPULL;
HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);
GPIO_InitStruct.Pin = LD2_Pin;
GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
GPIO_InitStruct.Pull = GPIO_NOPULL;
GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);
```

This excerpt is included as configuration evidence for the supplied Experiment 3 source. It is not presented as the original Experiment 2 button-control loop, which was not supplied.

#### Experiment 3 — Transmitting a message over USART2
This is the actual loop shared by our group:

```c
while (1)
{
    uint8_t Test[] = "Mariam, Rouda, Joory\r\n"; // Data to send
    HAL_UART_Transmit(&huart2, Test, sizeof(Test), 10); // Sending in normal mode
    HAL_Delay(1000);
}
```
The complete `main.c` shared by our group also contains the generated initialization routine for USART2. The following excerpt records its relevant settings exactly as provided:

```c
huart2.Instance = USART2;
huart2.Init.BaudRate = 115200;
huart2.Init.WordLength = UART_WORDLENGTH_8B;
huart2.Init.StopBits = UART_STOPBITS_1;
huart2.Init.Parity = UART_PARITY_NONE;
huart2.Init.Mode = UART_MODE_TX_RX;
huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
huart2.Init.OverSampling = UART_OVERSAMPLING_16;
```

`huart2` is the UART handle generated for USART2. The `HAL_UART_Transmit` call receives the address of this handle, the byte array to send, the number of bytes, and the timeout. The timeout argument in the supplied loop is `10`. The loop then calls `HAL_Delay(1000)` before sending the message again.

The `Test` array includes the message, the carriage-return and line-feed characters, and a terminating null byte. Since the original code uses `sizeof(Test)`, that null byte is included in the requested transmit length. It normally does not appear as a visible character in the terminal. If the intent is to transmit only the visible message and line ending, a length that excludes the null terminator would be used, but the excerpt above preserves the actual code provided by our group.

The repeated lines in our Tera Term capture match the message and the intended one-second repetition in this loop. The screenshot is the visual evidence; the code explains why the same text is sent repeatedly.

The `\r\n` characters start a new terminal line, and `HAL_Delay(1000)` pauses for one second between transmissions. The original code uses `sizeof(Test)`, which also counts the terminating null byte.

### System Photo

The photographs below are evidence of the physical Lab 1 board. They show the Nucleo board connected to USB and document the visible LED and button states captured during the experiments. Photographs demonstrate the physical setup and the moment shown; they do not, by themselves, prove the exact timing or conditional logic of the program.

The USB connection supplies power and provides the programming and virtual serial interface through ST-LINK. The onboard indicator LEDs should not be confused with the user-controlled green LD2: some LEDs on the board indicate power or ST-LINK activity rather than the application output.


#### Experiment 1 — LED blinking
[Board photo, LED off — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab1/exp1_led_off.jpg)

#### Experiment 2 — Pushbutton controlling the LED
[Board photo with button pressed — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab1/exp2_button_pressed.jpg)

### Screenshots

The Tera Term screenshot is the direct output evidence for Experiment 3. It shows the string from our group's actual program on consecutive lines. This is the expected type of observation for a repeated UART transmission, because each call sends the same message and the `\r\n` characters move the terminal cursor to the next line.

The COM port number is specific to the connected computer and may differ when the board is connected to another USB port or another computer. The relevant configuration is the matching UART baud rate and framing, not a fixed COM number across all computers.


#### Experiment 3 — USART2 output in Tera Term
[Our Tera Term output displaying Mariam, Rouda, Joory — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab1/exp3_uart_output.png)

---

## Lab 2 — Analog Sensors and an Interactive Light Monitor

Lab 2 extends the earlier GPIO and UART exercises by adding analog inputs. A digital GPIO input is read as a logic state, while an analog input represents a voltage that may take many values within the permitted range. The STM32 ADC converts that voltage into a numerical result that the application can process.

Our group connected a two-axis joystick and a photoresistor module to the NUCLEO-L476RG board. The joystick provides two analog outputs associated with its X and Y axes and a switch output that can be used as a digital input. The photoresistor module provides a signal that changes with illumination. The board reads the analog signals and sends the values to the computer through USART2.

The first checkpoint characterizes the sensors by observing the joystick at its center and at its measured extremes and by comparing the photoresistor under different lighting conditions. The later monitor activity uses the measured light value, a threshold, and a state variable. The photographs show the connected system and LED states; the serial screenshot shows the fields that our group's program actually printed.

A 12-bit ADC has 4096 possible output codes, numbered 0 through 4095. The numerical output depends on the sensor voltage and the ADC reference voltage. Therefore, the expected 0, 2047, and 4095 values in the worksheet represent ideal reference points, not a guarantee that a real sensor will reach those exact codes.

Our measured data should be interpreted according to the actual wiring and module behavior. In particular, our light-sensor measurement was higher when the sensor was covered than when it was illuminated with a phone flashlight. The sensor-direction statement below reflects this observed result.


### Introduction
We used ADC1 to read a two-axis joystick and a photoresistor. We observed their readings over USART2 and used the board's LED for the light-monitor demonstration.

### Description

Our connected hardware has three main analog signals: joystick X, joystick Y, and the photoresistor analog output. The first two vary as the joystick is moved, while the third varies with illumination. The joystick module also has a push-switch, which is separate from its analog outputs. The monitor can use the switch to change its armed or disarmed state.

For Checkpoint 1, the program reports `X`, `Y`, and `LIGHT` as numerical values in Tera Term. The group recorded a centered X value of 1994 and a centered Y value of 2992. The different center values show why real measurements are needed before interpreting a joystick position: the measured neutral value is not necessarily the ideal midpoint on every axis.

For the light-monitor stage, the UART output reports `LIGHT`, `THRESHOLD`, and `STATE`. The light value represents the sensor reading. The threshold is the comparison level selected by the monitor logic. The state field indicates whether the monitor is armed or disarmed. In the supplied screenshot, the state is 1 and the displayed light value is much greater than the displayed threshold.

The required submission description also mentions an `ALARM` field. Our available terminal screenshot does not show that field. The README therefore describes the three visible fields accurately and flags the fourth as missing evidence instead of altering the screenshot or claiming that it is present.

The physical demonstration photographs include an illuminated and an unilluminated LED. The photographs are embedded in the system-photo section below and are distinct from the UART output screenshots, which document numerical readings rather than the physical light output.

The joystick X and Y outputs and the photoresistor output were measured with a 12-bit ADC. The joystick switch and onboard LED were used in the interactive-monitor setup. The supplied UART screenshot reports `LIGHT`, `THRESHOLD`, and `STATE`; it does not visibly show an `ALARM` field.

### Circuit Diagram

The Cirkit Designer diagram supplied by our group shows the Nucleo board, breadboard, joystick module, and photoresistor module. The breadboard distributes power and ground and provides a convenient place to join the sensor wires. The circuit must share a common ground so that the sensor voltages are measured against the same reference as the microcontroller.

The diagram labels the analog joystick outputs and the photoresistor analog output. The joystick X output connects to PA0, and its Y output connects to PA1. The photoresistor analog signal connects to PA4. The joystick switch is shown connected to PB6. The sensors are supplied from 3.3 V rather than from the 5 V rail.

| Signal or supply | Nucleo connection | Purpose |
|---|---|---|
| Joystick VRx | PA0 / ADC1_IN5 | Read joystick X voltage |
| Joystick VRy | PA1 / ADC1_IN6 | Read joystick Y voltage |
| Joystick SW | PB6 | Read joystick push-switch |
| Photoresistor analog output | PA4 / ADC1_IN9 | Read light-sensor voltage |
| Module VCC | 3.3 V | Power both sensor modules |
| Module GND | GND | Common reference for the signals |
| Onboard LD2 | PA5 | Visible monitor output |
| UART2 TX / RX | PA2 / PA3 | Serial output through ST-LINK |

The drawing is an overview of the intended connections. The photographs in the System Photo section show our actual connected hardware. Both are included because the drawing makes pin assignments readable, while the photograph documents the physical implementation.

The supplied Cirkit Designer diagram connects joystick X to PA0, joystick Y to PA1, the joystick switch to PB6, and the photoresistor analog output to PA4. The sensors use 3.3 V and share ground with the board.

[Our Cirkit Designer diagram — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/circuit_diagram.png)

### CubeMX (.ioc file) screenshots showing all relevant configurations

The three screenshots in this section are from our group's STM32CubeMX project. They document the ADC1 configuration, GPIO configuration, and USART2 configuration requested for Lab 2. The pinout view shows the microcontroller pins used by the sensors and serial interface.

The ADC1 screenshot shows 12-bit resolution and single-conversion settings. The GPIO screenshot shows the relevant mapped pins in the project. The USART2 screenshot shows the serial communication parameters, including 115200 baud. These settings explain how the board acquires sensor readings and sends them to the host computer.

A screenshot is evidence of the configuration visible in that particular view. It does not replace the generated `.ioc` file, which should be included with the actual STM32CubeIDE project when the repository is assembled.



#### Reading the ADC configuration screenshot

The ADC screenshot identifies the resolution and conversion mode selected in CubeMX. A 12-bit resolution setting means that the raw conversion result can represent 4096 distinct codes. The selected conversion mode determines whether conversions run automatically or must be started by software. The screenshot supplied by our group shows the configuration view, while the terminal capture demonstrates that the application produced readings from the connected sensors.

The three analog inputs must be sampled separately or through an appropriately configured scan sequence. The exact channel-selection and conversion sequence used in our group's program should be documented from the original `main.c` when that file is added to the repository. The pinout and the terminal output are not sufficient to reconstruct the full function reliably.

#### Reading the GPIO configuration screenshot

The GPIO configuration relates the board pins to their intended digital functions. The onboard LED uses a GPIO output. The joystick switch uses a digital input. These roles are different from the analog sensor pins, which must be configured for ADC use rather than treated as ordinary digital inputs.

The supplied GPIO screenshot is included below. Its visible settings should be compared with the actual `.ioc` file when finalizing the repository, especially for the switch input and its pull configuration. An input that is left floating when the switch is open can produce unpredictable logic readings, so the actual switch wiring and pull configuration matter.

#### Reading the USART2 configuration screenshot

USART2 provides the text output used in both laboratory activities. Its baud rate and framing settings must match the terminal settings on the host computer. The screenshot shows the configuration used in the Lab 2 project, while the terminal captures show the formatted values being received.

The printed labels help distinguish the data fields. In Part C, the labels identify the joystick axes and the light sensor. In Part D, they identify the light reading, threshold, and monitor state. These labels make it possible to interpret a sequence of numeric values without confusing one sensor with another.

#### GPIO configuration
[Our GPIO configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/cubemx_gpio.png)

#### ADC1 channels and parameters
ADC1 is configured for 12-bit resolution and single conversion; the pinout shows PA0, PA1 and PA4 as ADC inputs.

[Our ADC1 configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/cubemx_adc1.png)

#### USART2 configuration
USART2 is configured for 115200 baud, 8 data bits, no parity and one stop bit.

[Our USART2 configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/cubemx_usart2.png)

### Key Code Segments

The laboratory combines analog sampling, state management, digital output, and serial reporting. The code must read the ADC inputs, determine the threshold and current monitor state, update the LED as required, and format a message for the terminal. The actual implementation details should be taken from our group's `main.c` rather than inferred from the appearance of the terminal alone.

The Part C screenshot establishes that the program successfully displayed X, Y, and LIGHT values. The Part D screenshot establishes that the program displayed LIGHT, THRESHOLD, and STATE. Neither screenshot shows the complete ADC helper function or the exact debounce and hysteresis implementation. The sections below distinguish the demonstrated behavior from source code that still needs to be inserted from the project.


#### Part C — Reading multiple ADC channels
The captured serial output displays X, Y and LIGHT readings. **Add the group’s actual Part C source code here before submission.** The UART screenshot documents the measured ADC readings.

[Our Part C UART output — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/uart_adc.png)

#### Part D — Interactive monitor
The supplied output displays the light reading, threshold, and armed state. **Add the group’s actual Part D source code here before submission.** The UART screenshot documents the measured values and armed state.

[Our monitor UART output — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/uart_monitor.png)

#### Refinement 1 — Debouncing
Debouncing prevents one physical switch press from registering as multiple toggles due to contact bounce. Include the actual debounce implementation if completed; no original refinement code was supplied here.

#### Refinement 2 — Hysteresis
Hysteresis uses different turn-on and turn-off boundaries to prevent an LED from flickering when a noisy light reading is near the threshold. Include the actual hysteresis implementation if completed; no original refinement code was supplied here.

### Checkpoint 1 — Characterizing the inputs

Checkpoint 1 compares expected reference readings with the values observed during our measurements. A 12-bit ADC has a nominal output range from 0 to 4095. The midpoint is approximately 2047 or 2048. Real modules may have offset, limited mechanical travel, supply variation, or different output-divider behavior, so a measured endpoint may differ from the ideal ADC endpoint.

We recorded the joystick readings at the center and at the minimum and maximum positions reached during the test. We then compared the photoresistor output when covered with its output under a phone flashlight. These two lighting conditions establish the direction of the sensor's response in our actual circuit.

The measured-value column below is copied from our group's submitted measurement table. It has not been replaced with the other group's data or with values estimated from the screenshots.


| Condition | Expected observation | Measured value |
|---|---:|---:|
| Joystick centered - X | 2047 | 1994 |
| Joystick minimum X | 0 | 972 |
| Joystick maximum X | 4095 | 3025 |
| Joystick centered - Y | 2047 | 2992 |
| Joystick minimum Y | 0 | 1984 |
| Joystick maximum Y | 4095 | 4025 |
| Photoresistor covered | 4095 | 3970 |
| Photoresistor with phone flashlight | 0 | 2779 |

[Our Checkpoint 1 measurement table — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/checkpoint1_table.png)

#### Sensor-direction statement

The two photoresistor measurements must be compared directly. When covered, the reading was 3970. Under the phone flashlight, the reading was 2779. Because 2779 is lower than 3970, increased illumination corresponded to a lower ADC reading in this setup.

This direction matters for the alarm comparison. A condition intended to detect darkness should use the direction established by the actual sensor circuit, not assume that every light-sensor module produces a higher value in brighter conditions. The required comparison also depends on whether the system is armed and on how the threshold is defined in the program.

In our measurements, the photoresistor ADC value **decreased as illumination increased**: the covered reading was 3970 and the flashlight reading was 2779.

#### Observations

The centered X value was 1994, which is close to the ideal midpoint of 2047. The measured X minimum was 972 and the maximum was 3025, giving a span of 2053 counts. The fact that the endpoints did not reach 0 and 4095 means that a threshold mapping based on the full ADC range may not use the entire intended threshold range unless the implementation accounts for the observed endpoints.

The centered Y value was 2992, the measured minimum was 1984, and the maximum was 4025. This axis therefore had a different neutral point and range from the X axis. These are observations of the reported data; they do not, by themselves, establish the cause of the difference. Possible explanations would need to be checked against the actual wiring, sensor module, and ADC configuration.

The covered light reading of 3970 was near the upper end of the ADC range. The flashlight reading of 2779 was lower. The direction of change is clear from the measurements, although the precise reading in normal room lighting can vary with sensor placement, ambient illumination, and the position of the flashlight.

The Part C UART screenshot shows repeated readings near X = 1994 and Y = 2992 while the light reading changes over time. The Part D screenshot shows repeated LIGHT readings near 3130–3147, a threshold near 470, and STATE = 1. These screenshots provide evidence of live data being sent to the computer.

The joystick X reading was 1994 at the center, 972 at the measured minimum, and 3025 at the measured maximum. The Y reading was 2992 at the center, 1984 at the measured minimum, and 4025 at the measured maximum. The observed endpoints differ from the ideal 0–4095 ADC range.

### Screenshots

The first terminal capture documents the analog-input checkpoint. It shows X and Y readings together with LIGHT. The joystick values remain approximately constant over several lines, while the light value changes, showing that the program is reporting multiple inputs rather than a fixed string.

The second capture documents the interactive monitor's serial display. It shows the LIGHT, THRESHOLD, and STATE labels and their values. The `ALARM` label required by the submission checklist is not visible in the provided capture. If the actual program prints that field, a new screenshot should be taken from the running system; it should not be added to the report as though it were already visible.


#### Checkpoint 1 — joystick and light readings
[Our serial output with X, Y and LIGHT — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/uart_adc.png)

#### Part D — the monitor running
The captured display shows LIGHT approximately 3121–3147, THRESHOLD approximately 469–473, and STATE = 1. **ALARM is not visible in this screenshot**; a screenshot containing all four required labels should be added if available.

[Our monitor UART screenshot — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/uart_monitor.png)

### System Photo

The system photographs show the Nucleo board connected by USB, the breadboard, the joystick, the photoresistor module, and jumper wires. These photographs are useful evidence that the sensor modules were connected to the physical development board rather than only represented in a software diagram.

The LED-on and LED-off photographs document two visible output states. Because a still image captures only one moment, it does not show the timing of the state transition or independently prove the precise threshold comparison. The UART screenshot and the source code are complementary evidence for those details.

[Our connected joystick, photoresistor, breadboard and Nucleo board — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/working_system.jpg)

| LED on demonstration | LED off demonstration |
|---|---|
| [Our LED-on setup photo — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/led_on.jpg) | [Our LED-off setup photo — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report-1-group-11/blob/main/images/lab2/led_off.jpg) |

### How debouncing and hysteresis improve reliability

A mechanical push-switch does not always produce one perfectly clean electrical transition. The contacts may open and close briefly while settling. If a program treats every detected transition as a new press, a single physical press can change the armed state more than once. Debouncing is intended to prevent those unintended repeated state changes.

One common approach is to accept a press only after an appropriate interval has elapsed since the last accepted press. Another useful technique is to recognize a new press edge rather than repeatedly toggling while the button remains held down. The actual timing constant and logic used by our group must be confirmed from our Lab 2 source file before a specific implementation is claimed in this report.

The analog light reading can also fluctuate slightly even when the illumination is approximately steady. If the alarm changes state at one exact threshold, readings that alternate just above and below that value can make the LED flicker. Hysteresis uses different turn-on and turn-off conditions so that small changes near the threshold do not repeatedly reverse the output.

For example, a conceptual hysteresis band has an upper boundary and a lower boundary. Once the alarm has turned on, the signal must cross the lower boundary before it turns off; once it has turned off, the signal must cross the upper boundary before it turns on. This example explains the refinement concept and is not a claim about the exact boundaries in our group's program.

The important distinction is that debouncing addresses repeated digital switch events, while hysteresis addresses repeated output changes caused by analog fluctuations. Both are relevant to an interactive monitor that uses a switch to control its state and a continuously varying sensor value to control an LED.

Debouncing helps a single press of the joystick switch change the armed state only once, instead of allowing mechanical contact bounce to cause repeated changes. Hysteresis reduces repeated alarm switching when the light reading fluctuates close to the threshold. These are explanations of the intended refinements, not verification of source code that was not provided.


---
Portfolio copy of the original group documentation. Student IDs and grading headers removed. Evidence links point to the original private classroom repository; access is required. Original report limitations remain applicable.
