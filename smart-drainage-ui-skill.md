# Smart Drainage UI Skill

**Filename:** `smart-drainage-ui-skill.md`\
**Product:** Smart Drainage Telemetry Dashboard\
**Stack:** Semantic HTML5, CSS Custom Properties, Vanilla JavaScript,
Chart.js

> **Mandat utama:** Bangun antarmuka operasional untuk membaca kondisi
> drainase dan mengambil keputusan. Dashboard harus terasa seperti
> instrumen telemetri industri: tenang, presisi, padat informasi, dan
> dapat dipercaya. Jangan membuat halaman marketing, template admin
> generik, atau dekorasi yang mengalahkan data.

------------------------------------------------------------------------

## 1. Design Philosophy & Hard Bans

### 1.1 Prinsip desain

1.  **Data lebih penting daripada dekorasi.** Hierarki visual harus
    mengikuti tingkat risiko operasional, bukan jumlah komponen yang
    ingin dipamerkan.
2.  **Tenang, bukan kosong.** Gunakan ruang secara terukur. Kepadatan
    data boleh tinggi selama alignment, grouping, dan tipografi tetap
    jelas.
3.  **Presisi, bukan futuristik klise.** Gunakan permukaan datar, garis
    batas halus, angka yang konsisten, dan ikon fungsional.
4.  **Satu sistem, bukan kumpulan kartu.** Semua komponen harus memakai
    token warna, spacing, radius, type scale, dan state yang sama.
5.  **Status harus dapat dibaca tanpa warna.** Gabungkan warna dengan
    teks, ikon, bentuk, atau posisi.
6.  **Operational first.** Informasi penting---ketinggian air, kecepatan
    arus, debit, indikasi sumbatan, status sensor, dan prediksi
    luapan---harus terlihat tanpa mencari-cari.

### 1.2 Larangan keras anti-slop

  -----------------------------------------------------------------------
  Dilarang                            Pengganti yang diwajibkan
  ----------------------------------- -----------------------------------
  Template admin generik dengan tiga  Hierarki asimetris berdasarkan
  kartu identik sebagai komposisi     urgensi data; gunakan bento hanya
  default                             jika hubungan datanya masuk akal

  Palet dark-slate AI seperti         Neutral flat: `#000000`, `#181818`,
  `#0f172a` dan `#1e293b`             `#1F1F1F`, `#272727`, `#313131`

  Background gradient, glassmorphism  Permukaan solid dan border penuh
  dekoratif, blur berlebihan, neon    1px
  glow                                

  Aksen ungu/cyan generik atau banyak Satu aksen produk yang terukur;
  warna aksen bersamaan               saturasi di bawah 80%

  Warna hijau/kuning/merah sebagai    Warna semantik hanya ketika status
  dekorasi                            terkait benar-benar aktif

  Pill dan badge berwarna pada setiap Tipografi, angka monospace, atau
  kartu, tabel, atau label            titik indikator 6--8px

  Badge untuk status biasa yang tidak Badge hanya untuk **Status
  membutuhkan keputusan               Keputusan AI utama**

  Border satu sisi pada kartu/panel   Border penuh `1px solid` atau tanpa
                                      border

  Radius acak dan nested radius yang  Gunakan token radius dan rumus
  tidak dihitung                      nested radius

  Ikon emoji, campuran icon packs,    Phosphor Icons dalam SVG dengan
  atau ketebalan stroke berbeda       satu ketebalan stroke konsisten

  Italic, font weight 900, atau angka Geist + Geist Mono untuk data
  sensor memakai font UI              numerik

  Angka dummy bulat dan mencurigakan  Data demo realistis dengan desimal
                                      dan timestamp bervariasi

  Copywriting hype, klaim AI          Copy teknis, singkat, faktual, dan
  bombastis, tanda seru berlebihan    tenang

  Animasi dekoratif, parallax,        Gerakan singkat hanya pada
  bouncing, atau transisi layout yang `transform` dan `opacity`
  berat                               

  Tombol/tautan tanpa aksi nyata atau Implementasikan aksi, atau
  `href="#"`                          tampilkan sebagai disabled yang
                                      jelas
  -----------------------------------------------------------------------

### 1.3 Aturan warna khusus produk

-   Dark mode adalah mode utama dan menggunakan permukaan neutral flat.
-   Gunakan satu aksen non-semantik untuk interaksi dan penekanan
    produk. Aksen awal yang disarankan: **muted amber** `#B58A4A`
    (perkiraan saturasi rendah, bukan neon). Jika brand menetapkan warna
    lain, ganti melalui `Core Colors`, bukan dengan menambahkan aksen
    kedua.
-   Hijau hanya untuk kondisi normal/berhasil yang benar-benar
    terkonfirmasi.
-   Kuning hanya untuk peringatan aktif.
-   Merah hanya untuk kondisi kritis/error aktif.
-   Jangan memberi warna semantik pada semua angka. Angka normal tetap
    memakai warna teks utama.
