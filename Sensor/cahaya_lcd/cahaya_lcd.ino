#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===== LCD I2C 16x2 =====
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== Pin =====
const int PIN_LDR    = A0;
const int PIN_BUZZER = 9;
const int PIN_LED    = 10;
const int PIN_TOMBOL = 11;

// ===== Variabel =====
bool buzzerAktif  = false;
bool statusLED    = false;
unsigned long waktuLED = 0;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED,    OUTPUT);
  pinMode(PIN_TOMBOL, INPUT_PULLUP); // tombol ke GND

  digitalWrite(PIN_BUZZER, LOW);
  digitalWrite(PIN_LED,    LOW);

  // Layar awal
  lcd.setCursor(3, 0);
  lcd.print("SELAMAT");
  lcd.setCursor(3, 1);
  lcd.print("DATANG :)");
  delay(2000);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Status: AMAN    ");
  lcd.setCursor(0, 1);
  lcd.print("Menunggu...     ");
}

void loop() {
  int nilaiLDR  = analogRead(PIN_LDR);
  bool tombol   = (digitalRead(PIN_TOMBOL) == LOW); // aktif LOW

  Serial.print("LDR: ");
  Serial.println(nilaiLDR);

  // ===== Deteksi Cahaya =====
  // Nilai tinggi = terang = terpapar cahaya
  if (nilaiLDR > 500) {
    buzzerAktif = true;

    // Tampil peringatan di LCD
    lcd.setCursor(0, 0);
    lcd.print("!! ADA MALING !!");
    lcd.setCursor(0, 1);
    lcd.print("Tekan tombol OFF");

    // Nyalakan buzzer
    digitalWrite(PIN_BUZZER, HIGH);

    // LED Hidup-Mati bergantian tiap 300ms
    if (millis() - waktuLED >= 300) {
      waktuLED = millis();
      statusLED = !statusLED;
      digitalWrite(PIN_LED, statusLED);
    }

  } else {
    // Kondisi gelap = aman
    buzzerAktif = false;

    digitalWrite(PIN_BUZZER, LOW);
    digitalWrite(PIN_LED,    LOW);

    lcd.setCursor(0, 0);
    lcd.print("Status: AMAN    ");
    lcd.setCursor(0, 1);
    lcd.print("Menunggu...     ");
  }

  // ===== Tombol: Hentikan Buzzer =====
  if (tombol && buzzerAktif) {
    digitalWrite(PIN_BUZZER, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Buzzer DIMATIKAN");

    Serial.println("Buzzer dihentikan oleh tombol!");
    delay(500); // debounce
  }
}