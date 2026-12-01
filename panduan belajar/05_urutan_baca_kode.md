# 05 — Urutan membaca kode

Jangan membaca kode dari file terbesar. Baca dari yang **kecil, aktif, dan berdiri
sendiri** dulu, baru yang besar. Total kode yang benar-benar jalan sekitar 5.000
baris; sisanya duplikat atau tidak terpakai.

Setiap langkah di bawah punya: **file**, **berapa lama**, **apa yang dicari**, dan
**pertanyaan yang harus bisa kamu jawab** sebelum lanjut. Kalau belum bisa menjawab,
ulang langkah itu — jangan dipaksakan.

Gunakan editor dengan fitur "go to definition" (VS Code sudah terpasang di mesin
ini: `code ~/emosver_rov`). Klik kanan nama fungsi → *Go to Definition* jauh lebih
cepat daripada scroll manual.

---

## Sebelum mulai: bersihkan pandangan

Buat daftar "jangan dibaca dulu" dan patuhi:

| Abaikan | Alasan |
|---|---|
| `rov_intelligent/src/intwlligwntnw.cpp`, `intelligentnw.hpp` | duplikat, nama salah ketik, tidak masuk kompilasi |
| `rov_comm/src/*.cpp`, `rov_comm/src/*.hpp` | tidak dikompilasi (`add_executable` di-comment). Baca komentarnya nanti sebagai referensi desain, bukan sekarang |
| `rov_vision/src/vision_node/` | folder kosong |
| `build/`, `install/`, `log/` | hasil generate |
| `realsense-ros/` | kode pihak ketiga |
| `*.tlog`, `*.parm`, `can` | data, bukan program |

---

## Langkah 1 — Bentuk datanya (30 menit)

**Baca:** `rov_comm/msg/BaseCommand.msg` lalu `rov_comm/msg/RovTelemetry.msg`.

Dua file ini adalah "kamus" seluruh sistem. Setiap nama field yang kamu lihat di
kode C++ berasal dari sini.

Perhatikan pola di `BaseCommand.msg`: ada **dua cara** menyampaikan perintah gerak
sekaligus — `cmd_forward`/`cmd_yaw`/... (nilai yang sudah dihitung) **dan**
`left_x`/`left_y`/`right_x`/`right_y`/`l2`/`r2` (posisi joystick mentah) **dan**
`thruster[6]` (nilai per motor). Artinya basestation bisa memerintah di tiga tingkat
berbeda. Saat membaca `applyCommand()` nanti, perhatikan tingkat mana yang benar-benar
dipakai.

**Harus bisa jawab:**
- Apa beda `arming` (int32) dan `arm_status` (bool di `RovTelemetry`)?
- Field apa yang membawa keadaan tombol darurat?
- Berapa elemen array `thruster`?

## Langkah 2 — Program terkecil: `rov_embedded` (1 jam)

**Baca berurutan:**
1. `rov_embedded/src/main.cpp` (9 baris — seluruhnya)
2. `rov_embedded/src/embedded.hpp` (32 baris)
3. `rov_embedded/src/embedded.cpp` (121 baris)

Ini contoh lengkap satu node ROS dari nol: bikin node, bikin publisher, baca
hardware di thread terpisah, publish. Karena kecil, kamu bisa paham **100%**-nya,
dan pola yang sama berulang di semua package lain.

Hal yang baru di sini dibanding konsep ROS:
- **Thread kedua** (`serial_thread_`) karena membaca serial tidak boleh menghalangi
  callback ROS. Data dibaca terus-menerus di latar belakang.
- **`termios`**: cara Linux mengatur port serial (kecepatan 115200, 8 bit, tanpa
  parity). Kamu tidak perlu menghafal flag-nya; cukup tahu blok itu "menyetel port".

**Harus bisa jawab:**
- Apa yang terjadi kalau papan STM32 tidak tercolok saat program dijalankan?
- Kenapa pembacaan dilakukan per 1 karakter, bukan per baris sekaligus?
- Apa isi pesan yang sampai ke subscriber `/embedded/data`?

## Langkah 3 — Cara sistem dinyalakan (45 menit)

