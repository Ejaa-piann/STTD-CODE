// Definisi Pin
int pinA = 2;
int pinB = 3;
int pinC = 4;
int pinD = 5;
int pinE = 6;
int pinF = 7;
int pinG = 8;
int pinButton = 10;
void setup() {
  pinMode(pinA, OUTPUT);
  pinMode(pinB, OUTPUT);
  pinMode(pinC, OUTPUT);
  pinMode(pinD, OUTPUT);
  pinMode(pinE, OUTPUT);
  pinMode(pinF, OUTPUT);
  pinMode(pinG, OUTPUT);
}

// Fungsi pembantu agar kode lebih rapi
// Karena Common Anode: LOW = Nyala, HIGH = Mati
void tampilkanAngka(int angka) {
  switch (angka) {
    case 0: displayDigit(0,0,0,0,0,0,1); break;
    case 1: displayDigit(1,0,0,1,1,1,1); break;
    case 2: displayDigit(0,0,1,0,0,1,0); break;
    case 3: displayDigit(0,0,0,0,1,1,0); break;
    case 4: displayDigit(1,0,0,1,1,0,0); break;
    case 5: displayDigit(0,1,0,0,1,0,0); break;
    case 6: displayDigit(0,1,0,0,0,0,0); break;
    case 7: displayDigit(0,0,0,1,1,1,1); break;
    case 8: displayDigit(0,0,0,0,0,0,0); break;
    case 9: displayDigit(0,0,0,0,1,0,0); break;
  }
}

void displayDigit(int a, int b, int c, int d, int e, int f, int g) {
  digitalWrite(pinA, a);
  digitalWrite(pinB, b);
  digitalWrite(pinC, c);
  digitalWrite(pinD, d);
  digitalWrite(pinE, e);
  digitalWrite(pinF, f);
  digitalWrite(pinG, g);
}

void loop() {
  // --- ANGKA ---
  displayDigit(0,0,0,0,0,0,1); delay(1000); // 0
  displayDigit(1,0,0,1,1,1,1); delay(1000); // 1
  displayDigit(0,0,1,0,0,1,0); delay(1000); // 2
  displayDigit(0,0,0,0,1,1,0); delay(1000); // 3
  displayDigit(1,0,0,1,1,0,0); delay(1000); // 4
  displayDigit(0,1,0,0,1,0,0); delay(1000); // 5
  displayDigit(0,1,0,0,0,0,0); delay(1000); // 6
  displayDigit(0,0,0,1,1,1,1); delay(1000); // 7
  displayDigit(0,0,0,0,0,0,0); delay(1000); // 8
  displayDigit(0,0,0,0,1,0,0); delay(1000); // 9

  // --- KATA: POLINES ---
  // P
  displayDigit(0, 0, 1, 1, 0, 0, 0); 
  delay(1000);

  // // O (Sama dengan Nol)
  displayDigit(0, 0, 0, 0, 0, 0, 1); 
  delay(1000);

  // // L
  displayDigit(1, 1, 1, 0, 0, 0, 1); 
  delay(1000);

  // // I (Garis tegak kanan)
  displayDigit(1, 0, 0, 1, 1, 1, 1); 
  delay(1000);

  // // N (Versi Kapital Kotak)
  displayDigit(0, 0, 0, 1, 0, 0, 1); 
  delay(1000);

  // // E
  displayDigit(0, 1, 1, 0, 0, 0, 0); 
  delay(1000);

  // // S (Sama dengan angka 5)
  displayDigit(0, 1, 0, 0, 1, 0, 0); 
  delay(1000);

  // Efek Berkedip di akhir kata (Opsional)
  displayDigit(1, 1, 1, 1, 1, 1, 1); // Semua Mati
  delay(2000); 
}