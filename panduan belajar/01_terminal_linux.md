# 01 — Terminal Linux

Semua pekerjaan di program ini dilakukan lewat terminal. Bagian ini hanya berisi
perintah yang **benar-benar relevan** untuk workspace ini, bukan daftar lengkap
perintah Linux.

Buka terminal, lalu ketik perintah di bawah persis seperti tertulis. Teks setelah
tanda `#` adalah penjelasan, tidak perlu diketik.

---

## 1. Posisi kamu di mana

```bash
pwd          # print working directory: folder mana yang sedang aktif
ls           # lihat isi folder
ls -la       # sama, tapi tampilkan juga file tersembunyi (yang diawali titik)
```

Pindah folder:

```bash
cd /home/emosver/emosver_rov     # masuk ke workspace
cd rov_intelligent               # masuk ke subfolder (relatif)
cd ..                            # naik satu tingkat
cd ~                             # kembali ke folder home (/home/emosver)
```

Tombol yang paling sering dipakai:

- `Tab` — melengkapi nama file/folder otomatis. Tekan terus, jangan diketik manual.
- `Ctrl + C` — menghentikan program yang sedang berjalan.
- `Ctrl + L` — bersihkan layar.
- tanda panah atas — mengulang perintah sebelumnya.

## 2. Melihat isi file tanpa mengubahnya

```bash
cd /home/emosver/emosver_rov

less rov_comm/msg/BaseCommand.msg     # baca file, scroll dengan panah, keluar dengan q
head -30 rov_embedded/src/embedded.cpp # 30 baris pertama
wc -l rov_strategy/src/strategy.cpp    # hitung jumlah baris
```

`less` adalah cara paling aman untuk membaca file besar. Keluar dengan menekan `q`.

## 3. Mencari

Mencari **teks di dalam file** (ini perintah yang paling sering kamu butuhkan):

```bash
cd /home/emosver/emosver_rov

# di file mana saja kata "arming" muncul?
grep -rn "arming" rov_intelligent/src

# tampilkan nomor baris (-n) dan hanya file sumber
grep -n "create_publisher" rov_intelligent/src/*.cpp
```

Arti `grep -rn`: `-r` cari di semua subfolder, `-n` tampilkan nomor baris.

Mencari **file berdasarkan nama**:

```bash
find . -name "*.msg"        # semua file pesan
find . -name "CMakeLists.txt"
```

## 4. Menjalankan program dan membaca keluarannya

Kalau sebuah perintah menghasilkan teks sangat panjang:

```bash
ros2 topic list | less      # tanda | meneruskan hasil ke program berikutnya
```

Melihat perintah apa saja yang pernah kamu jalankan:

```bash
history | grep ros2
```

## 5. env: variabel lingkungan

Program ini bergantung pada variabel yang harus "dinyalakan" dulu di tiap terminal
baru. Cek apakah sudah aktif:

```bash
echo $ROS_DISTRO        # harusnya mencetak: humble
echo $ROS_DOMAIN_ID     # harusnya: 26
echo $ROV_ID            # harusnya: 1
```

Kalau kosong, kamu belum `source`. Jalankan:

```bash
source /home/emosver/emosver_rov/config
```

Lalu ulangi `echo` di atas untuk memastikan.

`source` artinya: jalankan isi file itu di terminal yang **sedang ini**, sehingga
variabelnya nempel. Kalau kamu buka terminal baru, semuanya hilang dan harus
di-`source` lagi.

## 6. tmux — beberapa program dalam satu terminal

Launch file di workspace ini membuka banyak jendela `xterm`. `tmux` adalah
alternatif yang lebih rapi: satu terminal, banyak "panel".

```bash
tmux new -s rov        # buat sesi bernama "rov"
# di dalam tmux:
#   Ctrl+B lalu c     -> panel baru
#   Ctrl+B lalu n     -> pindah ke panel berikutnya
#   Ctrl+B lalu d     -> keluar TANPA menghentikan program (detach)
tmux attach -t rov     # kembali masuk ke sesi yang tadi ditinggal
tmux ls                # lihat sesi yang ada
```

Kenapa ini penting: node ROS harus tetap berjalan sementara kamu mengetik perintah
lain. Dengan tmux, kamu menjalankan node di satu panel dan mengamatinya dari panel
lain.

## 7. Hak akses & perangkat

Hardware muncul sebagai file di `/dev`:

```bash
ls -l /dev/ttyUSB* /dev/ttyACM*          # port serial yang sedang tercolok
ls -l /dev/serial/by-id/                 # nama stabil per perangkat (dipakai kode ini)
```

Kalau program bilang "Permission denied" saat membuka `/dev/ttyUSB0`:

```bash
groups                        # cek apakah kamu anggota grup "dialout"
sudo usermod -aG dialout $USER  # tambahkan (perlu login ulang agar berlaku)
```

## 8. Git — melihat riwayat, bukan mengubah

```bash
cd /home/emosver/emosver_rov
git log --oneline          # daftar commit
git status                 # apa yang berubah dan belum disimpan
git diff                   # lihat perubahannya baris per baris
```

Untuk tahap belajar, kamu **tidak perlu** `git commit` atau `git push`. Cukup
tiga perintah di atas untuk melihat sejarah.

---

## Coba sendiri

1. `cd /home/emosver/emosver_rov` lalu `ls`. Sebutkan 5 folder package yang kamu lihat
   (yang berawalan `rov_`).
2. Jalankan `source config` lalu `echo $ROS_DOMAIN_ID`. Catat angkanya.
3. Jalankan `grep -n "ROV_PUBLISH_MS" rov_intelligent/src/*.hpp`.
   Di baris berapa konstanta itu didefinisikan, dan nilainya berapa?
4. Buka `rov_comm/msg/RovTelemetry.msg` dengan `less`. Berapa banyak field yang
   bertipe `float32`?

Kalau keempatnya bisa kamu jawab, lanjut ke `02_konsep_ros2.md`.