**Baca:** `rov_comm/launch/rov_comm.py` (393 baris, tapi berulang).

Jangan dibaca baris per baris. Langsung loncat ke bagian paling bawah, yaitu daftar
di dalam `return LaunchDescription([...])`. Di situlah tertulis **apa yang
benar-benar dinyalakan**. Saat ini isinya:

- `rov_pixhawk1`, `rov_pixhawk2` — dua proses MAVProxy (pegang port USB Pixhawk)
- `rov_mavros1`, `rov_mavros2` — dua node MAVROS
- `rov_intelligent`, `rov_vision`
- sisanya (`rov_embedded`, `rov_strategy`, `rov_realsense`, dan semua varian
  `rov1_*`/`rov2_*`) diawali `#`, artinya **tidak ikut jalan**

Jadi launch file ini **belum menyalakan seluruh sistem**. Tiga node itu harus
dijalankan terpisah dengan `ros2 run` kalau dibutuhkan.

Lalu perhatikan tiga hal di definisi node-nya (bagian tengah file):
- `namespace="rov1/pixhawk1"` — ini yang membuat topic MAVROS berawalan
  `/rov1/pixhawk1/...`, bukan `/mavros/...`.
- `parameters=[{'fcu_url': 'udp://127.0.0.1:***@'}]` — MAVROS tidak terhubung
  langsung ke Pixhawk, tapi ke MAVProxy yang sudah berjalan di komputer yang sama.
- `prefix='xterm -hold -title "..." -e'` — tiap node dibuka di jendela terminal
  sendiri supaya log-nya terpisah.

**Harus bisa jawab:**
- Ada berapa proses yang **benar-benar** dijalankan (yang tidak di-comment)?
- Kalau kamu hanya ingin koneksi ke Pixhawk tanpa menyalakan node ROV, file mana
  yang dipakai? (petunjuk: ada 3 file di `rov_comm/launch/`)
- Node apa yang harus kamu jalankan manual dengan `ros2 run` karena tidak termasuk
  di launch ini?

## Langkah 4 — Inti sistem: `rov_intelligent` (2–3 jam, boleh dipecah)

**Baca berurutan:**
1. `rov_intelligent/src/main.cpp` — bagaimana `rov_id` ditentukan
2. `rov_intelligent/src/intelligent.hpp` — hanya bagian konstanta dan daftar fungsi
   (jangan baca struct satu per satu dulu)
3. `rov_intelligent/src/intelligent.cpp` — fungsi per fungsi, urutan ini:

| Urutan | Fungsi | Baris (perkiraan) | Isi |
|---|---|---|---|
| 1 | `initQoS` | 47 | aturan pengiriman pesan |
| 2 | `initSubscription` | 74 | topic apa yang didengarkan |
| 3 | `initPublisher` | 175 | topic apa yang dikirim |
| 4 | `initClient` | 205 | service MAVROS (arm, set mode) |
| 5 | `initTimers` | 226 | jadwal: 10 ms, 50 ms, 5 detik |
| 6 | `callbackCommand` | 255 | apa yang dilakukan saat perintah masuk |
| 7 | `applyCommand` | 395 | terjemahkan perintah jadi PWM |
| 8 | `onPublishTelemetry` | 514 | kirim laporan ke basestation |
| 9 | `onWatchdog` + `enterSafeMode` | 577, 742 | pengaman koneksi putus |
| 10 | `fillTelemetryMsg` | 751 | field telemetri diisi dari mana |
| 11 | `updateEmbeddedData` | 794 | **perhatikan: tidak pernah dipanggil** |

Langkah 11 sengaja dicantumkan. Fungsi itu satu-satunya yang mengisi `sensor_data_`,
tapi tidak ada yang memanggilnya (pemanggilnya dulu ada di `broker.cpp` yang sudah
tidak dikompilasi). Akibatnya sebagian field telemetri selalu 0. Penjelasan lengkap
ada di `04_alur_data.md` bagian 5. Menemukan hal seperti ini — kode yang ada tapi
tidak tersambung — adalah keterampilan membaca kode yang paling berharga.

