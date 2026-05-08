<div align="center">

# 🐟 Smart Feeder IoT
### ESP32-Based Automatic Pet Feeding System with Blynk Integration

An IoT-based smart feeding system capable of scheduled and manual feeding control using ESP32 and Blynk.

</div>

---

# 📌 Overview 

Smart Feeder IoT is an automatic feeding system designed to provide accurate and scheduled food dispensing for pets or fish.  
The system uses an ESP32 microcontroller connected to the Blynk IoT platform, allowing users to control feeding remotely through a smartphone application.

The project includes:

- Real-time feeding control
- Automatic scheduling
- Gram-based feeding calibration
- WiFi auto-configuration
- Remote WiFi reset
- EEPROM data persistence

---

# ✨ Features

- 📱 Remote control using Blynk IoT
- ⏰ Up to 5 automatic feeding schedules
- ⚖️ Adjustable food portion (gram-based)
- 🔧 Automatic calibration system
- 💾 EEPROM-based calibration storage
- 🌐 WiFiManager auto setup portal
- 🔄 WiFi reset directly from Blynk
- 🕒 RTC synchronization using Blynk server
- 🛡️ Double-trigger prevention system

---

# 🛠️ Hardware Components

| Component | Description |
|---|---|
| ESP32 | Main microcontroller |
| Motor Driver | DC motor controller |
| DC Gear Motor | Feeding mechanism motor |
| Power Supply | 5V–12V input |
| Feeder Mechanism | Food dispensing mechanism |
| Smartphone | Blynk application control |

---

# 📚 Required Libraries

Install the following libraries in Arduino IDE:

```cpp
WiFi.h
BlynkSimpleEsp32.h
WidgetRTC.h
EEPROM.h
TimeLib.h
WiFiManager.h
```

---

# ⚙️ Pin Configuration

| ESP32 Pin | Function |
|---|---|
| GPIO 25 | RPWM |
| GPIO 27 | LPWM |
| GPIO 26 | REN |
| GPIO 17 | LEN |

---

# 📲 Blynk Virtual Pins

| Virtual Pin | Function |
|---|---|
| V0 | Feed Now |
| V1 | Food Portion Slider |
| V2 | Timer 1 |
| V3 | Timer 2 |
| V4 | Timer 3 |
| V5 | Timer 4 |
| V6 | Timer 5 |
| V7 | Start Calibration |
| V8 | Calibration Weight Input |
| V9 | Reset WiFi |

---

# 🚀 Installation

## 1️⃣ Clone the Repository

```bash
git clone https://github.com/rakaaksara62/smart-feeder-iot.git
```

---

## 2️⃣ Open the Project

Open the `blynkautofeeder.ino` file using Arduino IDE.

---

## 3️⃣ Install ESP32 Board

Add the ESP32 board manager URL:

```txt
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

Then install the ESP32 board from Board Manager.

---

## 4️⃣ Install Required Libraries

Install all required libraries using Arduino IDE Library Manager.

---

## 5️⃣ Configure Blynk Credentials

Replace the following lines with your own credentials:

```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
```

---

## 6️⃣ Upload the Code

- Select the ESP32 board
- Select the correct COM port
- Click Upload

---

# 🌐 Initial WiFi Setup

When powered on for the first time, ESP32 will create a WiFi hotspot:

```txt
SmartFeeder-Setup
```

### Setup Steps

1. Connect your smartphone or laptop to the hotspot
2. Open the captive portal
3. Enter your WiFi credentials
4. ESP32 will automatically restart and connect

---

# ⚖️ Calibration Process

The calibration feature ensures accurate food dispensing.

### Steps

1. Press the **Calibration** button in Blynk
2. The motor will run for 5 seconds
3. Measure the dispensed food using a scale
4. Input the measured weight into the app
5. The system automatically calculates grams-per-second

Calibration data is stored permanently in EEPROM.

---

# ⏰ Automatic Scheduling

The system supports:

- Up to 5 feeding schedules
- Day selection
- RTC-based timing
- Automatic trigger protection

---

# 🔄 WiFi Reset Feature

The WiFi credentials can be reset remotely from Blynk.

### Steps

1. Press the **Reset WiFi** button
2. ESP32 will restart
3. Previous WiFi credentials will be erased
4. Setup mode will appear again

---

# 🧠 System Flow

```txt
Boot System
     ↓
Connect to WiFi
     ↓
RTC Synchronization
     ↓
Standby Mode
     ↓
Manual / Scheduled Trigger
     ↓
Calculate Motor Duration
     ↓
Motor ON
     ↓
Timeout
     ↓
Motor OFF
```

---

# 👨‍💻 Author

**Raka Khairan Taqi Aksara**  
Electrical Engineering Student  
Universitas Sultan Ageng Tirtayasa

---

# 📜 License

This project is licensed under the MIT License.
