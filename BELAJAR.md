# Belajar program ROV — mulai dari sini

Folder ini berisi panduan bertahap untuk memahami program di workspace ini, ditulis
untuk orang yang belum pernah memakai ROS maupun C++.

Kalau baru pertama kali, buka:

**`panduan/00_MULAI_DISINI.md`**

Urutan lengkap:

1. `panduan/00_MULAI_DISINI.md` — gambaran sistem, peringatan keselamatan, fakta penting soal kode
2. `panduan/01_terminal_linux.md` — perintah terminal yang benar-benar dipakai
3. `panduan/02_konsep_ros2.md` — 8 konsep ROS 2, dengan contoh dari kode ini
4. `panduan/03_struktur_workspace.md` — arti setiap folder dan file
5. `panduan/04_alur_data.md` — bagaimana data mengalir dari sensor ke basestation
6. `panduan/05_urutan_baca_kode.md` — file mana dibaca dulu, mana diabaikan
7. `panduan/06_glosarium.md` — istilah teknis, satu kalimat masing-masing
8. `panduan/07_cheatsheet.md` — perintah harian + daftar masalah dan solusinya

Semua contoh perintah di panduan sudah dicocokkan dengan yang benar-benar terpasang
di mesin ini (ROS 2 Humble, paket `demo_nodes_cpp`, `rqt_graph`, dan `ros2 bag`
sudah ada).

Sebelum menjalankan apa pun yang berhubungan dengan motor: `rov_comm/launch/rov_comm.py`
dan `rov_strategy_node` bisa meng-ARM thruster. Uji tanpa baling-baling terpasang.

Cara mengaktifkan lingkungan di terminal baru:

```bash
source ~/emosver_rov/config
```
