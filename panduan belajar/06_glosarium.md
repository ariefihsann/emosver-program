# 06 — Glosarium

Satu kalimat per istilah, pakai konteks program ini. Disusun per kelompok, bukan
alfabet, supaya bisa dibaca berurutan.

---

## Robot & perangkat keras

- **ROV** — Remotely Operated Vehicle, robot bawah air yang dikendalikan jarak jauh.
  Bukan drone otomatis; ada operator di atas air.
- **Thruster** — motor + baling-baling. ROV ini punya 6 buah, sehingga bisa bergerak
  ke segala arah termasuk menyamping dan berputar di tempat.
- **ESC** — Electronic Speed Controller, rangkaian yang mengubah perintah jadi
  kecepatan motor. Pixhawk mengirim sinyal PWM ke ESC.
- **Pixhawk** — papan kendali penerbangan yang menjalankan firmware ArduSub. Dia
  yang benar-benar mengatur motor. ROV ini punya dua.
- **ArduSub** — firmware (sistem operasi khusus) untuk ROV, bagian dari keluarga
  ArduPilot. Menentukan mode terbang dan cara mencampur sinyal motor.
- **STM32** — mikrokontroler kecil buatan STMicroelectronics. Di sini dipakai untuk
  membaca sensor (ultrasonic, tombol) lalu mengirim hasilnya sebagai teks ke NucBox.
- **NucBox** — komputer kecil di dalam ROV tempat semua program ROS ini berjalan.
- **Basestation** — komputer di atas air, tempat operator melihat data dan mengirim
  perintah. Terhubung ke ROV lewat kabel jaringan (tether).
- **Tether** — kabel yang menghubungkan ROV ke permukaan. Membawa data (dan biasanya
  juga listrik).
- **RealSense T265** — kamera Intel dengan dua lensa yang menghitung posisi dan
  orientasi kamera itu sendiri (bukan menangkap gambar untuk dilihat). Output-nya
  topic `/camera/pose/sample`.
- **IMU** — sensor gabungan akselerometer + giroskop. Mengukur kemiringan dan
  percepatan.
- **DVL** — Doppler Velocity Log, sensor yang mengukur kecepatan ROV terhadap dasar
  laut. Disebut di komentar kode, belum tentu terpasang.
- **Ultrasonic (US)** — sensor jarak pakai gelombang suara. `us1` dan `us2` di
  `rov_embedded` adalah pembacaan dua sensor ini.

## Kendali

- **PWM** — sinyal berupa pulsa dengan lebar bervariasi. Untuk thruster: 1500 µs =
  diam, 1100 = penuh satu arah, 1900 = penuh arah sebaliknya.
- **Kanal RC** — satu jalur perintah. ArduSub memakai 6 kanal: pitch, roll, throttle,
  yaw, forward, lateral.
- **RC override** — pesan ROS (`mavros_msgs/OverrideRCIn`) yang "menimpa" nilai
  kanal RC. Ini cara program memerintah Pixhawk seolah-olah ada remote control yang
  memegang kendali. Topic-nya `/rov1/pixhawk1/rc/override`.
- **Motor mixing** — perhitungan yang mengubah "maju + belok" menjadi kecepatan
  masing-masing thruster. Dikerjakan ArduSub, bukan kode ini.
- **Arm / Disarm** — mengaktifkan / menonaktifkan motor. Saat disarm, perintah apa
  pun tidak akan memutar baling-baling. Ini pengaman utama.
- **Flight mode** — cara Pixhawk menafsirkan perintah. Yang relevan di sini:
  - **MANUAL** — perintah joystick langsung jadi tenaga motor, tanpa bantuan.
  - **STABILIZE** — Pixhawk otomatis menjaga ROV tetap tegak.
  - **DEPTH_HOLD** — seperti stabilize, plus otomatis menahan kedalaman.
  - **GUIDED** — Pixhawk menerima target (posisi/kecepatan) dari program, bukan
    dari joystick.
- **Safe mode** — kondisi buatan kode ini (bukan mode ArduSub): kalau perintah dari
  basestation terputus lebih dari 0,5 detik, ROV berhenti menuruti perintah terakhir.
  Lihat `enterSafeMode()`.
