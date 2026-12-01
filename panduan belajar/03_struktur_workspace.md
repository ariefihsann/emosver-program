# 03 — Struktur workspace: file apa itu, untuk apa

Ini peta folder `~/emosver_rov`. Tujuan bagian ini: kamu bisa menebak isi sebuah
file hanya dari namanya, dan tahu mana yang **penting** vs mana yang **sampah
teknis** (semua workspace nyata punya sampah).

---

## Gambaran tingkat atas

```text
/home/emosver/emosver_rov/
│
├── config                  <- SATU-SATUNYA file yang harus kamu ingat namanya
├── can                      (catatan pingin: hasil scan wifi, tidak penting)
├── mav.parm, mav_2_1.parm   (parameter Pixhawk, file data bukan program)
├── mav.tlog, mav.tlog.raw   (rekaman telemetri penerbangan, 178 MB, bukan program)
├── rs_data_viewer.py        (skrip bantu lihat data RealSense, bukan bagian utama)
│
├── rov_comm/                <- package: MESSAGE + LAUNCH
├── rov_embedded/            <- package: baca STM32 lewat serial
├── rov_intelligent/         <- package: inti komunikasi + kendali
├── rov_strategy/            <- package: urutan misi otomatis
├── rov_vision/              <- package: kamera
│
├── realsense-ros/           <- library pihak ketiga (git submodule), jangan diedit
│
├── build/                   <- HASIL build (dibuat otomatis, jangan diedit)
├── install/                 <- HASIL build yang dipakai saat runtime
├── log/                     <- catatan tiap kali build dijalankan
└── panduan/                 <- dokumen yang sedang kamu baca
```

Aturan sederhana: **kamu hanya membaca/mengedit folder yang berawalan `rov_` dan
`config`. Sisanya bukan kode yang kamu tulis.**

---

## 1. `config` — buka ini dulu setiap kali buka terminal

Isinya 863 byte, tapi menentukan seluruh perilaku sistem:

```bash
ROS_VERSION="humble"
WORKSPACE_NAME="emosver_rov"
source /opt/ros/${ROS_VERSION}/setup.bash
source /home/${USER}/${WORKSPACE_NAME}/install/setup.bash
export ROV_ID=1
export ROS_DOMAIN_ID=26
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
```

Fungsinya: menyiapkan ROS, menyiapkan hasil build workspace ini, dan menetapkan
identitas ROV. Cara pakai: `source ~/emosver_rov/config`.

Kalau ada yang aneh (node tidak saling melihat, paket tidak ditemukan), **langkah
pertama troubleshooting selalu: buka terminal baru, `source config` lagi.**

## 2. Isi setiap package ROS

Setiap folder `rov_*` adalah satu **package**. Semua package ROS punya bentuk yang
sama. Kenali sekali, berlaku untuk kelimanya:

| File/folder | Isi | Perlu dibaca? |
|---|---|---|
| `package.xml` | identitas package + daftar dependensi | ya, sekilas |
| `CMakeLists.txt` | cara mengompilasi + file mana yang ikut dibangun | **ya, penting** |
| `src/` | kode C++ sumber | ya, ini intinya |
| `include/` | header untuk dipakai package lain | biasanya kosong di sini |
| `msg/` | definisi pesan (hanya `rov_comm`) | ya, baca pertama |
| `launch/` | skrip menjalankan banyak node | ya, untuk melihat urutan start |

### `package.xml` — KTP sebuah package

Dua hal yang perlu kamu lihat:

```xml
<name>rov_intelligent</name>
<depend>mavros_msgs</depend>
```

Baris `<name>` adalah nama package (dipakai di `ros2 run`, `ros2 launch`).
Baris `<depend>` menyebut library yang dibutuhkan. Jadi kalau kamu ingin tahu
"package ini ngobrol sama siapa saja", baca daftar `<depend>`-nya.

### `CMakeLists.txt` — apa yang benar-benar dibangun

Ini file yang paling sering menjawab kebingungan "kok kode ini tidak berefek?".
Cari baris `add_executable`:

```cmake
add_executable(rov_intelligent_node     # nama program yang dihasilkan
  src/main.cpp                          # hanya file yang terdaftar di sini
  src/intelligent.cpp                   # yang ikut dikompilasi
  # src/broker.cpp                      # <- tanda # = TIDAK ikut
)
```

