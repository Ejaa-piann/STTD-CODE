#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// Inisialisasi LCD 20x4 (Alamat I2C umum: 0x27 atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','+'},
  {'4','5','6','-'},
  {'7','8','9','*'},
  {'C','0','=','/'}
};

// Sesuaikan pin ini dengan koneksi fisikmu
byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3, 2}; 

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

long num1 = 0;
long num2 = 0;
double total = 0;
char op = ' ';
boolean presentValue = false;
boolean finalResult = false;
String inputString = "";

void setup() {
  lcd.init();
  lcd.backlight();
  showWelcomeMessage();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    // Jika tombol 'C' ditekan, reset semuanya
    if (key == 'C') {
      resetKalkulator();
    }
    
    // Jika angka ditekan (0-9)
    else if (key >= '0' && key <= '9') {
      // Jika baru saja dapet hasil, lalu tekan angka baru, anggap mulai dari awal
      if (finalResult) {
        resetKalkulator();
      }
      
      inputString += key;
      if (!presentValue) {
        num1 = inputString.toInt();
      } else {
        num2 = inputString.toInt();
      }
      displayUpdate();
    }
    
    // Jika operator ditekan (+, -, *, /)
    else if (key == '+' || key == '-' || key == '*' || key == '/') {
      if (inputString.length() > 0 || num1 != 0) {
        op = key;
        presentValue = true;
        inputString = ""; // Reset string input untuk angka kedua
        finalResult = false;
        displayUpdate();
      }
    }
    
    // Jika tombol '=' ditekan
    else if (key == '=') {
      if (presentValue && inputString.length() > 0) {
        calculate();
        lcd.setCursor(0, 2);
        lcd.print("Hasil: ");
        
        if (op == '/' && num2 == 0) {
          lcd.print("Error (Div 0)");
        } else {
          lcd.print(total);
        }
        finalResult = true;
      }
    }
  }
}

void displayUpdate() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Input:");
  
  lcd.setCursor(0, 1);
  if (!presentValue) {
    lcd.print(num1);
  } else {
    lcd.print(num1);
    lcd.print(" ");
    lcd.print(op);
    lcd.print(" ");
    lcd.print(num2);
  }
}

void calculate() {
  switch (op) {
    case '+': total = (double)num1 + num2; break;
    case '-': total = (double)num1 - num2; break;
    case '*': total = (double)num1 * num2; break;
    case '/': 
      if (num2 != 0) total = (double)num1 / (double)num2;
      else total = 0;
      break;
  }
}

void resetKalkulator() {
  num1 = 0;
  num2 = 0;
  total = 0;
  op = ' ';
  inputString = "";
  presentValue = false;
  finalResult = false;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Masukkan Angka:");
}

void showWelcomeMessage() {
  lcd.setCursor(3, 1);
  lcd.print("KALKULATOR SIAP");
  lcd.setCursor(4, 2);
  lcd.print("LCD 20x4 I2C");
  delay(2000);
  lcd.clear();
  lcd.print("Masukkan Angka:");
}