-   Jangan mengandalkan warna saja untuk membedakan kondisi. Sertakan
    label seperti `NORMAL`, `WASPADA`, `KRITIS`, `OFFLINE`, atau
    deskripsi yang lebih spesifik.

------------------------------------------------------------------------

## 2. CSS Token Architecture

### 2.1 Kontrak dua lapis

Semua warna wajib mengikuti dua lapis berikut:

1.  **Core Colors:** palet mentah berisi nilai warna. Komponen tidak
    boleh menggunakan token ini secara langsung.
2.  **Color System:** alias semantik berdasarkan peran UI (`Surface`,
    `Text`, `Border`, `Action`, `Icon`, `Overlay`, dan `Status`).
    Seluruh komponen hanya boleh memakai token lapis ini.

Dengan demikian, perubahan brand atau tema dilakukan pada satu tempat
tanpa mencari dan mengganti warna di setiap selector.

### 2.2 Implementasi `:root`

Kode berikut adalah baseline dark mode produk. Nilai warna dapat
disesuaikan setelah uji kontras dan validasi perangkat, tetapi struktur
dan nama token harus dipertahankan.

``` css
:root {
  /* =========================================================
     CORE COLORS — raw palettes; do not consume directly
     ========================================================= */

  /* Grayscale: 00 = near white, 500 = middle, 1000 = near black */
  --core-gray-00: #F5F5F3;
  --core-gray-50: #E8E8E5;
  --core-gray-100: #D8D8D4;
  --core-gray-150: #C9C9C4;
  --core-gray-200: #B8B8B2;
  --core-gray-250: #A8A8A2;
  --core-gray-300: #989892;
  --core-gray-400: #858580;
  --core-gray-450: #777772;
  --core-gray-500: #696964;
  --core-gray-600: #595954;
  --core-gray-700: #41413E;
  --core-gray-750: #313131;
  --core-gray-800: #272727;
  --core-gray-850: #1F1F1F;
  --core-gray-870: #181818;
  --core-gray-900: #111111;
  --core-gray-950: #080808;
  --core-gray-1000: #000000;

  /* Primary: restrained muted amber */
  --core-primary-00: #F5EFE5;
  --core-primary-100: #E8D9C2;
  --core-primary-200: #D9C29B;
  --core-primary-300: #C9A875;
  --core-primary-400: #BD9860;
  --core-primary-500: #B58A4A;
  --core-primary-600: #98723D;
  --core-primary-700: #785A32;
  --core-primary-800: #594326;
  --core-primary-900: #392C1A;
  --core-primary-1000: #21190F;

  /* Secondary is deliberately neutral; no competing brand hue */
  --core-secondary-00: #F0F0ED;
  --core-secondary-100: #DADAD5;
  --core-secondary-200: #C3C3BD;
  --core-secondary-300: #A6A69F;
  --core-secondary-400: #888881;
  --core-secondary-500: #6B6B65;
  --core-secondary-600: #52524D;
  --core-secondary-700: #3C3C38;
  --core-secondary-800: #292926;
  --core-secondary-900: #171715;
  --core-secondary-1000: #080808;

  /* Accent aliases the restrained primary family */
  --core-accent-100: #E8D9C2;
  --core-accent-300: #C9A875;
  --core-accent-500: #B58A4A;
  --core-accent-700: #785A32;
  --core-accent-900: #392C1A;

  /* Semantic palettes: reserved for active states */
  --core-green-100: #DCE9DF;
  --core-green-300: #91B59A;
  --core-green-400: #79A785;
  --core-green-500: #5E8E6B;
  --core-green-700: #365D40;
  --core-green-900: #1C3322;

  --core-yellow-100: #F1E7CB;
  --core-yellow-300: #D9B96E;
  --core-yellow-400: #C9A34F;
  --core-yellow-500: #B58A35;
  --core-yellow-700: #785B25;
  --core-yellow-900: #403014;

  --core-red-100: #F0DDDA;
  --core-red-300: #D99A91;
  --core-red-400: #C97B70;
  --core-red-500: #B95F54;
  --core-red-700: #7D3D36;
  --core-red-900: #421F1C;

  /* Transparent grayscale overlays */
  --core-gray-alpha-16: rgb(0 0 0 / 16%);
  --core-gray-alpha-24: rgb(0 0 0 / 24%);
  --core-gray-alpha-40: rgb(0 0 0 / 40%);
  --core-gray-alpha-64: rgb(0 0 0 / 64%);
  --core-gray-alpha-80: rgb(0 0 0 / 80%);

  /* =========================================================
     COLOR SYSTEM — semantic aliases; use these in components
     ========================================================= */

  /* Surfaces */
  --color-surface-canvas: var(--core-gray-1000);
  --color-surface-primary: var(--core-gray-870);
  --color-surface-primary-hover: var(--core-gray-800);
  --color-surface-primary-selected: var(--core-gray-700);
  --color-surface-primary-subtle: var(--core-gray-850);
  --color-surface-secondary: var(--core-gray-800);
  --color-surface-secondary-hover: var(--core-gray-700);
  --color-surface-tertiary: var(--core-gray-750);
  --color-surface-raised: var(--core-gray-800);
  --color-surface-inverted: var(--core-gray-00);

  /* Text */
  --color-text-primary: var(--core-gray-00);
  --color-text-secondary: var(--core-gray-200);
  --color-text-tertiary: var(--core-gray-400);
  --color-text-muted: var(--core-gray-500);
  --color-text-disabled: var(--core-gray-700);
  --color-text-inverted: var(--core-gray-870);

  /* Borders */
  --color-border-primary: var(--core-gray-750);
  --color-border-secondary: var(--core-gray-700);
  --color-border-subtle: var(--core-gray-800);
  --color-border-strong: var(--core-gray-600);
  --color-border-focus: var(--core-primary-400);

  /* Actions */
  --color-action-primary: var(--core-primary-500);
  --color-action-primary-hover: var(--core-primary-400);
  --color-action-primary-pressed: var(--core-primary-600);
  --color-action-secondary: var(--core-gray-700);
  --color-action-secondary-hover: var(--core-gray-600);
  --color-action-disabled: var(--core-gray-800);

  /* Icons */
  --color-icon-primary: var(--core-gray-00);
  --color-icon-secondary: var(--core-gray-200);
  --color-icon-muted: var(--core-gray-500);
  --color-icon-disabled: var(--core-gray-700);
  --color-icon-accent: var(--core-primary-400);

  /* Semantic status — only when the corresponding state is active */
  --color-status-normal: var(--core-green-400);
  --color-status-normal-subtle: var(--core-green-900);
  --color-status-warning: var(--core-yellow-300);
  --color-status-warning-subtle: var(--core-yellow-900);
  --color-status-critical: var(--core-red-400);
  --color-status-critical-subtle: var(--core-red-900);
  --color-status-info: var(--core-primary-300);
  --color-status-offline: var(--core-gray-400);

  /* Overlay */
  --color-overlay-xs: var(--core-gray-alpha-16);
  --color-overlay-sm: var(--core-gray-alpha-24);
  --color-overlay-md: var(--core-gray-alpha-40);
  --color-overlay-lg: var(--core-gray-alpha-64);
  --color-overlay-xl: var(--core-gray-alpha-80);

  /* =========================================================
     SPACING — fixed scale only
     ========================================================= */
  --space-0: 0;
  --space-25: 2px;
  --space-50: 4px;
  --space-75: 8px;
  --space-100: 12px;
  --space-200: 16px;
  --space-300: 24px;
  --space-400: 32px;
  --space-500: 40px;
  --space-600: 48px;
  --space-700: 64px;
  --space-800: 80px;
  --space-900: 96px;

  /* =========================================================
     RADIUS — fixed Tailwind-compatible scale
     ========================================================= */
  --radius-0: 0;
  --radius-2: 2px;
  --radius-4: 4px;
  --radius-6: 6px;
  --radius-8: 8px;
  --radius-12: 12px;
  --radius-16: 16px;
  --radius-24: 24px;
  --radius-full: 9999px;

  /* =========================================================
     TYPOGRAPHY, MOTION, AND LAYOUT
     ========================================================= */
  --font-ui: "Geist", sans-serif;
  --font-mono: "Geist Mono", monospace;

  --motion-curve: cubic-bezier(0.22, 1, 0.36, 1);
  --motion-fast: 200ms;
  --motion-standard: 300ms;
  --motion-layout: 500ms;

  --border-width: 1px;
  --focus-ring-width: 2px;
  --focus-ring-offset: 2px;

  --sidebar-width: 248px;
  --sidebar-width-collapsed: 68px;
  --topbar-height: 64px;
  --content-max-width: 1600px;
}
```

