# IoT and RTOS-Based Greenhouse Monitoring System

## Overview

The **IoT and RTOS-Based Greenhouse Monitoring System** is an embedded and IoT solution designed to monitor greenhouse environmental parameters in real time.

The system uses an **STM32F407 microcontroller** as the primary controller and **FreeRTOS** for task management. Environmental data is collected through sensors and communicated to an **ESP32** over UART. The ESP32 provides Wi-Fi connectivity and publishes the collected data to **ThingSpeak** for remote monitoring and visualization.

The project demonstrates practical implementation of **embedded systems, real-time operating systems, sensor interfacing, serial communication, and IoT connectivity**.

---

## System Architecture

```text
┌──────────────────────┐
│      Sensors         │
│                      │
│  DHT11               │
│  Soil Moisture       │
│  LDR                 │
└──────────┬───────────┘
           │
           │ Sensor Data
           ▼
┌──────────────────────┐
│      STM32F407       │
│                      │
│    FreeRTOS          │
│  Task Management     │
│  Data Processing     │
└──────────┬───────────┘
           │
           │ UART
           ▼
┌──────────────────────┐
│        ESP32         │
│                      │
│   Wi-Fi Connectivity │
└──────────┬───────────┘
           │
           │ Internet
           ▼
┌──────────────────────┐
│      ThingSpeak      │
│                      │
│  Data Visualization  │
└──────────────────────┘
```

---

## Key Features

* Real-time monitoring of greenhouse environmental parameters.
* STM32F407-based embedded control system.
* FreeRTOS-based task management.
* DHT11 sensor interfacing for temperature and humidity.
* Soil moisture monitoring.
* LDR-based light intensity monitoring.
* UART communication between STM32F407 and ESP32.
* ESP32-based Wi-Fi connectivity.
* ThingSpeak integration for IoT data visualization.
* Serial debugging and system-level troubleshooting.

---

## Hardware

| Component            | Function                          |
| -------------------- | --------------------------------- |
| STM32F407            | Main microcontroller              |
| ESP32                | Wi-Fi and IoT connectivity        |
| DHT11                | Temperature and humidity sensing  |
| Soil Moisture Sensor | Soil moisture measurement         |
| LDR                  | Light intensity measurement       |
| LCD                  | Local data/status display         |
| Relay Module         | External device control interface |

---

## Software and Technologies

**Programming**

* Embedded C

**Microcontroller**

* STM32F407
* ARM Cortex-M

**RTOS**

* FreeRTOS

**Development Tools**

* STM32CubeMX
* STM32CubeIDE

**Communication**

* UART
* Serial Communication
* Wi-Fi

**IoT**

* ESP32
* ThingSpeak

**Sensors**

* DHT11
* Soil Moisture Sensor
* LDR

---

## RTOS Design

FreeRTOS is used to organize the application into independent tasks and provide predictable execution of different system operations.

The RTOS implementation involves:

* Task creation and management
* Task scheduling
* Task priorities
* Periodic sensor acquisition
* Data processing
* Communication handling

This approach improves the modularity and responsiveness of the embedded application.

---

## Communication Flow

```text
DHT11 / Soil Moisture / LDR
            │
            ▼
       STM32F407
            │
            │ UART
            ▼
          ESP32
            │
            │ Wi-Fi
            ▼
       ThingSpeak
```

The STM32F407 acquires and processes sensor data. The processed information is transmitted to the ESP32 through UART. The ESP32 connects to the internet and uploads the data to ThingSpeak for remote monitoring.

---

## IoT Monitoring

ThingSpeak is used to visualize the sensor data remotely.

Example serial output:

```text
Received: LDR=2, Moist=3731
ThingSpeak Upload Successful
```

This confirms successful communication between the embedded controller and IoT layer and successful data transmission to the ThingSpeak platform.

---

## My Contribution

My primary responsibility in the project was the **IoT and communication layer**.

Key contributions included:

* Implemented ESP32 Wi-Fi connectivity.
* Developed UART-based communication between STM32F407 and ESP32.
* Worked on transferring sensor data from STM32 to ESP32.
* Integrated ThingSpeak for cloud-based monitoring.
* Configured ThingSpeak channel and API parameters.
* Implemented sensor-data upload to ThingSpeak.
* Worked on DHT11 and soil moisture sensor interfacing.
* Monitored sensor data through serial output.
* Debugged sensor, Wi-Fi, and ThingSpeak communication issues.

---

## Challenges and Debugging

### Sensor Reading Reliability

The DHT11 occasionally returned incorrect or default values.

**Debugging approach:**

* Verified sensor wiring and power supply.
* Checked GPIO configuration.
* Verified sensor initialization.
* Reviewed timing and communication logic.
* Used serial output to validate readings.

### Wi-Fi Connectivity

Intermittent Wi-Fi connectivity affected IoT data transmission.

**Debugging approach:**

* Verified network configuration.
* Added connection checks.
* Reviewed connection and retry logic.
* Tested communication using serial output.

### ThingSpeak Data Upload

Data uploads were occasionally unsuccessful.

**Debugging approach:**

* Verified ThingSpeak channel configuration.
* Checked API key.
* Verified network connectivity.
* Monitored upload responses through serial output.

---

## Repository Structure

```text
iot-greenhouse-monitoring/
│
├── Documentation/
│
├── ESP32/
│   └── Final_esp_code/
│
├── Images/
│
├── STM32/
│   └── ProjectRTOS/
│
├── Tests/
│
├── .gitignore
│
└── README.md
```

---

## Documentation

Detailed project documentation is available in the [`Documentation`](./Documentation) directory.

Source code for the STM32 and ESP32 components is available in their respective directories.

Project images and monitoring results are available in the [`Images`](./Images) directory.

---

## Future Improvements

Potential enhancements include:

* Remote actuator control through the IoT platform.
* Real-time alerts and notifications.
* Mobile application integration.
* Additional environmental sensors.
* Historical data analysis.
* Predictive monitoring using machine learning.
* Improved power management.

---

## Project Information

**Project:** IoT and RTOS-Based Greenhouse Monitoring System
**Domain:** Embedded Systems | RTOS | IoT
**Course:** PG-DESD / PGCP-ESD
**Institute:** SunBeam Institute of Information Technology, Pune-Karad

---

## Author

**Prapti Rajendra Dhote**

BE – Information Technology
PG-DESD – Embedded System Design

**Interests:** Embedded Systems | Firmware Development | RTOS | IoT

---

## Technical Keywords

`Embedded C` `STM32F407` `FreeRTOS` `ESP32` `UART` `DHT11` `LDR` `Soil Moisture` `ThingSpeak` `IoT` `RTOS` `Embedded Systems` `Firmware Development`

---

## Repository

[GitHub Repository](https://github.com/praptidhote/iot-greenhouse-monitoring)
