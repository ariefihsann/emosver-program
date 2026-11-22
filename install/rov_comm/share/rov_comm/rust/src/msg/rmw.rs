#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "rov_comm__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__RovTelemetry() -> *const std::ffi::c_void;
}

#[link(name = "rov_comm__rosidl_generator_c")]
extern "C" {
    fn rov_comm__msg__RovTelemetry__init(msg: *mut RovTelemetry) -> bool;
    fn rov_comm__msg__RovTelemetry__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<RovTelemetry>, size: usize) -> bool;
    fn rov_comm__msg__RovTelemetry__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<RovTelemetry>);
    fn rov_comm__msg__RovTelemetry__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<RovTelemetry>, out_seq: *mut rosidl_runtime_rs::Sequence<RovTelemetry>) -> bool;
}

// Corresponds to rov_comm__msg__RovTelemetry
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// RovTelemetry.msg
/// Data telemetri yang dikirim ROV → Basestation
/// Topic: /rov/telemetry{id}

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RovTelemetry {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// Posisi X (meter, dari origin)
    pub pos_x: f32,

    /// Posisi Y (meter)
    pub pos_y: f32,

    /// Posisi Z / depth (meter, positif = ke bawah)
    pub pos_z: f32,

    /// Heading / yaw (derajat, 0-360)
    pub heading: f32,

    /// Kedalaman aktual dari sensor pressure (meter)
    pub depth: f32,

    /// Roll (derajat)
    pub roll: f32,

    /// Pitch (derajat)
    pub pitch: f32,

    /// Tegangan baterai (Volt)
    pub battery_v: f32,

    /// Persentase baterai (0.0 - 100.0)
    pub battery_pct: f32,

    /// State mesin misi ROV
    pub mission_state: i32,

    /// true = ROV dalam kondisi armed/aktif
    pub arm_status: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs_pos_x: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs_pos_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs_pos_z: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs_roll: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs_pitch: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs_yaw: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rs_valid: bool,

}



impl Default for RovTelemetry {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rov_comm__msg__RovTelemetry__init(&mut msg as *mut _) {
        panic!("Call to rov_comm__msg__RovTelemetry__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for RovTelemetry {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__RovTelemetry__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__RovTelemetry__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__RovTelemetry__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for RovTelemetry {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for RovTelemetry where Self: Sized {
  const TYPE_NAME: &'static str = "rov_comm/msg/RovTelemetry";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__RovTelemetry() }
  }
}


#[link(name = "rov_comm__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__BaseCommand() -> *const std::ffi::c_void;
}

#[link(name = "rov_comm__rosidl_generator_c")]
extern "C" {
    fn rov_comm__msg__BaseCommand__init(msg: *mut BaseCommand) -> bool;
    fn rov_comm__msg__BaseCommand__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<BaseCommand>, size: usize) -> bool;
    fn rov_comm__msg__BaseCommand__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<BaseCommand>);
    fn rov_comm__msg__BaseCommand__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<BaseCommand>, out_seq: *mut rosidl_runtime_rs::Sequence<BaseCommand>) -> bool;
}

// Corresponds to rov_comm__msg__BaseCommand
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct BaseCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub target_pixhawk: i8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub e_stop: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub cmd_forward: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub cmd_lateral: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub cmd_throttle: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub thruster: [f32; 6],


    // This member is not documented.
    #[allow(missing_docs)]
    pub cmd_yaw: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub cmd_pitch: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub cmd_roll: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub state: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub arming: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub mission_state: i32,

    /// Left stick horizontal  (+right / -left)
    pub left_x: f32,

    /// Left stick vertical    (+up / -down)
    pub left_y: f32,

    /// Right stick horizontal (+right / -left)
    pub right_x: f32,

    /// Right stick vertical   (+up / -down)
    pub right_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub l2: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub r2: f32,

    /// +1.0 = right, -1.0 = left
    pub dpad_x: f32,

    /// +1.0 = up,    -1.0 = down
    pub dpad_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub cross: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub circle: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub triangle: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub square: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub l1: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub r1: bool,

    /// L2 as digital button
    pub l2_btn: bool,

    /// R2 as digital button
    pub r2_btn: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub select: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub start: bool,

    /// Left stick click
    pub l3: bool,

    /// Right stick click
    pub r3: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub home: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub controller_handler: i8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub gripper: [f32; 2],

}



