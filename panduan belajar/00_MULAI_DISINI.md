# Panduan Belajar Program ROV — mulai dari sini

Kamu bilang kamu awam banget. Tidak apa-apa. Panduan ini disusun persis untuk itu:
tidak mengasumsikan kamu sudah tahu ROS, C++, atau cara kerja ROV.

Baca file-file ini **berurutan**. Jangan loncat.

| Urutan | File | Isi |
|---|---|---|
| 1 | `01_terminal_linux.md` | Perintah terminal yang benar-benar dipakai di mesin ini |
| 2 | `02_konsep_ros2.md` | 8 konsep ROS 2 yang dipakai kode ini, dengan contoh dari kode sendiri |
| 3 | `03_struktur_workspace.md` | Apa arti setiap folder dan file di `emosver_rov` |
| 4 | `04_alur_data.md` | Bagaimana data mengalir dari sensor sampai ke basestation |
| 5 | `05_urutan_baca_kode.md` | File mana yang dibaca dulu, mana yang diabaikan, dan kenapa |
| 6 | `06_glosarium.md` | Istilah yang muncul di kode, satu kalimat per istilah |
| 7 | `07_cheatsheet.md` | Perintah harian + daftar masalah dan solusinya |

Semua contoh di panduan ini diambil dari kode yang ada di folder ini, bukan contoh
generik dari internet.

---

## Yang harus kamu tahu sebelum mulai

### Program ini apa?

Ini program **ROV** (Remotely Operated Vehicle) — robot bawah air. Komputer yang kamu
pakai (NucBox) adalah **otak** ROV. Dia terhubung ke:

- **2 buah Pixhawk** — papan kendali yang langsung menggerakkan motor (thruster).
  Pixhawk menjalankan firmware **ArduSub**.
- **Papan STM32** — mikrokontroler kecil yang membaca sensor (ultrasonic, tombol)
  lalu mengirim angka lewat kabel serial USB.
- **Kamera** — 2 kamera biasa + 1 kamera RealSense T265 (bisa menghitung posisi).
- **Basestation** — komputer di atas air, tempat operator melihat dan mengendalikan
  ROV, lewat kabel jaringan (tether).

Program ini ditulis dalam bahasa **C++** dan memakai kerangka kerja **ROS 2 Humble**.

### Satu peringatan keamanan, baca dulu

File `rov_comm/launch/rov_comm.py` bisa memerintahkan Pixhawk untuk **ARM**
(mengaktifkan motor) dan mengirim sinyal ke thruster. Kalau thruster terpasang,
**propeller bisa berputar dan melukai orang**.

Selama belajar:
- Jangan jalankan launch file itu kalau thruster terpasang.
- Kalau mau mengamati sistem hidup, lepas dulu sambungan motor, atau pakai
  rekaman data (`ros2 bag`), bukan hardware asli.

### Fakta penting soal kode ini (biar tidak bingung)

Saya sudah memeriksa mana yang benar-benar dikompilasi. Ada dua hal yang tidak
kelihatan dari luar:

1. **`rov_comm` tidak punya program yang jalan.** Di `rov_comm/CMakeLists.txt`,
   bagian yang membuat programnya (`add_executable`) di-comment. Folder `rov_comm`
   sekarang hanya menyimpan **definisi pesan** (file `.msg`) dan **launch file**.
   File `rov_comm/src/rov_comm.cpp` dan `rov_comm/src/broker.cpp` adalah **kode lama
   yang ditinggalkan** — jangan jadikan acuan utama.

2. **Logika utamanya ada di `rov_intelligent`.** File `rov_intelligent/src/intelligent.cpp`
   isinya hampir sama dengan `rov_comm.cpp` yang lama: dia yang menerima perintah dari
   basestation dan yang mengirim telemetri. Jadi kalau ada dua file yang kelihatannya
   mengerjakan hal yang sama, yang berlaku adalah yang di `rov_intelligent`.

3. **Ada file duplikat dengan nama salah ketik**: `rov_intelligent/src/intwlligwntnw.cpp`
   dan `intelligentnw.hpp`. Tidak dipakai (tidak masuk `CMakeLists.txt`). Abaikan.

### Lingkungan yang sudah terpasang di mesin ini

- Ubuntu 22.04, ROS 2 **Humble** di `/opt/ros/humble`
- Library yang sudah ada: `mavros`, `cv_bridge`, `image_transport`, `joy`, OpenCV, RealSense
- Workspace ini: `/home/emosver/emosver_rov`

### Cara mengaktifkan lingkungan (wajib sebelum perintah `ros2` apa pun)

```bash
source /opt/ros/humble/setup.bash
source /home/emosver/emosver_rov/install/setup.bash
```

Atau cukup satu baris, karena file `config` di folder ini sudah berisi semuanya
ditambah pengaturan `ROS_DOMAIN_ID` dan `ROV_ID`:

```bash
source /home/emosver/emosver_rov/config
```

Kalau terminal baru dibuka, perintah `source` harus diulang. Kalau tidak, perintah
`ros2` akan bilang "command not found" atau tidak menemukan paketmu.

---

## Cara pakai panduan ini

Setiap file materi punya bagian **"Coba sendiri"** di akhir. Kerjakan itu sebelum
lanjut ke file berikutnya. Masing-masing cuma butuh 10–20 menit.

Kalau ada istilah yang tidak kamu kenal, buka `06_glosarium.md` dulu sebelum
mencari di internet — kemungkinan besar istilah itu sudah dijelaskan dengan konteks
kode ini.
