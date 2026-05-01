#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===== LCD I2C 16x2 =====
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== Pin Sensor =====
const int PIN_LDR  = A0;
const int PIN_LM35 = A1;

// ===== Pin Seven Segment =====
// Segment: a  b  c  d  e  f  g
const int SEG[7] = {2, 3, 4, 5, 6, 7, 8};

const byte POLA[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}, // 9
};

void tampilAngka(int digit) {
  if (digit < 0 || digit > 9) return;
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEG[i], POLA[digit][i]);
  }
}

void setup() {
  Serial.begin(9600);

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  // Inisialisasi pin Seven Segment
  for (int i = 0; i < 7; i++) {
    pinMode(SEG[i], OUTPUT);
    digitalWrite(SEG[i], LOW);
  }

  // Layar pembuka
  lcd.setCursor(2, 0);
  lcd.print("SENSOR MONITOR");
  lcd.setCursor(3, 1);
  lcd.print("LDR & LM35");
  delay(2000);
  lcd.clear();
}

void loop() {
  // ===== Baca Sensor =====
  int nilaiLDR  = analogRead(PIN_LDR);
  int rawLM35   = analogRead(PIN_LM35);
  float tegangan = rawLM35 * (5.0 / 1023.0);
  float suhu     = tegangan * 100.0;

  // ===== Tampil di LCD 16x2 =====
  // Baris 1: nilai LDR
  lcd.setCursor(0, 0);
  lcd.print("LDR:");
  lcd.print(nilaiLDR);
  lcd.print("      "); // hapus sisa karakter

  // Baris 2: nilai suhu
  lcd.setCursor(0, 1);
  lcd.print("SUHU:");
  lcd.print(suhu, 1);
  lcd.print((char)223); // simbol °
  lcd.print("C   ");

  // ===== Tampil di Seven Segment =====
  // Alternasi tiap 1 detik: digit puluhan & satuan suhu
  static unsigned long waktuLalu = 0;
  static bool tampilPuluhan = true;

  if (millis() - waktuLalu >= 1000) {
    waktuLalu = millis();
    tampilPuluhan = !tampilPuluhan;
  }

  int suhuBulat = (int)suhu;
  if (tampilPuluhan) {
    tampilAngka((suhuBulat / 10) % 10);
  } else {
    tampilAngka(suhuBulat % 10);
  }

  // ===== Serial Monitor =====
  Serial.print("LDR: ");
  Serial.print(nilaiLDR);
  Serial.print(" | Suhu: ");
  Serial.print(suhu, 1);
  Serial.println(" C");

  delay(200);
}