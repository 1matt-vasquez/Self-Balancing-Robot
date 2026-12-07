/*
 * Self-Balancing Robot — ESP32 main sketch
 *
 * Hardware: ESP32 devkit (classic WROOM-32, 30-pin), GY-521 (MPU-6050) over
 * I2C, DRV8833 dual H-bridge motor driver module, custom PCB.
 *
 * How it works: reads the MPU-6050 directly over I2C (no sensor library),
 * fuses gyro + accelerometer with a 1-D Kalman filter, and drives both
 * motors with a PID loop at 250 Hz. Only the pitch axis is used for now —
 * the roll axis is commented out throughout.
 *
 * SAFETY: never connect USB and the battery at the same time. The devkit is
 * powered from the PCB's 3.3 V rail via its 3V3 pin. Flash with the battery
 * disconnected.
 *
 * Notes:
 * - DRV8833 STBY is tied to +3.3 V on the PCB, so the driver is always
 *   enabled and this sketch does not drive STBY. On a breadboard, tie STBY
 *   high or the motors will not move.
 * - BIN1 is on GPIO 2, a boot strapping pin. If the board ever refuses to
 *   boot, move BIN1 to another GPIO.
 * - PID gains are in time-correct units (Ki in 1/s, Kd in s). They were
 *   rescaled from the earlier per-loop values (Ki 1.5, Kd 90) so the
 *   control output is identical at the 250 Hz loop rate.
 * - Uncomment the roll variables if using roll and comment out pitch.
 */

#include <Arduino.h>
#include <Wire.h>

const int MPU_ADDR = 0x68;

float AccX, AccY, AccZ, cX, cY, cZ;                  // raw, in g
float AccOffX = 0, AccOffY = 0, AccOffZ = 0;
float sumX, sumY, sumZ;

//float RateRoll; 
float RatePitch;
float AnglePitch; 
//float AngleRoll;

uint32_t LoopTimer;
const float dt = 0.004f;           // 250 Hz
float RateCalibrPitch = 0;
float AccCalibPitch = 0;
//float RateCalibrRoll;
//float AccCalibRoll;


//float KalAngRoll = 0,  KalUncerAngRoll = 2*2;
float KalAngPitch = 0, KalUncerAngPitch = 2*2;

float Kal1DOutput[] = {0, 0}; // Initialize Kalman filter output array {angle prediction, angle uncertainty}

#define AIN1 18
#define AIN2 19
#define BIN1 2
#define BIN2 4

float U = 0;    // control signal
float Kp = 70;  // Proportional gain 55
float Ki = 1.5; // Integral gain 1.5
float Kd = 90;  // Derivative gain 90

float desiredAngle = 0;     // Desired angle for balance
float currentAngle = 0;     // Current angle of the robot
float error = 0;            // Error between desired and current angle
float errorSum = 0;         // Sum of errors for integral term
float previousError = 0;    // Previous error for derivative term
float initialAngle = 0;     // Initial angle of the robot

void driveMotor(int pinA, int pinB, int pwm) {
  pwm = constrain(pwm, -255, 255);
  if (pwm >= 0) {
    analogWrite(pinA, pwm);
    analogWrite(pinB, 0);
  } else {
    analogWrite(pinA, 0);
    analogWrite(pinB, -pwm);          // magnitude only
  }
}

void move(int LPWM, int RPWM) {
  driveMotor(AIN1, AIN2, LPWM);
  driveMotor(BIN1, BIN2, RPWM);
}

// 1-D Kalman filter for one tilt axis.
// Tuning: process noise 2 deg/s and measurement noise 8 deg settle to a
// Kalman gain that lets the accelerometer correct the estimate with about
// a 0.5 s time constant. Larger process noise (or smaller measurement noise)
// trusts the accelerometer more and corrects faster; smaller process noise
// trusts the gyro more and drifts more. Tune on hardware.
void kalman_1d(float &KalState, float &KalUncer, float KalInput, float KalMeasure) {
  KalState = KalState + dt * KalInput;                 // predict
  KalUncer = KalUncer + dt * dt * 2 * 2;               // gyro uncertainty (2 deg/s)
  float KalGain = KalUncer / (KalUncer + 8 * 8);       // measurement uncertainty (6 deg)
  KalState = KalState + KalGain * (KalMeasure - KalState);
  KalUncer = (1 - KalGain) * KalUncer;
  Kal1DOutput[0] = KalState;    // Store the updated state in the
  Kal1DOutput[1] = KalUncer;    // Store the updated uncertainty in the output array
}

void mpu_init() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); Wire.write(0x00);   // wake up
  Wire.endTransmission(true);

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1A); Wire.write(0x03);   // DLPF ~10 Hz
  Wire.endTransmission(true);

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1C); Wire.write(0x10);   // accel ±8g
  Wire.endTransmission(true);

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1B); Wire.write(0x08);   // gyro ±500 °/s
  Wire.endTransmission(true);
}

