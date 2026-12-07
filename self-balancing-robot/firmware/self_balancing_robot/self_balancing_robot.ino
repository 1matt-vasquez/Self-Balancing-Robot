/*
 * Self-Balancing Robot — template sketch
 *
 * Hardware: ESP32 devkit (WROOM-32), GY-521 (MPU-6050) over I2C,
 * DRV8833 dual H-bridge motor driver module.
 *
 * SAFETY: never connect USB and the battery at the same time. The devkit is
 * powered from the PCB's 3.3 V rail via its 3V3 pin. Flash with the battery
 * disconnected.
 *
 * Fill in the pin numbers below to match your wiring, then tune the PID gains.
 * This is a starting template, not tuned code.
 */

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// ---- Pins: set these to match your wiring ----
const int MPU_SDA = 21;  // ESP32 default I2C data — check against your board
const int MPU_SCL = 22;  // ESP32 default I2C clock — check against your board
const int AIN1 = 0;      // TODO: DRV8833 motor A input 1
const int AIN2 = 0;      // TODO: DRV8833 motor A input 2
const int BIN1 = 0;      // TODO: DRV8833 motor B input 1
const int BIN2 = 0;      // TODO: DRV8833 motor B input 2
const int STBY = 0;      // TODO: DRV8833 standby (drive high to enable)

// ---- PID gains: tune these on the robot ----
float Kp = 0.0;  // TODO
float Ki = 0.0;  // TODO
float Kd = 0.0;  // TODO

// ---- Complementary filter ----
const float FILTER_TAU = 0.5;  // seconds; matches the Python Week 3 work
float angle = 0.0;             // estimated tilt (radians)
float gyroBias = 0.0;
unsigned long lastMicros = 0;

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  Wire.begin(MPU_SDA, MPU_SCL);

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);  // enable the DRV8833

  if (!mpu.begin()) {
    Serial.println("MPU-6050 not found — check wiring");
    while (true) {
      delay(10);
    }
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  lastMicros = micros();
}

void loop() {
  // --- Timing ---
  unsigned long now = micros();
  float dt = (now - lastMicros) / 1e6;
  lastMicros = now;
  if (dt <= 0 || dt > 0.1) {
    dt = 0.01;  // guard against glitches
  }

  // --- Read the IMU ---
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  // Tilt from the accelerometer. The axis and sign depend on how the IMU is
  // mounted — verify on your robot.
  float accelAngle = atan2(accel.acceleration.x, accel.acceleration.z);

  // --- Complementary filter ---
  // Gyro axis also depends on mounting — check it matches the accel axis.
  float alpha = FILTER_TAU / (FILTER_TAU + dt);
  angle = alpha * (angle + (gyro.gyro.y - gyroBias) * dt)
        + (1.0 - alpha) * accelAngle;

  // --- PID (TODO: add integral + derivative, tune gains) ---
  float error = 0.0 - angle;  // target: upright (0 radians)
  float output = Kp * error;  // TODO: + Ki * integral + Kd * derivative
  driveMotors(output);

  Serial.print("angle: ");
  Serial.print(angle);
  Serial.print("  output: ");
  Serial.println(output);
  delay(5);
}

// Drive both motors from one PID output (-255..255).
// TODO: check the direction signs on your robot — flip AIN/BIN if it runs backwards.
void driveMotors(float output) {
  int speed = constrain((int)output, -255, 255);
  // Motor A
  if (speed >= 0) {
    analogWrite(AIN1, speed);
    analogWrite(AIN2, 0);
  } else {
    analogWrite(AIN1, 0);
    analogWrite(AIN2, -speed);
  }
  // Motor B (same direction as A)
  if (speed >= 0) {
    analogWrite(BIN1, speed);
    analogWrite(BIN2, 0);
  } else {
    analogWrite(BIN1, 0);
    analogWrite(BIN2, -speed);
  }
}
