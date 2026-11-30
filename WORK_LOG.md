# UR5e simulation work log

## Source

- Repository: `Shu980101/UR5e_robotiq85_pick-place`
- Pinned revision: `4455566b3ec6a4b1983aef8d0553eef3ea9d9fcd`
- Workspace: `/home/user/ur5_ws`

## Local dependency

`ros-humble-gazebo-ros2-control` 0.4.10 was extracted under
`local_deps/` because system package installation required an interactive
sudo password. `/opt/ros/humble` was not modified.

## Upstream fixes applied

1. Do not load the physical Robotiq hardware plugin in Gazebo mode.
2. Let the Gazebo plugin own the controller manager; do not start a duplicate
   standalone `ros2_control_node`.
3. Spawn controllers only after the robot entity has been inserted.
4. Start physics unpaused.
5. Disable the Gazebo GUI by default because `gzclient` crashes on the current
   graphics setup. RViz remains enabled; pass `gui:=true` to retry Gazebo GUI.

## Verified

- Seven selected packages build successfully.
- Combined UR5e + Robotiq Xacro parses with `check_urdf`.
- `joint_state_broadcaster`, `joint_trajectory_controller`, and
  `robotiq_gripper_controller` become active.
- Gripper action succeeds at open position 0.0 and closed position 0.79.
- MoveIt OMPL plans and executes a six-joint target with result code 1.
- Tests run with the system `/usr/bin/ctest`; the user-local `ctest` launcher
  is broken because its Python `cmake` module is missing.

## Stage 3: table and objects (2026-11-30)

- Added the Apache-2.0 `ur5_grasp` ament Python package.
- Added a 1.0 x 0.8 x 0.06 m static table with its top at Z=0.76 m.
- Added a 0.0631 x 0.0310 x 0.0231 m Duplo box model.
- Added a compound hammer model with a cylindrical handle and box head.
- Values absent from `grasp_vision` are configurable assumptions:
  0.026 m handle diameter, 0.030 m head thickness, 0.040 m head height,
  and 0.45 kg mass.
- Object center Z is computed from the quaternion and every collision
  primitive, so the rotated lowest point contacts the table surface.
- `colcon build --packages-select ur5_grasp --symlink-install` succeeded.
- `colcon test --packages-select ur5_grasp` passed 5/5 tests.
- Gazebo spawned `ur5_grasp_table` and `grasp_object` for both Duplo and hammer.
- Identity Duplo settled at `(0.450001, 0.000005, 0.771545)`; expected center
  Z was 0.77155 m. A 90-degree-pitch Duplo used center Z=0.79155 m.
- Hammer identity spawn used center Z=0.7800 m.
- All three controllers were active. Gripper OPEN 0.0 and CLOSE 0.79 goals
  both returned `SUCCEEDED` and `reached_goal=true`.
- `/ATTACHLINK` and `/DETACHLINK` were present but were not used in Stage 3.

## Run

```bash
source /home/user/ur5_ws/setup_sim.bash
ros2 launch ur5_grasp ur5_grasp.launch.py object_class:=duplo gui:=false
```

Use `object_class:=hammer` for the hammer. The default domain is 44 for
standalone safety. Do not switch to domain 4 until namespaces and TF prefixes
have been added for integration.

## Robotiq Gazebo mimic fix (2026-11-30)

- Fixed five empty ros2_control parameter names in
  `ur5e_golf_pick_place/urdf/2f_85.ros2_control.xacro` to use `mimic`.
