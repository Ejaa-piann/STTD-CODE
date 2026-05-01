#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD: alamat 0x27, 16 kolom, 2 baris
// Jika tidak tampil, ganti 0x27 menjadi alamat hasil scan Anda
LiquidCrystal_I2C lcd(0x3F, 16, 2); 

// Daftar data mahasiswa
String dataMahasiswa[] = {
  "43325202 - Alvian - D4TI POLINES",
  "43325203 - Amanda - D4TI POLINES",
  "43325216 - Naufal - D4TI POLINES"
};

void setup() {
  lcd.init();         // Inisialisasi LCD
  lcd.backlight();    // Menyalakan lampu latar
}

void loop() {
  // Mengulang untuk setiap data dalam array
  for (int i = 0; i < 3; i++) {
    String teks = "Karakter : " + dataMahasiswa[i];
    
    // Logika running text
    // Kita tambahkan spasi di depan agar teks mulai muncul dari sisi kanan
    String tampilan = "                " + teks + "                ";
    
    // Geser teks
    for (int posisi = 0; posisi < tampilan.length() - 16; posisi++) {
      lcd.setCursor(0, 0); // Baris kedua untuk teks berjalan
      lcd.print(tampilan.substring(posisi, posisi + 16));
      
      delay(250); // Kecepatan gerak teks (semakin kecil semakin cepat)
    }
    
    lcd.clear(); // Bersihkan layar sebelum ganti nama berikutnya
    delay(500);  // Jeda singkat antar pergantian nama
  }
}