// Konfigurasi Blynk
#define BLYNK_TEMPLATE_ID "ISI_TOKEN_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Drainage IoT"
#define BLYNK_AUTH_TOKEN "ISI_TOKEN_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "IOT Drainase";
char pass[] = "123456789";

// Pin hardware
const int PIN_TRIG = 5;
const int PIN_ECHO = 18;
const int PIN_FLOW = 27;
const int PIN_IR   = 25;

const int PIN_LED_HIJAU  = 32;
const int PIN_LED_KUNING = 33;
const int PIN_LED_MERAH  = 14;
const int PIN_BUZZER     = 12;

// Ambang batas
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
StatusDrainase statusJarakTerakhir = STATUS_AMAN;
int timeoutStreak = 0;

unsigned long buzzerTimerMs = 0;
int buzzerStep = 0;
bool buzzerActive = false;

// Interrupt flow meter
void IRAM_ATTR onFlowPulse() {
  pulseCount++;
}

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

StatusDrainase evaluasiStatusJarak(float jarakCm) {
  if (jarakCm < 0.0f) return STATUS_AMAN;
  if (jarakCm <= JARAK_BAHAYA_CM) return STATUS_BAHAYA;
  if (jarakCm <= JARAK_AMAN_CM) return STATUS_HATI_HATI;
  return STATUS_AMAN;
}

StatusDrainase evaluasiStatusDebit(float literPerMenit) {
  if (literPerMenit >= DEBIT_BAHAYA_LPM) return STATUS_BAHAYA;
  if (literPerMenit >= DEBIT_HATI_HATI_LPM) return STATUS_HATI_HATI;
  return STATUS_AMAN;
}

void setIndikatorLED(StatusDrainase status) {
  digitalWrite(PIN_LED_HIJAU,  status == STATUS_AMAN      ? HIGH : LOW);
  digitalWrite(PIN_LED_KUNING, status == STATUS_HATI_HATI ? HIGH : LOW);
  digitalWrite(PIN_LED_MERAH,  status == STATUS_BAHAYA    ? HIGH : LOW);
}

// Kontrol buzzer
void setBuzzer(bool active) {
  if (active == buzzerActive) return;
  buzzerActive = active;
  if (active) {
    tone(PIN_BUZZER, 2500);
  } else {
    noTone(PIN_BUZZER);
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW);
  }
}

void resetBuzzerPattern(unsigned long sekarang, StatusDrainase status) {
  buzzerTimerMs = sekarang;
  buzzerStep = 0;
  setBuzzer(status != STATUS_AMAN);
}

void updateBuzzer(unsigned long sekarang, StatusDrainase status) {
  if (status == STATUS_AMAN) {
    buzzerStep = 0;
    setBuzzer(false);
    return;
  }

  if (status == STATUS_BAHAYA) {
    setBuzzer(true);
    return;
  }

  const unsigned long durasiLangkah[4] = {120, 120, 120, 2000};
  const bool stateLangkah[4]         = {true, false, true, false};

  if (sekarang - buzzerTimerMs >= durasiLangkah[buzzerStep]) {
    buzzerTimerMs = sekarang;
    buzzerStep = (buzzerStep + 1) % 4;
    setBuzzer(stateLangkah[buzzerStep]);
  }
}

// Kirim data Blynk
void kirimDataBlynk(float jarakCm, float literPerMenit, bool adaSampah, StatusDrainase status) {
  if (WiFi.status() != WL_CONNECTED) return;

  if (jarakCm >= 0.0f) {
    Blynk.virtualWrite(V0, jarakCm);
  }
  Blynk.virtualWrite(V1, literPerMenit);
  Blynk.virtualWrite(V2, adaSampah ? 1 : 0);

  const char* labelStatus = "AMAN";
  if (status == STATUS_BAHAYA) labelStatus = "BAHAYA";
  else if (status == STATUS_HATI_HATI) labelStatus = "HATI-HATI";
  Blynk.virtualWrite(V3, labelStatus);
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
  resetBuzzerPattern(millis(), statusAktif);

  attachInterrupt(digitalPinToInterrupt(PIN_FLOW), onFlowPulse, FALLING);

  // Koneksi Wi-Fi
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Smart Drainage IoT siap diuji...");
}

void loop() {
  Blynk.run();

  unsigned long sekarang = millis();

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

    StatusDrainase statusJarak;
    if (jarakCm < 0.0f) {
      timeoutStreak++;
      statusJarak = (timeoutStreak >= 2) ? STATUS_AMAN : statusJarakTerakhir;
    } else {
      timeoutStreak = 0;
      statusJarak = evaluasiStatusJarak(jarakCm);
      statusJarakTerakhir = statusJarak;
    }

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
      resetBuzzerPattern(sekarang, statusAktif);
    }

    kirimDataBlynk(jarakCm, literPerMenit, adaSampah, statusAktif);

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

  updateBuzzer(millis(), statusAktif);
}