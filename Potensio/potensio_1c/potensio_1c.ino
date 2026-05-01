// Konfigurasi pin untuk Seven Segment (a-g) [cite: 28]
const int segA = 2;
const int segB = 3;
const int segC = 4;
const int segD = 5;
const int segE = 6;
const int segF = 7;
const int segG = 8;

const int sensorPin = A1; // Input dari Potensio [cite: 108]

// Pola angka 0-9 (Common Cathode)
byte angka[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

void setup() {
  // Set semua pin segment sebagai OUTPUT [cite: 115]
  for (int i = 2; i <= 8; i++) {
    pinMode(i, OUTPUT);
  }
}

void loop() {
  // Membaca nilai analog (0-1023) [cite: 36, 118]
  int sensorValue = analogRead(sensorPin); 
  
  // Konversi range 0-1023 menjadi 0-9 untuk 1 digit [cite: 157, 181]
  int tampil = map(sensorValue, 0, 1023, 0, 9); 
  
  // Menampilkan angka ke Seven Segment
  for (int j = 0; j < 7; j++) {
    digitalWrite(j + 2, angka[tampil][j]);
  }
  delay(100); // Jeda agar pembacaan stabil [cite: 172]
}