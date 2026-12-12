# Self-Balancing Robot

## Group Information

- **Course:** COE411 – Embedded & Cyber-Physical Systems
- **Semester:** Fall 2026
- **Group:** S02-Group09
- **Instructor:** Dr. Mohamed Hassan
- **Lab Instructor:** Ms. Salsabeel Shapsough

### Team Members


|---|---|
| Rouda Alawadhi | [redacted] |
| Mariam Al Nauimi | [redacted] |
| Jory Alkhoori | [redacted] |

## Project Description

The Self-Balancing Robot is a two-wheeled robotic system developed using the STM32 Nucleo-L476RG microcontroller. The project aims to maintain the robot's balance through sensor feedback, tilt estimation, and real-time motor control.

The MPU6050 accelerometer and gyroscope provide motion measurements, which are processed using a complementary filter to estimate the robot's tilt angle. A feedback controller calculates the required motor corrections to maintain balance.

The system uses FreeRTOS to manage real-time tasks and support timely sensor processing and motor control.

The project also incorporates an ultrasonic sensor and motor encoders as part of its hardware architecture, with the aim of supporting obstacle detection and wheel-speed feedback.

The main objective is to apply embedded systems and real-time processing concepts to a practical robotic system while integrating hardware, software, sensors, and control algorithms.

## System Diagram

### System Block Diagram

The following diagram illustrates the interaction between the STM32 Nucleo-L476RG microcontroller, sensors, motor driver, DC motors, encoders, and power supply.

[System Block Diagram — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-project-group-8/blob/main/Images/system_diagram.png)

### Hardware Wiring Diagram

The following diagram illustrates the electrical connections between the hardware components of the self-balancing robot.

[Hardware Wiring Diagram — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-project-group-8/blob/main/Images/wiring_diagram.png)

## How It Works

The self-balancing robot operates using a continuous feedback control loop.

1. The STM32 microcontroller initializes the system and its peripherals.
2. The MPU6050 measures acceleration and angular velocity.
3. A complementary filter combines the accelerometer and gyroscope measurements to estimate the robot's tilt angle.
4. The feedback controller calculates the required motor correction based on the estimated tilt angle.
5. PWM and direction signals are sent to the motor driver.
6. The DC motors respond by moving the wheels to correct the robot's tilt.
7. The process repeats continuously to maintain balance.

### Program Flowchart

The following flowchart illustrates the overall system design, including sensor acquisition, tilt estimation, feedback control, motor control, and planned encoder feedback.

[Program Flowchart — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-project-group-8/blob/main/Images/flowchart.png)

## Project Impact

The self-balancing robot demonstrates the practical application of embedded and cyber-physical systems by combining sensor feedback, real-time processing, and motor control.

The project provides hands-on experience in:

- Embedded systems programming using STM32.
- Real-time task management using FreeRTOS.
- Sensor integration and motion estimation.
- Feedback control and motor control.
- Hardware and software integration.

The system provides a foundation for future applications in autonomous robots, personal transportation systems, and intelligent motion control.

Future improvements include:

- Improving balancing accuracy through controller tuning.
- Resolving voltage compatibility challenges.
- Improving wireless smartphone control.
- Fully integrating obstacle detection.
- Optimizing motor response and overall system reliability.

## FreeRTOS Implementation

FreeRTOS is used to manage real-time task scheduling and separate time-critical balancing operations from telemetry reporting.

### Tasks

| Task Name | Priority | Period | Frequency | Stack Size | Description |
|---|---|---|---|---|---|
| balanceTask | High (3) | 5 ms | 200 Hz | 512 words | Reads the MPU6050 and motor encoders, estimates the tilt angle, executes the PID controller, and controls the motors. |
| telemetryTask | Low (1) | 200 ms | 5 Hz | 512 words | Receives telemetry data and displays system information through the Serial Monitor. |

Both tasks use `vTaskDelayUntil()` to maintain periodic execution. The balancing task has a higher priority to ensure that telemetry reporting does not interfere with time-critical motor control.

### Task Communication and Synchronization

Communication between the balancing task and the telemetry task is implemented using a FreeRTOS queue.

- `xQueueCreate()` creates a single-element queue that acts as a mailbox.
- `xQueueOverwrite()` allows the balancing task to publish the latest telemetry data without blocking.
- `xQueuePeek()` allows the telemetry task to read the latest available data without removing it from the queue.
- `vTaskDelayUntil()` maintains the periodic execution of both tasks.
- `noInterrupts()` and `interrupts()` protect encoder count access from interruption.

This implementation separates real-time control from serial reporting and reduces interference with the balancing control loop.

The system also includes a safety mechanism that disables the motors when a fall is detected and suspends the balancing task.

## System Photo

The following image shows the assembled self-balancing robot, including the STM32 Nucleo-L476RG microcontroller, sensors, motor driver, DC motors, wheels, and supporting mechanical structure.

[Self-Balancing Robot — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-project-group-8/blob/main/Images/robot.png)

## Video

The demonstration video showcases the physical implementation of the self-balancing robot and its movement during testing.

The robot uses motion measurements from the MPU6050 sensor to estimate its tilt angle. The feedback controller calculates motor corrections, while FreeRTOS manages the periodic execution of balancing and telemetry tasks.

The demonstration illustrates the integration of the hardware components, embedded software, and motor control system.

[Original project demonstration (requires classroom access)](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-project-group-8/blob/main/Demo/demonstration.mp4)


---
Portfolio copy of the original group documentation. Student IDs and grading headers removed. Evidence links point to the original private classroom repository; access is required. Original report limitations remain applicable.
