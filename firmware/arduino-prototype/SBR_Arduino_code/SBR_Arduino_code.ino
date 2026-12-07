/*
 * Self-Balancing Robot — Arduino Uno prototype sketch
 *
 * Hardware: Arduino Uno, GY-521 (MPU-6050) over I2C, L293D motor driver,
 * DC gear motors. This is the early prototype, kept for reference — the
 * current firmware is the ESP32 version in firmware/esp32/.
 *
 * This sketch mirrors the ESP32 sketch: it reads the MPU-6050 directly over
 * I2C, fuses gyro + accelerometer with no Kalman filter.
 *
 * SAFETY: the robot stops if it leans past 45 degrees. Keep hands clear
 * of the wheels while testing.
 *
 * Notes:
 * - PID gains can be tuned manually (Kp 170, Ki 10.2, Kd 70.5). 
 */

// adding libraries
#include "Wire.h"
#include "MPU6050_light.h"

// setting up variables
int LM1 = 10; // IN1 pin for left motor
int LM2 = 9;  // IN2 pin for left motor
int RM1 = 5;  // IN4 pin for right motor
int RM2 = 4;  // IN3 pin for right motor

int Lspeed = 11;
int Rspeed = 3;

float U = 0; // control signal
float Kp = 170;  // Proportional gain
float Ki = 10.2; // Integral gain
float Kd = 70.5; // Derivative gain

float desiredAngle = 0;     // Desired angle for balance
float currentAngle = 0;     // Current angle of the robot
float error = 0;            // Error between desired and current angle
float errorSum = 0;         // Sum of errors for integral term
float previousError = 0;    // Previous error for derivative term
float initialAngle = 0;     // Initial angle of the robot

MPU6050 mpu(Wire);          // creating an object of the MPU6050 class

void setup()
{
    Serial.begin(9600);
    Wire.begin();                   // starting the I2C communication
    byte status = mpu.begin();      // initializing the MPU6050 sensor
    Serial.print("MPU6050 status: ");
    Serial.println(status);
    while (status = 0) {Serial.print("Waiting for MPU6050... "); delay(1000);}         // wait until the sensor is ready
    Serial.println("Calculating offsets, do not move the sensor");
    delay(1000);
    mpu.calcOffsets();  
    delay(100);                     // calculating offsets for the sensor
    Serial.println("Done calculating offsets");
    initialAngle = mpu.getAngleY(); // getting the initial angle of the robot

    pinMode(LM1, OUTPUT);
    pinMode(LM2, OUTPUT);
    pinMode(RM1, OUTPUT);
    pinMode(RM2, OUTPUT);
    pinMode(Lspeed, OUTPUT);
    pinMode(Rspeed, OUTPUT);
   
}

// Function
void move(int LPWM, int RPWM)
{
    digitalWrite(LM1, LPWM > 0);
    digitalWrite(LM2, LPWM < 0);
    digitalWrite(RM1, RPWM > 0);
    digitalWrite(RM2, RPWM < 0);
    analogWrite(Lspeed, abs(LPWM));
    analogWrite(Rspeed, abs(RPWM));
}

float getAngle()
{
    mpu.update();
    return mpu.getAngleY(); //- initialAngle; // return the current angle of the robot
}

// Main loop
void loop()
{
 float angle = getAngle(); // getting the current angle of the robot

 if (abs(angle) > 45)      // if the angle is greater than 30 degrees, stop the robot
 {
   stop();
   Serial.println("Robot has fallen!");
   while (1);               // stop the program
 }
  
 previousError = error;                                         // storing the previous error
 error = desiredAngle - angle;                                  // calculating the error
 errorSum += error;                                             // adding the error to the sum of errors
 errorSum = constrain(errorSum, -300, 300);                     // limiting the sum of errors to prevent integral windup
 U = Kp * error + Ki * errorSum + Kd * (error - previousError); // calculating the control signal
 U = constrain(U, -255, 255);                                   // limiting the control signal to the range of PWM values

 move(-U, -U); // moving the robot based on the control signal    

 Serial.print("Angle: ");
 Serial.print(angle);
 Serial.print(" | Control Signal: ");
 Serial.println(U);

 delay(10); // small delay for stability
}
