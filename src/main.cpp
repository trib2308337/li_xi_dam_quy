#include <Arduino.h>
int led[] = {13, 27, 33, 32};
int button[] = {4, 16, 21, 23};

bool usedLed[4] = {false, false, false, false};
bool usedButton[4] = {false, false, false, false};

void effect3s() {
  unsigned long start = millis();
  while (millis() - start < 3000) {
    for (int i = 0; i < 4; i++) {
      digitalWrite(led[i], HIGH);
      delay(100);
      digitalWrite(led[i], LOW);
    }
  }
}

int getRandomUnusedLed() {
  int index;
  do {
    index = random(0, 4);
  } while (usedLed[index]);
  return index;
}

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 4; i++) {
    pinMode(led[i], OUTPUT);
    pinMode(button[i], INPUT_PULLUP);  // nút kéo xuống GND
  }

  randomSeed(analogRead(35)); // tạo seed random
}

void loop() {
  for (int i = 0; i < 4; i++) {

    if (!usedButton[i] && digitalRead(button[i]) == LOW) {

      delay(50); // chống dội
      if (digitalRead(button[i]) == LOW) {

        usedButton[i] = true;

        effect3s();

        int ledIndex = getRandomUnusedLed();
        usedLed[ledIndex] = true;

        digitalWrite(led[ledIndex], HIGH);

        Serial.print("Nut ");
        Serial.print(i);
        Serial.print(" -> LED ");
        Serial.println(ledIndex);

        while (digitalRead(button[i]) == LOW); // đợi nhả nút
      }
    }
  }
}


