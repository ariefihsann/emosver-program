# RovTelemetry.msg
# Data telemetri yang dikirim ROV → Basestation
# Topic: /rov/telemetry{id}

std_msgs/Header header

float32 pos_x           # Posisi X (meter, dari origin)
float32 pos_y           # Posisi Y (meter)
float32 pos_z           # Posisi Z / depth (meter, positif = ke bawah)
float32 heading         # Heading / yaw (derajat, 0-360)
float32 depth           # Kedalaman aktual dari sensor pressure (meter)
float32 roll            # Roll (derajat)
float32 pitch           # Pitch (derajat)

float32 battery_v       # Tegangan baterai (Volt)
float32 battery_pct     # Persentase baterai (0.0 - 100.0)

int32   mission_state   # State mesin misi ROV
bool    arm_status      # true = ROV dalam kondisi armed/aktif

float32 rs_pos_x
float32 rs_pos_y
float32 rs_pos_z
float32 rs_roll
float32 rs_pitch
float32 rs_yaw
bool    rs_valid