impl Default for BaseCommand {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rov_comm__msg__BaseCommand__init(&mut msg as *mut _) {
        panic!("Call to rov_comm__msg__BaseCommand__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for BaseCommand {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__BaseCommand__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__BaseCommand__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__BaseCommand__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for BaseCommand {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for BaseCommand where Self: Sized {
  const TYPE_NAME: &'static str = "rov_comm/msg/BaseCommand";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__BaseCommand() }
  }
}


#[link(name = "rov_comm__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__EmbeddedData() -> *const std::ffi::c_void;
}

#[link(name = "rov_comm__rosidl_generator_c")]
extern "C" {
    fn rov_comm__msg__EmbeddedData__init(msg: *mut EmbeddedData) -> bool;
    fn rov_comm__msg__EmbeddedData__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<EmbeddedData>, size: usize) -> bool;
    fn rov_comm__msg__EmbeddedData__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<EmbeddedData>);
    fn rov_comm__msg__EmbeddedData__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<EmbeddedData>, out_seq: *mut rosidl_runtime_rs::Sequence<EmbeddedData>) -> bool;
}

// Corresponds to rov_comm__msg__EmbeddedData
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// EmbeddedData.msg
/// Data dari EmbeddedNode → BrokerNode
/// Topic: /rov/internal/embedded

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EmbeddedData {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// --- Posisi & Orientasi (IMU / DVL) ---
    pub pos_x: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pos_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pos_z: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub heading: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub depth: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub roll: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pitch: f32,

    /// --- Baterai ---
    pub battery_v: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub battery_pct: f32,

    /// --- Status ---
    pub arm_status: bool,

}



impl Default for EmbeddedData {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rov_comm__msg__EmbeddedData__init(&mut msg as *mut _) {
        panic!("Call to rov_comm__msg__EmbeddedData__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for EmbeddedData {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__EmbeddedData__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__EmbeddedData__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__EmbeddedData__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for EmbeddedData {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for EmbeddedData where Self: Sized {
  const TYPE_NAME: &'static str = "rov_comm/msg/EmbeddedData";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__EmbeddedData() }
  }
}


#[link(name = "rov_comm__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__VisionData() -> *const std::ffi::c_void;
}

#[link(name = "rov_comm__rosidl_generator_c")]
extern "C" {
    fn rov_comm__msg__VisionData__init(msg: *mut VisionData) -> bool;
    fn rov_comm__msg__VisionData__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<VisionData>, size: usize) -> bool;
    fn rov_comm__msg__VisionData__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<VisionData>);
    fn rov_comm__msg__VisionData__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<VisionData>, out_seq: *mut rosidl_runtime_rs::Sequence<VisionData>) -> bool;
}

// Corresponds to rov_comm__msg__VisionData
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// VisionData.msg
/// Data dari VisionNode → BrokerNode
/// Topic: /rov/internal/vision

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct VisionData {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// TODO: Isi sesuai output vision pipeline ROV Anda
    /// Contoh:
    /// bool    object_detected
    /// float32 object_x
    /// float32 object_y
    /// float32 object_dist
    /// int32   object_class
    /// Placeholder agar file valid saat build
    pub placeholder: bool,

}



impl Default for VisionData {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rov_comm__msg__VisionData__init(&mut msg as *mut _) {
        panic!("Call to rov_comm__msg__VisionData__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for VisionData {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__VisionData__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__VisionData__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rov_comm__msg__VisionData__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for VisionData {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for VisionData where Self: Sized {
  const TYPE_NAME: &'static str = "rov_comm/msg/VisionData";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rov_comm__msg__VisionData() }
  }
}


