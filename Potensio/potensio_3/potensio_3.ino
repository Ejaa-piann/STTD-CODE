#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x3F, 16, 2);

const int buttonPin = 2;
const int potPin = A1;
String pesan = "Anda tidak punya Akses";

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("Latihan 3 Ready");
  delay(1000);
  lcd.clear();
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    int potValue = analogRead(potPin);
    
    lcd.setCursor(0, 0);
    lcd.print("Akses Diterima  "); 
    
    lcd.setCursor(0, 1);
    lcd.print("ADC: ");
    lcd.print(potValue);
    lcd.print("    "); 
    
    delay(100); 
  } else {
    for (int i = 0; i < pesan.length() + 16; i++) {
      if (digitalRead(buttonPin) == LOW) break; 
      
      lcd.setCursor(0, 0);
      lcd.print("DILARANG MASUK! ");
      
      String subPesan = "                " + pesan + "                ";
      lcd.setCursor(0, 1);
      lcd.print(subPesan.substring(i, i + 16));
      
      delay(250);
    }
  }
}