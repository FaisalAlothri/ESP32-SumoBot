#include <Arduino.h>
#include <Wire.h>
#include <VL53L4CD.h>
#include <ESP32Servo.h>

// =====================================================
// VL53L4CD ToF sensor
// =====================================================
constexpr int SENSOR_SDA = 13;
constexpr int SENSOR_SCL = 12;

constexpr uint16_t DETECTION_DISTANCE_MM = 100;

VL53L4CD sensor;

// =====================================================
// Servo
// =====================================================
constexpr int SERVO_PIN = 10;

constexpr int SERVO_LEFT = 30;
constexpr int SERVO_RIGHT = 150;

constexpr int SERVO_STEP_DELAY_MS = 10;

Servo scanServo;

int servoAngle = SERVO_LEFT;
int servoDirection = 1;

// =====================================================
// Motor-driver pins
// =====================================================

// Left motor
constexpr int ENA = 4;
constexpr int IN1 = 5;
constexpr int IN2 = 6;

// Right motor    
constexpr int ENB = 7;
constexpr int IN3 = 15;
constexpr int IN4 = 16;

// =====================================================
// Motor functions
// =====================================================

void stopMotors()
{
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void driveForward()
{
  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Enable both motors
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);
}

// =====================================================
// Servo sweep
// =====================================================

void updateServo()
{
  servoAngle += servoDirection;

  if (servoAngle >= SERVO_RIGHT)
  {
    servoAngle = SERVO_RIGHT;
    servoDirection = -1;
  }
  else if (servoAngle <= SERVO_LEFT)
  {
    servoAngle = SERVO_LEFT;
    servoDirection = 1;
  }

  scanServo.write(servoAngle);
}

// =====================================================
// Setup
// =====================================================

void setup()
{
  Serial.begin(115200);
  delay(1000);

  // -------------------------
  // Motor setup
  // -------------------------
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();

  // -------------------------
  // Servo setup
  // -------------------------
  scanServo.setPeriodHertz(50);
  scanServo.attach(SERVO_PIN, 500, 2400);
  scanServo.write(servoAngle);

  // -------------------------
  // I2C setup
  // -------------------------
  Wire.begin(SENSOR_SDA, SENSOR_SCL);
  Wire.setClock(400000);

  sensor.setBus(&Wire);

  Serial.println("Starting VL53L4CD sensor...");

  if (!sensor.init())
  {
    Serial.println("ERROR: VL53L4CD not detected.");

    while (true)
    {
      stopMotors();
      delay(1);
    }
  }

  sensor.setRangeTiming(100, 0);
  sensor.startContinuous();

  Serial.println("Sensor, servo and motors ready.");
}

// =====================================================
// Main loop
// =====================================================

void loop()
{
  // Move servo one degree
  updateServo();

  // Read ToF sensor
  sensor.read();

  uint16_t distance = sensor.ranging_data.range_mm;

  // Print results
  Serial.print("Servo angle: ");
  Serial.print(servoAngle);

  Serial.print(" degrees | Distance: ");
  Serial.print(distance);

  Serial.println(" mm");

  // Drive forward when an opponent is close
  if (distance > 0 && distance <= DETECTION_DISTANCE_MM)
  {
    driveForward();
  }
  else
  {
    stopMotors();
  }

  delay(SERVO_STEP_DELAY_MS);
}
