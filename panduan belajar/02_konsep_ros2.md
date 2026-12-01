# 02 — Konsep ROS 2 yang dipakai program ini

ROS 2 adalah kerangka kerja untuk membuat beberapa program kecil saling bertukar data.
Daripada satu program raksasa, sistem ini dipecah menjadi **node-node** yang bicara
lewat **topic**.

Kamu hanya perlu 8 konsep. Semuanya ada contoh nyatanya di workspace ini.

Aktifkan dulu lingkungannya:

```bash
source /home/emosver/emosver_rov/config
```

---

## Konsep 1 — Node

**Node = satu program yang jalan dan mengerjakan satu tugas.**

Di workspace ini node yang benar-benar dihasilkan saat build:

| Program (executable) | Package | Tugasnya |
|---|---|---|
| `rov_embedded_node` | `rov_embedded` | baca data dari STM32 lewat serial |
| `rov_vision_node` | `rov_vision` | ambil gambar kamera, kirim ke jaringan |
| `rov_intelligent_node` | `rov_intelligent` | terima perintah, kirim ke Pixhawk, kirim telemetri |
| `rov_strategy_node` | `rov_strategy` | jalankan urutan misi otomatis |

Cara melihat node yang sedang berjalan:

```bash
ros2 node list
```

Di kode, sebuah node dibuat dengan membuat kelas yang mewarisi `rclcpp::Node`.
Contoh dari `rov_embedded/src/embedded.cpp`:

```cpp
EmbeddedNode::EmbeddedNode()
: Node("embedded_node")      // <- "embedded_node" adalah nama node ini
{
    ...
}
```

Teks `"embedded_node"` itulah yang nanti muncul di `ros2 node list`.

## Konsep 2 — Topic, Publisher, Subscriber

**Topic = saluran data bernama.** Yang mengirim disebut **publisher**, yang menerima
disebut **subscriber**. Satu topic bisa punya banyak subscriber.

Analogi: topic seperti saluran radio dengan nama tetap. Siapa pun yang menyetel
nama yang sama akan mendengar siaran yang sama.

Contoh nyata. Di `rov_embedded/src/embedded.cpp` baris 14–16, node membuat publisher:

```cpp
publisher_ = create_publisher<std_msgs::msg::Int32MultiArray>("/embedded/data", 10);
```

Artinya: "saya akan mengirim pesan bertipe `Int32MultiArray` ke saluran bernama
`/embedded/data`".

Lalu di `serialLoop()` dia mengirim:

```cpp
publisher_->publish(msg);
```

Perintah untuk mengintip:

```bash
ros2 topic list                     # semua saluran yang ada
ros2 topic echo /embedded/data      # cetak setiap pesan yang lewat (Ctrl+C untuk berhenti)
ros2 topic hz /embedded/data        # berapa kali per detik pesan masuk
ros2 topic info /embedded/data      # siapa yang mengirim dan siapa yang menerima
```

## Konsep 3 — Message (tipe data)

**Message = bentuk/cetakan data yang dikirim.** Pengirim dan penerima wajib memakai
cetakan yang sama, kalau tidak datanya tidak nyambung.

Cetakan didefinisikan di file `.msg`. Buka `rov_comm/msg/RovTelemetry.msg`:

```text
std_msgs/Header header
float32 pos_x
float32 pos_y
float32 depth
float32 battery_v
bool    arm_status
...
```

Setiap baris adalah satu field: `tipe nama`. Tipe dasarnya sedikit saja:
`bool`, `int32`, `float32`, ditambah `string`, dan array seperti `float32[6]`.

Workspace ini punya **4 message buatan sendiri**, semuanya di `rov_comm/msg/`:

| File | Arah data | Fungsi |
|---|---|---|
| `BaseCommand.msg` | basestation → ROV | perintah: gerak, mode, tombol joystick, arm |
| `RovTelemetry.msg` | ROV → basestation | laporan: posisi, arah, kedalaman, baterai |
| `EmbeddedData.msg` | sensor internal | IMU, depth, baterai (dipakai versi lama) |
| `VisionData.msg` | vision internal | hasil deteksi objek (masih placeholder) |

Melihat definisi message lewat terminal:

```bash
ros2 interface show rov_comm/msg/BaseCommand
ros2 interface list | grep rov_comm
```

## Konsep 4 — QoS (Quality of Service)

**QoS = aturan seberapa penting sebuah pesan dijamin sampai.**

Ada dua pilihan utama yang perlu kamu tahu:

