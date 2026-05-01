#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// Inisialisasi LCD 20x4
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Tentukan Password kamu di sini
const String passwordBenar = "1234"; 
String inputPassword = "";

// Konfigurasi Keypad
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  lcd.init();
  lcd.backlight();
  tampilkanLayarUtama();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    // Jika menekan tombol '#' maka cek password (seperti Enter)
    if (key == '#') {
      cekPassword();
    } 
    // Jika menekan tombol '*' maka hapus input (Clear)
    else if (key == '*') {
      inputPassword = "";
      tampilkanLayarUtama();
    }
    // Jika menekan angka, tambahkan ke variabel input
    else {
      if (inputPassword.length() < 10) { // Batasi maksimal 10 karakter
        inputPassword += key;
        updateDisplayPassword();
      }
    }
  }
}

void tampilkanLayarUtama() {
  lcd.clear();
  lcd.print("Password:");
  lcd.setCursor(0, 0);
}

void updateDisplayPassword() {
  lcd.setCursor(0, 1);
  // Menampilkan bintang (*) agar password tidak terlihat orang lain
  String sensor = "";
  for (int i = 0; i < inputPassword.length(); i++) {
    sensor += "*";
  }
  lcd.print(sensor);
}

void cekPassword() {
  lcd.clear();
  lcd.setCursor(0, 1);
  
  if (inputPassword == passwordBenar) {
    lcd.print("    GOOD :)");
    lcd.setCursor(0, 2);
    lcd.print("  Akses Diterima");
    delay(3000);
  } else {
    lcd.print("    BAD :(");
    lcd.setCursor(0, 2);
    lcd.print("   Password Salah");
    delay(2000);
  }
  
  // Reset setelah selesai
  inputPassword = "";
  tampilkanLayarUtama();
}