### 2.3 Aturan pemakaian token

-   Selector komponen wajib memakai `--color-*`, `--space-*`, dan
    `--radius-*`, bukan nilai mentah.
-   `--core-*` hanya boleh dipakai untuk mendefinisikan alias Color
    System atau saat membangun tema.
-   Jangan menambahkan nilai spacing/radius baru di tengah skala.
-   Jika nilai layout berada di antara dua token, pilih token terdekat
    yang menjaga keterbacaan.
-   Semua border komponen berbentuk penuh:
    `border: var(--border-width) solid var(--color-border-primary)`.
-   Jangan membuat Light mode kecuali memang menjadi requirement produk.
    Jika ditambahkan, petakan ulang alias Color System; jangan menulis
    ulang komponen dengan hex baru.
-   Untuk produksi, validasi kontras minimal **4.5:1** untuk teks normal
    dan **3:1** untuk teks besar, ikon, border input, serta focus ring.

------------------------------------------------------------------------

## 3. Typography & Telemetry Copywriting Rules

### 3.1 Font

-   **Geist** adalah satu-satunya font UI.
-   **Geist Mono** hanya untuk angka sensor, debit, ketinggian air,
    kecepatan arus, ID perangkat, kode, dan timestamp.
-   Dilarang memakai Inter, Roboto, Arial, Open Sans, Helvetica, atau
    font display dekoratif.
