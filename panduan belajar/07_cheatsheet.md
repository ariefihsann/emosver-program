# 07 — Cheatsheet: perintah harian

Satu halaman, untuk ditempel di samping meja. Semua perintah di sini sudah disesuaikan
dengan mesin ini (NucBox, ROS 2 Humble, workspace `emosver_rov`).

---

## Wajib tiap buka terminal baru

```bash
source ~/emosver_rov/config
```

Cek berhasil:

```bash
echo $ROS_DISTRO $ROS_DOMAIN_ID $ROV_ID     # humble 26 1
```

## Build

```bash
cd ~/emosver_rov

colcon build --symlink-install                              # semua package
colcon build --packages-select rov_embedded                 # satu package (cepat)
colcon build --packages-select rov_comm rov_intelligent     # dua package sekaligus

source install/setup.bash                                    # WAJIB setelah build
```

Urutan dependensi: `rov_comm` menghasilkan message, jadi **build dulu** sebelum
package lain. Kalau mengubah `.msg`, build ulang `rov_comm` lalu package yang
memakainya.

Kalau build gagal:

```bash
cat log/latest_build/rov_intelligent/stderr.log     # error sebenarnya ada di sini
```

## Menjalankan (aman untuk belajar)

```bash
# Semua node dalam satu terminal (tanpa jendela xterm)
ros2 run rov_embedded rov_embedded_node
ros2 run rov_vision rov_vision_node
ros2 run rov_intelligent rov_intelligent_node

# Misi otomatis — HATI-HATI: bisa menggerakkan thruster
ros2 run rov_strategy rov_strategy_node

# Launch lengkap (MAVProxy + MAVROS + semua node) — thruster bisa bergerak!
ros2 launch rov_comm rov_comm.py
```

Peringatan yang tidak boleh dilewat: `rov_comm.py` dan `rov_strategy_node` bisa
memerintah motor. Uji tanpa thruster terpasang.

## Melihat isi sistem yang sedang jalan

```bash
ros2 node list
ros2 topic list
ros2 topic list -t                                    # plus tipe pesannya

ros2 topic echo /rov/telemetry/rov1
ros2 topic echo /embedded/data
ros2 topic hz /rov/telemetry/rov1
ros2 topic info /rov/telemetry/rov1 -v                # publisher, subscriber, QoS

ros2 node info /rov_intelligent
ros2 param list
rqt_graph                                             # gambar hubungan node-topic
```

Melihat struktur sebuah pesan:

```bash
ros2 interface show rov_comm/msg/BaseCommand
```

## Menyuntik data tanpa hardware

Ini cara tercepat belajar: pura-pura jadi basestation.

```bash
# kirim 1 perintah maju pelan (tipe pesan disesuaikan)
ros2 topic pub --once /base/cmd/rov1 rov_comm/msg/BaseCommand \
  "{cmd_forward: 0.2, cmd_yaw: 0.0, arming: 0}"

# kirim terus tiap 100 ms (-r 10 = 10 kali per detik)
ros2 topic pub -r 10 /base/cmd/rov1 rov_comm/msg/BaseCommand "{cmd_forward: 0.0}"

# intip data embedded palsu
ros2 topic pub --once /embedded/data std_msgs/msg/Int32MultiArray "{data: [100,200,1]}"
```

## Rekam & putar ulang

```bash
ros2 bag record -o sesi_uji /rov/telemetry/rov1 /base/cmd/rov1
ros2 bag info sesi_uji
ros2 bag play sesi_uji
```

Berguna untuk menganalisis perilaku tanpa menyalakan hardware.

## Hardware

```bash
ls -l /dev/serial/by-id/            # nama stabil perangkat USB serial
ls -l /dev/ttyUSB* /dev/ttyACM*     # nama tidak stabil (bisa berubah urutan)
ls -l /dev/video*                   # kamera
v4l2-ctl --list-devices             # daftar kamera + nama
groups | grep dialout                # izin akses port serial
```

