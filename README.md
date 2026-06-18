# ESP32 Smart Environmental Controller 🤖

An interactive, multi-mode environmental monitoring and control system built on the ESP32 platform. This project reads real-time data from temperature and light sensors, displays status updates on an OLED screen, and allows the user to switch between autonomous operation and manual control.

## ✨ Features

The system operates in three distinct modes, navigable via a dedicated hardware push-button:

* Auto Mode: Autonomous environmental response. Triggers alerts and controls LEDs automatically based on predefined thresholds (e.g., Temp > 30°C or Low Light).
* Manual Mode: Direct tactile control. Allows the user to toggle actuators (LEDs) independently using hardware buttons.
* Smart Info Mode: Analytical display. Evaluates current sensor data and displays real-time health decisions (e.g., "SAFE", "HIGH TEMP!", "LOW LIGHT") on the OLED interface.

## 🧰 Hardware Requirements

To build this project, you will need the following components:

* 1x ESP32 Development Board
* 1x 0.96" OLED Display (SSD1306, I2C)
* 1x DHT22 Temperature & Humidity Sensor
* 1x LDR (Photoresistor)
* 2x LEDs (e.g., Red and Green)
* 1x Active Buzzer
* 3x Push Buttons
* Resistors (Appropriate values for LEDs and LDR voltage divider)
* Breadboard & Jumper Wires

## 🔌 Pin Mapping

Wire your components to the ESP32 according to the following table:

| Component | ESP32 Pin | Notes / Function |
| :--- | :--- | :--- |
| DHT22 | GPIO 15 | Temperature Data |
| LDR | GPIO 34 | Analog Light Reading |
| OLED SDA | GPIO 21 | I2C Data (Default ESP32) |
| OLED SCL | GPIO 22 | I2C Clock (Default ESP32) |
| LED 1 | GPIO 2 | Actuator 1 |
| LED 2 | GPIO 5 | Actuator 2 |
| Buzzer | GPIO 4 | Audio Alerts |
| Button 1 | GPIO 12 | Mode Toggle (`INPUT_PULLUP`) |
| Button 2 | GPIO 14 | Manual LED1 Toggle (`INPUT_PULLUP`) |
| Button 3 | GPIO 27 | Manual LED2 Toggle (`INPUT_PULLUP`) |

💻 Software Dependencies

Ensure you have the following libraries installed in your Arduino IDE via the Library Manager:

* `Adafruit GFX Library`
* `Adafruit SSD1306`
* `DHT sensor library` (by Adafruit)
* `Wire` (Built-in)
