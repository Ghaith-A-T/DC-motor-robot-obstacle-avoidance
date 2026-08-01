#include <Servo.h>

Servo myServo;

// ===== L293D الأولى =====
const int ENA1 = 5;
const int IN1 = 2;
const int IN2 = 3;

const int ENB1 = 6;
const int IN3 = 4;
const int IN4 = 7;

// ===== L293D الثانية =====
const int ENA2 = 9;
const int IN5 = 8;
const int IN6 = 10;

const int ENB2 = 11;
const int IN7 = 12;
const int IN8 = 13;

// ===== Servo =====
const int servoPin = A0;

// ===== Ultrasonic =====
const int trigPin = A1;
const int echoPin = A2;

long duration;
int distance;

void setup()
{
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(IN5, OUTPUT);
  pinMode(IN6, OUTPUT);
  pinMode(IN7, OUTPUT);
  pinMode(IN8, OUTPUT);

  pinMode(ENA1, OUTPUT);
  pinMode(ENB1, OUTPUT);
  pinMode(ENA2, OUTPUT);
  pinMode(ENB2, OUTPUT);

  analogWrite(ENA1,255);
  analogWrite(ENB1,255);
  analogWrite(ENA2,255);
  analogWrite(ENB2,255);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myServo.attach(servoPin);
  myServo.write(90);

  Serial.begin(9600);
}

int getDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.034 / 2;

  return distance;
}

void stopMotors()
{
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,LOW);

  digitalWrite(IN3,LOW);
  digitalWrite(IN4,LOW);

  digitalWrite(IN5,LOW);
  digitalWrite(IN6,LOW);

  digitalWrite(IN7,LOW);
  digitalWrite(IN8,LOW);
}

void forward()
{
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);

  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);

  digitalWrite(IN5,HIGH);
  digitalWrite(IN6,LOW);

  digitalWrite(IN7,HIGH);
  digitalWrite(IN8,LOW);
}

void backward()
{
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);

  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);

  digitalWrite(IN5,LOW);
  digitalWrite(IN6,HIGH);

  digitalWrite(IN7,LOW);
  digitalWrite(IN8,HIGH);
}

void turnRight()
{
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);

  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);

  digitalWrite(IN5,LOW);
  digitalWrite(IN6,HIGH);

  digitalWrite(IN7,LOW);
  digitalWrite(IN8,HIGH);
}

void turnLeft()
{
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);

  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);

  digitalWrite(IN5,HIGH);
  digitalWrite(IN6,LOW);

  digitalWrite(IN7,HIGH);
  digitalWrite(IN8,LOW);
}

void avoidObstacle()
{
  stopMotors();
  delay(500);

  // وضع السيرفو في المنتصف
  myServo.write(90);
  delay(500);

  // الرجوع للخلف
  backward();
  delay(1000);

  // تغيير الاتجاه
  turnRight();
  delay(1000);

  stopMotors();
  delay(500);
}

void loop()
{
  // أمام 30 ثانية
  unsigned long start = millis();

  while(millis() - start < 30000)
  {
    if(getDistance() <= 10)
    {
      avoidObstacle();
      return;
    }

    forward();
  }

  // خلف دقيقة
  start = millis();

  while(millis() - start < 60000)
  {
    if(getDistance() <= 10)
    {
      avoidObstacle();
      return;
    }

    backward();
  }

  // يمين ويسار لمدة دقيقة
  start = millis();

  while(millis() - start < 60000)
  {
    if(getDistance() <= 10)
    {
      avoidObstacle();
      return;
    }

    turnRight();
    delay(2000);

    if(getDistance() <= 10)
    {
      avoidObstacle();
      return;
    }

    turnLeft();
    delay(2000);
  }

  stopMotors();

  while(true);
}
