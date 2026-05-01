#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD 16x2 dengan alamat 0x3F
LiquidCrystal_I2C lcd(0x3F, 16, 2); 

// Pin Tombol
const int pinBenar = 2;
const int pinSalah = 3;

void setup() {
  lcd.init();
  lcd.backlight();

  // Menggunakan Pull-up Internal
  pinMode(pinBenar, INPUT_PULLUP);
  pinMode(pinSalah, INPUT_PULLUP);

  tampilanAwal();
}

void loop() {
  // Cek Tombol Benar (Pin 2)
  if (digitalRead(pinBenar) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Selamat Datang");
    delay(3000); // Tampil 3 detik
    tampilanAwal();
  }

  // Cek Tombol Salah (Pin 3)
  if (digitalRead(pinSalah) == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Password Salah");
    delay(3000); // Tampil 3 detik
    tampilanAwal();
  }
}

void tampilanAwal() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Masukkan Pass:");
  lcd.setCursor(0, 1);
  lcd.print("Tekan Tombol...");
}