- **Watchdog** — timer yang bertugas memeriksa "apakah lawan bicara masih hidup?".
  `onWatchdog()` berjalan tiap 50 ms.
- **e_stop** — emergency stop. Field di `BaseCommand` untuk menghentikan segalanya
  seketika.
- **Dead code** — kode yang ada di file tapi tidak pernah dijalankan: tidak masuk
  kompilasi, atau fungsinya tidak pernah dipanggil. Workspace ini punya beberapa,
  misalnya `intwlligwntnw.cpp` dan `updateEmbeddedData()`. Bukan sampah sembarangan;
  biasanya sisa versi lama. Tandai, jangan langsung hapus.
- **Heading** — arah hadap ROV dalam derajat, 0–360.
- **Depth** — kedalaman dalam meter, biasanya positif ke bawah.
- **Gain / PID** — angka pengali di kendali otomatis yang menentukan seberapa agresif
  ROV mengejar target (misalnya saat menahan kedalaman). Disetel di parameter
  ArduSub, tersimpan di `mav.parm`.

## Komunikasi

- **MAVLink** — protokol pesan antara Pixhawk dan komputer. Bentuknya paket biner
  ringkas. Kamu tidak menulis MAVLink langsung; MAVROS yang menerjemahkannya.
- **MAVROS** — paket ROS yang menjembatani MAVLink ↔ ROS. Satu instance MAVROS untuk
  satu Pixhawk. Di sini ada dua, di namespace `rov1/pixhawk1` dan `rov1/pixhawk2`.
- **MAVProxy** — program perantara yang membagi satu koneksi Pixhawk ke banyak
  tujuan sekaligus (MAVROS, QGroundControl, dll). Di launch file dia yang memegang
  port USB.
- **QGroundControl (QGC)** — aplikasi GUI untuk melihat dan menyetel Pixhawk.
  Bukan bagian dari kode ini, tapi disebut di komentar launch file (`--out udpbcast`).
- **UDP** — protokol kirim data lewat jaringan tanpa jaminan urutan. Dipakai untuk
  hubungan MAVProxy ↔ MAVROS di dalam komputer yang sama (`127.0.0.1`).
- **127.0.0.1** — alamat "komputer ini sendiri". Koneksi ke alamat ini tidak keluar
  ke jaringan.
- **Baud rate** — kecepatan port serial, dalam bit per detik. STM32 di sini 115200;
  Pixhawk di launch file disetel 921600.
- **Serial / ttyUSB / ttyACM** — cara Linux menampilkan sambungan USB-serial sebagai
  file, misalnya `/dev/ttyUSB0`. `/dev/serial/by-id/...` adalah nama yang lebih stabil
  karena mengikuti identitas perangkat, bukan urutan colok.
- **DDS** — protokol yang dipakai ROS 2 agar node saling menemukan tanpa server
  pusat. Implementasi yang dipakai di sini: **CycloneDDS** (`rmw_cyclonedds_cpp`).
- **ROS_DOMAIN_ID** — nomor kanal DDS. Node hanya saling melihat kalau nomornya sama.
  Di mesin ini: 26.
- **Namespace** — awalan nama yang memisahkan node/topic sejenis. `rov1/pixhawk1`
  dan `rov1/pixhawk2` membuat dua MAVROS tidak bentrok.
- **QoS** — aturan jaminan pengiriman pesan ROS. Lihat `02_konsep_ros2.md` konsep 4.
- **BEST_EFFORT** — kirim sekali, tidak diulang kalau hilang. Dipakai di sini karena
  data kendali cepat usang.
- **KeepLast(1)** — hanya simpan satu pesan terbaru; yang lama dibuang.

## ROS & pemrograman

- **Node** — satu program ROS yang menjalankan satu tugas.
- **Topic** — saluran data bernama, misalnya `/embedded/data`.
- **Publisher / Subscriber** — pengirim / penerima di sebuah topic.
- **Message (`.msg`)** — cetakan data. Empat buatan sendiri ada di `rov_comm/msg/`.
- **Service** — permintaan satu kali yang menunggu jawaban (beda dengan topic yang
  mengalir terus). Contoh: `/rov1/pixhawk1/cmd/arming` — "tolong arm, lalu kabari
  berhasil atau tidak".