-   Dilarang memakai italic dan font weight 900.
-   Bobot maksimum adalah 700. Gunakan 400 untuk body, 500 untuk label,
    600 untuk heading/penekanan, dan 700 hanya untuk prioritas tinggi.

``` css
body {
  font-family: var(--font-ui);
  font-size: 14px;
  line-height: 20px;
  font-weight: 400;
  color: var(--color-text-primary);
  font-variant-numeric: tabular-nums;
}

.telemetry-value,
.telemetry-unit,
.timestamp,
.device-id,
.numeric-cell {
  font-family: var(--font-mono);
  font-variant-numeric: tabular-nums lining-nums;
  font-feature-settings: "tnum" 1, "lnum" 1;
}
```

### 3.2 Skala tipografi ketat

Gunakan skala berikut. Jangan menciptakan ukuran font arbitrer.

  Token gaya      Ukuran / line-height   Weight Penggunaan
  ------------- ---------------------- -------- -------------------------------------
  `heading-1`                  60 / 60      600 Judul halaman utama, jarang dipakai
  `heading-2`                  48 / 48      600 Judul area utama
  `heading-3`                  36 / 40      600 Judul section besar
  `heading-4`                  30 / 36      600 Judul panel dominan
  `heading-5`                  24 / 32      600 Judul halaman dashboard
  `heading-6`                  20 / 28      600 Judul panel
  `title-1`                    20 / 28      500 Nama lokasi/perangkat utama
  `title-2`                    18 / 28      500 Judul komponen
  `title-3`                    16 / 24      500 Judul kartu/panel
  `title-4`                    14 / 20      500 Label navigasi
  `title-5`                    12 / 16      500 Label kecil
  `body-1`                     16 / 24      600 Penekanan isi
  `body-2`                     16 / 24      500 Isi utama
  `body-3`                     16 / 24      400 Paragraf
  `body-4`                     14 / 20      600 Isi ringkas tegas
  `body-5`                     14 / 20      500 Isi standar
  `body-6`                     14 / 20      400 Deskripsi
  `caption-1`                  14 / 20      500 Metadata penting
  `caption-2`                  14 / 20      400 Metadata biasa
  `caption-3`                  12 / 16      600 Label status/kolom
  `caption-4`                  12 / 16      500 Timestamp ringkas
  `caption-5`                  12 / 16      400 Helper text

### 3.3 Aturan angka telemetri

-   Angka yang berubah dari waktu ke waktu harus memakai Geist Mono dan
    `tabular-nums` agar digit tidak bergeser.
-   Pisahkan nilai dan unit secara visual tetapi tetap dekat: `4.7` +
    `cm`, `2.35` + `L/s`.
-   Pertahankan presisi sesuai karakter sensor. Jangan menambahkan
    desimal palsu pada data aktual; jangan membulatkan data aktual
    secara sembarangan.
-   Data demo harus realistis, misalnya `4.7 cm`, `0.83 m/s`,
    `2.35 L/s`, `68.4 cm`, `12.6 min`.
-   Jangan gunakan angka bulat yang berulang di semua kartu. Timestamp
    dan nilai antarbaris harus bervariasi secara masuk akal.
-   Tampilkan waktu pembaruan data dan status koneksi sensor. Jangan
    membuat data lama tampak real-time.
-   Jika data tidak tersedia, tampilkan `—` atau `Tidak tersedia`, bukan
    angka nol yang dapat disalahartikan.

### 3.4 Copywriting telemetri

-   Gunakan kalimat pendek, spesifik, netral, dan operasional.
-   Gunakan sentence case untuk heading, tombol, label, dan navigasi.
-   Dilarang memakai hype words seperti `revolutionize`, `supercharge`,
    `cutting edge`, `effortless`, `world class`, `smartest`, atau klaim
    sejenis.
-   Jangan memakai tanda seru untuk pesan sistem.
-   Jangan mengklaim AI memprediksi sesuatu jika model/data tidak
    benar-benar menyediakan prediksi tersebut.
-   Bedakan **pengukuran**, **estimasi**, dan **prediksi** dengan label
    yang eksplisit.
-   Contoh copy yang benar:
    -   `Ketinggian air`
    -   `Kecepatan arus`
    -   `Indikasi penyumbatan`
    -   `Risiko luapan dalam 30 menit`
    -   `Data terakhir diterima 14:32:08`
    -   `Sensor tidak mengirim data selama 6 menit`
    -   `Prediksi belum tersedia: data historis belum mencukupi`