**Cara membaca fungsi yang efektif:** untuk tiap fungsi, tulis satu kalimat
"fungsi ini menerima X dan menghasilkan Y". Kalau satu fungsi lebih dari 40 baris,
pecah jadi beberapa kalimat. Ini memaksa kamu paham, bukan sekadar mengenali.

Dua fungsi boleh dilewati dulu: `fullAutonomus()` (baris 441) dan `quaternionToEuler()`
(baris 151, rumus matematika konversi orientasi — pakai saja, jangan diturunkan ulang).

**Harus bisa jawab:**
- Berapa milidetik sekali telemetri dikirim, dan di konstanta mana angkanya?
- Apa yang terjadi tepat 0,5 detik setelah basestation berhenti mengirim perintah?
- Sebutkan 3 topic yang di-publish node ini dan tipe pesannya masing-masing.

## Langkah 5 — Kamera: `rov_vision` (1–2 jam)

**Baca:** `rov_vision/src/rov_vision/rov_vision.hpp` (konstanta di atas), lalu
`rov_vision.cpp`.

Yang perlu dipahami hanya alurnya, bukan detail OpenCV:
1. Dua kamera dikonfigurasi di `cam_config_[0]` dan `[1]` (device, topic, apakah pakai
   MJPEG passthrough).
2. Tiap kamera punya thread sendiri yang terus mengambil frame (`startCaptureThreads`).
3. Timer 15 fps mengambil frame terbaru dan mem-publish `CompressedImage`.

Konsep baru: **kenapa thread terpisah untuk kamera?** Karena mengambil frame dari
USB butuh waktu dan sering menunggu. Kalau dilakukan di callback timer, seluruh node
jadi ikut melambat. Sama seperti pola serial di `rov_embedded`.

**Harus bisa jawab:**
- Berapa resolusi dan fps yang dikirim?
- Kenapa kamera 1 tidak memakai MJPEG passthrough sedangkan kamera 2 memakai?
  (jawabannya ada di komentar kode, baris ~24)

## Langkah 6 — Misi otomatis: `rov_strategy` (beberapa sesi)

File terbesar (3.086 baris) dan paling tidak terstruktur. **Jangan dibaca urut dari
atas.** Baca berdasarkan fungsi, dan mulai dari yang kecil:

1. `rov_strategy/src/strategy.hpp` — daftar nama fungsi. Ini daftar isinya.
2. `rov_strategy/src/main.cpp` — lihat fungsi mana yang benar-benar dipanggil di
   dalam `while (rclcpp::ok())`. Banyak yang di-comment; yang tidak di-comment itulah
   yang jalan.
3. Baru buka `strategy.cpp`, dan hanya fungsi yang dipanggil dari `main.cpp` itu.
   Sekalian catat **dari mana datanya berasal**, karena ini bagian yang paling jelas
   di seluruh codebase. Semua subscription-nya ada di `strategy_init()` (baris 79):

   | Data | Topic sumber |
   |---|---|
   | Jarak ultrasonic + tombol (`us1`, `us2`, `button`) | `/embedded/data` (dari `rov_embedded`) |
   | Kemiringan, giroskop, percepatan | `/rov1/pixhawk1/imu/data` |
   | Arah kompas (`heading_deg`) | `/rov1/pixhawk1/global_position/compass_hdg` |
   | Kedalaman (`depth`) | `/rov1/pixhawk1/global_position/rel_alt` |
   | GPS mentah + kualitas sinyal | `/rov1/pixhawk1/gpsstatus/gps1/raw` |
   | Posisi dari RealSense | `/camera/pose/sample` |
   | Posisi global | `/rov1/pixhawk1/global_position/global` |

   Dan satu-satunya yang dia kirim: `/rov1/pixhawk1/rc/override`.

   Perhatikan bedanya dengan `rov_intelligent`: `rov_strategy` **langsung** berlangganan
   ke `/embedded/data`, sedangkan `rov_intelligent` menanti data lewat fungsi
   `updateEmbeddedData()` yang sudah tidak terpanggil. Jadi untuk jalur sensor STM32,
   `rov_strategy` adalah yang benar-benar tersambung.

