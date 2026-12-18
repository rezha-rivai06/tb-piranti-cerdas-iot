// Smart Drainage: Deteksi Dini Penyumbatan & Luapan Saluran Air
// Kelompok 12 - Piranti Cerdas (ESP32 + On-Device Decision Tree Responsif)

// --- Konfigurasi Blynk & Wi-Fi ---
#define BLYNK_TEMPLATE_ID "ISI_TOKEN_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Drainage IoT"
#define BLYNK_AUTH_TOKEN "ISI_TOKEN_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "IOT Drainase";
char pass[] = "123456789";

// --- Pemetaan Pin & Interval ---
const int PIN_TRIG = 5;
const int PIN_ECHO = 18;  // Input dari voltage divider 5V -> ~2,5V
const int PIN_FLOW = 27;  // Pin interrupt pulsa YF-S201
const int PIN_IR   = 25;  // Active LOW saat mendeteksi objek/sampah

const int PIN_LED_HIJAU  = 32;
const int PIN_LED_KUNING = 33;
const int PIN_LED_MERAH  = 14;
const int PIN_BUZZER     = 12;

const unsigned long INTERVAL_BACA_MS  = 500;   // Respon cepat sensor & aktuator (0,5 dtk)
const unsigned long INTERVAL_BLYNK_MS = 1000;  // Kirim rutin ke Blynk tiap 1 dtk

// --- State Global ---
enum StatusDrainase {
  STATUS_AMAN,
  STATUS_HATI_HATI,
  STATUS_BAHAYA
};

volatile unsigned long pulseCount = 0;
unsigned long lastReadTime = 0;
unsigned long lastBlynkTime = 0;
StatusDrainase statusAktif = STATUS_AMAN;
float jarakTerakhirCm = 100.0f;
int timeoutStreak = 0;

unsigned long buzzerTimerMs = 0;
int buzzerStep = 0;
bool buzzerActive = false;

// --- Sensor & Interrupt ---
// Disimpan di IRAM agar pembacaan pulsa turbin tetap responsif
void IRAM_ATTR onFlowPulse() {
  pulseCount++;
}

// Baca jarak HC-SR04 (cm); return -1 jika gema timeout >20 ms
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

// --- Inferensi AI (On-Device Decision Tree + Pengaman OR) ---
// Hasil latih_evaluasi.py | max_depth=4 | 528 data (396 latih, 132 uji) | akurasi uji 99,24%
StatusDrainase prediksiAI(float jarak_cm, float debit_lpm, int sampah) {
  if (jarak_cm <= 41.1600f) {
    if (jarak_cm <= 14.6050f) {
      if (jarak_cm <= 0.4950f) {
        return STATUS_AMAN;       // n=1 (sampel timeout -1.0 cm)
      } else {
        return STATUS_BAHAYA;     // n=44
      }
    } else {
      return STATUS_HATI_HATI;    // n=60
    }
  } else {
    if (debit_lpm <= 7.9350f) {
      if (sampah <= 0.5000f) {
        return STATUS_AMAN;       // n=204
      } else {
        return STATUS_HATI_HATI;  // n=28
      }
    } else {
      if (debit_lpm <= 18.0650f) {
        return STATUS_HATI_HATI;  // n=34
      } else {
        return STATUS_BAHAYA;     // n=25
      }
    }
  }
}

// Evaluasi paralel OR: cabang debit & sampah tetap diuji di semua rentang jarak
StatusDrainase evaluasiAI(float jarak_cm, float debit_lpm, int sampah) {
  StatusDrainase statusUtama  = prediksiAI(jarak_cm, debit_lpm, sampah);
  StatusDrainase statusAliran = prediksiAI(999.0f, debit_lpm, sampah);
  return (statusAliran > statusUtama) ? statusAliran : statusUtama;
}