- Retained the multiplier pattern `[-1, +1, -1, -1, +1]` from the URDF.
- The local Gazebo Classic plugin exports legacy mimic resources with a
  `_mimic` suffix (upstream gazebo_ros2_control issue #173). Restricted
  `joint_state_broadcaster` to six arm joints plus the driven left knuckle so
  MoveIt receives only names present in the URDF. Robot State Publisher derives
  the passive finger transforms from the URDF mimic tags.
- Gazebo reported all five joints as mimicking the driven knuckle with the
  expected multipliers. MoveIt produced zero mimic-name errors.
- Gripper OPEN 0.0 and CLOSE 0.79 both returned `SUCCEEDED` and
  `reached_goal=true`; the final driven joint positions were -0.000055 and
  0.790003 rad respectively.
- Restored the missing local gazebo_ros2_control colcon package hook and added
  `install/gazebo_ros2_control` as a symlink to the existing local dependency.
  `/opt/ros/humble` was not changed.
- Final build: 2 packages succeeded. Tests: 5 passed, 0 failed.

## Stage 4 source implementation: snapshot and PlanningScene (2026-11-30)

- Confirmed MoveIt's chain ends at `tool0` and the Robotiq base has identity
  rotation there. Vision +X closing and +Z approach axes match tool0.
- Added ROS-independent quaternion/pose composition, grasp-to-TCP orientation,
  local-Z 180-degree symmetry, immutable snapshots, and unit tests.
- Gazebo now replaces the object only for an accepted candidate snapshot.
  Camera XYZ is ignored; fixed YAML XY and rotated contact Z are retained.
- Added independent `/apply_planning_scene` registration for the table and the
  same Duplo or compound-hammer pose and dimensions.
- Object and grasp orientations are separately transformed to `base_link`;
  invalid quaternions reject the request.
- Reused installed `grasp_interfaces` from `grasp_ws`; `ROS_DOMAIN_ID=44`
  remains enforced by `setup_sim.bash`.
- No trajectory execution, physical command, Gazebo run, colcon build, or
  colcon test was performed during this source-edit stage.

### Stage 4 build verification

- `colcon build --packages-select ur5_grasp --symlink-install` succeeded on
  2026-11-30: 1 package finished in 0.95 seconds.
- The warning about `local_deps/opt/ros/humble` lacking a prefix-level
  `local_setup.*` file was non-fatal. The desktop restore installs
  `ros-humble-gazebo-ros2-control` through apt instead of copying this local
  binary fallback.

## GitHub migration (2026-11-30)

- Prepared `kr28284-max/ur5_sim_ws` as a reproducible workspace repository.
- Pinned the upstream simulation as a submodule at
  `4455566b3ec6a4b1983aef8d0553eef3ea9d9fcd`.
- Exported the three upstream modifications as
  `patches/ur5e_robotiq85_sim_fixes.patch`.
- Added portable environment, dependency bootstrap, version reference, and
  desktop restore documentation.
- Excluded generated `build/install/log` trees and machine-local binaries.

## Stage 5 source implementation: UR5 planning backend (2026-11-30)

- Added a planning-only UR5 executor consuming immutable
  `/grasp/ur5/candidate` requests.
- Preserved the measured object-to-grasp translation while remapping the
  object to the fixed Gazebo position.
- Added MoveIt planning for both local-Z 180-degree TCP symmetry candidates
  and deterministic joint-path-cost selection.
- Added `/grasp/ur5/result` and `/grasp/ur5/selected_pregrasp_pose` outputs;
  no trajectory is executed at this stage.
- Extended `GraspCandidate` with `object_class` and changed the router to pair
  object/grasp poses by identical timestamp.
- Added router `fallback_backend` selection (`rb3_dummy` by default, `ur5`
  for integration) without duplicate dummy execution.
- Corrected table height semantics: `base_link` is at world Z=0.805 m, so a
  world-Z=0.760 m tabletop is represented as base-link Z=-0.045 m.
- ROS-independent UR5 helper tests pass 14/14. Interface-dependent build and
  router tests require regeneration of `grasp_interfaces` after this change.
## 2026-11-30 - UR5 guarded PICK/LIFT executor

- Added the 0.162 m jaw-contact-to-`tool0` TCP offset.
- Both symmetric candidates now require complete collision-checked
  PRE-GRASP, Cartesian PICK, and vertical LIFT plans.
- Added optional exact-trajectory execution, Robotiq OPEN/CLOSE, Gazebo link
  attach, and failure-time detach recovery.
- Execution remains disabled by default pending MoveIt attached-object scene
  synchronization and PLACE/OPEN.

## 2026-11-30 - Complete guarded pick/place sequence

- Added collision-checked TRANSFER and Cartesian PLACE/RETREAT paths.
- Added MoveIt attached collision objects using the Duplo/hammer primitives
  and the measured object-to-tool relative transform.
- Synchronized MoveIt attach/detach state with Gazebo Link Attacher.
- The grasp target is temporarily removed only during approach, restored in
  planning-only mode, and reinserted at the configured place pose after OPEN.
- Added `place.*` and Robotiq `touch_links` configuration. Execution remains
  opt-in until the first planning-only integration result is accepted.

## 2026-11-30 - Physical 6D pose to UR5 simulation bridge

- Preserved fixed Gazebo XYZ while applying the physical object quaternion.
- Preserved the physical object-to-grasp offset and grasp quaternion for the
  UR5 `tool0` target, including its 180-degree parallel-jaw alternative.
- Added an isolated two-domain bridge: `GraspCandidate` physical-to-simulation
  and `GraspExecutionResult` simulation-to-physical.
- Kept physical and simulated TF, joint states, and MoveIt actions isolated.