-   Contoh copy yang dilarang:
    -   `AI super pintar menjaga drainase Anda!`
    -   `Revolusi monitoring saluran air`
    -   `Semua aman 100%`
    -   `Sistem paling canggih`

------------------------------------------------------------------------

## 4. Layout, Component & Anti-Pill Rules

### 4.1 Kerangka dashboard

Gunakan shell aplikasi yang stabil:

-   **Sidebar kiri:** navigasi area, lokasi, dan perangkat. Dapat
    diciutkan.
-   **Topbar:** nama halaman/lokasi aktif, waktu sistem atau rentang
    waktu, status koneksi global, dan kontrol akun seperlunya.
-   **Main content:** satu area scroll utama; jangan membuat beberapa
    scrollbar bersarang tanpa alasan.
-   **Content width:** maksimum sekitar 1600px. Pada layar lebar, jangan
    membiarkan data melebar tanpa batas.
-   **Responsive:** pada layar kecil sidebar berubah menjadi drawer;
    tabel memakai overflow horizontal yang terkontrol atau tampilan
    baris ringkas. Jangan mengecilkan semua teks sampai sulit dibaca.

### 4.2 Navbar / topbar

-   Tinggi baseline `64px`, surface solid, border penuh pada container
    bila container memiliki bentuk.
-   Hindari floating glass navbar, blur dekoratif, dan pill navigation.
-   Susun: identitas area di kiri, kontrol waktu/filter seperlunya di
    tengah, status koneksi dan kontrol pengguna di kanan.
-   Status koneksi global ditampilkan sebagai teks singkat dengan satu
    titik 6--8px.
-   Jangan menumpuk banyak ikon tanpa label atau tooltip yang dapat
    diakses.
-   Topbar harus tetap ringkas dan tidak mengambil perhatian dari data.

### 4.3 Collapsible sidebar

-   Lebar terbuka `248px`, lebar tertutup `68px`.
-   Gunakan surface `--color-surface-primary`; border penuh pada panel.
-   Navigasi berupa daftar vertikal dengan tinggi target klik yang
    nyaman.
-   Item aktif memakai perubahan surface netral dan indikator
    tipografi/ikon. Jangan membuat setiap item menjadi pill.
-   Saat collapsed, tampilkan ikon dan tooltip; pastikan aksesibilitas
    melalui `aria-label`.
-   Transisi collapse hanya pada `transform` dan `opacity`. Hindari
    animasi `width` jika bertentangan dengan aturan motion; boleh
    mengganti state layout secara langsung atau memakai transform pada
    panel/isi.
-   Pada mobile, sidebar menjadi drawer dengan backdrop solid/transparan
    yang terukur dan tombol close yang jelas.

### 4.4 Metric cards

Metric card bukan dekorasi. Setiap kartu harus menjawab satu pertanyaan
operasional.

Susunan yang disarankan: 1. Label metrik dan konteks lokasi/sensor. 2.
Nilai utama dalam Geist Mono. 3. Unit. 4. Perubahan terhadap periode
sebelumnya atau batas normal, hanya jika datanya tersedia. 5.
Timestamp/indikator freshness.

Aturan: - Jangan semua kartu memakai ukuran, warna, dan bobot visual
yang sama. - Metrik paling kritis mendapat area lebih dominan. Contoh:
ketinggian air dan risiko luapan dapat menempati area utama; metrik
sekunder menjadi pendamping. - Hindari sparkline dekoratif jika tidak
menyampaikan tren yang relevan. - Jangan menaruh badge pada setiap
kartu. - Gunakan titik status 6--8px dan label teks untuk kondisi
sensor. - Kartu memakai radius sesuai token dan border penuh 1px. Tidak
ada shadow tebal atau glow.

### 4.5 Layout data: asymmetric, bukan grid otomatis

-   Jangan otomatis membuat tiga atau empat kolom kartu simetris.
-   Mulai dari pertanyaan: data apa yang paling penting untuk keputusan
    operator?
-   Gunakan grid asimetris jika hierarki datanya mendukung, misalnya
    panel ketinggian air dominan, grafik tren di sebelahnya, dan
    ringkasan sensor/indikasi sumbatan pada area sekunder.
-   Bento layout bukan tujuan. Jangan memecah setiap metrik menjadi
    kotak hanya agar tampak modern.
-   Jaga alignment label, nilai, dan baseline antarkomponen.
-   Gunakan whitespace untuk mengelompokkan informasi, bukan menambahkan
    ornamen.

### 4.6 Chart.js

-   Chart harus menjawab pertanyaan yang jelas: tren ketinggian air,
    kecepatan arus, debit, atau ambang risiko.
-   Gunakan satu warna aksen untuk seri utama. Warna semantik hanya
    untuk threshold atau kejadian status aktif.
