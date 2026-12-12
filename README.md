# Embedded & Cyber-Physical Systems — COE411

**STM32 | C/C++ | FreeRTOS | IoT | TinyML**

Nine hands-on embedded systems laboratories spanning peripheral programming, real-time concurrency, connected devices and on-device machine learning. Developed through Computer Engineering coursework at the American University of Sharjah, Fall 2026.

## Engineering highlights

- **Real-time firmware:** interrupt-driven sensing, hardware timers and PWM actuation.
- **Concurrent systems:** FreeRTOS tasks, queues, semaphores, mutexes and event flags.
- **Connected devices:** ESP8266-to-STM32 serial communication and MQTT messaging.
- **Edge intelligence:** hand-gesture recognition connected to embedded PWM control.
- **Experimental evidence:** nine laboratories supported by 49 original hardware photographs, configuration captures and output screenshots.

## Laboratory portfolio

| Lab | Topic | Original report and selected firmware |
|---|---|---|
| 1 | GPIO, onboard LED, pushbutton, UART | [Report 1](Report-01-Labs-01-02/) |
| 2 | ADC, joystick, photoresistor and light monitor | [Report 1](Report-01-Labs-01-02/) |
| 3 | Matrix keypad, I²C LCD and access-code interface | [Report 2](Report-02-Labs-03-04/) |
| 4 | Timer PWM, RGB LED and buzzer | [Report 2](Report-02-Labs-03-04/) |
| 5 | EXTI and ADC analog watchdog | [Report 3](Report-03-Labs-05-07/) |
| 6 | FreeRTOS tasks, queues and LCD counter | [Report 3](Report-03-Labs-05-07/) |
| 7 | Binary semaphores and servo mutex | [Report 3](Report-03-Labs-05-07/) |
| 8 | ESP8266, MQTT, UART and event flags | [Report 4](Report-04-Labs-08-09/) |
| 9 | TinyML hand-gesture recognition and PWM control | [Report 4](Report-04-Labs-08-09/) |

## Embedded system architecture

```mermaid
flowchart LR
 A[Sensors and user inputs] --> B[STM32 peripherals]
 B --> C[Application logic and RTOS tasks]
 C --> D[GPIO and PWM actuators]
 C --> E[UART and LCD feedback]
```

## Real-time communication

```mermaid
flowchart LR
 A[MQTT client] --> B[MQTT broker]
 B --> C[ESP8266]
 C -->|UART| D[STM32 command task]
 D --> E[Event flags]
 E --> F[LED task]
```

## Selected hardware and verification evidence

| Investigation | Original evidence |
|---|---|
| ADC and analog watchdog | [Hardware](Report-03-Labs-05-07/images/lab5-hardware.jpeg) · [UART output](Report-03-Labs-05-07/images/lab5-uart.png) |
| RTOS synchronization | [Before synchronization](Report-03-Labs-05-07/images/lab7-uart-unsynchronized.png) · [After synchronization](Report-03-Labs-05-07/images/lab7-uart-synchronized.png) |
| MQTT-connected system | [Hardware](Report-04-Labs-08-09/images/lab8-system-hardware.png) · [Published messages](Report-04-Labs-08-09/images/lab8-mqttx-counter.png) |
| TinyML gesture recognition | [Hardware](Report-04-Labs-08-09/images/lab9-system-hardware.png) · [Live predictions](Report-04-Labs-08-09/images/lab9-live-predictions.png) |

The progression connects low-level peripheral control with increasingly complex event-driven and networked applications.

## Tools and technical skills

STM32 NUCLEO-L476RG, STM32CubeIDE, STM32CubeMX, HAL, GPIO, ADC, I²C, UART, hardware timers, PWM, EXTI, FreeRTOS, CMSIS-RTOS v2, queues, semaphores, mutexes, ESP8266, MQTT, and TinyML.

## Original engineering evidence

Explore the four report collections for technical explanations, application firmware, CubeMX configurations and 49 original photographs and screenshots. Evidence includes circuit layouts, hardware demonstrations, serial output, RTOS configuration and gesture recognition results.

![STM32 hardware](Report-02-Labs-03-04/images/lab3/working-system.jpeg)

![TinyML predictions](Report-04-Labs-08-09/images/lab9-live-predictions.png)

For firmware review, the C application files and `.ioc` configurations document the peripheral and task implementations; full projects use STM32CubeIDE and the appropriate HAL and RTOS libraries.

## Team

Rouda Alawadhi, Mariam Al Nuaimi and Jory Alkhoori. Collaborative engineering laboratory work.
