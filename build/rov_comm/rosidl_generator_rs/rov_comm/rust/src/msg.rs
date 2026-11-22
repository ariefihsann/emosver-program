#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to rov_comm__msg__RovTelemetry
/// RovTelemetry.msg
/// Data telemetri yang dikirim ROV → Basestation
/// Topic: /rov/telemetry{id}

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct RovTelemetry {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::RovTelemetry::default())
  }
}

impl rosidl_runtime_rs::Message for RovTelemetry {
  type RmwMsg = super::msg::rmw::RovTelemetry;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        pos_x: msg.pos_x,
        pos_y: msg.pos_y,
        pos_z: msg.pos_z,
        heading: msg.heading,
        depth: msg.depth,
        roll: msg.roll,
        pitch: msg.pitch,
        battery_v: msg.battery_v,
        battery_pct: msg.battery_pct,
        mission_state: msg.mission_state,
        arm_status: msg.arm_status,
        rs_pos_x: msg.rs_pos_x,
        rs_pos_y: msg.rs_pos_y,
        rs_pos_z: msg.rs_pos_z,
        rs_roll: msg.rs_roll,
        rs_pitch: msg.rs_pitch,
        rs_yaw: msg.rs_yaw,
        rs_valid: msg.rs_valid,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      pos_x: msg.pos_x,
      pos_y: msg.pos_y,
      pos_z: msg.pos_z,
      heading: msg.heading,
      depth: msg.depth,
      roll: msg.roll,
      pitch: msg.pitch,
      battery_v: msg.battery_v,
      battery_pct: msg.battery_pct,
      mission_state: msg.mission_state,
      arm_status: msg.arm_status,
      rs_pos_x: msg.rs_pos_x,
      rs_pos_y: msg.rs_pos_y,
      rs_pos_z: msg.rs_pos_z,
      rs_roll: msg.rs_roll,
      rs_pitch: msg.rs_pitch,
      rs_yaw: msg.rs_yaw,
      rs_valid: msg.rs_valid,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      pos_x: msg.pos_x,
      pos_y: msg.pos_y,
      pos_z: msg.pos_z,
      heading: msg.heading,
      depth: msg.depth,
      roll: msg.roll,
      pitch: msg.pitch,
      battery_v: msg.battery_v,
      battery_pct: msg.battery_pct,
      mission_state: msg.mission_state,
      arm_status: msg.arm_status,
      rs_pos_x: msg.rs_pos_x,
      rs_pos_y: msg.rs_pos_y,
      rs_pos_z: msg.rs_pos_z,
      rs_roll: msg.rs_roll,
      rs_pitch: msg.rs_pitch,
      rs_yaw: msg.rs_yaw,
      rs_valid: msg.rs_valid,
    }
  }
}


// Corresponds to rov_comm__msg__BaseCommand

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct BaseCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::BaseCommand::default())
  }
}

