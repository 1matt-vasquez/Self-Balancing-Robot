// (c) Michael Schoeffler 2017
// GY-521 (MPU6050) Raw Data Example

#include <Wire.h>

const int MPU_ADDR = 0x68;  // MPU6050 I2C address

int16_t accelerometer_x, accelerometer_y, accelerometer_z;
int16_t gyro_x, gyro_y, gyro_z;
int16_t temperature;
int initialAngle;
int angle;
char tmp_str[7];

char* convert_int16_to_str(int16_t i)
{
  sprintf(tmp_str, "%6d", i);
  return tmp_str;
}

 

void setup()
{
  Serial.begin(9600);
  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);     // PWR_MGMT_1 register
  Wire.write(0);        // Wake up MPU6050
  Wire.endTransmission(true);
  initialAngle = Wire.read() << 8 | Wire.read();
}

void loop()
{
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);     // Starting register ACCEL_XOUT_H
  Wire.endTransmission(false);

  Wire.requestFrom(MPU_ADDR, 14, true);

  accelerometer_x = Wire.read() << 8 | Wire.read();
  accelerometer_y = Wire.read() << 8 | Wire.read();
  accelerometer_z = Wire.read() << 8 | Wire.read();

  temperature = Wire.read() << 8 | Wire.read();

  gyro_x = Wire.read() << 8 | Wire.read();
  gyro_y = Wire.read() << 8 | Wire.read();
  gyro_z = Wire.read() << 8 | Wire.read();
  angle = (accelerometer_x - 2800)/166.67
  Serial.print("aX = ");
  Serial.print(angle);

 

  Serial.println();

  delay(100);
}