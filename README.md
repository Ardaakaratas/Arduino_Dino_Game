# Arduino 16x2 I2C LCD Dino Game

An embedded system game built using an Arduino Uno, a 16x2 I2C LCD display, a push button, and a buzzer. This project was developed to practice the I2C communication protocol, custom 5x8 pixel character creation on an LCD, and `millis()`-based timing.

## Components Used
- Arduino Uno
- 16x2 I2C LCD Display (`0x27` address)
- 1× Push Button
- 1× Buzzer
- Breadboard and jumper wires

## Pin Connections

**16x2 I2C LCD Display**
- **VCC:** 5V
- **GND:** GND
- **SDA:** A4
- **SCL:** A5

**Push Button**
- **Signal:** Digital Pin 2 (`INPUT_PULLUP`)
- **Other Leg:** GND

**Buzzer**
- **Positive (+):** Digital Pin 3
- **Negative (-):** GND

## Features
- Custom 5x8 character matrices using `LiquidCrystal_I2C` (dinosaur, 3 different cactus sizes, and a bird)
- Smooth `millis()`-based game loop and collision detection
- Score tracking with progressively increasing game speed
- Start, jump, and game-over sound effects via buzzer

## Required Libraries
- `Wire.h` (built into Arduino IDE)
- `LiquidCrystal_I2C.h`
  
## DEMO OYNANIŞ
- https://github.com/user-attachments/assets/739b7f81-23dd-4fed-8ab9-f50fbaf77de9
