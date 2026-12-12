# coe411l-02-fall-2026-s2-report3-group-8

Fall 2026 | STM32 NUCLEO-L476RG | GitHub documentation for Lab 5 Interrupts, Lab 6 FreeRTOS, and Lab 7 Task Synchronization.  

This README documents `Lab5`, `Lab 6` (Experiment 1), `lab6b` (Experiment 2), and Lab 7 task synchronization (binary semaphore and servo mutex experiments).

The Lab 7 section includes UART results, STM32CubeMX configurations, and hardware photographs.

## Repository structure

```text
Lab5/                 Lab 5: external and ADC interrupts
Lab 6/                Lab 6 Experiment 1: FreeRTOS tasks and number queue
lab6b/                Lab 6 Experiment 2: button press counter
Lab7/                 Lab 7 Experiment 1: Binary semaphore synchronization
lab7b/                Lab 7 Experiment 2: Servo control using a mutex
images/               README evidence photographs and screenshots
```

The `images/` folder contains screenshots and hardware photographs for the documented experiments.

## Lab 5 — Interrupts: Treasure Chest Dual-Interrupt Alarm

### Aim
The treasure chest alarm detects movement using a ball/tilt switch and a loud sound using a microphone sensor. The combined event logic is intended to recognize both sensor events before reporting the alarm.

### Learning objectives
- Configure a GPIO external interrupt (EXTI).
- Configure an ADC Analog Watchdog interrupt.
- Communicate from interrupt callbacks to the main loop using event flags.
- Handle multiple interrupt sources and consider debounce/cooldown.

### Hardware
STM32 NUCLEO-L476RG, ball switch, microphone sound sensor, active buzzer, jumper wires and USB connection.

### Circuit connections
| Device | Signal | STM32 |
|---|---|---|
| Ball switch | S | PA0 / EXTI0 |
| Ball switch | center / negative | 3V3 / GND |
| Microphone | AO | PA1 / ADC1 IN6 |
| Microphone | VCC / GND | 3.3 V / GND |
| Buzzer | S / negative | PB4 / GND |

The microphone digital DO signal is not used for the ADC Analog Watchdog experiment. The analog output is connected to the ADC input.

### Lab 5 Cirkit Designer wiring diagram

[Lab 5 Cirkit Designer wiring diagram — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab5-circuit.png)

*Lab 5 Cirkit Designer wiring diagram.*

### Lab 5 ADC1 Analog Watchdog configuration

[Lab 5 ADC1 Analog Watchdog configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab5-adc.png)

*Lab 5 ADC1 Analog Watchdog configuration.*

### Lab 5 NVIC interrupt configuration

[Lab 5 NVIC interrupt configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab5-nvic.png)

*Lab 5 NVIC interrupt configuration.*

### Lab 5 observed UART terminal output

[Lab 5 observed UART terminal output — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab5-uart.png)

*Lab 5 observed UART terminal output.*

### Lab 5 assembled hardware

[Lab 5 assembled hardware — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab5-hardware.jpeg)

*Lab 5 assembled hardware.*

### Part A — External interrupt using ball switch

PA0 is configured for falling-edge EXTI with pull-up, enables EXTI0 in NVIC, and uses a short interrupt callback to set `ball_event`. The main loop handles the event and drives the buzzer. Keeping the interrupt callback short avoids long delays inside an ISR.

### Part B — ADC Analog Watchdog

The microphone analog output is connected to PA1 / ADC1 Channel 6. With 12-bit ADC readings (0–4095), the configuration uses a low threshold of **1800** and high threshold of **2030**. The Analog Watchdog fires when a conversion is outside that interval. NVIC enables the ADC1/ADC2 interrupt; the ADC callback sets a `sound_event` flag. The main code may read and print ADC values over USART2.

### Part C — Combined event alarm

The combined mission uses both event flags. Normal serial output includes the ADC reading and the two event states. When both flags are set, the UART displays `LOUD SOUND AND SHAKING` and resetting the flags.

**Observed screenshot:** the UART capture repeatedly shows ADC values around 2014–2021 with `Ball=1` and `Sound=0`. It therefore documents serial monitoring and a detected ball event, but by itself does **not** prove the simultaneous combined trigger occurred.

### Lab 5 verification and observations

- The Cirkit Designer diagram shows the circuit connections.
- The ADC1 configuration screenshot shows single-channel Analog Watchdog mode, Channel 6, high threshold 2030, low threshold 1800 and interrupt enabled.
- The NVIC screenshot shows EXTI line 0 and ADC1/ADC2 interrupt enabled.
- The hardware photograph shows the assembled circuit.
- The serial terminal screenshot displays live ADC and event-state values.

**Project components:** circuit diagram; GPIO/ADC/NVIC `.ioc` evidence; complete code in GitHub; UART capture; clear hardware photograph.

## Lab 6 — Introduction to FreeRTOS on STM32

### Learning objectives
Configure FreeRTOS tasks and queues through CubeMX; use blocking queue operations and task delays; and build a button counter with LCD and LED feedback. FreeRTOS is the underlying kernel, while the exercises use CMSIS-RTOS v2 functions such as `osDelay`, `osMessageQueuePut`, and `osMessageQueueGet`.

