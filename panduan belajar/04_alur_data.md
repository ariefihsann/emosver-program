# 04 — Alur data: dari sensor sampai ke basestation

Kalau kamu hanya menghafal satu hal dari seluruh panduan, hafalkan gambar di bagian
ini. Semua file kode hanyalah detail dari gambar ini.

---

## 1. Gambar besar

```text
                         DI DALAM AIR (NucBox)                         DI ATAS AIR
   ┌─────────── sensor & aktuator ──────────┐
   │                                         │
   │  STM32 ──USB serial──► rov_embedded     │
   │                        /embedded/data    │
   │                                         │
   │  Kamera 0,2 ─────────► rov_vision       │
   │                        cam1/compressed  │      ┌──────────────┐
   │                        cam2/compressed  ├─────►│  Basestation  │
   │                                         │ DDS  │  (operator)   │
   │  RealSense T265 ─────► /camera/pose/    │      └──────┬───────┘
   │                        sample           │             │
   │                                         │             │ /base/cmd/rov1
   │              ┌──────────────────────┐   │             │ (BaseCommand)
   │              │  rov_intelligent     │◄──┼─────────────┘
   │              │                      │   │
   │              │  /rov/telemetry/rov1 ├───┼─────────────► balik ke basestation
   │              │  (RovTelemetry)      │   │               (RovTelemetry)
   │              └──────────┬───────────┘   │
   │                         │               │
   │        arm / set_mode / rc override    │
   │                         ▼               │
   │              ┌──────────────────────┐   │
   │              │  MAVROS  (x2)        │   │
   │              │  namespace:          │   │
   │              │   rov1/pixhawk1      │   │
   │              │   rov1/pixhawk2      │   │
   │              └──────────┬───────────┘   │
   │                         │ UDP lokal     │
   │              ┌──────────▼───────────┐   │
   │              │  MAVProxy (x2)       │   │
   │              └──────────┬───────────┘   │
   │                         │ USB serial    │
   │              ┌──────────▼───────────┐   │
   │              │  Pixhawk 1 & 2       │   │
   │              │  (ArduSub)           │   │
   │              │      │               │   │
   │              │      ▼               │   │
   │              │   6 thruster         │   │
   │              └──────────────────────┘   │
   └─────────────────────────────────────────┘

   rov_strategy berdiri di samping: dia punya koneksi sendiri langsung ke MAVROS
   (topic yang sama dengan rov_intelligent), plus membaca /embedded/data langsung
   dari rov_embedded. Dipakai untuk misi otomatis, bergantian dengan mode manual.
```

Satu kalimat per jalur:

- **Naik (telemetri):** sensor → node → `RovTelemetry` → basestation. Operator melihat
  posisi, kedalaman, baterai, gambar.
- **Turun (perintah):** basestation → `BaseCommand` → `rov_intelligent` → MAVROS →
  MAVProxy → Pixhawk → thruster. Operator menggerakkan ROV.

## 2. Jalur perintah, langkah demi langkah

Misalkan operator mendorong joystick maju. Ini yang terjadi, berurutan:

1. **Basestation** mengirim satu pesan `BaseCommand` ke topic `/base/cmd/rov1`.
   Field yang terisi antara lain `cmd_forward`, `cmd_yaw`, dan keadaan tombol.

2. **`rov_intelligent`** menerimanya di `callbackCommand()`
   (`rov_intelligent/src/intelligent.cpp` baris 255). Pesan disimpan.

3. Tiap 10 ms, `MainLoop()` memanggil `applyCommand()` (baris 395) yang
   menerjemahkan angka perintah menjadi tiga hal yang dikirim ke MAVROS:
   - **arming** lewat service `/rov1/pixhawk1/cmd/arming`
   - **mode** lewat service `/rov1/pixhawk1/set_mode` (MANUAL, STABILIZE, DEPTH_HOLD, ...)
   - **gerak** lewat topic `/rov1/pixhawk1/rc/override` berisi nilai PWM per kanal

4. **MAVROS** mengubah pesan ROS itu menjadi paket **MAVLink** (protokol yang
   dimengerti Pixhawk) dan mengirimnya lewat UDP ke `127.0.0.1`.

5. **MAVProxy** menerima UDP itu dan meneruskannya lewat USB serial ke Pixhawk,
   sekaligus meneruskan telemetri Pixhawk ke QGroundControl (makanya di launch file
   ada banyak `--out udpbcast:...`).

