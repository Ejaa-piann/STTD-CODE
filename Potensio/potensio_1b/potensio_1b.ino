#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inisialisasi: alamat 0x27, 20 kolom, 4 baris
LiquidCrystal_I2C lcd(0x27, 20, 4); 

int sensorPin = A1;

void setup() {
  lcd.init();                      // Memulai LCD
  lcd.backlight();                 // Menyalakan lampu latar
  
  // Tampilan awal
  lcd.setCursor(0, 0);             // Kolom 0, Baris 0
  lcd.print("SISTEM MONITORING");
  lcd.setCursor(0, 1);             // Kolom 0, Baris 1
  lcd.print("ADC POTENSIOMETER");
  delay(2000);
  lcd.clear();
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  
  // Menampilkan pada baris pertama
  lcd.setCursor(0, 0);
  lcd.print("Status: AKTIF       "); 
  
  // Menampilkan pada baris kedua
  lcd.setCursor(0, 1);
  lcd.print("Nilai ADC: ");
  lcd.print(sensorValue);
  lcd.print("    "); // Menghapus sisa angka jika nilai turun
  
  // Contoh penggunaan baris ke-3 (baris 2) dan ke-4 (baris 3)
  lcd.setCursor(0, 2);
  lcd.print("--------------------");
  lcd.setCursor(0, 3);
  lcd.print("Pin Input: A1       ");

  delay(200);
}