Urutan fungsi dari "alat" ke "skenario":

| Tingkat | Fungsi | Untuk apa |
|---|---|---|
| Alat dasar | `set_rc_channels`, `rov_move` | kirim PWM ke Pixhawk |
| Alat dasar | `arm_pix1`, `disarm_pix1`, `set_pix1_mode` | nyalakan/matikan & ganti mode |
| Manuver | `rov_target_depth`, `rov_heading`, `wait_sec` | satu gerakan sampai selesai |
| Navigasi | `get_position_accurate`, `get_distance_deg1`, `get_lat_lon_offset` | hitung jarak & arah dari GPS |
| Skenario | `startegy_main`, `startegy_main_autonomous` | susunan manuver jadi misi |

Perhatikan `step_main` di `main.cpp`: misi di sini ditulis sebagai **state machine
sederhana berbasis angka langkah**. `wait_sec(3.0, 1)` artinya "tunggu 3 detik lalu
lompat ke langkah 1". Pola ini diulang di seluruh skenario: tiap langkah mengerjakan
satu hal, lalu menaikkan nomor langkah.

**Harus bisa jawab:**
- Dari `main.cpp`, misi apa yang benar-benar aktif (tidak di-comment)?
- Apa urutan pemanggilan di `startegy_main()` — sebutkan 5 langkah pertamanya.
- Dari mana `rov_strategy` mendapat data kedalaman saat ini?

## Langkah 7 — Baru sekarang baca kode lama (opsional)

Setelah langkah 1–6, baca `rov_comm/src/broker.hpp` dan `broker.cpp`. Bukan untuk
menghafal, tapi untuk membandingkan: apa yang dulu direncanakan terpisah (node
broker khusus) dan sekarang digabung ke `rov_intelligent`. Komentar di `broker.hpp`
adalah penjelasan arsitektur terbaik yang ada di seluruh codebase.

---

## Kebiasaan saat membaca yang menghemat waktu

- **Satu pertanyaan aktif.** Jangan membaca "untuk paham". Baca untuk menjawab
  pertanyaan konkret, misalnya "di mana nilai `cmd_forward` berubah jadi PWM?".
- **Gambar panah.** Tiap kali lihat `create_publisher("...")`, catat di kertas:
  `nama_node → /topic → tipe`. Setelah langkah 4, kertasmu harus mirip diagram di
  `04_alur_data.md`.
- **Jalankan yang aman.** `rov_embedded` butuh STM32, tapi `rov_vision` bisa diuji
  dengan webcam biasa, dan semua message bisa kamu buat sendiri dengan
  `ros2 topic pub`. Melihat data hidup membuat kode 10× lebih cepat paham daripada
  dibaca diam-diam.
- **Tandai, jangan langsung ubah.** Kalau menemukan yang aneh, tulis di catatan.
  Jangan "membereskan" kode sebelum kamu paham kenapa ditulis begitu — banyak yang
  kelihatannya aneh tapi sengaja (misalnya dua Pixhawk).

---

## Perkiraan jadwal

| Hari | Target | Selesai kalau... |
|---|---|---|
| 1 | Langkah 1 + latihan di `02_konsep_ros2.md` | bisa menjelaskan isi `BaseCommand` dengan kata sendiri |
| 2 | Langkah 2 (`rov_embedded`) | bisa menjelaskan alur serial → topic |
| 3 | Langkah 3 (launch) | bisa menyebut semua proses yang dinyalakan dan urutan hubungannya |
| 4–5 | Langkah 4 (`rov_intelligent`) | bisa menelusuri satu perintah joystick sampai jadi PWM |
| 6 | Langkah 5 (`rov_vision`) | bisa menjelaskan kenapa ada thread terpisah |
| 7–9 | Langkah 6 (`rov_strategy`) | bisa menerangkan satu misi dari awal sampai akhir |

Tidak apa-apa lebih lama. Yang penting tiap hari kamu bisa menjawab **satu**
pertanyaan "harus bisa jawab" di atas tanpa membuka catatan.