6. **Pixhawk (ArduSub)** yang akhirnya menghitung: "perintah maju sekian, roll sekian"
   lalu mengatur kecepatan 6 thruster lewat ESC.

Kenapa berlapis-lapis? Karena tiap lapisan bicara bahasa berbeda: joystick bicara
angka, ROS bicara message, Pixhawk bicara MAVLink, motor bicara sinyal PWM. Setiap
program di tengah hanya menerjemahkan satu bahasa ke bahasa berikutnya.

## 3. Angka PWM — satu-satunya "bahasa motor" yang perlu kamu hafal

Thruster tidak paham "maju 0,5". Dia hanya paham **lebar pulsa dalam mikrodetik**:

| Nilai PWM | Arti |
|---|---|
| 1500 | netral, motor diam |
| 1100 | penuh ke satu arah |
| 1900 | penuh ke arah sebaliknya |

Jadi rentang geraknya 400 ke kiri dan 400 ke kanan dari 1500. Fungsi `rov_move()`
di `rov_strategy` bahkan menulis komentar `//input +- 400` — itu angkanya.

Enam kanal yang dipakai ArduSub secara default (ini yang dipetakan joystick):

| Kanal | Gerakan |
|---|---|
| 1 | pitch (dongak / menunduk) |
| 2 | roll (miring kiri / kanan) |
| 3 | throttle (naik / turun) |
| 4 | yaw (belok kiri / kanan) |
| 5 | forward (maju / mundur) |
| 6 | lateral (geser samping) |

ArduSub sendiri yang menggabungkan keenamnya menjadi kecepatan tiap thruster
(**motor mixing**). Program ini tidak menghitung mixing — dia hanya mengirim
6 angka kanal. Ini penting: kalau ROV bergerak miring padahal diperintah lurus,
masalahnya biasanya di parameter mixing ArduSub (`mav.parm`), bukan di kode C++.

## 4. Dua Pixhawk, bukan satu

Launch file menyalakan **dua** jalur MAVROS:

| | Pixhawk 1 | Pixhawk 2 |
|---|---|---|
| Port USB | `...fmuv3_2C0041001651333138343030` | `...fmuv3_3C001A001251333138343030` |
| Namespace MAVROS | `rov1/pixhawk1` | `rov1/pixhawk2` |
| `target_system_id` | 1 | 3 |

Artinya ROV ini punya dua otak kendali. `rov_intelligent` mengirim ke **keduanya**
(`rc_pub_ph1_` dan `rc_pub_ph2_`). Kamu tidak perlu langsung paham kenapa ada dua;
yang perlu kamu sadari saat membaca kode: hampir semua fungsi kendali punya versi
"pix1" dan "pix2", dan itu bukan duplikasi sembarangan.

## 5. Jalur telemetri balik

Kebalikannya, tiap 10 ms (`ROV_PUBLISH_MS`):

1. `rov_intelligent` menyusun satu pesan `RovTelemetry` di `fillTelemetryMsg()`
   (baris 751). Isinya diambil dari dua sumber: blok `rs_*` (posisi RealSense, yang
   datang lewat subscription ke `/camera/pose/sample`) dan blok field utama
   (`pos_x`, `depth`, `battery_v`, `arm_status`, ...) yang diambil dari variabel
   `sensor_data_`.
2. Dikirim ke `/rov/telemetry/rov1`.
3. Basestation menampilkannya ke operator.

> **Temuan yang perlu kamu tahu (dan ini contoh bagus belajar membaca kode):**
> `sensor_data_` hanya diisi di dalam `updateEmbeddedData()` (baris 794), dan fungsi
> itu **tidak dipanggil di mana pun** pada build yang aktif — pemanggilnya dulu ada
> di `broker.cpp` yang sudah tidak dikompilasi. Akibatnya, kalau kamu menjalankan
> sistem sekarang dan mengintip `ros2 topic echo /rov/telemetry/rov1`, field
> `pos_x`, `depth`, `heading`, `battery_v`, `arm_status` akan bernilai **0**, dan
> hanya field `rs_*` yang berisi data nyata dari RealSense.
>
> Jangan buru-buru menyimpulkan "programnya rusak". Ini sisa dari perubahan
> arsitektur: jalur data sensor lama (levat Broker) diputus, tapi tempat
> pengisiannya belum disambungkan kembali. Kalau nanti kamu ingin memperbaikinya,
> inilah titik sambungnya — dan itu latihan nyata pertama yang bagus.

