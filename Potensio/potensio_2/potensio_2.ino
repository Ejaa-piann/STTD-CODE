int ledPins[] = {2, 3, 4, 5, 7}; // Pin untuk 5 LED [cite: 23]

void setup() {
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  int val = analogRead(A1);
  // Membagi range 0-1023 menjadi 5 bagian untuk 5 LED
  int numLeds = map(val, 0, 1023, 0, 5); 

  for (int i = 0; i < 5; i++) {
    if (i < numLeds) {
      digitalWrite(ledPins[i], HIGH);
    } else {
      digitalWrite(ledPins[i], LOW);
    }
  }
}