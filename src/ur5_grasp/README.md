# ur5_grasp

Stage 3 simulation assets for the UR5e + Robotiq 2F-85 project. The package
spawns a reachable static table and either a Duplo block or a compound hammer
in Gazebo Classic.

## Run

```bash
source /home/user/ur5_ws/setup_sim.bash
ros2 launch ur5_grasp ur5_grasp.launch.py object_class:=duplo gui:=false
```

Use `object_class:=hammer` for the hammer. If the upstream robot simulation is
already running, add `start_robot:=false`.

The object orientation is configured as an x/y/z/w quaternion in
`config/ur5_grasp.yaml`. The node projects every rotated collision primitive
onto world Z and places the lowest point on `table.surface_z`; this also works
for the hammer's compound head and handle.

## Geometry assumptions

- Duplo: 0.0631 x 0.0310 x 0.0231 m, with local X along the long side.
- Hammer total length: 0.262 m; head width: 0.081 m.
- Hammer values not present in the vision package are YAML parameters with
  initial values: 0.026 m handle diameter, 0.030 m head thickness, 0.040 m
  head height, and 0.45 kg mass.
- Dedicated table: 1.0 x 0.8 x 0.06 m, centered at (0.65, 0.0, 0.73), with
  its top surface at Z=0.76 m.

The models are intentionally simple collision geometry. Link Attacher-based
grasping in later stages will be simulated attachment, not contact/friction
validation.

## Camera snapshot and PlanningScene

`object_spawn_node` and `planning_scene_node` consume
`/grasp/ur5/candidate` (`grasp_interfaces/msg/GraspCandidate`). At receipt they
copy class, object pose, grasp pose, stamp, and frame into an immutable
snapshot; later vision frames cannot modify that request.

Camera object XYZ is intentionally ignored. The object uses fixed YAML XY and
a rotation-dependent contact Z. Its normalized quaternion is transformed to
`base_link` and shared by the Gazebo entity and MoveIt collision object.
Object and grasp rotations are transformed and logged independently.

Gazebo does not automatically synchronize entities into MoveIt. Gazebo is
updated with `delete_entity`/`spawn_entity`; MoveIt is updated independently
through `/apply_planning_scene`. The scene contains the table and either a
Duplo BOX or compound hammer (CYLINDER handle and BOX head).

The MoveIt chain ends at `tool0`, and the URDF mounts the Robotiq base there
with identity rotation. Robotiq local +X is the closing axis and local +Z
points toward the fingertips, matching the vision grasp frame. The base TCP
orientation mapping is identity; its parallel-gripper alternative rotates
180 degrees about local Z. Trajectory execution is not part of this stage.
