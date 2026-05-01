#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===== LCD I2C 16x2 =====
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== Pin =====
const int PIN_LM35   = A1;
const int PIN_BTN1   = 9; // Fahrenheit
const int PIN_BTN2   = 11; // Celsius

// ===== Variabel =====
bool modeCelsius = true; // default Celsius

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(PIN_BTN1, INPUT_PULLUP);
  pinMode(PIN_BTN2, INPUT_PULLUP);

  // Layar awal
  lcd.setCursor(1, 0);
  lcd.print("SENSOR SUHU");
  lcd.setCursor(3, 1);
  lcd.print("LM35 READY");
  delay(2000);
  lcd.clear();
}

void loop() {
  // ===== Baca Sensor =====
  int rawLM35      = analogRead(PIN_LM35);
  float tegangan   = rawLM35 * (5.0 / 1023.0);
  float celsius    = tegangan * 100.0;
  float fahrenheit = (celsius * 9.0 / 5.0) + 32.0;

  // ===== Baca Tombol =====
  bool btn1 = (digitalRead(PIN_BTN1) == LOW); // Fahrenheit
  bool btn2 = (digitalRead(PIN_BTN2) == LOW); // Celsius

  if (btn1) {
    modeCelsius = false;
    lcd.clear();
    delay(200); // debounce
  }
  if (btn2) {
    modeCelsius = true;
    lcd.clear();
    delay(200); // debounce
  }

  // ===== Tampilan LCD =====
  lcd.setCursor(0, 0);
  lcd.print("Mode:");
  lcd.print(modeCelsius ? "CELSIUS    " : "FAHRENHEIT ");

  lcd.setCursor(0, 1);
  lcd.print("Suhu:");
  if (modeCelsius) {
    lcd.print(celsius, 1);
    lcd.print((char)223); // °
    lcd.print("C   ");
  } else {
    lcd.print(fahrenheit, 1);
    lcd.print((char)223); // °
    lcd.print("F   ");
  }

  // ===== Serial Monitor =====
  Serial.print("Celsius: ");
  Serial.print(celsius, 1);
  Serial.print(" C | Fahrenheit: ");
  Serial.print(fahrenheit, 1);
  Serial.print(" F | Mode: ");
  Serial.println(modeCelsius ? "CELSIUS" : "FAHRENHEIT");

  delay(200);
}