Device yang dipakai kode ini:

| Perangkat | Path di kode |
|---|---|
| STM32 | `/dev/serial/by-id/usb-STMicroelectronics_STM32_Virtual_ComPort_36A237553135-if00` |
| Pixhawk 1 | `/dev/serial/by-id/usb-ArduPilot_fmuv3_2C0041001651333138343030-if00` |
| Pixhawk 2 | `/dev/serial/by-id/usb-ArduPilot_fmuv3_3C001A001251333138343030-if00` |
| Kamera | `device_id` 2 (cam1) dan 0 (cam2) — lihat `rov_vision.cpp` |

Kalau perangkat diganti, path ini harus diperbarui, atau program akan gagal membuka
port dengan pesan `RCLCPP_FATAL "Cannot open serial port"`.

## tmux

```bash
tmux new -s rov         # buat sesi
# Ctrl+B lalu c         panel baru
# Ctrl+B lalu n         panel berikutnya
# Ctrl+B lalu d         keluar tanpa mematikan program
tmux attach -t rov      # masuk lagi
tmux ls                 # daftar sesi
tmux kill-session -t rov
```

Pola yang nyaman untuk belajar:

```text
panel 1: ros2 run rov_intelligent rov_intelligent_node
panel 2: ros2 topic echo /rov/telemetry/rov1
panel 3: rqt_graph
```

## Git (hanya melihat)

```bash
cd ~/emosver_rov
git log --oneline
git status
git diff
git diff --stat
```

## Daftar masalah → penyebab → solusi

| Gejala | Penyebab paling sering | Perbaikan |
|---|---|---|
| `ros2: command not found` | belum `source` | `source ~/emosver_rov/config` |
| `Package 'rov_comm' not found` | belum source `install/setup.bash`, atau belum build | build lalu `source install/setup.bash` |
| Dua node tidak saling melihat, tanpa error | `ROS_DOMAIN_ID` beda, atau RMW beda | cek `echo $ROS_DOMAIN_ID` di kedua terminal |
| `topic echo` kosong padahal node jalan | QoS tidak cocok (RELIABLE vs BEST_EFFORT) | `ros2 topic info <topic> -v`, samakan QoS |
| `Cannot open serial port` | path `/dev/serial/by-id/...` berubah / papan tidak tercolok | `ls /dev/serial/by-id/` lalu sesuaikan path |
| `Permission denied` buka `/dev/ttyUSB0` | user tidak di grup `dialout` | `sudo usermod -aG dialout $USER`, login ulang |
| Build gagal di package tertentu | dependensi belum ada | baca `log/latest_build/<pkg>/stderr.log` |
| Kamera hitam / gagal buka | `device_id` salah atau kamera dipakai program lain | `v4l2-ctl --list-devices`, tutup program lain |
| Perubahan kode tidak berefek | file tidak terdaftar di `add_executable`, atau belum build ulang | cek `CMakeLists.txt`, `colcon build --packages-select <pkg>` |
| ROV bergerak tidak sesuai perintah | parameter mixing / mode ArduSub, bukan kode | cek mode di QGC, bandingkan `mav.parm` |

## Urutan start yang disarankan (saat semua hardware siap)

1. `source ~/emosver_rov/config`
2. `ls /dev/serial/by-id/` — pastikan STM32 dan kedua Pixhawk terdeteksi
3. Nyalakan MAVProxy + MAVROS dulu: `ros2 launch rov_comm pix_comm.py`
4. Cek `ros2 topic list | grep pixhawk` — topic MAVROS harus muncul
5. Baru nyalakan node ROV satu per satu, sambil mengamati log
6. Terakhir (kalau benar-benar siap dan aman) misi otomatis

Jangan menyalakan semuanya sekaligus saat masih belajar — kalau ada masalah, kamu
tidak akan tahu node mana penyebabnya.
