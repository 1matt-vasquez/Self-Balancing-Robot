// C++ code
//
int LM1 = 10;
int LM2 = 9;
int RM1 = 5;
int RM2 = 4;

int Lcontrol = 11;
int Rcontrol = 3;

void setup()
{
  pinMode(LM1, OUTPUT);
  pinMode(LM2, OUTPUT);
  pinMode(RM1, OUTPUT);
  pinMode(RM2, OUTPUT);
  pinMode(Lcontrol, OUTPUT);
  pinMode(Rcontrol, OUTPUT);
  Serial.begin(9600);
}
void backward()
{
  analogWrite(Lcontrol, 255);
  analogWrite(Rcontrol, 255);
  digitalWrite(LM1, HIGH);
  digitalWrite(RM1, HIGH);
  digitalWrite(LM2, LOW);
  digitalWrite(RM2, LOW);
}

void forward()
{
  analogWrite(Lcontrol, 255);
  analogWrite(Rcontrol, 255);
  digitalWrite(LM2, HIGH);
  digitalWrite(RM2, HIGH);
  digitalWrite(LM1, LOW);
  digitalWrite(RM1, LOW);
}

void stop()
{
  analogWrite(Lcontrol, 0);
  analogWrite(Rcontrol, 0);
  digitalWrite(LM2, LOW);
  digitalWrite(RM1, LOW);
  digitalWrite(LM1, LOW);
  digitalWrite(RM2, LOW);
}
  
void loop()
{
  forward();
  delay(1000);
  stop();
  delay(1000);
  backward();
  delay(1000);
  stop();
  delay(1000);
 }