**File yang tidak tercantum di sini tidak akan pernah jalan**, sebagus apa pun
isinya. Inilah sebabnya `intwlligwntnw.cpp` (nama salah ketik) tidak berpengaruh
apa pun.

---

## 3. Package satu per satu

### `rov_comm/` — definisi data + cara menjalankan sistem
Ini package paling penting untuk dibaca **pertama**, walaupun dia hampir tidak
punya kode yang jalan.

```text
rov_comm/
├── msg/
│   ├── BaseCommand.msg      perintah basestation -> ROV  (BACA INI DULU)
│   ├── RovTelemetry.msg     laporan ROV -> basestation
│   ├── EmbeddedData.msg     data sensor internal
│   └── VisionData.msg       data vision internal (masih placeholder)
├── launch/
│   ├── rov_comm.py          launch utama: mavproxy + mavros + intelligent + vision
│   ├── rov_comm_tmux.py     versi tmux dari launch di atas
│   └── pix_comm.py          hanya MAVProxy + MAVROS (tanpa node ROV)
├── src/                     KODE LAMA — tidak dikompilasi
│   ├── rov_comm.cpp/.hpp    versi lama logika komunikasi
│   ├── broker.cpp/.hpp      versi lama agregator data
│   └── main.cpp             versi lama entry point
├── cyclonedds_config.xml    konfigurasi jaringan DDS (opsional)
├── CMakeLists.txt           hanya generate message; executable di-comment
└── package.xml
```

Kesimpulan praktis: dari `rov_comm`, yang berperan sekarang hanya **`msg/`** dan
**`launch/`**. Folder `src/`-nya adalah sejarah.

### `rov_embedded/` — jembatan ke papan STM32
Package terkecil dan paling mudah dibaca (3 file, ~160 baris total).

```text
rov_embedded/src/
├── embedded.hpp    deklarasi kelas EmbeddedNode + struct data (us1, us2, button)
├── embedded.cpp    buka /dev/serial/..., baca baris CSV, publish /embedded/data
└── main.cpp        9 baris: buat node, spin
```

Yang perlu dipahami di sini: cara membuka port serial, dan cara memecah teks
`"123,456,1"` menjadi tiga angka. Ini contoh nyata "membaca hardware dari program".

### `rov_intelligent/` — inti sistem (paling penting yang benar-benar jalan)
```text
rov_intelligent/src/
├── intelligent.hpp          deklarasi kelas RovIntelligent + semua konstanta
├── intelligent.cpp          implementasi: 1.262 baris, ini yang jalan
├── main.cpp                 entry point: baca rov_id, buat node, spin
├── intelligentnw.hpp        DUPLIKAT (nw = new? tidak dipakai)
└── intwlligwntnw.cpp        DUPLIKAT, nama salah ketik, tidak dipakai
```

Tugasnya: menerima `BaseCommand` dari basestation, menerjemahkannya menjadi
perintah MAVROS ke Pixhawk (arm, set mode, RC override), lalu mengirim
`RovTelemetry` balik ke basestation tiap 10 ms. Ada juga watchdog: kalau perintah
berhenti masuk 0,5 detik, masuk safe mode.

### `rov_strategy/` — urutan misi otomatis
```text
rov_strategy/src/
├── strategy.hpp     deklarasi ±40 fungsi misi
├── strategy.cpp     3.086 baris — file terbesar, baca paling akhir
└── main.cpp         loop utama 100 Hz yang memanggil fungsi misi
```

Gaya penulisannya beda dari package lain: tidak memakai class, tapi **fungsi global
+ variabel global**. Contoh nama fungsinya: `arm_pix1()`, `manual_pix1()`,
`depth_hold_pix1()`, `rov_target_depth()`, `rov_heading()`, `rov_move()`, lalu
skenario lengkap seperti `startegy_main()` dan `startegy_main_autonomous()`.

Catatan: `startegy` adalah salah ketik dari `strategy` yang dibiarkan. Ada beberapa
skenario misi (`startegy_test1`, `startegy_main_autonomous_2`, dst) — biasanya yang
dipakai hanya satu, ditentukan di `main.cpp`.

