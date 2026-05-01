int sensorPin = A2;
int sensorValue = 0;

void setup() {
  Serial.begin(9600); // [cite: 177]
}

void loop() {
  sensorValue = analogRead(sensorPin); // [cite: 133]
  Serial.print("Nilai ADC: ");
  Serial.println(sensorValue); // Menampilkan ke Serial Monitor [cite: 193]
  delay(100);
}