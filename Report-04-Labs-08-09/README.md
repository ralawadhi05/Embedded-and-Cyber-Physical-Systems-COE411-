# coe411l-02-fall-2026-coe411-02-report-4-group-8
# COE411 — Embedded Systems Labs 8 & 9

**American University of Sharjah | Fall 2026 | Group 8**

This single README documents both labs, their objectives, experiment procedures, hardware configurations, results, and reflections. All submitted evidence images are stored in one `images/` folder at the same level as this README. Source-code projects are maintained separately by our group.

## Contents

- [Lab 8 — Wi-Fi and MQTT Communication](#lab-8--wi-fi-and-mqtt-communication)
- [Lab 9 — TinyML Hand Gesture Recognition and Real-Time Control](#lab-9--tinyml-hand-gesture-recognition-and-real-time-control)
- [Complete image paths](#complete-image-paths)
- [Repository structure](#repository-structure)

---

## Lab 8 — Wi-Fi and MQTT Communication


### 1. Overview

In this lab, we worked with a **NodeMCU ESP8266** and an **STM32 NUCLEO-L476RG** to explore wireless communication and real-time embedded control. The NodeMCU connects to Wi-Fi, publishes an increasing counter to a public MQTT broker approximately every two seconds, and subscribes to remote LED commands. The STM32 uses FreeRTOS event flags to separate UART command reception from LED control.

The intended communication path is:

`MQTTX (PC) → EMQX broker → NodeMCU → SoftwareSerial UART → STM32 commandTask → FreeRTOS event flags → ledTask → LD2`

The counter travels in the opposite direction: `NodeMCU → EMQX broker → MQTTX`.

### 2. Objectives

- Connect the NodeMCU to a 2.4 GHz Wi-Fi network and inspect its IP address and RSSI.
- Understand MQTT clients, brokers, topics, payloads, and client IDs.
- Publish counter messages and subscribe to ON/OFF commands.
- Forward commands over UART and use FreeRTOS event flags to control the STM32 LED.

### 3. Hardware and Software

| Hardware | Software / service |
|---|---|
| NodeMCU ESP8266 | Arduino IDE and ESP8266 board package |
| STM32 NUCLEO-L476RG | STM32CubeIDE / CubeMX |
| USB data cables and jumper wires | PubSubClient, ESP8266WiFi, SoftwareSerial |
| PC with internet access | MQTTX Web and public `broker.emqx.io` broker |

**Network:** NodeMCU MQTT 3.1.1 over TCP port `1883`; MQTTX Web over secure WebSockets port `8084`, path `/mqtt`. QoS 0, retained messages disabled. Actual Wi-Fi credentials must never be committed.

### 4. Experiment 1 — Connect the NodeMCU to Wi-Fi

We configured the NodeMCU as a Wi-Fi station in Arduino IDE and used the serial monitor at **115200 baud** to inspect the connection. The sketch reports the assigned local IP address and received signal strength (RSSI) every two seconds. A less negative RSSI indicates a stronger signal.

#### Evidence: Wi-Fi IP and signal strength

[NodeMCU serial monitor showing Wi-Fi IP and RSSI — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab8-wifi-ip-rssi.png)

The captured serial monitor shows repeated IP/RSSI output, supporting that the NodeMCU was connected to a Wi-Fi network during this test. This by itself does not verify MQTT broker connectivity.

### 5. Experiment 2 — Publish and Subscribe Using MQTT

We used MQTTX to subscribe to the group counter topic and view messages routed through the public EMQX broker. The NodeMCU sketch maintains the MQTT connection, resubscribes after reconnecting, and publishes an incrementing counter approximately every two seconds. The command callback processes incoming ON/OFF payloads.

The topics visible in the submitted MQTTX screenshot use the group path:

- Counter: `coe411/sec02/g09/counter`
- LED commands: `coe411/sec02/g09/led/set`

#### Evidence: MQTTX received counter values

[MQTTX client showing received counter messages — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab8-mqttx-counter.png)

The screenshot shows consecutive counter messages in the MQTTX client, supporting successful receipt through the broker.

#### Evidence: NodeMCU publishing counter values

[Arduino Serial Monitor showing published counters — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab8-serial-published-counter.png)

The serial output shows consecutive `Published:` values. Together with MQTTX reception, this demonstrates the counter publish-and-subscribe path. A successful local `publish()` call alone would not guarantee delivery to a subscriber.

### 6. Experiment 3 — STM32 Control with FreeRTOS Event Flags

The handout extends the NodeMCU MQTT callback to forward commands over a one-way SoftwareSerial connection. `ON` is encoded as ASCII `'1'` and `OFF` as ASCII `'0'`, without a newline. On the STM32, `commandTask` receives a UART byte and sets an event flag. `ledTask` blocks until an event arrives and updates the onboard LD2 LED. If both flags are pending, the provided logic gives OFF priority.

#### Wiring

| NodeMCU | STM32 NUCLEO-L476RG | Purpose |
|---|---|---|
| D6 / GPIO12 (SoftwareSerial TX) | D2 / PA10 (USART1 RX) | Send command characters |
| GND | GND | Common reference |
| D5 / GPIO14 | Not connected | Unused software RX |

Both boards are powered separately through USB. The UART uses **9600 baud, 8N1**, while the NodeMCU USB serial monitor remains at **115200 baud**.

#### STM32 configuration

- USART1 asynchronous RX on PA10, 9600 baud, 8N1.
- PA5 / LD2 configured as GPIO output, initially LOW.
- FreeRTOS with CMSIS-RTOS v2 and TIM6 HAL time base.
- Two normal-priority tasks: `commandTask` and `ledTask`.
- One event-flags object: `commandEvents`.
- `LED_ON_EVENT = (1U << 0)` and `LED_OFF_EVENT = (1U << 1)`.

#### Evidence: hardware assembly

[NodeMCU and STM32 hardware setup — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab8-system-hardware.png)

The submitted photo shows both development boards in the assembled setup. The handout calls for a live demonstration of ON/OFF control, but the embedded screenshots do not independently establish the final LED response to every command.

#### Expected command behavior

| MQTT command | UART character | Expected STM32 LED response |
|---|---|---|
| `ON` | `'1'` | ON |
| `OFF` | `'0'` | OFF |
| `TOGGLE` | None | Unchanged |
| `on` | None | Unchanged |

### 7. Results and Observations

The attached evidence demonstrates a Wi-Fi connection with IP/RSSI readings, periodic NodeMCU counter publishing, and receipt of the counter messages by MQTTX. The hardware photo documents the two-board setup. The final FreeRTOS LED command demonstration and CubeMX task/event screenshots are listed in the handout's submission requirements but are not independently visible in the supplied evidence.

### 8. Reflection

This lab helped us connect the concepts of wireless messaging and embedded real-time control. We learned how MQTT topics separate measurements from commands, why reconnection and resubscription are necessary, and how a UART link can bridge a Wi-Fi-enabled board with an STM32. The FreeRTOS event-flag design also showed us how communication and LED control can be organized as separate tasks rather than handled together in one loop.


#### Additional photographic evidence

[Lab 8 additional evidence — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab8-additional-evidence.png)

[Lab 8 additional screenshot — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab8-additional-screenshot.png)

---

## Lab 9 — TinyML Hand Gesture Recognition and Real-Time Control


### 1. Overview

In this lab, we explored how a small embedded AI model can turn camera images into physical actions. The **XIAO ESP32S3 Sense** runs the supplied four-class TensorFlow Lite Micro gesture classifier. It sends predictions to an **STM32 NUCLEO-L476RG** through UART. The STM32 uses FreeRTOS tasks and a message queue to control a common-cathode RGB LED using PWM.

**System flow:** `XIAO camera → image preprocessing → TinyML inference → UART → STM32 ReceiveTask → gestureQueue → LEDTask → RGB LED`.

The supplied model recognizes **paper, rock, scissors, and Other**. Training a replacement model is optional and was not required for the main experiments.

### 2. Objectives

- Run the supplied image classifier on the XIAO ESP32S3 Sense.
- Transmit gesture names and confidence values to the STM32 over UART.
- Use a CMSIS-RTOS v2 message queue to communicate between tasks.
- Control RGB LED color using TIM3 PWM and handle uncertain predictions or communication loss.

### 3. Hardware and Software

| Hardware | Software |
|---|---|
| XIAO ESP32S3 Sense with camera | Arduino IDE; instructor-supplied XIAO project |
| STM32 NUCLEO-L476RG | STM32CubeIDE / CubeMX |
| Common-cathode RGB LED | TensorFlow Lite Micro (included in supplied project) |
| Three 330 Ω resistors, breadboard, jumper wires | FreeRTOS CMSIS-RTOS v2 |
| Two USB data cables | Edge Impulse (optional retraining only) |

#### XIAO board settings from the handout

| Setting | Value |
|---|---|
| Board | `XIAO_ESP32S3` |
| USB CDC On Boot | Enabled |
| PSRAM | OPI PSRAM |
| Flash | 8 MB |
| CPU frequency | 240 MHz |
| USB Serial Monitor | 115200 baud |

The exact installed ESP32 board-core version was not specified in the handout.

### 4. Experiment 1 — Run the Supplied Gesture Model

We used the supplied `XIAO_Gesture_Direct` project, which contains the camera integration, image preprocessing, quantized model, and inference code. The camera captures an image, which is processed and resized to **96 × 96** before local inference. The class order is `Other`, `paper`, `rock`, `scissors`; the UART names are `OTHER`, `PALM`, `FIST`, `SCISSORS`.

The handout instructs us to begin with `SEND_UART = false` for camera-only testing and to inspect live predictions and confidence scores in the USB Serial Monitor.

#### Gesture mapping

| Camera gesture | Model class | UART label |
|---|---|---|
| Open palm | paper | `PALM` |
| Closed fist | rock | `FIST` |
| Two fingers in a V | scissors | `SCISSORS` |
| No hand / unsupported view | Other | `OTHER` |

#### Evidence: live inference output

[XIAO serial monitor with live gesture predictions and confidence values — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab9-live-predictions.png)

The screenshot contains repeated predictions and confidence values. Some observed scores are below the later LED activation threshold of **0.80**, so a displayed classification does not automatically imply an LED action. The screenshot alone does not establish a measured overall model accuracy.

### 5. Experiment 2 — Send Predictions to the STM32

We used a one-way UART connection to send the prediction and confidence value from the XIAO to the STM32. The handout requires the hardware `Serial1` interface, **115200 baud, 8N1**, with one newline-terminated message per inference. USB Serial is reserved for debugging.

#### Wiring

| XIAO ESP32S3 Sense | STM32 NUCLEO-L476RG | Purpose |
|---|---|---|
| D6 / GPIO43 TX | D2 / PA10 USART1 RX | Prediction data |
| GND | GND | Common reference |
| D7 / GPIO44 RX | D8 / PA9 USART1 TX | Optional return link; not used |

Each board uses its own USB power source; supply pins must not be tied together.

### UART message format

```text
GESTURE:PALM,CONF:0.950
GESTURE:FIST,CONF:0.950
GESTURE:SCISSORS,CONF:0.950
GESTURE:OTHER,CONF:0.970
```

These lines illustrate the prescribed message format and are **not claimed as measured values**. A line ends with `\n` and may include `\r` before it. The STM32 parser maps `PALM → 1`, `FIST → 2`, `SCISSORS → 3`, and other messages to `0`.

#### Evidence: STM32 debugger and UART output

**PALM**

[Debugger and serial monitor showing PALM gesture — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab9-debugger-palm.png)

**FIST**

[Debugger and serial monitor showing FIST gesture — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab9-debugger-fist.png)

**SCISSORS**

[Debugger and serial monitor showing SCISSORS gesture — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab9-debugger-scissors.png)

These embedded screenshots document gesture messages in the serial monitor alongside debugger views of the STM32 gesture variable.

### 6. Experiment 3 — Control the RGB LED

The STM32 application uses two FreeRTOS tasks. `ReceiveTask` collects a full UART line, identifies the gesture, checks confidence, and sends the gesture ID to `gestureQueue`. `LEDTask` reads the latest gesture and sets the PWM outputs. The queue holds **four `uint8_t` IDs**. The handout uses a queue reset before posting a new gesture so that the most recent result is prioritized.

#### RGB LED wiring

| STM32 output | LED channel | Required connection |
|---|---|---|
| PA7 / TIM3 CH2 | Green | Through 330 Ω resistor to green anode |
| PA6 / TIM3 CH1 | Red | Through 330 Ω resistor to red anode |
| PB0 / TIM3 CH3 | Blue | Through 330 Ω resistor to blue anode |
| GND | Common cathode | Ground |

#### Gesture-to-color mapping

| Gesture | Confidence requirement | Green | Red | Blue |
|---|---|---|---|---|
| PALM | ≥ 0.80 | ON | OFF | OFF |
| FIST | ≥ 0.80 | OFF | ON | OFF |
| SCISSORS | ≥ 0.80 | OFF | OFF | ON |
| OTHER / uncertain | No qualifying gesture | No qualifying color action specified in the visible experiment table |

The handout also lists uncertainty, communication loss, and response time as testing objectives. Exact timeout behavior and PWM duty-cycle values should be taken from the completed STM32 source rather than invented here.

#### Evidence: TIM3 configuration

[STM32CubeMX TIM3 PWM configuration screenshot — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab9-cubemx-tim3.png)

#### Evidence: hardware setup

[XIAO and STM32 hardware setup — original evidence](https://github.com/COE411-Fall2026/coe411l-02-fall-2026-coe411-02-report-4-group-8/blob/main/images/lab9-system-hardware.png)

The submitted photo shows the connected development boards and RGB LED hardware. The screenshots support the presence of the setup, but they do not independently verify all four final LED states or a measured response time.

### 7. Results and Observations

The supplied evidence includes live gesture classifications, debugger screenshots for PALM/FIST/SCISSORS, a CubeMX timer configuration screenshot, and a system hardware photo. These document the inference output, the UART/debugging workflow, and the intended PWM setup. The final RGB color behavior, uncertainty tests, communication-loss timeout, and response-time measurements are not established by the screenshots alone.

### 8. Reflection

This lab helped us understand how TinyML can be combined with a real-time embedded system. We explored the difference between a model's predicted label and its confidence score, and why confidence filtering matters before triggering physical outputs. We also learned how UART transfers predictions between microcontrollers and how FreeRTOS tasks and queues can separate data reception from RGB LED control. Using the debugger made the mapping from text messages to gesture IDs easier to follow.

---

## Complete image paths

Every image below exists in the single `images/` folder. The same relative paths are used in the image embeds above.

| Lab | Evidence image | Exact Markdown path |
|---|---|---|
| 8 | additional-evidence.png | `images/lab8-additional-evidence.png` |
| 8 | additional-screenshot.png | `images/lab8-additional-screenshot.png` |
| 8 | mqttx-counter.png | `images/lab8-mqttx-counter.png` |
| 8 | serial-published-counter.png | `images/lab8-serial-published-counter.png` |
| 8 | system-hardware.png | `images/lab8-system-hardware.png` |
| 8 | wifi-ip-rssi.png | `images/lab8-wifi-ip-rssi.png` |
| 9 | cubemx-tim3.png | `images/lab9-cubemx-tim3.png` |
| 9 | debugger-fist.png | `images/lab9-debugger-fist.png` |
| 9 | debugger-palm.png | `images/lab9-debugger-palm.png` |
| 9 | debugger-scissors.png | `images/lab9-debugger-scissors.png` |
| 9 | live-predictions.png | `images/lab9-live-predictions.png` |
| 9 | system-hardware.png | `images/lab9-system-hardware.png` |



---
Portfolio copy of the original group documentation. Student IDs and grading headers removed. Evidence links point to the original private classroom repository; access is required. Original report limitations remain applicable.
