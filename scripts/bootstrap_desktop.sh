#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
workspace_dir="$(cd -- "${script_dir}/.." && pwd)"
default_grasp_ws="$(cd -- "${workspace_dir}/.." && pwd)/grasp_ws"
grasp_ws_dir="${GRASP_WS_DIR:-${default_grasp_ws}}"

if [[ ! -f /etc/os-release ]]; then
  echo "Ubuntu 22.04 is required." >&2
  exit 1
fi
source /etc/os-release
if [[ "${VERSION_ID:-}" != "22.04" ]]; then
  echo "Expected Ubuntu 22.04; detected ${PRETTY_NAME:-unknown}." >&2
  exit 1
fi
if [[ ! -f /opt/ros/humble/setup.bash ]]; then
  echo "Install ROS 2 Humble desktop before running this script." >&2
  exit 1
fi

sudo apt update
sudo apt install -y \
  git \
  python3-colcon-common-extensions \
  python3-rosdep \
  ros-humble-gazebo-ros-pkgs \
  ros-humble-gazebo-ros2-control \
  ros-humble-moveit \
  ros-humble-realsense2-camera

if [[ ! -f /etc/ros/rosdep/sources.list.d/20-default.list ]]; then
  sudo rosdep init
fi
rosdep update

"${script_dir}/apply_upstream_patch.sh"

if [[ ! -d "${grasp_ws_dir}/.git" ]]; then
  git clone https://github.com/kr28284-max/grasp_ws.git "${grasp_ws_dir}"
fi

source /opt/ros/humble/setup.bash
rosdep install \
  --from-paths "${workspace_dir}/src" "${grasp_ws_dir}/src/grasp_interfaces" \
  --ignore-src -r -y

cd "${grasp_ws_dir}"
colcon build --packages-select grasp_interfaces --symlink-install
source "${grasp_ws_dir}/install/grasp_interfaces/share/grasp_interfaces/local_setup.bash"

cd "${workspace_dir}"
colcon build --symlink-install --packages-select \
  linkattacher_msgs \
  robotiq_controllers \
  robotiq_description \
  ros2_linkattacher \
  ur_description \
  ur5e_golf_pick_place \
  ur5e_gripper_moveit_config \
  ur5_grasp

echo
echo "Desktop setup complete."
echo "Source: ${workspace_dir}/setup_sim.bash"
echo "Test:   colcon test --packages-select ur5_grasp"