-   Background chart transparan/menyatu dengan surface; tanpa gradient
    fill dekoratif.
-   Gridline tipis dengan warna border sekunder. Kurangi jumlah tick
    agar tidak bising.
-   Label sumbu, unit, rentang waktu, dan tooltip harus jelas.
-   Tooltip menampilkan timestamp dan nilai beserta unit; gunakan angka
    dengan presisi yang konsisten.
-   Jangan memotong sumbu secara menyesatkan. Jika sumbu tidak dimulai
    dari nol, pastikan konteks visualnya jelas dan sesuai jenis data.
-   Gunakan data aktual jika tersedia. Data demo wajib ditandai sebagai
    simulasi.
-   Sediakan fallback bila Chart.js gagal dimuat atau data kosong;
    informasi inti tidak boleh hilang seluruhnya.
-   Pastikan chart responsif dan tidak memaksa horizontal overflow pada
    viewport kecil.

### 4.7 Log table

Kolom yang relevan dapat mencakup: - Waktu - Lokasi / ID sensor - Jenis
kejadian - Nilai terukur - Status / tindak lanjut

Aturan: - Header tabel memakai caption yang jelas, bukan huruf kapital
berlebihan. - Angka, ID, dan timestamp menggunakan Geist Mono. - Baris
dipisahkan dengan divider horizontal 1px netral di dalam table body;
larangan single-side border berlaku untuk **kartu/panel**, bukan divider
internal tabel. - Jangan memberi badge warna-warni pada setiap baris.
Status biasa berupa teks; status penting dapat memakai titik indikator
kecil. - Badge hanya untuk **Status Keputusan AI utama** yang
benar-benar meminta perhatian operator. - Sediakan empty state, loading
state, error state, dan pagination/filter jika jumlah data
membutuhkannya. - Pastikan header kolom tetap terbaca saat tabel padat.
Jangan mengorbankan kontras demi kepadatan.

### 4.8 Status Keputusan AI utama

Satu-satunya penggunaan badge yang diizinkan adalah status keputusan AI
utama, misalnya: - `NORMAL` - `WASPADA` - `KRITIS`

Badge ini harus: - Muncul pada satu area keputusan utama, bukan diulang
di semua komponen. - Memiliki teks yang eksplisit dan kontras memadai. -
Menggunakan warna semantik hanya ketika status tersebut aktif. -
Disertai alasan singkat, misalnya
`Ketinggian air meningkat 8.4 cm dalam 10 menit`. - Menampilkan waktu
pembaruan dan tingkat keyakinan hanya jika sistem memang menyediakan
datanya. - Tidak menyiratkan kepastian absolut dari sebuah prediksi.

### 4.9 Radius bersarang

Setiap elemen di dalam container harus mengikuti rumus:

``` text
inner radius = outer radius - gap
```

Contoh: - Outer panel radius `16px`. - Jarak dari tepi panel ke elemen
dalam `8px`. - Radius elemen dalam = `16px - 8px = 8px`.

Aturan: - Hitung berdasarkan gap/padding aktual, bukan perkiraan
visual. - Terapkan hanya jika gap kurang dari 32px dan hasil radius
lebih besar dari 2px. - Jika hasil 2px atau kurang, gunakan
square/unchanged sesuai konteks. - Jangan memberi radius `full` pada
tombol, input, tab, atau status hanya karena terlihat modern. Gunakan
radius kecil yang konsisten.

### 4.10 Ikon

-   Gunakan **Phosphor Icons** saja.
-   Ambil ikon sebagai SVG; jangan mencampur paket ikon.
-   Gunakan satu ketebalan stroke/weight secara konsisten di seluruh
    produk.
-   Ikon harus punya fungsi yang jelas dan ukuran konsisten.
-   Jangan mengganti label penting dengan ikon yang ambigu.
-   Ikon dekoratif harus dihindari. Ikon status tetap disertai teks.

------------------------------------------------------------------------

## 5. Interactive States & Motion

### 5.1 State wajib

Setiap elemen interaktif wajib memiliki state yang dirancang dan diuji.

  -----------------------------------------------------------------------
  State                   Perilaku visual         Ketentuan
  ----------------------- ----------------------- -----------------------
  Default                 Surface dan border      Kontras teks memadai
                          standar                 

  Hover                   Pergeseran surface      Jangan mengandalkan
                          netral atau opacity     perubahan warna saja
                          ringan                  

  Active / Pressed        `scale(0.98)` atau      Feedback singkat, tanpa
                          `translateY(1px)`       bounce

  Focus-visible           Ring 2px dengan offset  Wajib terlihat untuk
                          2px                     keyboard

  Disabled                Kontras diturunkan      Jangan terlihat seperti
                          secara terukur          elemen aktif

  Loading                 Skeleton mengikuti      Hindari spinner sebagai
                          bentuk konten aktual    satu-satunya feedback

  Empty                   Pesan spesifik dan      Jangan biarkan panel
                          tindakan berikutnya     kosong
                          bila relevan            

  Offline                 Status koneksi dan      Jangan tampilkan data
                          waktu data terakhir     stale seolah real-time

  Error                   Pesan yang menjelaskan  Jangan gunakan
                          kegagalan dan langkah   `window.alert()`
                          berikutnya              

  Success                 Konfirmasi singkat dan  Jangan gunakan
                          faktual                 animasi/perayaan
                                                  berlebihan
  -----------------------------------------------------------------------