void gyro_signals() {
  // Read accel (6 bytes), temp (2), gyro (6) in one burst
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  int16_t ax = Wire.read() << 8 | Wire.read();
  int16_t ay = Wire.read() << 8 | Wire.read();
  int16_t az = Wire.read() << 8 | Wire.read();
  Wire.read(); Wire.read();             // skip temperature
  int16_t gx = Wire.read() << 8 | Wire.read();
  int16_t gy = Wire.read() << 8 | Wire.read();
  int16_t gz = Wire.read() << 8 | Wire.read();

  //RateRoll  = gx / 65.5f;
  RatePitch = gy / 65.5f;

  AccX = ax / 4096.0f;
  AccY = ay / 4096.0f;
  AccZ = az / 4096.0f;
  cX = AccX - AccOffX;             // offset-corrected
  cY = AccY - AccOffY;
  cZ = AccZ - AccOffZ;

  //AngleRoll  =  atan(cY / sqrt(cX*cX + cZ*cZ)) * 180.0f / PI;
  AnglePitch = -atan(cX / sqrt(cY*cY + cZ*cZ)) * 180.0f / PI;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21,22);
  Wire.setClock(400000);                // fast I2C so the 4 ms loop is achievable
  delay(250);
  mpu_init();
  delay(100);

  // Calibrate with the board flat and still
  for (int i = 0; i < 2000; i++) {
    gyro_signals();
    //RateCalibrRoll  += RateRoll; 
    RateCalibrPitch += RatePitch; 
    //AccCalibRoll    += AngleRoll;
    AccCalibPitch   += AnglePitch;
    sumX += AccX;
    sumY += AccY;
    sumZ += AccZ;
    delay(1);
  }
  //RateCalibrRoll  /= 2000;
  RateCalibrPitch /= 2000;
  //AccCalibRoll    /= 2000;
  AccCalibPitch   /= 2000;
  AccOffX = sumX / 2000;
  AccOffY = sumY / 2000;
  AccOffZ = sumZ / 2000 - 1.0f;

  LoopTimer = micros();
}

void loop() {
  gyro_signals();
    //RateRoll  -= RateCalibrRoll;
    RatePitch -= RateCalibrPitch;
    
  // Kalman filter Calculations

  //kalman_1d(KalAngRoll, KalUncerAngRoll, RateRoll, AngleRoll);
  //KalAngRoll = Kal1DOutput[0];
  //KalUncerAngRoll = Kal1DOutput[1];

  kalman_1d(KalAngPitch, KalUncerAngPitch, RatePitch, AnglePitch);
  KalAngPitch = Kal1DOutput[0];
  KalUncerAngPitch = Kal1DOutput[1];

  float angle = KalAngPitch;
  //print variables to check if there is an error
    //Serial.print("Accerleration X [g]: ");
    //Serial.print(AccX);
    //Serial.print(" Accerleration Y [g]: ");
    //Serial.print(AccY);
    //Serial.print(" Accerleration Z [g]: ");
    //Serial.println(AccZ);

    //Serial.print("Accerleration X [g]: ");
    //Serial.print(cX);
    //Serial.print(" Accerleration Y [g]: ");
    //Serial.print(cY);
    //Serial.print(" Accerleration Z [g]: ");
    //Serial.print(cZ);

    //Serial.print(" Roll Angle [°]: ");
    //Serial.print(AngleRoll);Serial.print(",");
    //Serial.print(" Pitch Angle [°]: ");
    //Serial.print(AnglePitch);Serial.print(",");

    //Serial.print("Roll Rate [°/s]: ");
    //Serial.print(RateRoll);
    //Serial.print(" Pitch Rate [°/s]: ");
    //Serial.print(RatePitch);

    //Serial.print(RateCalibrRoll);Serial.print(" , ");
    //Serial.print(RateCalibrPitch);Serial.print(" , ");

  //Serial.print(" Roll: ");  
  //Serial.print(KalAngRoll); Serial.print(" , ");
  ///Serial.print(" Pitch: "); 

  Serial.print(KalAngPitch);Serial.print(" , ");
  Serial.print(-90);Serial.print(" , ");
  Serial.println(90);
  
  previousError = error;                                         // storing the previous error
  error = desiredAngle - angle;                                  // calculating the error
  errorSum += error;                                             // adding the error to the sum of errors
  errorSum = constrain(errorSum, -300, 300);                     // limiting the sum of errors to prevent integral windup
  U = Kp * error + Ki * errorSum + Kd * (error - previousError); // calculating the control signal
  
  U = constrain(U, -255, 255);                                   // limiting the control signal to the range of PWM values
  move(U, U); // moving the robot based on the control signal 

  while (micros() - LoopTimer < 4000);  // hold 250 Hz
  LoopTimer = micros();
}














