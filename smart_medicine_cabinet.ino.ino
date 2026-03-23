#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servoBox;

int buttonPin = 4;
int buzzer = 7;
int irSensor = 12;
int trig = 8;
int echo = 2;

int redPin = 10;
int greenPin = 11;
int bluePin = 9;

int state = 0;
bool buttonReleased = false;

unsigned long previousMillis = 0;
bool ledState = false;

long readDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 30000);
  if(duration == 0) return 999;
  return duration * 0.034 / 2;
}

void setRed() {
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
}

void setGreen() {
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, LOW);
}

void turnOffLED() {
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
}

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  pinMode(irSensor, INPUT_PULLUP);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  servoBox.attach(3);
  servoBox.write(0);

  lcd.print("Press Button");
  turnOffLED();
}

void loop() {

  // ===== STATE 0 : รอปุ่ม =====
  if(state == 0){
    turnOffLED();

    if(digitalRead(buttonPin) == HIGH){
      buttonReleased = true;
    }
    if(buttonReleased && digitalRead(buttonPin) == LOW){
      delay(300);
      state = 1;
      lcd.clear();
      lcd.print("Take Medicine!");
      tone(buzzer, 1000);
    }
  }

  // ===== STATE 1 : เตือน + ไฟแดงกระพริบ =====
  else if(state == 1){

  unsigned long currentMillis = millis();
  if(currentMillis - previousMillis >= 500){
  previousMillis = currentMillis;
  ledState = !ledState;

  if(ledState) setRed();
  else turnOffLED();
}

    if(readDistance() < 40){
      noTone(buzzer);
      servoBox.write(90);
      lcd.clear();
      lcd.print("Take Out Med");
      delay(1000);
      state = 2;
    }
  }

  // ===== STATE 2 : รอเอายาออก (ไฟแดงกระพริบต่อ) =====
  else if(state == 2){

  unsigned long currentMillis = millis();
  if(currentMillis - previousMillis >= 500){
  previousMillis = currentMillis;
  ledState = !ledState;

  if(ledState) setRed();
  else turnOffLED();
}

    if(digitalRead(irSensor) == HIGH){
      lcd.clear();
      lcd.print("Put Back Med");
      state = 3;
    }
  }

  // ===== STATE 3 : รอใส่ยากลับ =====
  else if(state == 3){
    if(digitalRead(irSensor) == LOW){
      lcd.clear();
      lcd.print("Closing 5 sec");
      delay(5000);

      servoBox.write(0); // ปิดฝา

      lcd.clear();
      lcd.print("Finished");

      // ไฟเขียว
      setGreen();
      delay(10000);

      // ปิดไฟ
      turnOffLED();

      lcd.clear();
      lcd.print("Press Button");

      state = 0;
      buttonReleased = false;
    }
  }
}