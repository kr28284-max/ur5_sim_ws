# Laptop reference environment

Captured on 2026-11-30 before migration.

| Component | Version |
|---|---|
| OS | Ubuntu 22.04.5 LTS |
| ROS distribution | Humble |
| `ros-humble-gazebo-ros-pkgs` | `3.9.0-1jammy.20260915.233200` |
| `gazebo_ros2_control` | `0.4.10` (locally extracted apt package) |
| `ros-humble-moveit` | `2.5.9-1jammy.20260505.203245` |
| `ros-humble-realsense2-camera` | `4.57.7-4jammy.20260422.083832` |
| `python3-colcon-common-extensions` | `0.3.0-100` |
| `python3-rosdep` | `0.26.0-1` |
| Upstream UR5 simulation | `4455566b3ec6a4b1983aef8d0553eef3ea9d9fcd` |

The bootstrap script intentionally does not pin binary apt revisions because
ROS repository snapshots may remove older revisions. The source revision and
local source patch are pinned exactly; `rosdep` installs compatible Humble
binary dependencies. Compare this table when diagnosing machine differences.
