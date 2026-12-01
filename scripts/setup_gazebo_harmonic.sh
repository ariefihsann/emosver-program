#!/usr/bin/env bash
set -euo pipefail

echo "============================================================"
echo " Tahap 1: Setup Gazebo Harmonic + ROS 2 Humble Bridge"
echo " Target : Ubuntu 22.04 (Jammy) + ROS 2 Humble + gz-harmonic"
echo "============================================================"

# 1. Pastikan prasyarat repo tersedia
echo "[1/5] Memasang utilitas prasyarat..."
sudo apt-get update
sudo apt-get install -y curl lsb-release gnupg wget

# 2. Tambahkan GPG key & repository resmi OSRF Gazebo Stable
echo "[2/5] Menambahkan repository resmi OSRF Gazebo..."
sudo wget -q https://packages.osrfoundation.org/gazebo.gpg \
  -O /usr/share/keyrings/pkgs-osrf-archive-keyring.gpg

echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/pkgs-osrf-archive-keyring.gpg] \
http://packages.osrfoundation.org/gazebo/ubuntu-stable $(lsb_release -cs) main" \
  | sudo tee /etc/apt/sources.list.d/gazebo-stable.list > /dev/null

# 3. Install Gazebo Harmonic + bridge ROS 2 Humble + tools URDF/TF/Camera
echo "[3/5] Memasang gz-harmonic dan paket ROS 2 pendukung..."
sudo apt-get update
sudo apt-get install -y \
  gz-harmonic \
  ros-humble-ros-gzharmonic \
  ros-humble-xacro \
  ros-humble-joint-state-publisher \
  ros-humble-joint-state-publisher-gui \
  ros-humble-compressed-image-transport \
  ros-humble-tf2-tools \
  ros-humble-robot-localization

# 4. Pastikan GZ_VERSION=harmonic diset di ~/.bashrc
echo "[4/5] Mengonfigurasi environment variable GZ_VERSION=harmonic..."
if ! grep -q "export GZ_VERSION=harmonic" "${HOME}/.bashrc"; then
  echo "" >> "${HOME}/.bashrc"
  echo "# Gazebo Harmonic untuk simulasi ROV RINI JR" >> "${HOME}/.bashrc"
  echo "export GZ_VERSION=harmonic" >> "${HOME}/.bashrc"
fi
export GZ_VERSION=harmonic

# 5. Verifikasi instalasi
echo "[5/5] Verifikasi instalasi..."
set +u
source /opt/ros/humble/setup.bash
set -u

echo "--- Gazebo Version ---"
gz sim --versions

echo "--- Paket ros_gz terpasang ---"
ros2 pkg list | grep -E "ros_gz|xacro|joint_state_publisher"

echo "============================================================"
echo " Selesai! Untuk uji buka GUI Gazebo, jalankan:"
echo "   gz sim shapes.sdf"
echo " Atau uji mode headless (tanpa GUI, 50 iterasi):"
echo "   gz sim -s -r --iterations 50 shapes.sdf"
echo "============================================================"