### `rov_vision/` — kamera
```text
rov_vision/src/rov_vision/
├── rov_vision.hpp      konstanta: 640x480, 15 fps, JPEG quality 80
├── rov_vision.cpp      541 baris: buka 2 kamera, ambil frame, kirim
└── main.cpp            entry point
rov_vision/src/vision_node/   <- folder KOSONG, sisa reorganisasi
rov_vision/launch/vision.launch.py
```

Dua kamera dikonfigurasi di satu tempat (`cam_config_[0]` dan `[1]`) dengan
`device_id` 2 dan 0. Output-nya `sensor_msgs/CompressedImage` di topic
`cam1/compressed` dan `cam2/compressed`.

Konsep yang dipelajari di sini: **MJPEG passthrough** (kamera sudah mengirim JPEG
jadi CPU tidak perlu mengolah) vs **software encode** (program yang mengubah gambar
ke JPEG, lebih berat tapi bisa diedit dulu misalnya di-flip).

---

## 4. Folder hasil build — jangan disentuh

```text
build/     file antara saat kompilasi (object file, cache CMake) — 73 MB
install/   hasil akhir: program yang bisa dijalankan + setup.bash — 91 MB
log/       598 catatan build lama — 259 MB
```

Ketiganya **dibuat ulang** oleh `colcon build`. Kalau kamu mengedit isinya, editannya
hilang saat build berikutnya, dan bisa merusak build.

Yang berguna dari sini hanya dua:

```bash
install/setup.bash        # di-source supaya program hasil build ditemukan
log/latest_build/         # kalau build gagal, lihat di sini
```

`install/` juga tempat memastikan "program apa yang benar-benar ada":

```bash
ls install/*/lib/*/       # daftar executable yang dihasilkan
```

Hasilnya saat ini: `rov_embedded_node`, `rov_intelligent_node`,
`rov_strategy_node`, `rov_vision_node`, `realsense2_camera_node`.
Tidak ada `rov_comm_node` — bukti bahwa kode di `rov_comm/src` memang tidak dipakai.

## 5. `realsense-ros/` — library pihak ketiga

Ini **git submodule**: salinan repository orang lain (Intel RealSense ROS wrapper)
yang dipakai untuk membaca kamera T265. Kamu boleh membacanya untuk belajar, tapi
jangan mengedit — perubahannya akan mengotori repo dan hilang saat update.

Kalau `git status` menampilkan `m realsense-ros`, itu artinya isi submodule berbeda
sedikit dari versi yang tercatat. Normal, bukan masalah.

## 6. File data di root (bukan program)

| File | Isi |
|---|---|
| `mav.parm`, `mav_2_1.parm`, `mav_3_1.parm` | dump parameter Pixhawk (hasil `param download`). Bisa dibuka dengan teks editor — berguna untuk melihat setelan ArduSub. |
| `mav.tlog`, `mav.tlog.raw` | rekaman telemetri MAVLink dari sesi uji. 178 MB. Bisa dianalisis dengan QGroundControl / MAVExplorer, tapi bukan bahan belajar kode. |
| `can` | 259 byte berisi hasil scan WiFi. Nama file menyesatkan (CAN adalah protokol bus, bukan WiFi) — tidak dipakai program. |
| `rs_data_viewer.py` | skrip kecil untuk membaca `/camera/pose/sample` dari T265 dan mencetaknya. Contoh bagus node Python minimal. |

---

## Coba sendiri

1. Tanpa membuka isi file, tebak: di package mana `add_executable` menghasilkan
   program bernama `rov_vision_node`? Lalu buktikan dengan `grep -n add_executable
   rov_vision/CMakeLists.txt`.
2. `ls install/*/lib/*/` — daftar executable. Cocokkan dengan tabel di
   `00_MULAI_DISINI.md`. Apakah ada yang tidak cocok?
3. Buka `rov_comm/CMakeLists.txt` dan cari semua baris yang diawali `#` di sekitar
   `add_executable`. Tuliskan kesimpulanmu dalam satu kalimat: kenapa `rov_comm_node`
   tidak ada di `install/`?
4. Jalankan `wc -l rov_*/src/*.cpp rov_*/src/*.hpp | sort -n` — urutkan dari file
   terkecil ke terbesar. File mana yang paling masuk akal dibaca pertama?

Lanjut ke `04_alur_data.md`.
