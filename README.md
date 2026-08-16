# LoRa-and-RF-based-mine-accident-preventor-using-FreeRTOS

# FreeRTOS Wireless Remote Control Transmitter & Receiver System

## Overview
This repository contains a dual-node embedded project powered by ATmega328 (Arduino) microcontrollers[cite: 9, 10]. It implements FreeRTOS task management and RadioHead ASK (`RH_ASK`) RF modules to facilitate wireless communication, enabling a transmitter to queue and broadcast physical button states and a receiver to parse these signals and execute motor driving actions asynchronously[cite: 9, 10].

**Author:** Eshanth Eshwar M[cite: 9, 10]  
**Email:** ehwareshanth@gmail.com[cite: 9, 10]  
**Phone:** 9150876938[cite: 9]

---

## Repository Structure & File Breakdown

### 1. Transmitter Node (`sketch_apr15a_copy_20260622230743.ino` / `sketch_may8b.ino`)
Monitors physical digital input buttons configured with internal pull-ups and utilizes FreeRTOS task queues to transmit corresponding radio frequency control signals ("1" through "5") over the air[cite: 9].

* **Hardware Inputs (Pins 4–8):** Configured as inputs with internal pull-up resistors (`INPUT` with `HIGH` state writes) to read state changes safely[cite: 9].
* **Task 1 (`task1`):** Continuously polls input pins 4 through 8, maps active signals (`signal0` through `signal4`), and pushes them into `queue1` using `xQueueSend` with `portMAX_DELAY`[cite: 9].
* **Task 2 (`task2`):** Blocks until data is retrieved from `queue1` via `xQueueReceive`, then broadcasts the respective message payload (`msg1` to `msg5`) using the `RH_ASK` radio driver[cite: 9].

### 2. Receiver & Motor Control Node (`sketch_apr4a_copy_20260622230611.ino`)
Listens for incoming radio packets via the `RH_ASK` driver and utilizes FreeRTOS task queues to drive motor logic across four output pins without blocking code execution[cite: 10].

* **Motor Outputs (Pins 9–12):** Configured as digital outputs to handle directional maneuvers (Forward, Backward, Left, Right, and Stop)[cite: 10].
* **Task 0 (`task0`):** Continuously polls for incoming RF data buffers, parses the received string payloads ("1" through "5"), and routes the respective states into the `button` queue[cite: 10].
* **Task 1 (`task1`):** Dequeues commands via `xQueueReceive` to adjust motor driver pin configurations in real time[cite: 10].

---

## Hardware Requirements & Pin Configurations

### Transmitter Node Pin Mapping
| Component | Arduino Pin | Mode | Description |
| :--- | :--- | :--- | :--- |
| **Input Button 1** | `Pin 4` | Input (Pull-Up) | Triggers signal `1` transmission[cite: 9] |
| **Input Button 2** | `Pin 5` | Input (Pull-Up) | Triggers signal `2` transmission[cite: 9] |
| **Input Button 3** | `Pin 6` | Input (Pull-Up) | Triggers signal `3` transmission[cite: 9] |
| **Input Button 4** | `Pin 7` | Input (Pull-Up) | Triggers signal `4` transmission[cite: 9] |
| **Input Button 5** | `Pin 8` | Input (Pull-Up) | Triggers signal `5` transmission[cite: 9] |

### Receiver Node Pin Mapping
| Component | Arduino Pin | Mode | Description |
| :--- | :--- | :--- | :--- |
| **Motor Drive 1** | `Pin 12` | Digital Output | Movement execution[cite: 10] |
| **Motor Drive 2** | `Pin 11` | Digital Output | Movement execution[cite: 10] |
| **Motor Drive 3** | `Pin 10` | Digital Output | Movement execution[cite: 10] |
| **Motor Drive 4** | `Pin 9` | Digital Output | Movement execution[cite: 10] |

---

## Software Dependencies
To compile these sketches in the Arduino IDE, ensure you have installed the following libraries:
* `<Arduino_FreeRTOS.h>`[cite: 9, 10]
* `<queue.h>`[cite: 9, 10]
* `<RH_ASK.h>` (RadioHead Amplitude Shift Keying library)[cite: 9, 10]
* `<SPI.h>`[cite: 10]

## Installation & Usage
1. Clone or download this repository.
2. Flash `sketch_apr15a_copy_20260622230743.ino` (or `sketch_may8b.ino`) onto your **Transmitter** Arduino board[cite: 9].
3. Flash `sketch_apr4a_copy_20260622230611.ino` onto your **Receiver** Arduino board[cite: 10].
4. Power both nodes up to establish wireless control over the RF/LoRa link.

5. # FreeRTOS LoRa Multi-Sensor Telemetry Node

## Overview
This repository contains the firmware for an advanced embedded sensor node designed to capture environmental data, acceleration metrics, and potentiometer input values. It leverages **FreeRTOS** multi-tasking architecture and a **LoRa** transceiver module to broadcast structured data payloads wirelessly.

