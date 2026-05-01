#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD 20x4 (atau 16x2 sesuai kebutuhan gambar)
LiquidCrystal_I2C lcd(0x3F, 16, 2); 

struct Mahasiswa {
  String nim;
  String nama;
};

Mahasiswa daftar[] = {
  {"43325202", "Alvian"},
  {"43325203", "Amanda"},
  {"43325216", "Naufal"}
};

// Fungsi untuk meletakkan teks di tengah baris
void tampilTengah(String teks, int baris) {
  // Potong teks jika lebih dari 16 karakter sesuai instruksi
  if (teks.length() > 16) {
    teks = teks.substring(0, 16);
  }

  // Hitung posisi kolom agar teks di tengah (untuk lebar layar 20 kolom)
  // Rumus: (Lebar Layar - Panjang Teks) / 2
  int kolom = (16 - teks.length()) / 2;
  
  lcd.setCursor(kolom, baris);
  lcd.print(teks);
}

void setup() {
  lcd.init();
  lcd.backlight();
}

void loop() {
  for (int i = 0; i < 3; i++) {
    lcd.clear();
    
    // Baris Pertama : [NIM]
    tampilTengah(daftar[i].nim, 0);
    
    // Baris Kedua : [NAMA]
    tampilTengah(daftar[i].nama, 1);
    
    delay(3000); // Tampilkan selama 3 detik sebelum ganti mahasiswa berikutnya
  }
}