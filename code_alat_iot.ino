

const int PIN_TRIG = 5;      
const int PIN_ECHO = 18;     
const int PIN_FLOW = 27;     
const int PIN_IR   = 25;     
const int PIN_RELAY = 26;    

// Ubah ke HIGH / LOW sesuai tipe modul relay (umumnya Active LOW)
const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

// Ambang batas awal (sesuaikan dengan tinggi bak/saluran saat uji fisik)
const float JARAK_AIR_TINGGI_CM = 10.0; // Jarak sensor ke air makin kecil = air makin tinggi
const unsigned long INTERVAL_BACA_MS = 1000;

volatile unsigned long pulseCount = 0;
unsigned long lastReadTime = 0;

void IRAM_ATTR onFlowPulse() {
  pulseCount++;
}

float bacaJarakCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // Timeout 30 ms (~5 meter) agar loop tidak macet jika pantulan hilang
  long durasiUs = pulseIn(PIN_ECHO, HIGH, 30000);
  if (durasiUs == 0) return -1.0;

  // Kecepatan suara ~0.0343 cm/us, dibagi 2 (pulang-pergi)
  return (durasiUs * 0.0343f) / 2.0f;
}

void setPompa(bool nyala) {
  digitalWrite(PIN_RELAY, nyala ? RELAY_ON : RELAY_OFF);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_IR, INPUT);
  pinMode(PIN_FLOW, INPUT_PULLUP);
  pinMode(PIN_RELAY, OUTPUT);

  setPompa(false); // Pastikan pompa mati saat awal boot

  attachInterrupt(digitalPinToInterrupt(PIN_FLOW), onFlowPulse, FALLING);
  Serial.println("Smart Drainage IoT siap diuji...");
}

void loop() {
  unsigned long sekarang = millis();
  if (sekarang - lastReadTime < INTERVAL_BACA_MS) return;

  unsigned long dtMs = sekarang - lastReadTime;
  lastReadTime = sekarang;

  // Ambil jumlah pulsa secara aman
  noInterrupts();
  unsigned long pulsa = pulseCount;
  pulseCount = 0;
  interrupts();

  float jarakCm = bacaJarakCm();
  int statusIR = digitalRead(PIN_IR);
  bool adaSampah = (statusIR == LOW); // Banyak modul IR obstacle mengeluarkan LOW saat ada halangan

  // Konversi kasar debit: sesuaikan faktor kalibrasi dengan spesifikasi YF-S201 kamu
  float frekuensiHz = (pulsa * 1000.0f) / dtMs;
  float literPerMenit = frekuensiHz / 7.5f;

  // Logika kontrol dasar: pompa nyala jika air melewati ambang batas
  bool airTinggi = (jarakCm > 0 && jarakCm <= JARAK_AIR_TINGGI_CM);
  bool nyalakanPompa = airTinggi;

  setPompa(nyalakanPompa);

  // Tampilkan telemetri ke Serial Monitor
  Serial.print("Jarak: ");
  if (jarakCm < 0) Serial.print("Timeout");
  else {
    Serial.print(jarakCm, 1);
    Serial.print(" cm");
  }

  Serial.print(" | Debit: ");
  Serial.print(literPerMenit, 2);
  Serial.print(" L/min");

  Serial.print(" | Sampah (IR): ");
  Serial.print(adaSampah ? "TERDETEKSI" : "AMAN");

  Serial.print(" | Pompa: ");
  Serial.println(nyalakanPompa ? "ON" : "OFF");
}