// --- Aktuator: LED & Buzzer Non-Blocking ---
void setIndikatorLED(StatusDrainase status) {
  digitalWrite(PIN_LED_HIJAU,  status == STATUS_AMAN      ? HIGH : LOW);
  digitalWrite(PIN_LED_KUNING, status == STATUS_HATI_HATI ? HIGH : LOW);
  digitalWrite(PIN_LED_MERAH,  status == STATUS_BAHAYA    ? HIGH : LOW);
}

// Nada 2,5 kHz; reset pin ke LOW saat diam agar buzzer tidak mendengung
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

// Hati-hati: 2 bip pendek tiap ~2 dtk | Bahaya: bunyi kontinu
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

// --- Integrasi Blynk ---
// Virtual pin: V0 jarak (cm), V1 debit (L/min), V2 sampah (0/1), V3 status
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

// --- Inisialisasi ---
void setup() {
  Serial.begin(115200);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_IR, INPUT_PULLUP);    // Cegah pin D25 floating saat kabel kendor
  pinMode(PIN_FLOW, INPUT_PULLUP);

  pinMode(PIN_LED_HIJAU, OUTPUT);
  pinMode(PIN_LED_KUNING, OUTPUT);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  statusAktif = STATUS_AMAN;
  setIndikatorLED(statusAktif);
  resetBuzzerPattern(millis(), statusAktif);

  attachInterrupt(digitalPinToInterrupt(PIN_FLOW), onFlowPulse, FALLING);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Mulai timer setelah koneksi selesai agar bacaan pertama tidak meleset
  unsigned long mulai = millis();
  lastReadTime = mulai;
  lastBlynkTime = mulai;
  Serial.println("Smart Drainage IoT (AI Decision Tree + OR Guard) siap diuji...");
}

// --- Loop Utama ---
void loop() {
  Blynk.run();

  unsigned long sekarang = millis();

  if (sekarang - lastReadTime >= INTERVAL_BACA_MS) {
    unsigned long dtMs = sekarang - lastReadTime;
    lastReadTime = sekarang;

    // Salin lalu reset pulsa dalam blok atomik agar tidak bentrok dengan interrupt
    noInterrupts();
    unsigned long pulsa = pulseCount;
    pulseCount = 0;
    interrupts();

    float jarakCm = bacaJarakCm();
    bool adaSampah = (digitalRead(PIN_IR) == LOW);
    float frekuensiHz = (pulsa * 1000.0f) / dtMs;
    float literPerMenit = frekuensiHz / 7.5f;

    // Timeout >=2x (~1 dtk) dipetakan ke 999 cm agar debit & sampah tetap dievaluasi
    float jarakUntukAI;
    if (jarakCm < 0.0f) {
      timeoutStreak++;
      jarakUntukAI = (timeoutStreak >= 2) ? 999.0f : jarakTerakhirCm;
    } else {
      timeoutStreak = 0;
      jarakUntukAI = jarakCm;
      jarakTerakhirCm = jarakCm;
    }

    // Klasifikasi AI + pengaman paralel OR
    StatusDrainase statusBaru = evaluasiAI(jarakUntukAI, literPerMenit, adaSampah ? 1 : 0);

    bool statusBerubah = (statusBaru != statusAktif);
    if (statusBerubah) {
      statusAktif = statusBaru;
      setIndikatorLED(statusAktif);
      resetBuzzerPattern(sekarang, statusAktif);
    }

    // Kirim segera saat status berubah; selain itu rutin tiap 1 dtk
    if (statusBerubah || (sekarang - lastBlynkTime >= INTERVAL_BLYNK_MS)) {
      lastBlynkTime = sekarang;
      kirimDataBlynk(jarakCm, literPerMenit, adaSampah, statusAktif);
    }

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

    Serial.print(" | Status (AI): ");
    if (statusAktif == STATUS_BAHAYA) Serial.println("BAHAYA");
    else if (statusAktif == STATUS_HATI_HATI) Serial.println("HATI-HATI");
    else Serial.println("AMAN");
  }

  updateBuzzer(millis(), statusAktif);
}