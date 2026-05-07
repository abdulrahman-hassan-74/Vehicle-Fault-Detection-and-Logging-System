


# 🚗 Vehicle Fault Detection and Logging System (VFDLS)
### ATmega32 Dual ECU Design

> **Embedded Systems Final Project** | EDGES For Training

---

## 📹 Demo Video

<!-- ▼▼▼ PASTE YOUR VIDEO LINK BELOW ▼▼▼ -->
https://github.com/user-attachments/assets/7893dbf1-3b6a-4500-814f-66b8d97b75b7

<!-- If uploading to GitHub, you can embed the video directly like this:
https://user-images.githubusercontent.com/YOUR_GITHUB_VIDEO_LINK_HERE
-->

> 📌 *Demo video covers: Main Menu, Start Operation, Display Values, Retrieve Faults, and Stop Monitoring.*

---

## 📋 Table of Contents

- [Overview](#overview)
- [System Architecture](#system-architecture)
- [Components](#components)
- [Communication Protocol](#communication-protocol)
- [System Workflow](#system-workflow)
- [Fault Codes (DTCs)](#fault-codes-dtcs)
- [Driver Requirements Summary](#driver-requirements-summary)
- [Project Structure](#project-structure)
- [How to Run](#how-to-run)

---

## 🔍 Overview

The **Vehicle Fault Detection and Logging System (VFDLS)** is an embedded system designed to:

- **Continuously monitor** critical vehicle subsystems
- **Detect abnormal conditions** in real-time
- **Log Diagnostic Trouble Codes (DTCs)** into external EEPROM (persistent storage)
- **Report faults** to the driver via an LCD interface

The system runs on **two ATmega32 microcontrollers** at **8 MHz**, communicating via **UART**.

---

## 🏗️ System Architecture

```
┌─────────────────────────┐         ┌──────────────────────────────┐
│       HMI ECU           │  UART   │        Control ECU           │
│     (ATmega32 #1)       │◄───────►│       (ATmega32 #2)          │
│                         │         │                              │
│  • 4×16 LCD Display     │         │  • Ultrasonic Sensor (ICU)   │
│  • 4×4 Keypad           │         │  • LM35 Temp Sensor (ADC)    │
│  • Timer Driver         │         │  • DC Motors (PWM / GPIO)    │
│  • GPIO / UART          │         │  • External EEPROM (I2C)     │
└─────────────────────────┘         └──────────────────────────────┘
```

### Layered Architecture

| Layer | HMI ECU | Control ECU |
|-------|---------|-------------|
| **Application** | Main Menu Logic | Fault Detection & Logging |
| **HAL** | Keypad, LCD | Motor, LM35, EEPROM |
| **MCAL** | GPIO, Timer, UART | GPIO, PWM, ADC, UART, I2C |

---

## 🔧 Components

### HMI ECU (ATmega32 #1)
| Component | Details |
|-----------|---------|
| Input | 4×4 Keypad |
| Output | 4×16 LCD Display |
| Communication | UART with Control ECU |
| Peripheral | Timer1 (Compare Mode) |

### Control ECU (ATmega32 #2)
| Component | Interface | Details |
|-----------|-----------|---------|
| Ultrasonic Sensor | ICU / GPIO | Trigger + Echo pins |
| LM35 Temperature Sensor | ADC | Analog channel input |
| DC Motors (Windows) | GPIO + PWM (Timer0) | 2 motors, 2 buttons each |
| External EEPROM (24C16) | I2C | Persistent DTC storage |

---

## 📡 Communication Protocol

### HMI ECU → Control ECU

| Command | Action |
|---------|--------|
| `Command 1` | Start Monitoring |
| `Command 2` | Send Live Sensor Values |
| `Command 3` | Send Logged Faults (DTCs) |
| `Command 4` | Stop Monitoring |

### Control ECU → HMI ECU

- Real-time sensor data: **Temperature**, **Distance**, **Window States**
- Stored DTCs when requested

**UART Configuration:**
```c
UART_ConfigType uart_config = {
    .bit_data  = EIGHT_BITS,
    .parity    = NO_PARITY,
    .stop_bit  = ONE_STOP_BIT,
    .baud_rate = 9600
};
UART_init(&uart_config);
```

---

## ⚙️ System Workflow

### Main Menu (LCD)
```
1. Start Operation
2. Display Values
3. Retrieve Faults
4. Stop Monitoring
```

### Key 1 — Start Operation
1. HMI sends **Start Monitoring** command to Control ECU
2. Control ECU activates all sensors and actuators
3. Fault detection and EEPROM logging begin
4. LCD shows:
```
Operation Started!
Monitoring Active...
```
5. Returns to Main Menu after 10 seconds

### Key 2 — Display Values
1. HMI requests live sensor data
2. LCD displays for 10 seconds:
```
Temp: 82 C
Distance: 40 cm
Win1: Closed Win2: Open
```
3. After 10 seconds:
```
Display again?
Press 2 = YES
Other key = MAIN MENU
```

### Key 3 — Retrieve Faults
1. HMI requests stored DTCs from Control ECU
2. Control ECU reads EEPROM and sends all logged fault codes
3. LCD scrolls through faults:
```
Logged Faults:
P001: DistanceTooClose
P002: Overheat
--End of List--
```
4. After 10 seconds, prompts to repeat or return to menu

### Key 4 — Stop Monitoring
1. HMI sends Stop command
2. Control ECU halts all monitoring
3. LCD shows:
```
System Monitoring
Stopped!
Returning to Menu...
```
4. Returns to Main Menu after 10 seconds

---

## 🚨 Fault Codes (DTCs)

| DTC Code | Error Description | Trigger Condition |
|----------|-------------------|-------------------|
| **P001** | `ACCIDENT_MIGHT_HAPPENED` | Distance < 10 cm |
| **P002** | `ENGINE_HIGH_TEMPERATURE` | Temperature > 90°C |

> ⚠️ Each fault is **logged only once** per occurrence and stored permanently in EEPROM even after power reset.

---

## 📦 Driver Requirements Summary

| Driver | ECU | Notes |
|--------|-----|-------|
| GPIO | Both | Same driver used in both ECUs |
| UART | Both | Modified to accept `UART_ConfigType*` |
| LCD | HMI ECU | 4×16, 8-bit data mode |
| Keypad | HMI ECU | 4×4 matrix keypad |
| Timer | HMI ECU | Timer0/1/2, Normal & Compare modes, ISR callbacks |
| I2C (TWI) | Control ECU | Modified to accept `TWI_ConfigType*` |
| ADC | Control ECU | Config-based, polling design |
| PWM | Control ECU | Timer0, Non-inverting, F_CPU/64 prescaler |
| DC Motor | Control ECU | Max speed via PWM |
| LM35 | Control ECU | Via ADC |
| ICU | Control ECU | For Ultrasonic sensor |
| Ultrasonic | Control ECU | Trigger + Echo |
| EEPROM | Control ECU | External 24C16 via I2C |

---

## 📁 Project Structure

```
VFDLS_Workspace/
│
├── HMI_ECU/
│   ├── Application/
│   │   └── main.c
│   ├── HAL/
│   │   ├── LCD/
│   │   └── Keypad/
│   └── MCAL/
│       ├── GPIO/
│       ├── UART/
│       └── Timer/
│
├── Control_ECU/
│   ├── Application/
│   │   └── main.c
│   ├── HAL/
│   │   ├── Motor/
│   │   ├── LM35/
│   │   ├── EEPROM/
│   │   └── Ultrasonic/
│   └── MCAL/
│       ├── GPIO/
│       ├── UART/
│       ├── ADC/
│       ├── PWM/
│       ├── I2C/
│       └── ICU/
│
└── Proteus_Simulation/
    └── VFDLS.pdsprj
```

---

## 🚀 How to Run

### Requirements
- **AVR-GCC** toolchain
- **Eclipse IDE** for Embedded C/C++
- **Proteus 8** (for simulation)
- **AVRDude** or equivalent programmer

### Steps

1. Clone or extract the project ZIP file
2. Open **Eclipse** and import both projects (`HMI_ECU` and `Control_ECU`) from the workspace
3. Set **F_CPU = 8000000UL** (8 MHz) in project settings
4. Build both projects
5. Flash `HMI_ECU.hex` to ATmega32 #1
6. Flash `Control_ECU.hex` to ATmega32 #2
7. Alternatively, open the **Proteus simulation** file and load the hex files to simulate

---

## 👨‍💻 Team

> Developed as part of the **Embedded Systems Diploma** at **EDGES For Training**

---

*"Our Edge Is Your Success"* — EDGES For Training Team