impl rosidl_runtime_rs::Message for BaseCommand {
  type RmwMsg = super::msg::rmw::BaseCommand;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        target_pixhawk: msg.target_pixhawk,
        e_stop: msg.e_stop,
        cmd_forward: msg.cmd_forward,
        cmd_lateral: msg.cmd_lateral,
        cmd_throttle: msg.cmd_throttle,
        thruster: msg.thruster,
        cmd_yaw: msg.cmd_yaw,
        cmd_pitch: msg.cmd_pitch,
        cmd_roll: msg.cmd_roll,
        mode: msg.mode,
        state: msg.state,
        arming: msg.arming,
        mission_state: msg.mission_state,
        left_x: msg.left_x,
        left_y: msg.left_y,
        right_x: msg.right_x,
        right_y: msg.right_y,
        l2: msg.l2,
        r2: msg.r2,
        dpad_x: msg.dpad_x,
        dpad_y: msg.dpad_y,
        cross: msg.cross,
        circle: msg.circle,
        triangle: msg.triangle,
        square: msg.square,
        l1: msg.l1,
        r1: msg.r1,
        l2_btn: msg.l2_btn,
        r2_btn: msg.r2_btn,
        select: msg.select,
        start: msg.start,
        l3: msg.l3,
        r3: msg.r3,
        home: msg.home,
        controller_handler: msg.controller_handler,
        gripper: msg.gripper,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      target_pixhawk: msg.target_pixhawk,
      e_stop: msg.e_stop,
      cmd_forward: msg.cmd_forward,
      cmd_lateral: msg.cmd_lateral,
      cmd_throttle: msg.cmd_throttle,
        thruster: msg.thruster,
      cmd_yaw: msg.cmd_yaw,
      cmd_pitch: msg.cmd_pitch,
      cmd_roll: msg.cmd_roll,
      mode: msg.mode,
      state: msg.state,
      arming: msg.arming,
      mission_state: msg.mission_state,
      left_x: msg.left_x,
      left_y: msg.left_y,
      right_x: msg.right_x,
      right_y: msg.right_y,
      l2: msg.l2,
      r2: msg.r2,
      dpad_x: msg.dpad_x,
      dpad_y: msg.dpad_y,
      cross: msg.cross,
      circle: msg.circle,
      triangle: msg.triangle,
      square: msg.square,
      l1: msg.l1,
      r1: msg.r1,
      l2_btn: msg.l2_btn,
      r2_btn: msg.r2_btn,
      select: msg.select,
      start: msg.start,
      l3: msg.l3,
      r3: msg.r3,
      home: msg.home,
      controller_handler: msg.controller_handler,
        gripper: msg.gripper,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      target_pixhawk: msg.target_pixhawk,
      e_stop: msg.e_stop,
      cmd_forward: msg.cmd_forward,
      cmd_lateral: msg.cmd_lateral,
      cmd_throttle: msg.cmd_throttle,
      thruster: msg.thruster,
      cmd_yaw: msg.cmd_yaw,
      cmd_pitch: msg.cmd_pitch,
      cmd_roll: msg.cmd_roll,
      mode: msg.mode,
      state: msg.state,
      arming: msg.arming,
      mission_state: msg.mission_state,
      left_x: msg.left_x,
      left_y: msg.left_y,
      right_x: msg.right_x,
      right_y: msg.right_y,
      l2: msg.l2,
      r2: msg.r2,
      dpad_x: msg.dpad_x,
      dpad_y: msg.dpad_y,
      cross: msg.cross,
      circle: msg.circle,
      triangle: msg.triangle,
      square: msg.square,
      l1: msg.l1,
      r1: msg.r1,
      l2_btn: msg.l2_btn,
      r2_btn: msg.r2_btn,
      select: msg.select,
      start: msg.start,
      l3: msg.l3,
      r3: msg.r3,
      home: msg.home,
      controller_handler: msg.controller_handler,
      gripper: msg.gripper,
    }
  }
}


// Corresponds to rov_comm__msg__EmbeddedData
/// EmbeddedData.msg
/// Data dari EmbeddedNode → BrokerNode
/// Topic: /rov/internal/embedded

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EmbeddedData {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::EmbeddedData::default())
  }
}

impl rosidl_runtime_rs::Message for EmbeddedData {
  type RmwMsg = super::msg::rmw::EmbeddedData;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        pos_x: msg.pos_x,
        pos_y: msg.pos_y,
        pos_z: msg.pos_z,
        heading: msg.heading,
        depth: msg.depth,
        roll: msg.roll,
        pitch: msg.pitch,
        battery_v: msg.battery_v,
        battery_pct: msg.battery_pct,
        arm_status: msg.arm_status,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      pos_x: msg.pos_x,
      pos_y: msg.pos_y,
      pos_z: msg.pos_z,
      heading: msg.heading,
      depth: msg.depth,
      roll: msg.roll,
      pitch: msg.pitch,
      battery_v: msg.battery_v,
      battery_pct: msg.battery_pct,
      arm_status: msg.arm_status,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      pos_x: msg.pos_x,
      pos_y: msg.pos_y,
      pos_z: msg.pos_z,
      heading: msg.heading,
      depth: msg.depth,
      roll: msg.roll,
      pitch: msg.pitch,
      battery_v: msg.battery_v,
      battery_pct: msg.battery_pct,
      arm_status: msg.arm_status,
    }
  }
}


// Corresponds to rov_comm__msg__VisionData
/// VisionData.msg
/// Data dari VisionNode → BrokerNode
/// Topic: /rov/internal/vision

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct VisionData {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::VisionData::default())
  }
}

impl rosidl_runtime_rs::Message for VisionData {
  type RmwMsg = super::msg::rmw::VisionData;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        placeholder: msg.placeholder,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      placeholder: msg.placeholder,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      placeholder: msg.placeholder,
    }
  }
}