### FreeRTOS configuration
- Enable FreeRTOS CMSIS_V2, preemption and time slicing.
- Use a 1000 Hz RTOS tick rate.
- Tasks use normal priority and 512-word stacks in the Lab 6 Experiment 1 configuration.
- Use TIM6 as the HAL timebase.
- Generate tasks and queues from `.ioc` rather than duplicating them manually.
- Use `osDelay` to block only the calling task.

### Experiment 1 — Tasks and a queue

**Project folder:** `Lab 6/`

**Mission:** the producer sends increasing numbers through `numberQueue`, the consumer receives and prints values over UART, and a separate heartbeat task toggles onboard LED LD2.

| Task | Entry function | Role |
|---|---|---|
| producerTask | StartProducerTask | Send a new counter value, then delay |
| consumerTask | StartConsumerTask | Wait for queued values and print over UART |
| heartbeatTask | StartHeartbeatTask | Blink onboard LED independently |

**Queue:** `numberQueue`, length 5, each item `uint32_t` (4 bytes). A blocking queue receive allows the consumer to sleep while no data is available. A queue copies each item into queue storage.

**Heartbeat timing:** The implemented heartbeat task uses `osDelay(100)`.

### Experiment 1 — UART output and behavior

The consumer task prints increasing counts (`Count: 0`, `Count: 1`, etc.) through UART while the heartbeat task toggles the LED.

**Question: Does the heartbeat stop while the consumer waits for data?**

No. The consumer blocks while waiting for an item on the queue, which lets the scheduler run other ready tasks. The heartbeat can therefore keep toggling the LED while the consumer is waiting.

### Experiment 2 — Button press counter

**Project folder:** `lab6b/`

**Mission:** each accepted button press increments a count, updates the LCD, and briefly flashes LD2. Holding the button must count only once until released.

**Circuit connections:** PA0 to button (active-low with pull-up), PA5 to onboard LD2, and I2C1 to the LCD (PB8/D15 SCL, PB9/D14 SDA), reusing the tested LCD driver and suitable supply/logic wiring.

| Task | Role |
|---|---|
| buttonTask | Detect a debounced press and publish the updated count |
| lcdTask | Receive count and update the LCD |
| ledTask | Receive count and briefly flash LD2 |

Two queues (`lcdQueue` and `ledQueue`) each hold 10 `uint32_t` values. The button task sends one copy to each queue. The LCD task overwrites the previous number, and the LED task turns on for approximately 200 ms followed by a short off period.

**Observed result:** the physical hardware photo shows the LCD displaying `Count: 23`. This is evidence of the assembled counter and display; it does not independently establish debounce or LED flash timing.

### Lab 6 Experiment 2 — physical demonstration

[Lab 6 Experiment 2 hardware, LCD Count: 23 — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab6-lcd.jpeg)


### Experiment 2 — discussion question

**Why do we use two queues instead of having both consumers read from one queue?**

Because receiving from a queue removes the item. If both the LCD task and LED task read one queue, each count would normally go to only one of them, not both. Two queues let the producer send a copy to each consumer so both outputs receive the same count.

### Lab 6 project files and documentation

**Experiment 1:** `.ioc` evidence of GPIO, TIM and FreeRTOS; complete source code in its separate project; UART terminal screenshot.

**Experiment 2:** Cirkit Designer diagram; `.ioc` evidence of GPIO, TIM and FreeRTOS; complete source code in its separate project; clear hardware connection photo.


## Lab 7 — Task Synchronization using FreeRTOS

### Aim

This lab uses CMSIS-RTOS v2 synchronization mechanisms on the STM32 NUCLEO-L476RG. Experiment 1 coordinates a countdown and launch message using a binary semaphore. Experiment 2 protects a servo PWM channel from competing tasks using a mutex.

### Learning objectives

- Coordinate two FreeRTOS tasks with a binary semaphore.
- Prevent simultaneous control of a shared PWM peripheral using a mutex.
- Compare unsynchronized and synchronized behavior.
- Configure FreeRTOS objects and TIM2 PWM through STM32CubeMX.

### Hardware and software

- STM32 NUCLEO-L476RG and STM32CubeIDE / STM32CubeMX
- FreeRTOS with CMSIS-RTOS v2
- USART2 serial output viewed in Tera Term
- Servo motor, breadboard, jumper wires and external power wiring for Experiment 2

### Experiment 1 — Binary semaphore synchronization

**Mission:** Complete the countdown from 5 to 1 before displaying `LAUNCH!`.

Two normal-priority tasks are used: `countdownTask` sends the countdown messages over UART, and `launchTask` prints the launch message. Without synchronization, each task runs according to its own delays, so the launch message can appear before the countdown finishes. The initial task bodies use `osDelay` for timing but do not coordinate the launch event.

#### Part A — UART output without synchronization

[Lab 7 UART output before synchronization — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-uart-unsynchronized.png)

*UART capture showing the countdown and launch messages in the unsynchronized run.*

#### Part B — Binary semaphore configuration

