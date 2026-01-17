#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define vib 7
#define button 2
#define buzzer 13

#define IN1 8
#define IN2 9
#define ENA 10

LiquidCrystal_I2C lcd(0x27, 16, 2);

int motorState = LOW;
int lastButton = LOW;

bool lockActive = false;
unsigned long lockTime = 0;

void motorON() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 100);
}

void motorOFF() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
}

void showAvailable() {
  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.print("Smart Elevator");
  lcd.setCursor(1, 1);
  lcd.print("Lift Available");
}

void showNotAvailable() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Lift Not");
  lcd.setCursor(0, 1);
  lcd.print("Available");
}

void setup() {
  pinMode(vib, INPUT);
  pinMode(button, INPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  motorOFF();
  digitalWrite(buzzer, LOW);

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  showAvailable();
}

void loop() {

  int vibValue = digitalRead(vib);
  int buttonNow = digitalRead(button);

  
  if (vibValue == HIGH && !lockActive) {
    lockActive = true;
    lockTime = millis();

    motorOFF();
    motorState = LOW;

    digitalWrite(buzzer, HIGH);
    showNotAvailable();

    Serial.println("Sensor HIGH -> Motor OFF");
  }

  
  if (lockActive && vibValue == LOW && millis() - lockTime >= 5000) {
    lockActive = false;

    digitalWrite(buzzer, LOW);
    motorOFF();
    motorState = LOW;

    showAvailable();
    Serial.println("Sensor LOW -> Motor remains OFF");
  }

  
  if (!lockActive) {
    if (buttonNow == HIGH && lastButton == LOW) {
      motorState = !motorState;

      if (motorState == HIGH)
        motorON();
      else
        motorOFF();

      delay(200);
    }
  }

  lastButton = buttonNow;
}
