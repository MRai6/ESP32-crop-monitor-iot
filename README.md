# ESP32 Crop Stress Monitor 🌱

An IoT + embedded systems project that monitors crop stress using an ESP32, DHT11 sensor, TFT display, I2C keypad, NeoPixel LED, and a buzzer, and logs data to ThingSpeak.

## 🔧 Features

- Reads **temperature** and **humidity** using DHT11.
- Lets you select the **crop type** (Rice / Cotton / Veg) using an I2C keypad.
- Computes a **stress level** (SAFE / WARNING / CRITICAL) based on crop-specific thresholds.
- Shows live readings and status on a **TFT display**.
- Uses a **NeoPixel LED** and **buzzer** for visual + audio alerts.
- Sends data (temperature, humidity, stress level, crop type) to **ThingSpeak** periodically.

## 🧱 Hardware Used

- ESP32 development board  
- DHT11 temperature & humidity sensor  
- TFT display (using `TFT_eSPI` library)  
- I2C keypad (`I2CKeyPad` module)  
- NeoPixel / WS2812 LED  
- Buzzer  
- Jumper wires, breadboard, power supply, etc.

## 🧪 Crop Profiles

The system currently supports three crop profiles:

- **Rice**  
- **Cotton**  
- **Veg** (generic vegetables)

Each crop has its own temperature and humidity limits.  
You can fine-tune these limits using the keypad:

- Key `1` → select Rice  
- Key `2` → select Cotton  
- Key `3` → select Veg  

Threshold adjustment:

- Key `A` → decrease temperature limit, increase humidity limit  
- Key `B` → increase temperature limit, decrease humidity limit  

## 🖥️ Display & Alerts

- The TFT shows:
  - Selected crop
  - Current temperature
  - Current humidity
  - Stress status: `SAFE`, `WARNING`, or `CRITICAL`
- The NeoPixel:
  - Green  → SAFE  
  - Orange → WARNING  
  - Red (with random intensity) → CRITICAL  
- The buzzer:
  - Off in SAFE and WARNING  
  - On in CRITICAL  

## ☁️ ThingSpeak Integration

The ESP32 connects to WiFi and periodically sends data to a ThingSpeak channel:

- Field 1 → Temperature  
- Field 2 → Humidity  
- Field 3 → Stress level (0 = SAFE, 1 = WARNING, 2 = CRITICAL)  
- Field 4 → Crop type index (0 = Rice, 1 = Cotton, 2 = Veg)

Update interval: ~15 seconds (configurable in the code).

> ⚠️ **Important:**  
> Replace the example `ssid`, `password`, `channelID`, and `writeAPI` in the code with **your** WiFi and ThingSpeak credentials before flashing.  
> Do **not** commit your real WiFi password or private API keys to a public repository.

## 📁 Project Structure

Example structure for this repo:

```text
.
├── src/
│   └── crop_monitor.ino      # Main ESP32 + ThingSpeak code
├── images/
│   ├── setup.jpg             # Hardware setup photo
│   ├── tft_safe.jpg          # SAFE status photo
│   └── tft_critical.jpg      # CRITICAL status photo
└── README.md                 # This file