### 5.2 Contoh CSS state

``` css
.interactive {
  transition:
    transform var(--motion-standard) var(--motion-curve),
    opacity var(--motion-standard) var(--motion-curve);
}

.interactive:hover {
  opacity: 0.92;
}

.interactive:active {
  transform: scale(0.98);
}

.interactive:focus-visible {
  outline: var(--focus-ring-width) solid var(--color-border-focus);
  outline-offset: var(--focus-ring-offset);
}

.interactive:disabled,
.interactive[aria-disabled="true"] {
  opacity: 0.48;
  cursor: not-allowed;
}

@media (prefers-reduced-motion: reduce) {
  *,
  *::before,
  *::after {
    scroll-behavior: auto !important;
    animation-duration: 0.01ms !important;
    animation-iteration-count: 1 !important;
    transition-duration: 0.01ms !important;
  }
}
```

### 5.3 Loading skeleton

-   Bentuk skeleton harus meniru struktur konten yang sedang dimuat:
    label, nilai, chart, atau baris tabel.
-   Gunakan permukaan netral bertingkat; jangan memakai shimmer
    gradient.
-   Jangan mengganti seluruh dashboard dengan spinner.
-   Pertahankan dimensi komponen agar layout tidak meloncat ketika data
    tiba.
-   Sertakan teks aksesibel seperti `Memuat data sensor`.

### 5.4 Empty state

-   Jelaskan apa yang belum tersedia:
    `Belum ada data pada rentang waktu ini`.
-   Beri konteks atau langkah yang masuk akal: ubah rentang waktu, pilih
    lokasi, atau periksa koneksi sensor.
-   Jangan menggunakan ilustrasi besar, karakter lucu, atau copy
    pemasaran.
-   Jangan menyamakan data kosong dengan nilai nol.

### 5.5 Offline dan stale data

-   Tampilkan status `OFFLINE` atau `DATA TERLAMBAT` dengan indikator
    kecil dan teks.
-   Tampilkan timestamp terakhir yang diterima.
-   Pertahankan data terakhir sebagai data historis hanya jika diberi
    penanda stale yang jelas.
-   Jangan terus menggerakkan animasi atau indikator live ketika sumber
    data terputus.
-   Jangan mengarang nilai pengganti.

### 5.6 Error state

-   Pesan menyebutkan apa yang gagal dan apa yang dapat dilakukan
    operator.
-   Contoh:
    `Data sensor SD-04 gagal dimuat. Periksa koneksi perangkat atau coba muat ulang.`
-   Error lokal ditampilkan dekat komponen terkait; error global
    ditampilkan di area status sistem.
-   Sediakan retry jika retry memang dapat dilakukan.
-   Jangan menyembunyikan kegagalan API di console saja.

### 5.7 Motion contract

Semua transisi menggunakan:

``` css
cubic-bezier(0.22, 1, 0.36, 1)
```

Ketentuan mutlak: - Hanya animasikan `transform` dan `opacity`. - Jangan
animasikan `top`, `left`, `width`, `height`, `margin`, `padding`,
`border-width`, atau properti layout lain. - Durasi standar 300ms;
perubahan posisi/layout yang memang perlu dapat memakai 500ms. - Hover
tidak boleh lebih cepat dari 200ms. - Hindari looping animation untuk
data yang tidak benar-benar live. - Jangan gunakan `ease`, `linear`,
atau `ease-in-out`. - Hormati `prefers-reduced-motion`. - Gunakan motion
untuk menjelaskan perubahan state, bukan untuk menarik perhatian tanpa
alasan.

------------------------------------------------------------------------

## 6. Pre-Commit Anti-Slop Checklist

Sebelum kode diterima, AI Coding Agent dan developer wajib memeriksa
semua poin berikut. Jika ada satu larangan keras yang dilanggar,
pekerjaan belum siap di-commit.

### 6.1 Visual system

-   [ ] Dashboard terasa seperti industrial telemetry, bukan template
    admin generik.
-   [ ] Tidak ada palet `#0f172a` / `#1e293b`, background gradient, neon
    glow, atau aksen ungu/cyan generik.
-   [ ] Dark surfaces hanya menggunakan neutral flat yang ditetapkan.
-   [ ] Hanya ada satu aksen produk non-semantik dan saturasinya di
    bawah 80%.
