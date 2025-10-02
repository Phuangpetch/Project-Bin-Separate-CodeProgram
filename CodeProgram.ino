#include <Servo.h>
Servo myservo;
Servo myservo2;
#include <NewPing.h>
#define TRIGGER_PIN  2
#define ECHO_PIN     3
#define MAX_DISTANCE 500
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);
#define ProximitySensor 5
#define PhotoelectricSensor 6
int ProximityValue;
int PhotoelectricValue;
int step = 1;
int Distance;

void setup() {
  Serial.begin(115200);
  pinMode(ProximitySensor, INPUT);
  pinMode(PhotoelectricSensor, INPUT);
  myservo.attach(9);
  myservo.write(0);
  delay(500);
  myservo2.attach(11);
  myservo2.write(120);
  delay(500);
  myservo2.write(180);
  delay(500);
  myservo2.write(120);
  delay(500);
}

void loop() {
  switch (step) {
    case 1:
      Serial.println("Case 1");
      delay(250);
      Distance = sonar.ping_cm();
      Serial.print("Ping: ");
      Serial.print(Distance);
      Serial.println("cm");
      if (Distance >= 1 && Distance <= 10) {
        step = 2;
      }
      break;

    case 2:
      Serial.println("Case 2");
      myservo.write(120);
      step = 3;
      break;

    case 3:
      Serial.println("Case 3");
      delay(3500);
      ProximityValue = digitalRead(ProximitySensor);
      PhotoelectricValue = digitalRead(PhotoelectricSensor);
      Serial.println("ProximityValue     : " + String(ProximityValue));
      Serial.println("PhotoelectricValue : " + String(PhotoelectricValue));

      if (ProximityValue == 1 && PhotoelectricValue == 0) {
        Serial.println("Bottle");
        for (int Rx = 1; Rx <= 3; Rx++) {
          myservo2.write(0);
          delay(500);
          myservo2.write(120);
          delay(500);
        }
        myservo.write(0);
        delay(500);
        step = 1;
      }

      if (ProximityValue == 0 && PhotoelectricValue == 0) {
        Serial.println("Can");
        for (int Rx = 1; Rx <= 3; Rx++) {
          myservo2.write(180);
          delay(500);
          myservo2.write(120);
          delay(500);
        }
        myservo.write(0);
        delay(500);
        step = 1;
      }

      if (ProximityValue == 0 && PhotoelectricValue == 1) {
        Serial.println("Can");
        for (int Rx = 1; Rx <= 3; Rx++) {
          myservo2.write(180);
          delay(500);
          myservo2.write(120);
          delay(500);
        }
        myservo.write(0);
        delay(500);
        step = 1;
      }

      if (ProximityValue == 1 && PhotoelectricValue == 1) {
        Serial.println("Bottle");
        for (int Rx = 1; Rx <= 3; Rx++) {
          myservo2.write(0);
          delay(500);
          myservo2.write(120);
          delay(500);
        }
        myservo.write(0);
        delay(500);
        step = 1;
      }
      break;
    default:
      Serial.println("Default");
      break;
  }
}
