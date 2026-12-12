# Embedded & Cyber-Physical Systems — COE411

**STM32 | C/C++ | FreeRTOS | IoT | TinyML | Robotics**

A portfolio of nine embedded systems laboratories and a two-wheel self-balancing robot project completed at the American University of Sharjah, Fall 2026.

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

## Capstone laboratory project — Self-Balancing Robot

[Project documentation and original Arduino/STM32 firmware](Self-Balancing-Robot/)

A two-wheel robotic platform using MPU6050 motion sensing, complementary filtering, feedback control, motor PWM and FreeRTOS scheduling. The submitted project describes a 5 ms balancing task and a 200 ms telemetry task communicating through a single-element queue.

```mermaid
flowchart LR
 A[MPU6050] --> B[Complementary filter]
 B --> C[Feedback controller]
 C --> D[Motor driver]
 D --> E[Wheels and robot motion]
 E --> A
 C --> F[Telemetry mailbox]
 F --> G[Serial telemetry]
```

| Task | Period | Priority |
|---|---|---|
| Balancing | 5 ms | 3 |
| Telemetry | 200 ms | 1 |

These are configured task periods, not independently measured timing guarantees. Obstacle detection is a proposed extension, not a verified implemented capability.

## Tools and technical skills

STM32 NUCLEO-L476RG, STM32CubeIDE, STM32CubeMX, HAL, GPIO, ADC, I²C, UART, hardware timers, PWM, EXTI, FreeRTOS, CMSIS-RTOS v2, queues, semaphores, mutexes, ESP8266, MQTT, TinyML, MPU6050 and feedback control.

## Source and evidence

Original group report text and selected application C files, CubeMX configurations and robot firmware were imported from the private classroom repositories. Student ID fields and grading headers were removed from the copied report text. Photos and screenshots remain linked to the original private repositories and require classroom access. They have not been independently reviewed for identifiers. Labs 1–2 lack usable complete submitted C sources. Generated libraries, complete build projects, external ESP sketches/models and binary media are not included in this selected-source portfolio. Regenerate or obtain the required dependencies before building; the imported code has not been independently compiled or hardware-tested.

## Team

Rouda Alawadhi, Mariam Al Nuaimi and Jory Alkhoori. Collaborative coursework; individual authorship is not implied. Keep private unless redistribution is authorized.
