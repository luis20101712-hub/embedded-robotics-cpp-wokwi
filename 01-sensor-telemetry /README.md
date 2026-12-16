# Module 01: Multi-Sensor Telemetry & Non-Blocking Alerts

An Arduino C++ module that monitors three ultrasonic distance sensors (left, right, and front), filters out noisy readings, and triggers visual and audible proximity alerts without blocking program execution.

## Simulation
- **Wokwi Live Circuit:** [Paste your Wokwi link here]

## Key Technical Features
- **Object-Oriented Design (`SensorDistancia`):** Encapsulates trigger/echo pins, sensor orientation, and measurement logic inside reusable objects stored in an array.
- **Hardware Initialization Separation:** Separates pin assignment in the constructor from hardware configuration in `iniciar()` (called inside `setup()`).
- **Moving Average Filter:** Averages 5 consecutive readings per sensor (`lectura()`) to prevent false triggers caused by signal noise.
- **Non-Blocking Alarm (`millis()`):** Uses `unsigned long` timestamps to blink a red RGB LED and pulse a buzzer every 200 ms in danger zones (`< 20 cm`) while continuously polling all three sensors.

## Hardware Setup (Simulated)
- **Microcontroller:** Arduino Uno
- **Sensors:** 3x HC-SR04 Ultrasonic Sensors (Pins `2/3`, `4/5`, `6/7`)
- **Indicators:** 1x Common-Cathode RGB LED with 220 Ω resistors (Pins `9`, `10`, `11`) + 1x Piezo Buzzer (Pin `8`)

## Alert Thresholds
| Minimum Distance | Status | RGB Color | Buzzer |
| :--- | :--- | :--- | :--- |
| `> 50 cm` | Safe (`seguro`) | Green | Off |
| `20 cm – 50 cm` | Caution (`peligro cercano`) | Yellow (Red + Green) | Off |
| `< 20 cm` | Danger (`peligro`) | Flashing Red (200 ms) | Pulsing 1000 Hz |
