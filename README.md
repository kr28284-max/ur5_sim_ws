# UR5e grasp simulation workspace

This repository reproduces the isolated ROS 2 Humble UR5e + Robotiq 2F-85
simulation developed for `grasp_ws`. It includes the custom `ur5_grasp`
package, a pinned upstream simulation repository, and the exact local fixes as
a patch. Generated `build`, `install`, `log`, and binary `local_deps` trees are
intentionally excluded.

## Versions

- Ubuntu 22.04
- ROS 2 Humble
- Gazebo Classic
- MoveIt 2
- Simulation domain: `ROS_DOMAIN_ID=44`
- Upstream source commit: `4455566b3ec6a4b1983aef8d0553eef3ea9d9fcd`

Upstream source:
<https://github.com/Shu980101/UR5e_robotiq85_pick-place>

The upstream authors and bundled projects retain their original copyright and
licenses. The local `ur5_grasp` package is Apache-2.0 licensed.

## Desktop restore

Install ROS 2 Humble Desktop on Ubuntu 22.04 first. Then run:

```bash
cd ~
git clone --recurse-submodules https://github.com/kr28284-max/ur5_sim_ws.git
cd ur5_sim_ws
./scripts/bootstrap_desktop.sh
```

The bootstrap script:

1. installs Gazebo, MoveIt, RealSense, rosdep, and colcon dependencies;
2. checks out the pinned upstream submodule and applies the simulation patch;
3. clones the adjacent `~/grasp_ws` repository when it is absent;
4. builds `grasp_interfaces`;
5. builds the seven upstream simulation packages and `ur5_grasp`.

If `grasp_ws` is located elsewhere, set `GRASP_WS_DIR` before bootstrap and
before sourcing the simulation environment.

```bash
export GRASP_WS_DIR=/absolute/path/to/grasp_ws
./scripts/bootstrap_desktop.sh
```

## Validate

```bash
source ~/ur5_sim_ws/setup_sim.bash
cd ~/ur5_sim_ws
colcon test --packages-select ur5_grasp
colcon test-result --verbose
```

Expected environment check:

```bash
echo "$ROS_DOMAIN_ID"
ros2 pkg prefix grasp_interfaces
ros2 pkg prefix ur5_grasp
```

`ROS_DOMAIN_ID` must print `44`.

## Launch

```bash
source ~/ur5_sim_ws/setup_sim.bash
ros2 launch ur5_grasp ur5_grasp.launch.py object_class:=duplo gui:=false
```

Use `object_class:=hammer` for the hammer model.

## Current scope

Implemented:

- UR5e and Robotiq Gazebo/MoveIt simulation;
- functional simulated gripper controllers;
- table, Duplo, and compound hammer collision geometry;
- immutable `GraspCandidate` snapshots;
- object quaternion TF conversion with fixed simulation XYZ;
- synchronized Gazebo and MoveIt PlanningScene object geometry;
- vision-grasp to `tool0` quaternion mapping and 180-degree symmetric pose;
- guarded UR5 pick/place executor with collision-aware symmetric-candidate
  planning and synchronized Gazebo/MoveIt attachment;
- fixed-position grasp remapping and joint-path-cost selection;
- router-selectable `rb3_dummy`/`ur5` fallback with timestamp-paired snapshots;
- isolated physical-to-simulation domain bridge for candidates and results.

Not implemented yet:

- hammer-specific live-camera integration validation.

See [WORK_LOG.md](WORK_LOG.md) for detailed verification history.
# ur5_sim_ws
