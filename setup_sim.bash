#!/usr/bin/env bash

# Source this file in every UR5 simulation terminal.
_ur5_sim_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
_grasp_ws_dir="${GRASP_WS_DIR:-$(cd -- "${_ur5_sim_dir}/.." && pwd)/grasp_ws}"

source /opt/ros/humble/setup.bash

_grasp_interfaces_setup="${_grasp_ws_dir}/install/grasp_interfaces/share/grasp_interfaces/local_setup.bash"
if [[ -f "${_grasp_interfaces_setup}" ]]; then
  source "${_grasp_interfaces_setup}"
else
  echo "Warning: grasp_interfaces is not built at ${_grasp_ws_dir}" >&2
fi

if [[ -f "${_ur5_sim_dir}/install/setup.bash" ]]; then
  source "${_ur5_sim_dir}/install/setup.bash"
else
  echo "Warning: UR5 workspace is not built yet: ${_ur5_sim_dir}" >&2
fi

# The laptop used a locally extracted fallback because sudo was unavailable.
# A fresh desktop should install ros-humble-gazebo-ros2-control via apt.
if [[ -f "${_ur5_sim_dir}/local_deps/opt/ros/humble/share/gazebo_ros2_control/local_setup.bash" ]]; then
  source "${_ur5_sim_dir}/local_deps/opt/ros/humble/share/gazebo_ros2_control/local_setup.bash"
fi

export GAZEBO_PLUGIN_PATH="${_ur5_sim_dir}/install/ros2_linkattacher/lib:${GAZEBO_PLUGIN_PATH:-/usr/lib/x86_64-linux-gnu/gazebo-11/plugins}"
export GAZEBO_MODEL_DATABASE_URI=""
export GAZEBO_MODEL_PATH="/usr/share/gazebo-11/models:${_ur5_sim_dir}/install/robotiq_description/share:${GAZEBO_MODEL_PATH:-}"
export GAZEBO_RESOURCE_PATH="/usr/share/gazebo-11:${GAZEBO_RESOURCE_PATH:-}"

# Keep simulation isolated from the physical robot graph (domain 4).
export ROS_DOMAIN_ID=44

unset _grasp_interfaces_setup _grasp_ws_dir _ur5_sim_dir