- **RELIABLE** — kalau pesan hilang, dikirim ulang. Aman, tapi bisa menambah jeda.
  Cocok untuk perintah yang tidak boleh hilang.
- **BEST_EFFORT** — kirim sekali, kalau hilang ya sudah. Lebih cepat, tidak ada
  penumpukan. Cocok untuk data sensor yang terus diperbarui.

Kode ini memilih BEST_EFFORT hampir di semua tempat, karena datanya cepat usang
(posisi 10 milidetik yang lalu sudah tidak berguna). Dari `rov_intelligent/src/intelligent.cpp`:

```cpp
qos_cmd_ = rclcpp::QoS(rclcpp::KeepLast(1));   // simpan hanya 1 pesan terbaru
qos_cmd_.best_effort();
```

`KeepLast(1)` artinya "kalau penerima ketinggalan, buang yang lama, kirim yang
paling baru saja". Masuk akal untuk kendali: yang penting perintah terakhir.

**Aturan praktis:** publisher dan subscriber harus cocok QoS-nya. Kalau tidak cocok,
keduanya diam-diam tidak terhubung — ini sumber bug paling umum bagi pemula.
Cek dengan `ros2 topic info /nama/topic -v`, lihat kolom QoS kedua sisi.

## Konsep 5 — Timer dan Callback

Program ROS tidak berjalan lurus dari atas ke bawah. Dia **menunggu kejadian**,
lalu menjalankan fungsi yang sesuai. Fungsi yang dipanggil saat kejadian itu
disebut **callback**.

Ada dua macam kejadian:

- **Pesan masuk** → callback subscriber. Contoh `callbackCommand()` dipanggil tiap
  ada `BaseCommand` baru.
- **Waktu habis** → callback timer.

Dari `rov_intelligent/src/intelligent.cpp`, fungsi `initTimers()`:

```cpp
timer_publish_ = this->create_wall_timer(
    std::chrono::milliseconds(ROV_PUBLISH_MS),          // tiap 10 ms
    std::bind(&RovIntelligent::onPublishTelemetry, this));

timer_watchdog_ = this->create_wall_timer(
    50ms,                                               // tiap 50 ms
    std::bind(&RovIntelligent::onWatchdog, this));
```

Jadi node ini punya "jam beker": tiap 10 ms kirim telemetri, tiap 50 ms cek apakah
basestation masih terhubung. `ROV_PUBLISH_MS` nilainya 10, didefinisikan di header.

**Watchdog** penting untuk dipahami: kalau perintah dari basestation berhenti masuk
lebih dari `CMD_TIMEOUT_SEC` (0,5 detik), ROV menganggap koneksi putus dan masuk
**safe mode** supaya tidak terus bergerak dengan perintah terakhir. Ini fitur
keselamatan.

## Konsep 6 — Parameter

**Parameter = nilai pengaturan yang bisa diubah saat program dijalankan, tanpa
mengompilasi ulang.**

Contoh paling penting di sini adalah `rov_id`, nomor identitas ROV (1 sampai 4).
Dari `rov_intelligent/src/main.cpp`:

```cpp
param_node->declare_parameter<int>("rov_id", ROV_ID);   // default 1
int rov_id = param_node->get_parameter("rov_id").as_int();
```

Nilai ini yang menentukan nama topic: ROV nomor 1 mendengarkan `/base/cmd/rov1`
dan mengirim ke `/rov/telemetry/rov1`. ROV nomor 2 memakai `.../rov2`. Dengan begitu
beberapa ROV bisa berada di jaringan yang sama tanpa saling tertukar.

Mengubahnya lewat launch file: `ros2 launch ... rov_id:=2`.

```bash
ros2 param list                 # butuh node yang sedang berjalan
ros2 param get /nama_node rov_id
```

## Konsep 7 — Executor

**Executor = bagian yang "memutar" node: menunggu kejadian dan memanggil callback.**

Tanpa executor, node tidak melakukan apa-apa. Di `main.cpp` kamu akan melihat
salah satu dari dua gaya:

```cpp
rclcpp::spin(node);                       // jalankan satu node, blok sampai Ctrl+C
```

atau, kalau satu proses menjalankan dua node sekaligus (seperti kode lama
`rov_comm/src/main.cpp`):

```cpp
rclcpp::executors::MultiThreadedExecutor executor(
    rclcpp::ExecutorOptions(), 2);        // 2 thread
executor.add_node(rov_node);
executor.add_node(broker_node);
executor.spin();
```