**Author:** Eshanth Eshwar M  
**Email:** ehwareshanth@gmail.com

---

## Hardware Requirements
* **Core Microcontroller:** Arduino-compatible platform (ATmega328 or similar).
* **Communication:** LoRa transceiver module communicating via SPI.
* **Environmental Sensor:** DHT11 Temperature and Humidity sensor.
* **Motion Sensor:** ADXL345 3-Axis Accelerometer (I2C interface).
* **Analog Input:** Potentiometer connected to an analog pin.

---

## Pin Configuration & Mapping
| Component | Pin / Interface | Description |
| :--- | :--- | :--- |
| **Potentiometer** | `Pin A0` (`pot`) | Analog input mapped for telemetry data (`sendata.z`) |
| **DHT11 Sensor** | `Pin 2` (`DHTPIN`) | Digital interface for temperature and humidity data |
| **ADXL345 Accelerometer** | I2C (`Wire`) | Communicates acceleration axes ($x, y, z$) |
| **Digital Control** | `Pin 6` | Configured digital input |
| **LoRa Transceiver** | SPI Bus | Broadcasts structured packet data wirelessly |

---

```markdown
# FreeRTOS LoRa Multi-Sensor Telemetry Node

## Overview
This repository contains the firmware for an advanced embedded sensor node designed to capture environmental data, acceleration metrics, and potentiometer input values[cite: 11]. It leverages **FreeRTOS** multi-tasking architecture and a **LoRa** transceiver module to broadcast structured data payloads wirelessly[cite: 11].

**Author:** Eshanth Eshwar M[cite: 11]  
**Email:** ehwareshanth@gmail.com[cite: 11]

---

## Hardware Requirements
* **Core Microcontroller:** Arduino-compatible platform (ATmega328 or similar).
* **Communication:** LoRa transceiver module communicating via SPI[cite: 11].
* **Environmental Sensor:** DHT11 Temperature and Humidity sensor[cite: 11].
* **Motion Sensor:** ADXL345 3-Axis Accelerometer (I2C interface)[cite: 11].
* **Analog Input:** Potentiometer connected to an analog pin[cite: 11].

---

## Pin Configuration & Mapping
| Component | Pin / Interface | Description |
| :--- | :--- | :--- |
| **Potentiometer** | `Pin A0` (`pot`) | Analog input mapped for telemetry data (`sendata.z`)[cite: 11] |
| **DHT11 Sensor** | `Pin 2` (`DHTPIN`) | Digital interface for temperature and humidity data[cite: 11] |
| **ADXL345 Accelerometer** | I2C (`Wire`) | Communicates acceleration axes ($x, y, z$)[cite: 11] |
| **Digital Control** | `Pin 6` | Configured digital input[cite: 11] |
| **LoRa Transceiver** | SPI Bus | Broadcasts structured packet data wirelessly[cite: 11] |

---

## Software Architecture & FreeRTOS Design
The application utilizes FreeRTOS task creation and queue management to decouple data acquisition from radio transmission, preventing blocking delays[cite: 11].

### Data Structure (`data`)
A custom C struct is used to bundle multi-sensor metrics into a single queue item[cite: 11]:
```c
typedef struct{
  float x; // Temperature (°C)
  float y; // Relative Humidity (%)
  float z; // Potentiometer reading
  float u; // Acceleration X-axis (m/s^2)
  float w; // Acceleration Y-axis (m/s^2)
  float r; // Acceleration Z-axis (m/s^2)
} data;

```

### System Tasks

1. **Task 1 (`task1` - Data Acquisition):**
* Polls the DHT11 sensor for temperature and humidity metrics.


* Reads 3-axis acceleration values from the ADXL345 sensor.


* Reads the analog potentiometer value (`analogRead(11)`).


* Packages all parameters into the `data` struct and pushes it to `queue1` using `xQueueSend`.


* Pauses execution via `vTaskDelay` for 200 ms between cycles.




2. **Task 2 (`task2` - LoRa Transmission):**
* Blocks safely via `xQueueReceive` until a new sensor data packet arrives in `queue1`.


* Opens a LoRa packet (`LoRa.beginPacket()`) and sequentially transmits each float parameter (`x, y, z, u, w, r`) with brief micro-delays to ensure packet integrity.


* Closes the packet transmission via `LoRa.endPacket()`.





---

## Dependencies & Libraries

Ensure the following libraries are installed in your Arduino IDE environment before compiling:

* `<Arduino_FreeRTOS.h>`

* `<Queue.h>`

* `<SPI.h>`

* `<LoRa.h>`

* `<Adafruit_Sensor.h>`

* `<DHT.h>` and `<DHT_U.h>`

* `<Adafruit_ADXL345_U.h>`


## Installation & Usage

1. Clone or download this repository.
2. Open the script file in the Arduino IDE.
3. Select your target microcontroller board and correct COM port.
4. Compile and upload the sketch to deploy the sensor node.

```

```
