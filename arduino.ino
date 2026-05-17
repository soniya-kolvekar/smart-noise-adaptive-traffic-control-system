#include <LiquidCrystal.h>

LiquidCrystal lcd(12,11,5,4,3,2);

// SOUND SENSOR
const int soundSensor = 6;

// BUZZER
const int buzzer = 7;

// NOISE COUNT
int noiseCount = 0;

void setup() {

  pinMode(soundSensor, INPUT);
  pinMode(buzzer, OUTPUT);

  lcd.begin(16,2);

  Serial.begin(9600);

  // STARTUP SCREEN

  lcd.setCursor(0,0);
  lcd.print("SMART CITY");

  lcd.setCursor(0,1);
  lcd.print("INITIALIZING");

  delay(2000);

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("SYSTEM READY");

  delay(2000);

  lcd.clear();
}

void loop() {

  // RESET COUNT
  noiseCount = 0;

  // =========================
  // GREEN SIGNAL
  // =========================

  for (int i = 10; i >= 1; i--) {

    monitorSound();

    lcd.setCursor(0,0);
    lcd.print("GO SAFE ");
    lcd.print(i);
    lcd.print("   ");

    lcd.setCursor(0,1);
    lcd.print("NOISE ");
    lcd.print(noiseCount);
    lcd.print("/5   ");

    delay(1000);
  }

  // =========================
  // WAIT SIGNAL
  // =========================

  for (int i = 5; i >= 1; i--) {

    monitorSound();

    lcd.setCursor(0,0);
    lcd.print("GET READY ");
    lcd.print(i);
    lcd.print(" ");

    lcd.setCursor(0,1);
    lcd.print("NOISE ");
    lcd.print(noiseCount);
    lcd.print("/5   ");

    delay(1000);
  }

  // =========================
  // NORMAL MODE
  // =========================

  if (noiseCount <= 2) {

    for (int i = 10; i >= 1; i--) {

      lcd.setCursor(0,0);
      lcd.print("STOP ");
      lcd.print(i);
      lcd.print("    ");

      lcd.setCursor(0,1);
      lcd.print("NORMAL        ");

      delay(1000);
    }
  }

  // =========================
  // WARNING MODE
  // =========================

  else if (noiseCount >= 3 && noiseCount <= 4) {

    for (int i = 10; i >= 1; i--) {

      lcd.setCursor(0,0);
      lcd.print("STOP ");
      lcd.print(i);
      lcd.print("    ");

      lcd.setCursor(0,1);
      lcd.print("REDUCE NOISE ");

      delay(1000);
    }
  }

  // =========================
  // HONKLESS MODE
  // =========================

  else {

    // PENALTY MESSAGE

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("PENALTY +5s");

    lcd.setCursor(0,1);
    lcd.print("NO HONKING");

    // BUZZER ONLY 3 SEC

    digitalWrite(buzzer, HIGH);

    delay(3000);

    digitalWrite(buzzer, LOW);

    // RED SIGNAL 15 SEC

    for (int i = 15; i >= 1; i--) {

      lcd.setCursor(0,0);
      lcd.print("STOP ");
      lcd.print(i);
      lcd.print("    ");

      lcd.setCursor(0,1);
      lcd.print("NO HONKING  ");

      delay(1000);
    }
  }
}

// =========================
// SOUND MONITOR FUNCTION
// =========================

void monitorSound() {

  int soundState = digitalRead(soundSensor);

  Serial.println(soundState);

  // SOUND DETECTED

  if (soundState == 1) {

    noiseCount++;

    delay(250);
  }
}