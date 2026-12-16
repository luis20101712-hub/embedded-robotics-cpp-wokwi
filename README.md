# embedded-robotics-cpp-wokwi
Progressive C++ and Arduino firmware modules for an autonomous mobile robot, simulated in Wokwi.
# Autonomous Robot Firmware (C++ / Arduino)

Progressive embedded systems and robotics firmware built from scratch in C++ and simulated in Wokwi. This repository documents the incremental development of control modules for an autonomous mobile robot, moving from basic sensor telemetry to state-machine navigation and serial command calibration.

## Project Roadmap

- [x] **Module 01: Multi-Sensor Telemetry & Non-Blocking Alerts** (`01-sensor-telemetry/`)
  - Object-oriented `SensorDistancia` driver, moving average noise filtering, minimum-distance threat detection, and non-blocking `millis()` alarms.
- [ ] **Module 02: Finite State Machine (FSM) Obstacle Avoidance** (`02-state-machine-navigation/`)
  - Autonomous navigation logic using `enum` + `switch-case` states and class composition (`Robot`, `Sensor`, `Motor`).
- [ ] **Module 03: Serial Command & Calibration Interface** (`03-serial-command-station/`)
  - Real-time parameter tuning via Serial parsing and pointer/reference configuration.

## Tech Stack
- **Language:** C++ (Arduino Framework)
- **Simulation:** Wokwi Electronics Simulator
- **Core Concepts:** Object-Oriented Programming (OOP), Non-blocking timing (`millis()`), Digital Signal Filtering, Finite State Machines (FSM).
