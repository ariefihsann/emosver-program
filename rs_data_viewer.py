import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry
from std_msgs.msg import String
from rclpy.qos import qos_profile_sensor_data
import math

class DataProcessorNode(Node):
    def __init__(self):
        super().__init__('data_processor_node')
        
        # Subscriber ke T265
        self.subscription = self.create_subscription(
            Odometry,
            '/camera/pose/sample',
            self.pose_callback,
            qos_profile_sensor_data
        )
        
        # Publisher untuk hasil
        self.publisher_ = self.create_publisher(String, '/hasil_pemrosesan', 10)
        self.get_logger().info('Node aktif. Membaca Posisi (X,Y,Z) dan Rotasi (Roll, Pitch, Yaw)...')

    def euler_from_quaternion(self, x, y, z, w):
        """
        Konversi Quaternion menjadi sudut Euler (Roll, Pitch, Yaw)
        Hasil dikembalikan dalam satuan Derajat (Degrees) agar mudah dibaca.
        """
        # Roll (Kemiringan Kanan/Kiri)
        t0 = +2.0 * (w * x + y * z)
        t1 = +1.0 - 2.0 * (x * x + y * y)
        roll_x = math.atan2(t0, t1)
        
        # Pitch (Menunduk/Mendongak)
        t2 = +2.0 * (w * y - z * x)
        t2 = +1.0 if t2 > +1.0 else t2
        t2 = -1.0 if t2 < -1.0 else t2
        pitch_y = math.asin(t2)
        
        # Yaw (Menoleh Kanan/Kiri - Arah Hadap)
        t3 = +2.0 * (w * z + x * y)
        t4 = +1.0 - 2.0 * (y * y + z * z)
        yaw_z = math.atan2(t3, t4)
        
        # Ubah dari Radian ke Derajat
        return math.degrees(roll_x), math.degrees(pitch_y), math.degrees(yaw_z)

    def pose_callback(self, msg):
        # 1. Ekstraksi Posisi (Translasi dalam Meter)
        x = msg.pose.pose.position.x
        y = msg.pose.pose.position.y
        z = msg.pose.pose.position.z
        
        # 2. Ekstraksi Rotasi (Quaternion)
        qx = msg.pose.pose.orientation.x
        qy = msg.pose.pose.orientation.y
        qz = msg.pose.pose.orientation.z
        qw = msg.pose.pose.orientation.w
        
        # 3. Konversi ke Derajat
        roll, pitch, yaw = self.euler_from_quaternion(qx, qy, qz, qw)
        
        # Format teks agar rapi saat diprint
        teks_posisi = f"Posisi [X:{x: .2f}m, Y:{y: .2f}m, Z:{z: .2f}m]"
        teks_rotasi = f"Rotasi [R:{roll: .1f}°, P:{pitch: .1f}°, Y:{yaw: .1f}°]"
        
        # Gabungkan pesan
        hasil_msg = String()
        hasil_msg.data = f"{teks_posisi} | {teks_rotasi}"
        
        # Publish ke topik baru
        self.publisher_.publish(hasil_msg)
        
        # Tampilkan langsung di terminal agar Anda bisa melihatnya bergerak
        self.get_logger().info(hasil_msg.data)

def main(args=None):
    rclpy.init(args=args)
    node = DataProcessorNode()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
