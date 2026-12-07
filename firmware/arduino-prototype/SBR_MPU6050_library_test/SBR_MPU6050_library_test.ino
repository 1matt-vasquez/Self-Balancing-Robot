// C++ code
// Self balancing robot code for Arduino

// adding libraries
#include "Wire.h"
#include <MPU6050_light.h>

// setting up variables
int LM1 = 10; // IN1 pin for left motor
int LM2 = 9;  // IN2 pin for left motor
int RM1 = 5;  // IN4 pin for right motor
int RM2 = 4;  // IN3 pin for right motor

int Lspeed = 11;
int Rspeed = 3;

float U = 0; // control signal
float Kp = 20;  // Proportional gain
float Ki = 0.5; // Integral gain
float Kd = 0.5; // Derivative gain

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
    while (status != 0) {Serial.print("Waiting for MPU6050... "); delay(1000);}         // wait until the sensor is ready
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
float getAngle()
{
    mpu.update();
    return mpu.getAngleY(); // return the current angle of the robot
}

// Main loop
void loop()
{
  float angle = getAngle(); // getting the current angle of the robot
  Serial.print("Angle: ");
  Serial.println(angle);
  delay(10); // small delay for stability
}

