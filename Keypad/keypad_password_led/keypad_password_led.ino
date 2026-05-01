#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// Inisialisasi LCD 16x2 (Ubah 20,4 menjadi 16,2)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Konfigurasi Password
const String passwordBenar = "1234"; 
String inputPassword = "";

// Konfigurasi Pin LED
const int ledHijau = 11;
const int ledMerah = 12;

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
  pinMode(ledHijau, OUTPUT);
  pinMode(ledMerah, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  
  digitalWrite(ledHijau, LOW);
  digitalWrite(ledMerah, LOW);
  
  resetTampilan();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    if (key == '#') { // Tombol ENTER
      cekPassword();
    } 
    else if (key == '*') { // Tombol CLEAR
      inputPassword = "";
      resetTampilan();
    }
    else {
      if (inputPassword.length() < 16) { 
        inputPassword += key;
        updateDisplayBintang();
      }
    }
  }
}

void resetTampilan() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Masukkan Pass:"); // Teks disingkat agar muat di 16 karakter
  lcd.setCursor(0, 1);
  inputPassword = "";
}

void updateDisplayBintang() {
  lcd.setCursor(0, 1); // Password muncul di baris kedua
  String sensor = "";
  for (int i = 0; i < inputPassword.length(); i++) {
    sensor += "*";
  }
  lcd.print(sensor);
}

void cekPassword() {
  lcd.clear();
  
  if (inputPassword == passwordBenar) {
    lcd.setCursor(1, 0);
    lcd.print("Selamat Datang");
    digitalWrite(ledHijau, HIGH);
    digitalWrite(ledMerah, LOW);
    delay(3000);
    digitalWrite(ledHijau, LOW);
  } else {
    lcd.setCursor(1, 0);
    lcd.print("Password Salah");
    digitalWrite(ledMerah, HIGH);
    digitalWrite(ledHijau, LOW);
    delay(2000);
    digitalWrite(ledMerah, LOW);
  }
  
  resetTampilan();
}