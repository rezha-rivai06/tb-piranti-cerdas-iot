# Dokumentasi Perakitan Perangkat Keras: Smart Drainage IoT

Catatan teknis ini merangkum konfigurasi jalur kelistrikan dan pemetaan pin (*pinout*) antara **ESP32**, **Breadboard**, sensor-sensor, indikator visual/audio, serta aktuator untuk prototipe sistem *Smart Drainage* IoT.

## 1. Arsitektur Dasar & Manajemen Daya (Common Rail)

Untuk menjaga stabilitas suplai tegangan, menghindari beban berlebih pada satu pin ESP32, serta mempermudah perawatan kabel, perakitan menggunakan pendekatan **jalur bersama (*common rail*)** di breadboard:

- **Posisi ESP32 di Breadboard:**
  - **Sisi Barat (Tertancap di Breadboard):** Deretan pin dari `3V3`, `GND`, `D15`, `D2`, `D4`, `RX2`, `TX2`, `D5`, `D18`, `D19`, `D21`, `RX0`, `TX0`, `D22`, hingga `D23` tertancap langsung ke lubang breadboard.
  - **Sisi Timur (Akses Luar):** Deretan pin dari `VIN`, `GND`, `D13`, `D12`, `D14`, `D27`, `D26`, `D25`, `D33`, `D32`, `D35`, `D34`, `VN`, `VP`, hingga `EN` berada di sisi luar untuk diakses menggunakan kabel jumper *Female-to-Male* (atau sambungan seri *Female-to-Female* + *Male-to-Male*).
- **Jalur Daya Bersama (`VIN` 5V):**
  - Satu kabel jumper ditarik dari pin **`VIN`** ESP32 (dekat port USB) menuju satu blok lubang kosong di breadboard sebagai titik distribusi **5V bersama**.
  - *Catatan:* Pin `VN` dan `VP` (di dekat `D34`/`D35`) adalah pin input analog internal dan **bukan** pin sumber daya.
- **Jalur Ground Bersama (`GND`) & Ekstensi Parit (*Trench*):**
  - Menggunakan blok lubang breadboard yang sejalur secara horizontal dengan pin **`GND`** ESP32 sebagai referensi ground bersama untuk seluruh sensor dan rangkaian pembagi tegangan.
  - **Ekstensi `GND` Seberang Parit:** Ditarik menggunakan kabel jumper melintasi parit tengah breadboard menuju blok kosong di sisi seberang untuk menampung kaki negatif (`-`) indikator LED dan Buzzer agar jalur utama tidak penuh.
- **Strategi Kabel Jumper & Resistor:**
  - Apabila stok kabel *Female-to-Male* terbatas, penyambungan seri antara kabel *Female-to-Female* dan *Male-to-Male* diizinkan selama sambungan antar-pin rapat dan tidak ada bagian logam yang terbuka.
  - Setiap LED dipasangi **1 resistor seri ($1\text{k}\Omega$)** tersendiri pada jalur positif (`+` anoda) sebelum masuk ke pin GPIO agar masing-masing lampu terkontrol secara independen.

## 2. Pemetaan Pin Sensor & Aktuator (Pinout Mapping)

### A. Sensor Ketinggian Air — Ultrasonik (`HC-SR04`)

| Pin HC-SR04 | Koneksi Tujuan | Keterangan Teknis |
| :--- | :--- | :--- |
| **`VCC`** | Jalur **`VIN` (5V) Bersama** | Suplai daya utama 5V dari breadboard. |
| **`GND`** | Jalur **`GND` Bersama** | Terhubung ke ground bersama di breadboard. |
| **`TRIG`** | **`D5` (`GPIO 5`)** | Terhubung langsung ke jalur breadboard sejajar `D5`. |
| **`ECHO`** | **`D18` (`GPIO 18`)** *(via Voltage Divider)* | Sinyal 5V diturunkan menjadi $\approx 2,5\text{V}$ menggunakan 2 resistor $2\text{k}\Omega$. |

**Skema Rangkaian *Voltage Divider* pada Pin `ECHO`:**

```text
ECHO (HC-SR04) ──▶ [Blok Luar Kosong di Breadboard]
                        │
                  (Resistor 1: 2kΩ)
                        │
                        ▼
                   [Simpul Tengah sejajar D18] ──▶ Masuk ke pin D18 ESP32
                        │
                  (Resistor 2: 2kΩ)
                        │
                        ▼
                   [Blok sejajar GND] ──▶ Masuk ke GND ESP32
```

### B. Sensor Kecepatan / Debit Air (`YF-S201`)

Menggunakan metode penyelipan pin jumper *Male-to-Male* ke dalam konektor 3-pin bawaan sensor:

| Warna Kabel | Fungsi | Koneksi Tujuan | Keterangan Teknis |
| :--- | :--- | :--- | :--- |
| **Merah** | `VCC` | Jalur **`VIN` (5V) Bersama** | Terhubung ke titik distribusi 5V di breadboard. |
| **Hitam** | `GND` | Jalur **`GND` Bersama** | Terhubung ke ground bersama di breadboard. |
| **Kuning** | `SIGNAL` | **`D27` (`GPIO 27`)** | Pin *interrupt* untuk membaca pulsa putaran turbin air. |

### C. Sensor Deteksi Sampah (`IR Obstacle`)

| Pin IR Obstacle | Koneksi Tujuan | Keterangan Teknis |
| :--- | :--- | :--- |
| **`VCC`** | Jalur **`VIN` (5V) Bersama** | Terhubung ke titik distribusi 5V di breadboard. |
| **`GND`** | Jalur **`GND` Bersama** | Terhubung ke ground bersama di breadboard. |
| **`OUT`** | **`D25` (`GPIO 25`)** | Membaca sinyal logika digital saat ada sampah menghalangi sensor. |

### D. Indikator Visual & Audio (`3 LED + Buzzer`)

| Komponen / Pin | Koneksi Tujuan | Keterangan Teknis |
| :--- | :--- | :--- |
| **LED Hijau (`+` Anoda)** | **`D32` (`GPIO 32`)** *(via resistor $1\text{k}\Omega$)* | Status **Aman** (jarak $\ge 100\text{ cm}$, debit $< 20\text{ L/min}$, tidak ada sampah); kaki negatif (`-`) ke `GND` ekstensi parit. |
| **LED Kuning (`+` Anoda)** | **`D33` (`GPIO 33`)** *(via resistor $1\text{k}\Omega$)* | Status **Hati-hati** (jarak $< 100\text{ cm}$ s/d $> 20\text{ cm}$, debit $20$–$< 35\text{ L/min}$, atau sampah terdeteksi); kaki negatif (`-`) ke `GND` ekstensi parit. |
| **LED Merah (`+` Anoda)** | **`D14` (`GPIO 14`)** *(via resistor $1\text{k}\Omega$)* | Status **Bahaya** (jarak $\le 20\text{ cm}$ atau debit $\ge 35\text{ L/min}$); kaki negatif (`-`) ke `GND` ekstensi parit. |
| **Buzzer (`+` / `I/O`)** | **`D12` (`GPIO 12`)** | **Aman:** mati; **Hati-hati:** bunyi 2x pendek berulang dengan jeda $\approx 2\text{ detik}$; **Bahaya:** bunyi terus-menerus; kaki negatif (`-`) ke `GND` ekstensi parit. |

### E. Aktuator Pompa Air

| Komponen / Pin | Koneksi Tujuan | Keterangan Teknis |
| :--- | :--- | :--- |
| **Kontrol Sinyal (`IN`)** | **`D26` (`GPIO 26`)** | Melalui modul **Relay** atau **MOSFET/Driver** (tidak boleh langsung ke pin GPIO ESP32). |
| **Daya Pompa (`+` / `-`)** | **Adaptor Eksternal / Jalur Daya Terpisah** | Mengisolasi lonjakan arus motor pompa agar tidak membuat ESP32 *reset* atau rusak. |

## 3. Daftar Periksa Keselamatan (*Safety Checklist*) & Tahapan Lanjutan

- [x] Sinyal `ECHO` HC-SR04 sudah melewati pembagi tegangan ($2\text{k}\Omega + 2\text{k}\Omega$) sebelum masuk ke `GPIO 18`.
- [x] Seluruh jalur `GND` sensor, ekstensi `GND` seberang parit, dan resistor terhubung ke satu referensi `GND` ESP32 yang sama.
- [x] Tidak ada ujung kaki resistor atau pin jumper yang bersentuhan antar-kolom di breadboard.
- [x] Pemetaan pin sensor `IR Obstacle` (`VCC` $\rightarrow$ `VIN`, `GND` $\rightarrow$ `GND`, `OUT` $\rightarrow$ `D25`) telah terpasang.
- [x] Pemasangan indikator 3 LED (`D32`, `D33`, `D14`) dengan masing-masing resistor $1\text{k}\Omega$ serta Buzzer (`D12`) telah terpasang.
- [x] Pemasangan modul driver/relay untuk Pompa Air (`D26`) telah terpasang.
- [ ] Simulasi menyeluruh alur sensor, aktuator pompa, indikator LED, dan pola bunyi buzzer.
- [ ] Pengumpulan data & *training* model AI untuk prediksi/klasifikasi kondisi drainase.
- [ ] Integrasi dasbor pemantauan dan notifikasi jarak jauh menggunakan **Blynk**.