A binary semaphore named `launchSemaphore` is configured in STM32CubeMX with an initial count of zero. The countdown task releases it only after completing the countdown, and the launch task waits to acquire it before printing `LAUNCH!`.

```c
/* Countdown task: after printing 5, 4, 3, 2, 1 */
osSemaphoreRelease(launchSemaphoreHandle);

/* Launch task: before printing LAUNCH! */
osSemaphoreAcquire(launchSemaphoreHandle, osWaitForever);
```

The countdown releases the semaphore after completing its sequence, and the launch task waits for the signal before printing `LAUNCH!`.

[Lab 7 FreeRTOS configuration parameters — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-freertos-settings.png)

*FreeRTOS CMSIS_V2 configuration and kernel parameters.*

[Lab 7 binary launch semaphore — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-launch-semaphore.png)

*STM32CubeMX binary semaphore configuration for `launchSemaphore` (the screenshot displays the state as Available).*

#### Part B — UART output after synchronization

[Lab 7 synchronized UART output — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-uart-synchronized.png)

*Serial output showing countdown sequences and `LAUNCH!` messages.*

**Observation:** The screenshots show repeated countdown and launch messages. A correctly configured semaphore prevents the launch task from proceeding before a countdown completion signal. It does not force UART messages from different cycles into uninterrupted blocks.

### Experiment 2 — Servo control using a mutex

**Mission:** Coordinate two tasks that command the same servo motor through TIM2 PWM Channel 1. A mutex protects the entire movement sequence so one task completes its operation before the other controls the servo.

#### Servo connections

| Servo connection | Connection |
|---|---|
| Signal (orange/yellow) | PA0 / TIM2_CH1 |
| Power (red) | Stable external +5 V |
| Ground (brown/black) | External supply GND connected to STM32 GND |

The hardware photographs show the STM32 Nucleo board, breadboard, servo, and jumper wiring.

#### STM32CubeMX PWM configuration

| Parameter | Configuration shown |
|---|---|
| Timer | TIM2 |
| PWM output | Channel 1, PA0 |
| Prescaler | 79 |
| Counter mode | Up |
| Auto-reload period | 19999 |
| Pulse value | 1500 |
| PWM mode | PWM mode 1 |
| Output polarity | High |

With an 80 MHz timer input clock, the prescaler gives a 1 MHz counter tick and a 20 ms PWM period (50 Hz). The 1500 µs pulse is the nominal midpoint/neutral command; the servo's response depends on whether it is positional or continuous-rotation.

[Lab 7 TIM2 PWM parameters — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-tim2-pwm.png)

*TIM2 Channel 1 PWM configuration, including prescaler, counter period, and pulse value.*

#### Mutex configuration and task behavior

STM32CubeMX shows a dynamically allocated mutex named `servoMutex`. The servo control uses a mutex to prevent simultaneous commands to the PWM channel. The movement sequence is protected between mutex acquisition and release. The final stop command belongs inside the protected section for a continuous-rotation servo; the entire sweep belongs inside for a positional servo. The 500 ms idle delay stays outside the mutex.

```c
/* Pattern used around each servo movement sequence */
osMutexAcquire(servoMutexHandle, osWaitForever);
/* Complete the servo command sequence here. */
osMutexRelease(servoMutexHandle);
osDelay(500);
```

The code below summarizes the mutex acquisition and release sequence.

[Lab 7 servo mutex configuration — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-servo-mutex.png)

*FreeRTOS mutex list showing `servoMutex`.*

#### Physical hardware evidence

[Lab 7 STM32 and breadboard servo setup — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-servo-hardware-1.png)

*STM32 Nucleo board, breadboard, jumper wiring, and power setup.*

[Lab 7 connected servo motor — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-s2-report3-group-8/blob/main/images/lab7-servo-hardware-2.png)

*Servo motor, cable, breadboard, and STM32 setup.*

#### Discussion — Why use a mutex instead of a binary semaphore?

The binary semaphore signals that a countdown has completed; it coordinates an event between tasks. The mutex instead provides exclusive ownership of the servo's PWM control sequence. A task that acquires the mutex must release it. FreeRTOS mutexes also support priority inheritance. Mutual exclusion prevents overlapping command sequences, but it does not guarantee strict alternation between tasks or exact mechanical movement.

### Lab 7 submission evidence

| Requirement | Evidence |
|---|---|
| Experiment 1 Part B source code | Lab 7 project source files |
| Countdown and launch UART output | `images/lab7-uart-synchronized.png` |
| FreeRTOS / semaphore configuration | `images/lab7-freertos-settings.png` and `images/lab7-launch-semaphore.png` |
| Experiment 2 Part C source code | Lab 7 project source files |
| Servo setup photographs | `images/lab7-servo-hardware-1.png`, `images/lab7-servo-hardware-2.png` |
| Mutex configuration | `images/lab7-servo-mutex.png` |
| TIM2 PWM configuration | `images/lab7-tim2-pwm.png` |





---
Portfolio copy of the original group documentation. Student IDs and grading headers removed. Evidence links point to the original private classroom repository; access is required. Original report limitations remain applicable.