- **Client** — sisi yang mengirim permintaan service. `call_arming_service()` adalah
  client.
- **Parameter** — nilai pengaturan yang diubah saat jalan tanpa kompilasi ulang.
  Contoh: `rov_id`.
- **Callback** — fungsi yang dipanggil otomatis saat sesuatu terjadi (pesan masuk,
  atau timer berbunyi).
- **Timer** — jadwal pemanggilan callback, misalnya tiap 10 ms.
- **Executor / spin** — mesin yang menjalankan callback. `rclcpp::spin()` membuat
  node hidup sampai `Ctrl+C`.
- **Launch file** — skrip Python yang menjalankan banyak node sekaligus.
- **Package** — satu folder berisi satu unit ROS: `package.xml`, `CMakeLists.txt`,
  dan kodenya. Workspace ini punya 5.
- **Workspace** — folder induk tempat banyak package di-build bersama.
  `/home/emosver/emosver_rov` adalah workspace-nya.
- **colcon** — alat untuk build workspace ROS 2. Perintah:
  `colcon build --packages-select rov_embedded`.
- **`source .../setup.bash`** — perintah yang mendaftarkan hasil build ke terminal
  yang sedang terbuka, sehingga `ros2` menemukan package-mu.
- **`ament_cmake`** — sistem build yang mendasari `CMakeLists.txt` ROS 2.
- **Header (`.hpp`) vs source (`.cpp`)** — `.hpp` berisi deklarasi (nama fungsi,
  tipe data), `.cpp` berisi isinya. Keduanya selalu berpasangan.
- **`#include`** — menyisipkan isi file lain. `<rclcpp/rclcpp.hpp>` artinya pakai
  library ROS 2 versi C++.
- **`std::shared_ptr`** — penunjuk ke objek yang otomatis dihapus saat tidak dipakai
  lagi. Hampir semua node di kode ini dibuat dengan `std::make_shared<...>`.
- **`std::mutex`** — kunci yang mencegah dua thread mengubah data yang sama
  bersamaan. Penting karena node ini memakai banyak thread.
- **`std::thread`** — utas eksekusi terpisah. Dipakai untuk baca serial dan kamera
  supaya tidak menghalangi ROS.
- **`std::chrono`** — library C++ untuk waktu. `50ms`, `5s` yang kamu lihat adalah
  tipenya.
- **Thread** — jalur eksekusi yang berjalan bersamaan dengan jalur utama dalam satu
  program.
- **CSV** — teks berisi angka yang dipisah koma, misalnya `123,456,1`. Format yang
  dikirim STM32.
- **JPEG / MJPEG** — format kompresi gambar. MJPEG = rangkaian JPEG. "Passthrough"
  artinya gambar JPEG dari kamera langsung diteruskan tanpa diolah ulang, hemat CPU.
- **Frame / fps** — satu gambar / jumlah gambar per detik. Vision di sini 15 fps,
  resolusi 640×480.
- **Quaternion** — cara menyatakan rotasi dengan 4 angka (x, y, z, w). RealSense
  mengirim orientasi dalam bentuk ini; `quaternionToEuler()` mengubahnya jadi roll,
  pitch, yaw yang lebih mudah dibaca.
- **Latitude / Longitude** — koordinat GPS. Dipakai `rov_strategy` untuk menghitung
  jarak dan arah ke titik target (`get_distance_deg1`, `get_lat_lon_offset`).
- **State machine** — cara menulis misi sebagai deretan langkah bernomor, di mana
  program berada di tepat satu langkah pada satu waktu. `step_main` di `rov_strategy`
  adalah nomor langkahnya.

## Perintah yang sering muncul di kode

- **`RCLCPP_INFO` / `RCLCPP_WARN` / `RCLCPP_FATAL`** — mencetak log dengan tingkat
  kepentingan berbeda. `FATAL` biasanya diikuti program berhenti.
- **`rclcpp::shutdown()`** — menghentikan ROS dengan rapi.
- **`Ctrl+C`** — mengirim sinyal `SIGINT`, yang ditangkap `signalHandler()` di
  `main.cpp` supaya program beres-beres dulu sebelum mati (menutup port, melepas
  thread) alih-alih langsung terputus.