Kamu tidak perlu menghafal jenis-jenis executor. Cukup pahami: `spin()` adalah
baris yang membuat program "hidup" dan terus berjalan sampai kamu menekan `Ctrl+C`.

## Konsep 8 — Launch file

**Launch file = skrip yang menjalankan banyak node sekaligus dengan pengaturannya.**

Menjalankan node satu per satu dengan tangan itu melelahkan dan rawan lupa. Launch
file (Python) mendaftarkan semuanya. Yang utama di workspace ini:

`rov_comm/launch/rov_comm.py`

Isinya menyalakan:

- `mavproxy.py` untuk Pixhawk 1 dan Pixhawk 2 (jembatan ke protokol MAVLink)
- `mavros_node` dua buah, masing-masing di namespace `rov1/pixhawk1` dan `rov1/pixhawk2`
- `rov_intelligent_node` dan `rov_vision_node`

Dan **tidak** menyalakan (baris terakhirnya di-comment): `rov_embedded_node`,
`rov_strategy_node`, `realsense2_camera_node`. Artinya launch ini belum lengkap
menyalakan seluruh sistem — kamu harus menjalankan sisanya sendiri dengan
`ros2 run`. Ini penting diketahui supaya tidak bingung mencari node yang "tidak
muncul".

Menjalankannya:

```bash
ros2 launch rov_comm rov_comm.py
ros2 launch rov_comm rov_comm.py rov_id:=2     # timpa parameter
```

> Ulangi peringatan: file ini bisa meng-ARM motor. Jangan dijalankan dengan thruster
> terpasang selagi belajar.

---

## Perintah `ros2` yang paling sering dipakai (ringkasan)

```bash
ros2 node list                         # node yang hidup
ros2 topic list                        # saluran data
ros2 topic echo /rov/telemetry/rov1    # lihat isi pesan
ros2 topic hz /rov/telemetry/rov1      # frekuensi
ros2 topic info /rov/telemetry/rov1 -v # siapa terhubung + QoS
ros2 interface show rov_comm/msg/BaseCommand
ros2 param list
rqt_graph                              # gambar hubungan node-topic (GUI)
```

`rqt_graph` sangat membantu pemula: dia menggambar kotak (node) dan panah (topic)
secara langsung dari sistem yang sedang berjalan.

---

## Cara node saling menemukan: DDS dan ROS_DOMAIN_ID

ROS 2 tidak punya "server pusat". Setiap node mengumumkan dirinya lewat jaringan
memakai protokol **DDS**, lalu yang membutuhkan saling menemukan.

Dua pengaturan yang mengontrol ini ada di file `config`:

```bash
export ROS_DOMAIN_ID=26
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
```

- `ROS_DOMAIN_ID` seperti nomor kanal. Node hanya saling melihat kalau nomornya sama.
  Angka 26 dipilih supaya tidak bentrok dengan sistem ROS lain di jaringan yang sama.
- `RMW_IMPLEMENTATION` memilih implementasi DDS-nya. Di sini dipakai **CycloneDDS**.

**Akibat praktis:** kalau kamu menjalankan node di dua terminal, keduanya wajib
punya `ROS_DOMAIN_ID` yang sama. Kalau satu lupa di-`source`, dia tidak akan
melihat yang lain — dan tidak ada pesan error, hanya diam. Ini jebakan klasik.

---

## Coba sendiri

Latihan ini tidak butuh hardware sama sekali.

1. Buat workspace latihan terpisah supaya tidak mengotak-atik kode ROV:

   ```bash
   mkdir -p ~/latihan_ros2/src && cd ~/latihan_ros2
   source /opt/ros/humble/setup.bash
   ```

2. Jalankan dua contoh bawaan ROS di **dua terminal** (dua-duanya sudah di-`source`):

   ```bash
   ros2 run demo_nodes_cpp talker        # terminal 1: mengirim
   ros2 run demo_nodes_cpp listener      # terminal 2: menerima
   ```

3. Di terminal ketiga: `ros2 topic list`, lalu `ros2 topic echo /chatter`,
   lalu `ros2 topic info /chatter -v`. Perhatikan QoS-nya RELIABLE atau BEST_EFFORT?

4. Jalankan `rqt_graph` dan lihat gambarnya.

5. Buka `rov_comm/msg/BaseCommand.msg` dan tuliskan, dengan kata-katamu sendiri,
   apa arti field `cmd_forward`, `cmd_yaw`, dan `e_stop`.

Kalau langkah 2–4 berhasil, kamu sudah paham 80% dari cara program ini bekerja.
Lanjut ke `03_struktur_workspace.md`.
