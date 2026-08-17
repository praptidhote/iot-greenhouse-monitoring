# IoT and RTOS-Based Greenhouse Monitoring System

An embedded IoT project for real-time greenhouse monitoring using an STM32F407 microcontroller, FreeRTOS, ESP32, environmental sensors, UART communication, and ThingSpeak cloud monitoring.

The system acquires sensor data through the STM32, processes the readings using an RTOS-based architecture, displays selected values locally on an LCD, and transfers sensor data to an ESP32 for Wi-Fi-based cloud monitoring.

---

## Project Overview

Traditional greenhouse monitoring can require continuous manual observation of environmental conditions.

This project demonstrates an embedded monitoring architecture that combines:

- STM32F407-based sensor acquisition and processing
- FreeRTOS-based task management
- Environmental sensor interfacing
- UART communication between STM32 and ESP32
- ESP32 Wi-Fi connectivity
- ThingSpeak cloud monitoring
- LCD-based local visualization
- Relay-based actuator control concept

The implemented system was tested for continuous sensor acquisition, STM32-to-ESP32 communication, LCD output, and ThingSpeak data upload.

The project report identifies the overall communication path as:

**Sensors → STM32 → UART → ESP32 → Wi-Fi → ThingSpeak**

---

## System Architecture

```text
             Environmental Sensors
                     |
                     v
              +-------------+
              |  STM32F407  |
              |             |
              | Sensor Data  |
              | Processing   |
              | FreeRTOS     |
              +------+------+
                     |
                   UART
                     |
                     v
              +-------------+
              |    ESP32    |
              |             |
              | Wi-Fi       |
              | Data Upload |
              +------+------+
                     |
                  Internet
                     |
                     v
              +-------------+
              | ThingSpeak  |
              |   Cloud     |
              +------+------+
                     |
                     v
             Remote Monitoring