-   [ ] Warna hijau/kuning/merah hanya muncul saat status terkait aktif.
-   [ ] Tidak ada badge/pill berwarna yang diulang pada kartu atau
    setiap baris tabel.
-   [ ] Badge hanya dipakai untuk Status Keputusan AI utama.
-   [ ] Tidak ada tiga kartu simetris sebagai default tanpa alasan
    hierarki data.
-   [ ] Border kartu/panel penuh 1px atau tidak ada; tidak ada
    single-side border pada kartu.
-   [ ] Nested radius dihitung dengan rumus `inner = outer - gap`.

### 6.2 Tokens and code quality

-   [ ] Semua warna komponen berasal dari Color System tokens.
-   [ ] Core Colors hanya digunakan untuk membentuk alias Color System.
-   [ ] Semua spacing berasal dari skala token yang disediakan.
-   [ ] Semua radius berasal dari skala token yang disediakan.
-   [ ] Tidak ada hex ad hoc di selector komponen.
-   [ ] CSS tidak berisi nilai spacing/radius arbitrer yang menyimpang
    dari sistem.
-   [ ] HTML memakai elemen semantik (`header`, `nav`, `main`,
    `section`, `aside`, `table`, dan elemen form sesuai fungsi).
-   [ ] Vanilla JavaScript dipisah dari manipulasi DOM yang tidak perlu;
    event listener dan state dikelola jelas.
-   [ ] Chart.js memiliki fallback ketika library atau data gagal
    tersedia.

### 6.3 Typography and content

-   [ ] UI memakai Geist dan angka telemetri memakai Geist Mono.
-   [ ] Angka memakai `font-variant-numeric: tabular-nums`.
-   [ ] Tidak ada italic atau font weight 900.
-   [ ] Ukuran teks mengikuti skala yang ditentukan.
-   [ ] Heading dan label menggunakan sentence case.
-   [ ] Copy teknis, ringkas, tenang, dan bebas hype.
-   [ ] Tidak ada tanda seru berlebihan.
-   [ ] Data demo realistis dan ditandai sebagai simulasi.
-   [ ] Tidak ada angka dummy yang tampak dibuat asal atau terlalu
    bulat.
-   [ ] Data kosong tidak ditampilkan sebagai nol.
-   [ ] Pengukuran, estimasi, dan prediksi dibedakan secara eksplisit.

### 6.4 Components and interaction

-   [ ] Navbar/topbar ringkas dan tidak memakai glassmorphism dekoratif.
-   [ ] Sidebar dapat diciutkan dan memiliki state mobile yang layak.
-   [ ] Metric card menunjukkan konteks, nilai, unit, dan freshness.
-   [ ] Chart memiliki unit, rentang waktu, tooltip, dan gridline yang
    tenang.
-   [ ] Log table menggunakan angka/timestamp monospace dan status tanpa
    badge berlebihan.
-   [ ] Semua kontrol memiliki hover, active, focus-visible, dan
    disabled state.
-   [ ] Loading menggunakan skeleton sesuai bentuk konten.
-   [ ] Empty state menjelaskan kondisi dan langkah berikutnya.
-   [ ] Offline/stale state menampilkan waktu data terakhir.
-   [ ] Error state spesifik dan tidak menggunakan `window.alert()`.
-   [ ] Tidak ada dead button, dead link, atau `href="#"`.
-   [ ] Navigasi aktif ditandai dengan jelas.

### 6.5 Motion and accessibility

-   [ ] Semua transisi memakai `cubic-bezier(0.22, 1, 0.36, 1)`.
-   [ ] Hanya `transform` dan `opacity` yang dianimasikan.
-   [ ] `prefers-reduced-motion` dihormati.
-   [ ] Focus ring terlihat dan tidak hanya berupa perubahan warna teks.
-   [ ] Kontras teks normal minimal 4.5:1.
-   [ ] Kontras teks besar dan komponen UI minimal 3:1.
-   [ ] Status tidak disampaikan melalui warna saja.
-   [ ] Kontrol dapat dioperasikan dengan keyboard.
-   [ ] Ikon menggunakan Phosphor SVG dengan satu ketebalan stroke.

### 6.6 Final review

-   [ ] Tampilan diuji pada desktop, tablet, dan viewport mobile sekitar
    390px.
-   [ ] Tidak ada horizontal overflow yang tidak disengaja.
-   [ ] Hierarki visual mengarahkan mata ke risiko operasional paling
    penting.
-   [ ] Tidak ada ornamen yang lebih dominan daripada data.
-   [ ] Data aktual tidak pernah diganti dengan angka demo tanpa label.
-   [ ] Semua state penting sudah diperiksa, bukan hanya tampilan
    default.

**Keputusan akhir:** `PASS` hanya jika semua larangan keras dipatuhi dan
seluruh state penting berfungsi. Jika belum, perbaiki sebelum commit.
Jangan menyebut desain "selesai" hanya karena halaman berhasil dirender.
