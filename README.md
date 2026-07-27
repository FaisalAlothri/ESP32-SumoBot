# ESP32 SumoBot

An autonomous SumoBot built using an ESP32-S3, VL53L4CD time-of-flight
sensor, servo-mounted scanner and two DC motors.

## Hardware

- ESP32-S3
- VL53L4CD ToF sensor
- Servo motor
- Dual motor driver
- Two DC geared motors

## Current Logic

- The servo scans from 30° to 150°.
- The distance sensor searches for an opponent.
- The robot turns toward the detected opponent.
- The motors drive forward to push the opponent.

## Pin Configuration

### Sensor
- SDA: GPIO 13
- SCL: GPIO 12

### Servo
- Signal: GPIO 10

### Motors
- ENA: GPIO 4
- IN1: GPIO 5
- IN2: GPIO 6
- ENB: GPIO 7
- IN3: GPIO 15
- IN4: GPIO 16
