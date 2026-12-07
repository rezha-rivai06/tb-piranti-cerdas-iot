# Implementation Plan — Smart Drainage Telemetry Dashboard

**Mode:** Planning & Visual Specification (Belum ada kode produksi yang ditulis)  
**Sumber Kebenaran:** [smart-drainage-ui-skill.md](file:///d:/perkuliahan_semester_5/piranti%20cerdas/web_dasboard_smart_drainase/smart-drainage-ui-skill.md)  
**Stack:** Semantic HTML5, CSS Custom Properties (2-Layer Tokens), Vanilla JavaScript (ES6+ Modular), Chart.js (CDN), Phosphor Icons (SVG, stroke seragam `1.5px`)

---

## 1. Visual Mockup Referensi (Desktop 1440px)

Mockup visual tab `Dashboard Live` pada viewport Desktop `1440px` telah disusun dalam format SVG vektor presisi di direktori artefak:  
[smart-drainage-mockup-1440.svg](file:///C:/Users/User/.gemini/antigravity/brain/637754c2-efda-4f2b-bdb1-4898314a7fb8/smart-drainage-mockup-1440.svg) *(Catatan: generator gambar raster server `gemini-3.1-flash-image` mengembalikan status `503 UNAVAILABLE`, sehingga mockup disajikan dalam format SVG 1440×900 agar proporsi, warna hex, nested radius, dan tipografi tetap presisi).*

Prinsip visual yang ditegakkan pada mockup:
- **Neutral Flat Dark:** Canvas `#000000`, permukaan utama `#181818`–`#1F1F1F`, sekunder `#272727`, border penuh `1px solid #313131`. Bebas `#0f172a` / `#1e293b`, bebas gradient, bebas glassmorphism, bebas neon glow.
- **Aksen Tunggal:** Muted amber `#B58A4A` dipakai terukur untuk penekanan interaksi aktif dan seri utama grafik tren.
- **Single-Badge Discipline:** Badge status semantik hanya muncul pada **Area Keputusan AI Utama** (`NORMAL`, `SAMPAH MENUMPUK`, `WASPADA DEBIT`, `KRITIS / LUAPAN`). Status perangkat dan baris log memakai teks + titik indikator `6–8px` atau teks monospace.

---

## 2. Struktur Direktori & Pembagian File

Struktur dipisah per tanggung jawab (*separation of concerns*) agar mudah dibaca, di-debug, dan dimodifikasi secara hybrid:

```text
web_dasboard_smart_drainase/
├── index.html                  # Semantic HTML5 shell: Topbar, Sidebar, 3 Tab Panels, Fallback DOM
├── smart-drainage-ui-skill.md  # Sumber kebenaran desain & larangan anti-slop
├── implementation_plan.md      # Dokumen rencana arsitektur ini
├── css/
│   ├── tokens.css              # Layer 1 (--core-*) & Layer 2 (--color-*, --space-*, --radius-*, typography, motion)
│   ├── layout.css              # App shell: Topbar 64px, Sidebar 248px/68px, Mobile Drawer 390px, Asymmetric Grids
│   └── components.css          # AI Decision panel, Asymmetric metrics, Chart wrap, Log table, Dev bar, States
└── js/
    ├── state.js                # Central state store, konstanta status AI, & skema payload telemetri
    ├── telemetry.js            # SimulationAdapter (dummy realistis) + Esp32ApiAdapter (fetch endpoint)
    ├── chart.js                # Inisialisasi & update Chart.js flat + fallback ketika offline/CDN gagal
    ├── render.js               # Selective DOM renderer (textContent/classList diffing tanpa flicker)
    ├── export.js               # Generator & downloader CSV dataset (tanpa window.alert)
    └── main.js                 # Bootstrap, event delegation, keyboard accessibility, clock & polling loop
```

*(Catatan: File starter lama `styles.css` dan `script.js` di root akan dibersihkan/digantikan saat tahap implementasi disetujui agar tidak ada stylesheet atau script ganda yang bertentangan.)*

---

## 3. Hierarki Layout Asimetris & Perhitungan Nested Radius

### 3.1 Komposisi Desktop (`1440px`)

Max-width area konten dibatasi `--content-max-width: 1600px` dengan satu scrollbar utama pada `<main>`.

1. **Topbar (`64px` fixed height, solid `--color-surface-primary`)**
   - Kiri: Tombol toggle sidebar (di mobile/desktop) + Nama produk `Smart Drainage` + konteks lokasi `Saluran SD-04`.
   - Kanan: Indikator koneksi `ESP32` berupa titik `8px` + teks status (`Terhubung` / `Offline`), diikuti jam sistem real-time (`Geist Mono`, `tabular-nums`, format `HH:MM:SS WIB`). Tidak ada pill atau blur.
2. **Collapsible Sidebar (`248px` terbuka / `68px` tertutup)**
   - Menggunakan `--color-surface-primary` dan border penuh `1px solid var(--color-border-primary)`.
   - Hanya berisi 3 tab navigasi fungsional: `Dashboard Live`, `Log & Dataset`, `Perangkat & AI`.
   - Item aktif ditandai perubahan surface netral (`--color-surface-secondary`) dan aksen tipis pada teks/ikon, tanpa pill.
   - Footer sidebar menampilkan penanda mode data (`Mode: Simulasi` atau `Mode: ESP32 Live`).
3. **Main Content — Tab `Dashboard Live` (Hierarki Berbasis Risiko Operasional)**
   - **Baris 1 — Area Keputusan AI Utama (Full width):**
     - Kiri: Satu-satunya badge keputusan (`NORMAL` / `SAMPAH MENUMPUK` / `WASPADA DEBIT` / `KRITIS / LUAPAN`) + alasan operasional faktual (misal: *"Ketinggian air naik 4.8 cm dalam 3 menit dengan saringan terhalang"*) + timestamp pembaruan terakhir.
     - Kanan: Status aktuator siklus tertutup dalam format teks tenang + titik `6px` (`LED`, `Buzzer`, `Telegram`).
   - **Baris 2 — Hierarki Metrik Asimetris (`grid-template-columns: 1.4fr 1fr`):**
     - **Kolom Kiri (Dominan — Prioritas 1):** Panel **Ketinggian Air** (`14.7 cm` dalam skala besar `heading-2` monospace, laju kenaikan `Δh/Δt: +0.42 cm/dtk`, ambang batas saluran `18.0 cm`, serta bar proporsi tinggi air horizontal flat memakai aksen `--color-action-primary`).
     - **Kolom Kanan (Pendamping — Prioritas 2, 2 panel bertumpuk vertikal):**
       - Panel atas: **Kecepatan Arus Air** (`2.35 L/mnt`, perbandingan terhadap laju normal `4.10 L/mnt`, timestamp freshness).
       - Panel bawah: **Status Saringan Sampah (Sensor IR)** (titik indikator `8px` + teks `Bersih` atau `Terhalang`, nilai logika `IR = 0` / `IR = 1`).
   - **Baris 3 — Tren & Kejadian (`grid-template-columns: 1.5fr 1fr`):**
     - Kiri (`~60%`): **Grafik Tren (Chart.js)** — Tren tinggi air (`cm`, aksen `#B58A4A`) dan kecepatan arus (`L/mnt`, netral `#989892`) pada canvas transparan tanpa gradient fill.
     - Kanan (`~40%`): **Log Kejadian Terbaru** — Tabel ringkas 6–8 kejadian terakhir dengan divider horizontal `1px solid var(--color-border-subtle)`, timestamp dan angka `Geist Mono`, tanpa badge per baris.
   - **Baris 4 — Kontrol Simulasi Dev (Full width, compact bar):**
     - Penanda eksplisit `Simulasi Dev (Data Dummy)` + 4 tombol datar tenang: `Normal`, `Sampah menumpuk`, `Waspada debit`, `Kritis / luapan` + tombol `Jeda simulasi`.

### 3.2 Adaptasi Mobile (`390px`)

- **Sidebar:** Berubah menjadi slide-over drawer (`248px`) menggunakan transisi `transform` (`cubic-bezier(0.22, 1, 0.36, 1)`), disertai backdrop `--color-overlay-lg` dan tombol close aksesibel.
- **Topbar:** Nama lokasi diringkas jika perlu, indikator `ESP32` + titik `8px` tetap terlihat, jam real-time tetap tampil di `390px` (atau pindah ke sub-bar metadata di bawah `360px` tanpa horizontal overflow).
- **Grid Asimetris:** Seluruh grid `1.4fr 1fr` dan `1.5fr 1fr` runtuh menjadi `1fr` (1 kolom penuh) mengikuti urutan risiko: Keputusan AI -> Ketinggian Air (Dominan) -> Kecepatan Arus -> Sensor IR -> Grafik Tren -> Log Kejadian (dengan `overflow-x: auto` terkontrol pada tabel) -> Kontrol Simulasi Dev.

### 3.3 Perhitungan Nested Radius (`inner = outer - gap`)

Semua nilai diambil tepat dari skala token `--radius-*` dan `--space-*` pada skill:

| Komponen / Panel | Outer Radius | Padding / Gap Aktual | Rumus (`outer - gap`) | Inner Radius Terpakai |
| :--- | :--- | :--- | :--- | :--- |
| **AI Decision Panel** | `--radius-16` (`16px`) | `--space-100` (`12px`) | `16px - 12px = 4px` | `--radius-4` (`4px`) untuk AI Status Badge & kotak status aktuator |
| **Panel Ketinggian Air (Dominan)** | `--radius-16` (`16px`) | `--space-100` (`12px`) | `16px - 12px = 4px` | `--radius-4` (`4px`) untuk track bar ketinggian air |
| **Panel Metrik Pendamping (Arus & IR)** | `--radius-12` (`12px`) | `--space-100` (`12px`) | `12px - 12px = 0px` (`<= 2px`) | `--radius-2` (`2px`) / `--radius-0` sesuai aturan `<= 2px` |
| **Panel Grafik Tren & Tabel Log** | `--radius-12` (`12px`) | `--space-100` (`12px`) | `12px - 12px = 0px` (`<= 2px`) | `--radius-0` (square) pada area plot & wrapper tabel |
| **Panel Simulasi Dev** | `--radius-12` (`12px`) | `--space-75` (`8px`) | `12px - 8px = 4px` | `--radius-4` (`4px`) untuk 4 tombol skenario dummy |
| **Sidebar (`248px`)** | `--radius-0` (menempel tepi layar) | `--space-75` (`8px`) | — | `--radius-6` (`6px`) untuk item navigasi vertikal |

---

## 4. Mapping Komponen ke Design Tokens

| Komponen / Elemen | Surface | Text | Border | Spacing | Tipografi (Skill §3.2) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Body / Canvas** | `--color-surface-canvas` | `--color-text-primary` | — | `--space-0` | `body-6` (`14/20`, 400) |
| **Topbar (`64px`)** | `--color-surface-primary` | `--color-text-primary` / `--color-text-secondary` | `1px solid --color-border-primary` | `0 var(--space-200)` | `title-4` (`14/20`, 500) + `caption-4` Mono |
| **Sidebar (`248px`/`68px`)** | `--color-surface-primary` | `--color-text-secondary` (active: `--color-text-primary`) | `1px solid --color-border-primary` | `padding: var(--space-75)` | `title-4` (`14/20`, 500) |
| **Nav Item Aktif** | `--color-surface-secondary` | `--color-text-primary` (ikon: `--color-icon-accent`) | `1px solid --color-border-secondary` | `var(--space-75) var(--space-100)` | `title-4` (`14/20`, 500) |
| **AI Decision Panel** | `--color-surface-primary` | `--color-text-primary` / `--color-text-secondary` | `1px solid --color-border-primary` | `var(--space-100) var(--space-200)` | `body-4` (`14/20`, 600) + `caption-3` |
| **AI Badge (Single)** | `--color-status-*-subtle` | `--color-status-*` | `1px solid --color-status-*` | `var(--space-50) var(--space-100)` | `caption-3` (`12/16`, 600) |
| **Metric Dominan (`cm`)** | `--color-surface-primary` | `--color-text-primary` | `1px solid --color-border-primary` | `var(--space-200)` | Label `title-5`, Nilai `heading-2` Mono (`48/48`) |
| **Metric Pendamping** | `--color-surface-primary-subtle` | `--color-text-primary` / `--color-text-tertiary` | `1px solid --color-border-primary` | `var(--space-200)` | Label `title-5`, Nilai `heading-5` Mono (`24/32`) |
| **Chart.js Container** | `--color-surface-primary` (canvas transparan) | Axis `--color-text-tertiary` | `1px solid --color-border-primary` | `var(--space-200)` | `title-3` (`16/24`, 500) + `caption-4` |
| **Log Table** | `--color-surface-primary` (header: `--color-surface-primary-subtle`) | `--color-text-primary` / `--color-text-secondary` | Outer `1px solid --color-border-primary`; row divider `1px solid --color-border-subtle` | Cell `var(--space-75) var(--space-100)` | Header `caption-3`, Isi `caption-4` Mono |
| **Primary Button (Export CSV)** | `--color-action-primary` (hover: `--color-action-primary-hover`) | `--color-text-inverted` | `1px solid --color-action-primary` | `var(--space-75) var(--space-200)` | `body-5` (`14/20`, 500) |
| **Secondary / Sim Button** | `--color-surface-secondary` (hover: `--color-surface-secondary-hover`) | `--color-text-primary` | `1px solid --color-border-secondary` (active: `--color-border-focus`) | `var(--space-75) var(--space-100)` | `caption-1` (`14/20`, 500) |

---

## 5. Rancangan State & Data Flow

### 5.1 Skema Payload JSON (Seragam untuk Simulasi & ESP32)

```json
{
  "sourceMode": "simulation",
  "deviceId": "ESP32-SD04",
  "location": "Saluran SD-04",
  "timestampIso": "2026-12-07T14:32:08+07:00",
  "receivedAtMs": 1796628728000,
  "sensors": {
    "waterLevelCm": 14.7,
    "deltaHPerSec": 0.42,
    "flowRateLpm": 2.35,
    "irBlocked": true
  },
  "aiDecision": {
    "status": "SAMPAH MENUMPUK",
    "severity": "warning",
    "reason": "Ketinggian air naik 4.8 cm dalam 3 menit dengan saringan terhalang.",
    "confidence": 0.938,
    "modelName": "Random Forest (100 trees)"
  },
  "actuators": {
    "led": "Kuning",
    "buzzer": "Aktif (intermiten)",
    "telegram": "Terkirim 14:31:52"
  }
}
```

### 5.2 Update DOM Tanpa Flicker

1. **Inisialisasi Cache Referensi DOM:** Semua elemen target (`#valWaterLevel`, `#aiStatusBadge`, `#logTableBody`, dll.) disimpan dalam objek `refs` satu kali saat bootstrap.
2. **Selective Text & Class Patching:** Pada setiap sampel masuk, `render.js` membandingkan nilai baru dengan `lastRenderedSnapshot`. Properti `.textContent` dan `.className` hanya diperbarui jika nilainya berubah.
3. **Chart.js Incremental Update:** Memodifikasi array referensi `chart.data.labels` dan `chart.data.datasets[i].data` secara in-place (`push` + `shift`) dan memanggil `chart.update("none")` agar garis bergerak mulus tanpa flicker atau animasi layout ulang.
4. **Table Row Prepending:** Pada tabel log terbaru, hanya menyisipkan baris `<tr>` baru di posisi atas (`prepend`) dan menghapus baris ke-N (`lastElementChild.remove()`) daripada menimpa `innerHTML` seluruh `<tbody>`.

### 5.3 Jalur Integrasi API ESP32 (Siap Pakai Hardware)

- `telemetry.js` menyediakan antarmuka tunggal `TelemetrySource`:
  - **`SimulationAdapter`:** Aktif secara default selama ESP32 belum terhubung; setiap payload menyertakan flag `sourceMode: "simulation"` yang ditampilkan eksplisit di UI.
  - **`Esp32HttpAdapter`:** Melakukan `fetch(endpointUrl, { signal: AbortSignal.timeout(4000) })` tiap interval sampling (`2000 ms`) ke endpoint JSON ESP32 / backend lokal.
- **Freshness & Stale Guard:** Timer pengawas setiap `1000 ms` menghitung `ageMs = Date.now() - state.lastReceivedAtMs`. Jika `ageMs > 10000 ms` tanpa paket baru (saat mode live), state koneksi otomatis bergeser ke `DATA TERLAMBAT` atau `OFFLINE` dan **menghentikan** pergerakan grafik.

---

## 6. Rencana Seluruh Interactive States

Mengacu pada Bab 5 `smart-drainage-ui-skill.md`, setiap state dirancang eksplisit:

1. **Default:** Permukaan datar `--color-surface-primary` dengan border penuh `1px solid --color-border-primary` dan kontras teks `>= 4.5:1`.
2. **Hover:** Transisi `opacity: 0.92` atau pergeseran surface ke `--color-surface-primary-hover` dalam `200ms cubic-bezier(0.22, 1, 0.36, 1)`.
3. **Active / Pressed:** `transform: scale(0.98)` (tanpa bounce) dengan durasi `200ms cubic-bezier(0.22, 1, 0.36, 1)`.
4. **Focus-visible:** `outline: 2px solid var(--color-border-focus)` dengan `outline-offset: 2px` wajib terlihat pada tombol, tab sidebar, select filter, dan input.
5. **Disabled:** `opacity: 0.48; cursor: not-allowed;` (contoh: tombol `Export CSV` saat dataset masih kosong 0 baris).
6. **Loading (Skeleton Non-Shimmer):** Placeholder blok solid bertingkat (`--color-surface-secondary` di dalam `--color-surface-primary`) yang meniru ukuran angka ketinggian air, area chart, dan 4 baris tabel — **tanpa shimmer gradient** dan disertai teks aksesibel `Memuat data sensor`.
7. **Empty State:** Jika log kosong atau filter kelas tidak memiliki baris, tampilkan pesan spesifik di dalam area tabel/chart: *"Belum ada data pada rentang atau filter ini. Ubah filter atau aktifkan simulasi data."* (tidak pernah menampilkan angka `0` palsu untuk data kosong).
8. **Offline / Stale Data State:** Menampilkan indikator `OFFLINE` / `DATA TERLAMBAT` dengan titik merah/abu-abu, menyertakan `Data terakhir diterima HH:MM:SS`, mempertahankan angka historis terakhir dengan label penanda stale yang jelas, serta menghentikan seluruh animasi live.
9. **Error State (Tanpa `window.alert()`):**
   - Error lokal pada komponen (misal gagal memuat Chart.js atau gagal `fetch` endpoint ESP32) menampilkan banner inline ringkas di dalam panel terkait berisi deskripsi kesalahan dan tombol `Coba lagi` (misal: *"Data sensor SD-04 gagal dimuat. Periksa koneksi perangkat atau coba muat ulang."*).
   - Kegagalan ekspor CSV (misal dataset kosong) ditangani via status inline di panel `Log & Dataset`, bukan `window.alert()`.
10. **Motion & Reduced Motion:** Seluruh transisi dibatasi hanya pada `transform` dan `opacity` dengan kurva `cubic-bezier(0.22, 1, 0.36, 1)` serta blok `@media (prefers-reduced-motion: reduce)`.

---

## 7. Checklist Pre-Commit Anti-Slop (Gate Sebelum Kode Diterima)



Mengacu langsung pada Bab 6 `smart-drainage-ui-skill.md`:

- [ ] **Visual & Anti-Slop:** Tidak ada `#0f172a` / `#1e293b`, tidak ada gradient, glassmorphism, neon glow, atau aksen ungu/cyan; hanya neutral flat (`#000000`–`#313131`) + muted amber `#B58A4A`.
- [ ] **Hierarchy & Badge:** Tidak ada 3 kartu metrik simetris; badge hanya dipakai di **Area Keputusan AI utama**; tidak ada pill di topbar, sidebar, maupun baris tabel.
- [ ] **Border & Nested Radius:** Semua panel memakai border penuh `1px solid` (tanpa single-side border pada kartu) dan radius terhitung dengan rumus `inner = outer - gap`.
- [ ] **2-Layer Tokens:** Tidak ada hex atau ukuran spacing/radius ad hoc di `layout.css` atau `components.css`; seluruh komponen hanya memanggil `--color-*`, `--space-*`, dan `--radius-*`.
- [ ] **Tipografi & Copywriting:** UI pakai `Geist`, angka/timestamp pakai `Geist Mono` + `tabular-nums`, tanpa italic/weight 900, sentence case, bebas hype words dan tanda seru, angka simulasi ditandai jelas sebagai simulasi.
- [ ] **Ikonografi & Grafik:** Hanya SVG Phosphor Icons dengan satu ketebalan stroke seragam; Chart.js memiliki background flat transparan, tanpa gradient fill, dan memiliki fallback UI saat gagal dimuat.
- [ ] **Interactive States & A11y:** Seluruh tombol/navigasi punya state hover, active, focus-visible, disabled; loading pakai skeleton non-shimmer; error tanpa `window.alert()`; navigasi bisa dioperasikan keyboard; kontras `>= 4.5:1`.
- [ ] **Motion & Viewport:** Hanya `transform` & `opacity` dengan `cubic-bezier(0.22, 1, 0.36, 1)`, menghormati `prefers-reduced-motion`, teruji pada Desktop `1440px` dan Mobile `390px` tanpa horizontal overflow.