Sekaligus, `onWatchdog()` (baris 577) berjalan tiap 50 ms. Dia mencatat kapan
terakhir kali `BaseCommand` diterima. Lewat dari `CMD_TIMEOUT_SEC` (0,5 detik)?
Panggil `enterSafeMode()` (baris 742): ROV berhenti menuruti perintah lama dan
bertahan di tempat. **Ini baris paling penting untuk keselamatan di seluruh kode.**

## 6. Di mana `rov_strategy` berdiri

`rov_strategy` **tidak** lewat `rov_intelligent`. Dia punya koneksi sendiri langsung
ke MAVROS: subscriber ke IMU, GPS, altitude, compass, dan publisher `rc/override`
plus client untuk arming dan set_mode.

Jadi ada **dua program yang sama-sama bisa memerintah Pixhawk**:

- `rov_intelligent` — saat operator mengendalikan manual dari basestation.
- `rov_strategy` — saat misi otomatis berjalan (`startegy_main()`, dll).

Keduanya menulis ke topic yang sama (`/rov1/pixhawk1/rc/override`). Siapa yang
menulis terakhir, itulah yang didengar Pixhawk. Karena itu, secara desain, hanya
**satu** dari keduanya yang seharusnya aktif memberi perintah pada satu waktu.
Kalau dua-duanya mengirim bersamaan, gerak ROV akan "berebut" dan tidak terduga.
Ini hal pertama yang harus kamu pahami sebelum menyalakan keduanya bersama-sama.

## 7. `rov_embedded` — jalur terpendek

Ini jalur paling sederhana, bagus untuk dipelajari paling awal:

1. STM32 mengirim teks `123,456,1\n` lewat USB serial dengan kecepatan 115200 baud.
2. `serialLoop()` membaca satu karakter demi satu karakter sampai ketemu `\n`.
3. `parseCSV()` memecahnya di tanda koma menjadi `us1=123`, `us2=456`, `button=1`.
4. Nilainya dibungkus `Int32MultiArray` dan dikirim ke topic `/embedded/data`.

Tiga angka itu: dua pembacaan sensor ultrasonic dan satu keadaan tombol.

Perhatikan device path-nya ditulis lengkap:
`/dev/serial/by-id/usb-STMicroelectronics_STM32_Virtual_ComPort_36A237553135-if00`.
Itu nama **unik per papan**. Kalau papan STM32-nya diganti, path ini berubah dan
program akan gagal buka port — itu sebabnya ada pesan `RCLCPP_FATAL` "Cannot open
serial port".

## 8. Kenapa ada kode `BrokerNode` kalau tidak dipakai?

Kamu akan melihat `broker.cpp` dan komentar di banyak header yang menggambarkan
alur `Embedded → Broker → RovNode`. Itu **desain lama**: idenya data dari semua
sensor dikumpulkan satu node perantara dulu baru diteruskan.

Desainnya masuk akal (lihat komentar di `rov_comm/src/broker.hpp`, tertulis jelas
alasannya), tapi implementasinya tidak lagi dikompilasi. Fungsinya sekarang menyatu
di dalam `rov_intelligent`. Anggap `broker.cpp` sebagai **dokumen desain**, bukan
kode yang berjalan: tetap layak dibaca karena komentarnya bagus, tapi jangan mencari
efeknya saat program dinyalakan.

---

## Coba sendiri

1. Gambar ulang diagram bagian 1 **dengan tangan** di kertas, tanpa melihat. Lalu
   cocokkan. Kalau kamu bisa menggambarnya dari ingatan, kamu sudah paham sistemnya.
2. Buka `rov_intelligent/src/intelligent.cpp`. Cari (dengan `grep -n`) ketiga fungsi
   ini dan tulis nomor barisnya: `callbackCommand`, `applyCommand`, `enterSafeMode`.
3. Di `rov_strategy/src/strategy.cpp`, cari fungsi `rov_move` (sekitar baris 620).
   Baca 30 barisnya. Apa arti parameter `vx`, `vy`, `vz`? Berapa nilai maksimum yang
   masuk akal untuk masing-masing, dilihat dari komentarnya?
4. Jelaskan dalam dua kalimat: kenapa `rov_intelligent` dan `rov_strategy` tidak
   boleh mengirim `rc/override` pada saat yang bersamaan?

Lanjut ke `05_urutan_baca_kode.md`.
