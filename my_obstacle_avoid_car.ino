//ostatnia zmiana 14.10.2025

#include <Servo.h>   //Servo motor library. This is standard library
#include <NewPing.h> //Ultrasonic sensor function library. You must install this library

//our L298N control pins
int pin_1=12;
int pin_2=11;
int pin_3=10;
int pin_4=9;
int en_1=6;
int en_2=5;
int valSpeed=100;

//sensor pins
#define trig_pin A2 //analog input 1
#define echo_pin A3 //analog input 2

#define servo_pin A1

#define maximum_distance 200
boolean goesForward = false;
int distance = 100;

NewPing sonar(trig_pin, echo_pin, maximum_distance); //sensor function
Servo servo_motor; //our servo name

void setup() {

  pinMode(pin_4, OUTPUT);
  pinMode(pin_3, OUTPUT);
  pinMode(pin_2, OUTPUT);
  pinMode(pin_1, OUTPUT);
  pinMode(en_1, OUTPUT);
  pinMode(en_2, OUTPUT);

  analogWrite(en_1,valSpeed);
  analogWrite(en_2,valSpeed);
  
  servo_motor.attach(servo_pin); //our servo pin

  servo_motor.write(90);
  delay(2000);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
}

void loop() {

  int distanceRight = 0;
  int distanceLeft = 0;
  delay(50);

  if (distance <= 20){
    moveStop();
    delay(300);
    moveBackward();
    delay(400);
    moveStop();
    delay(300);
    distanceRight = lookRight();
    delay(300);
    distanceLeft = lookLeft();
    delay(300);

    if (distance >= distanceLeft){
      turnRight();
      moveStop();
    }
    else{
      turnLeft();
      moveStop();
    }
  }
  else{
    moveForward(); 
  }
    distance = readPing();

}

int lookRight(){  
  servo_motor.write(10);
  delay(500);
  int distance = readPing();
  delay(100);
  servo_motor.write(90);
  return distance;
}

int lookLeft(){
  servo_motor.write(170);
  delay(500);
  int distance = readPing();
  delay(100);
  servo_motor.write(90);
  return distance;
  delay(100);
}

int readPing(){
  delay(70);
  int cm = sonar.ping_cm();
  if (cm==0){
    cm=250;
  }
  return cm;
}

void moveStop(){
      digitalWrite(pin_1, LOW);
      digitalWrite(pin_2, LOW);
      digitalWrite(pin_3, LOW);
      digitalWrite(pin_4, LOW);
}

void moveForward(){
  if(!goesForward){
    goesForward=true;
    digitalWrite(pin_1, HIGH);
    digitalWrite(pin_2, LOW);
    digitalWrite(pin_3, HIGH);
    digitalWrite(pin_4, LOW);
  }
}

void moveBackward(){
  goesForward=false;
  digitalWrite(pin_1, LOW);
  digitalWrite(pin_2, HIGH);
  digitalWrite(pin_3, LOW);
  digitalWrite(pin_4, HIGH);
}

void turnRight(){

      digitalWrite(pin_1, HIGH);
      digitalWrite(pin_2, LOW);
      digitalWrite(pin_3, LOW);
      digitalWrite(pin_4, HIGH);
  
  delay(500);
  
      digitalWrite(pin_1, HIGH);
      digitalWrite(pin_2, LOW);
      digitalWrite(pin_3, HIGH);
      digitalWrite(pin_4, LOW);
}

void turnLeft(){

      digitalWrite(pin_1, LOW);
      digitalWrite(pin_2, HIGH);
      digitalWrite(pin_3, HIGH);
      digitalWrite(pin_4, LOW);

  delay(500);
  
      digitalWrite(pin_1, HIGH);
      digitalWrite(pin_2, LOW);
      digitalWrite(pin_3, HIGH);
      digitalWrite(pin_4, LOW);
}
