# New Year Countdown 2027
A New Year Countdown Timer using an Arduino Nano, I2C OLED, LEDs, buzzer, &amp; pushbuttons.

---

## 🚀 How It Works

You adjust the countdown to the amount of time you want by pressing the button once to +10 seconds and twice to -10 seconds. Once you are satisfied with the countdown time, you hold the button down for >3 seconds and the countdown will begin. The LEDs will flash in a pattern up until 10 seconds. When there is <= 10 seconds left on the countdown, **all** of the LEDs will flash and there will be a beep for each second. Once the countdown reaches 0, Happy New Year shows on the OLED, a sound effect is played, and the LEDs will keep flashing & the RGB LED will change colors constantly.

### Hardware
- **Development Board:** Arduino Nano
- **Main Components:** LEDs + I2C SSD1309 OLED
- **Software:** Arduino IDE

### Cool Features
- Sound effects
- Adjustable countdown

---

## ⚙️ Setup Instructions

1. Install the Arduino IDE.
2. Install the **Adafruit_GFX** library (version 2.0.1 used).
3. Install the **DIYables_OLED_SSD1309** library (version 1.0.2 used).
4. Connect the components according to the wiring diagram and pinout table.
5. Open `New_Year_Countdown_2027.ino`.
6. Select Arduino Nano (or other, but you'd have to change the wiring for the pins) as the board and upload the sketch.

Make sure the required libraries are installed before compiling.

---

## 📊 Circuit Layouts

### Wiring Diagram

[![New Year Countdown 2027](New_Year_Countdown_2027.png)](New_Year_Countdown_2027.png)

A Wire Pinout Table has been also been made for ease of creating this project yourself:
## 🔌 Wiring Pinout

| Component | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| RGB LED `R` | `A0` | Connection |
| RGB LED `-` | `GND` | Ground |
| RGB LED `G` | `A2` | Connection |
| RGB LED `B` | `A3` | Connection |
| Red LED 1 `+` | `D12` | Connection |
| Red LED 1 `-` | `GND` | Ground |
| Red LED 2 `+` | `D11` | Connection |
| Red LED 2 `-` | `GND` | Ground |
| Red LED 3 `+` | `D10` | Connection |
| Red LED 3 `-` | `GND` | Ground |
| Yellow LED 1 `+` | `D9` | Connection |
| Yellow LED 1 `-` | `GND` | Ground |
| Yellow LED 2 `+` | `D8` | Connection |
| Yellow LED 2 `-` | `GND` | Ground |
| Yellow LED 3 `+` | `D7` | Connection |
| Yellow LED 3 `-` | `GND` | Ground |
| Green LED 1 `+` | `D6` | Connection |
| Green LED 1 `-` | `GND` | Ground |
| Green LED 2 `+` | `D5` | Connection |
| Green LED 2 `-` | `GND` | Ground |
| Green LED 3 `+` | `D4` | Connection |
| Green LED 3 `-` | `GND` | Ground |
| Blue LED 1 `+` | `D3` | Connection |
| Blue LED 1 `-` | `GND` | Ground |
| Blue LED 2 `+` | `D2` | Connection |
| Blue LED 2 `-` | `GND` | Ground |
| Blue LED 3 `+` | `D0` | Connection |
| Blue LED 3 `-` | `GND` | Ground |
| I2C SSD1309 OLED `GND` | `GND` | Ground |
| I2C SSD1309 OLED `VCC` | `5V` | Power |
| I2C SSD1309 OLED `SDA` | `A4` | I2C Connection |
| I2C SSD1309 OLED `SCL` | `A5` | I2C Connection |
| Passive Buzzer `+` | `D13` | Connection |
| Passive Buzzer `-` | `GND` | Ground |

**Note: For Blue LED 3, before uploading, disconnect the wire that is connected to D0. This is because D0 is the Arduino Nano's RX pin, and leaving it connected may cause interference with the upload.**

### Schematic

Below is the schematic generated in Tinkercad:

[![Schematic](Schematic.png)](Schematic.png)

*Schematic coming soon*

---

### 🕹️ Wokwi Simulation

[Click here to open the simulation](https://wokwi.com/projects/484977998779555841)

## 🖼️ Project Photo

See the project (may have some issues viewing it on desktop):

[![New Year Countdown 2027](New_Year_Countdown_2027_Image.png)](New_Year_Countdown_2027_Image.png)

## 🎥 Video Demonstration

Watch the project in action + an explanation of the build:

[▶ Watch the Video](Not ready yet)

[▶ Watch the Short Demo](https://www.youtube.com/shorts/Xe9XNC1TTW0)

---

## 📁 Repository Contents

- `New_Year_Countdown_2027.ino` — Arduino source code
- `README.md` — Project documentation
- `LICENSE` — Apache License 2.0
- `New_Year_Countdown_2027_Image.png` — Project photo
- `New_Year_Countdown_2027.png` — Wiring Diagram
- `Schematic.png` — Coming Soon!

---

## 🛠️ Components Used

- Arduino Nano Board
- LEDs
- RGB LEDs
- 220Ω Resistor
- I2C SSD1309 OLED
- Pushbutton
- Passive Buzzer
- Jumper wires

---

## 💡 What I Learned

I learned how to manage the amount of pins I used. Because this project needed a lot of LEDs, I needed many pins. In the future, I may use charlieplexing to control lots of LEDs instead of 1 pin for each LED. 

---
## 📜 License

This project is licensed under the Apache License 2.0.

