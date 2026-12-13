// Pin sensor dan indikator
const int PIN_TRIG = 5;
const int PIN_ECHO = 18;
const int PIN_FLOW = 27;
const int PIN_IR   = 25;

const int PIN_LED_HIJAU  = 32;
const int PIN_LED_KUNING = 33;
const int PIN_LED_MERAH  = 14;
const int PIN_BUZZER     = 12;

// Ambang batas jarak dan debit
const float JARAK_AMAN_CM   = 40.0f;
const float JARAK_BAHAYA_CM = 15.0f;

const float DEBIT_HATI_HATI_LPM = 8.0f;
const float DEBIT_BAHAYA_LPM    = 18.0f;

const unsigned long INTERVAL_BACA_MS = 1000;

enum StatusDrainase {
  STATUS_AMAN,
  STATUS_HATI_HATI,
  STATUS_BAHAYA
};

volatile unsigned long pulseCount = 0;
unsigned long lastReadTime = 0;
StatusDrainase statusAktif = STATUS_AMAN;

unsigned long buzzerTimerMs = 0;
int buzzerStep = 0;

// Hitung pulsa sensor debit
void IRAM_ATTR onFlowPulse() {
  pulseCount++;
}

// Baca jarak ultrasonik dalam cm
float bacaJarakCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long durasiUs = pulseIn(PIN_ECHO, HIGH, 20000);
  if (durasiUs == 0) return -1.0f;

  return (durasiUs * 0.0343f) / 2.0f;
}

// Evaluasi status berdasarkan jarak
StatusDrainase evaluasiStatusJarak(float jarakCm) {
  if (jarakCm < 0.0f) return STATUS_AMAN;
  if (jarakCm <= JARAK_BAHAYA_CM) return STATUS_BAHAYA;
  if (jarakCm <= JARAK_AMAN_CM) return STATUS_HATI_HATI;
  return STATUS_AMAN;
}

// Evaluasi status berdasarkan debit air
StatusDrainase evaluasiStatusDebit(float literPerMenit) {
  if (literPerMenit >= DEBIT_BAHAYA_LPM) return STATUS_BAHAYA;
  if (literPerMenit >= DEBIT_HATI_HATI_LPM) return STATUS_HATI_HATI;
  return STATUS_AMAN;
}

// Atur nyala LED sesuai status
void setIndikatorLED(StatusDrainase status) {
  digitalWrite(PIN_LED_HIJAU,  status == STATUS_AMAN      ? HIGH : LOW);
  digitalWrite(PIN_LED_KUNING, status == STATUS_HATI_HATI ? HIGH : LOW);
  digitalWrite(PIN_LED_MERAH,  status == STATUS_BAHAYA    ? HIGH : LOW);
}

// Reset pola bunyi buzzer saat ganti status
void resetBuzzerPattern(unsigned long sekarang) {
  buzzerTimerMs = sekarang;
  buzzerStep = 0;
  digitalWrite(PIN_BUZZER, LOW);
}

// Jalankan pola bunyi buzzer secara non-blocking
void updateBuzzer(unsigned long sekarang, StatusDrainase status) {
  if (status == STATUS_AMAN) {
    buzzerStep = 0;
    digitalWrite(PIN_BUZZER, LOW);
    return;
  }

  if (status == STATUS_BAHAYA) {
    digitalWrite(PIN_BUZZER, HIGH);
    return;
  }

  const unsigned long durasiLangkah[4] = {120, 120, 120, 2000};
  const bool stateLangkah[4]         = {true, false, true, false};

  if (sekarang - buzzerTimerMs >= durasiLangkah[buzzerStep]) {
    buzzerTimerMs = sekarang;
    buzzerStep = (buzzerStep + 1) % 4;
    digitalWrite(PIN_BUZZER, stateLangkah[buzzerStep] ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_IR, INPUT);
  pinMode(PIN_FLOW, INPUT_PULLUP);

  pinMode(PIN_LED_HIJAU, OUTPUT);
  pinMode(PIN_LED_KUNING, OUTPUT);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  statusAktif = STATUS_AMAN;
  setIndikatorLED(statusAktif);
  resetBuzzerPattern(millis());

  attachInterrupt(digitalPinToInterrupt(PIN_FLOW), onFlowPulse, FALLING);
  Serial.println("Smart Drainage IoT siap diuji...");
}

void loop() {
  unsigned long sekarang = millis();

  // Baca sensor dan perbarui status berkala
  if (sekarang - lastReadTime >= INTERVAL_BACA_MS) {
    unsigned long dtMs = sekarang - lastReadTime;
    lastReadTime = sekarang;

    noInterrupts();
    unsigned long pulsa = pulseCount;
    pulseCount = 0;
    interrupts();

    float jarakCm = bacaJarakCm();
    bool adaSampah = (digitalRead(PIN_IR) == LOW);
    float frekuensiHz = (pulsa * 1000.0f) / dtMs;
    float literPerMenit = frekuensiHz / 7.5f;

    StatusDrainase statusJarak = evaluasiStatusJarak(jarakCm);
    StatusDrainase statusDebit = evaluasiStatusDebit(literPerMenit);

    StatusDrainase statusBaru = STATUS_AMAN;
    if (statusJarak == STATUS_BAHAYA || statusDebit == STATUS_BAHAYA) {
      statusBaru = STATUS_BAHAYA;
    } else if (statusJarak == STATUS_HATI_HATI || statusDebit == STATUS_HATI_HATI || adaSampah) {
      statusBaru = STATUS_HATI_HATI;
    }

    if (statusBaru != statusAktif) {
      statusAktif = statusBaru;
      setIndikatorLED(statusAktif);
      resetBuzzerPattern(sekarang);
    }

    // Cetak telemetri ke Serial Monitor
    Serial.print("Jarak: ");
    if (jarakCm < 0.0f) Serial.print("Timeout");
    else {
      Serial.print(jarakCm, 1);
      Serial.print(" cm");
    }

    Serial.print(" | Debit: ");
    Serial.print(literPerMenit, 2);
    Serial.print(" L/min");

    Serial.print(" | Sampah: ");
    Serial.print(adaSampah ? "TERDETEKSI" : "AMAN");

    Serial.print(" | Status: ");
    if (statusAktif == STATUS_BAHAYA) Serial.println("BAHAYA");
    else if (statusAktif == STATUS_HATI_HATI) Serial.println("HATI-HATI");
    else Serial.println("AMAN");
  }

  updateBuzzer(sekarang, statusAktif);
}
