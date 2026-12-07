//Motor Pins
#define AIN1 18
#define AIN2 19
#define BIN1 2
#define BIN2 4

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


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  move(110, 110); //forward
  delay(1000);
  move(105, 105); //stop
  delay(1000);
  move(101, 101); //backward
  delay(1000);
  move(100, 100); //stop
  delay(1000);
} 