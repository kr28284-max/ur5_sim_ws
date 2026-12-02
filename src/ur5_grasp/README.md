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

The first integration run should use the default `execution_enabled:=false`.
After a complete planning result is reported, restart with
`execution_enabled:=true` to execute the same guarded pick/place pipeline.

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
- Dedicated table: 1.0 x 0.8 x 0.06 m. Its `base_link` surface height is
  -0.045 m; because the robot base is mounted at world Z=0.805 m, the physical
  tabletop remains at world Z=0.760 m.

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
180 degrees about local Z.

`ur5_executor_node` discards both physical object and grasp XYZ. It creates
the grasp position from the simulation object position plus the rotated
object-local `grasp_offset_xyz_m`: zero for Duplo, and the modeled handle
center for hammer. Physical fallback poses must already use the physical
`base_link` convention; rotations are copied numerically without looking up
physical camera TF in the simulation. The vision pose is the
jaw contact frame, so the node applies `tcp_offset_z_m` to obtain the `tool0`
pose. For both 180-degree symmetric orientations it plans the complete
collision-checked PRE-GRASP, Cartesian PICK, LIFT, TRANSFER, and PLACE path,
then selects the lowest joint-space path cost. During approach the grasp target
is removed from the world collision set; from LIFT through PLACE its real
primitive geometry is attached to `tool0` with only Robotiq links allowed to
touch it.

The default `execution_enabled: false` keeps the node in planning-only safety
mode. When enabled, it executes the verified pick/place trajectories, keeps
Gazebo Link Attacher and MoveIt's attached collision object synchronized,
opens and detaches at the configured place pose, restores the world collision
object there, and retreats vertically. Keep execution disabled for the first
integration run; enable it only after the planning-only result succeeds.

For the lightweight Duplo simulation, attachment occurs at the verified PICK
pose against the stable `wrist_3_link` before commanding a partial gripper
close. Attaching to a moving fingertip over-constrains Gazebo and causes
contact oscillation; the stable wrist attachment prevents that while the
fingers close visually around the block.

## Live vision quaternion bridge

`vision_candidate_node` pairs `/grasp/object_pose` and
`/grasp/target_grasp_pose` only when their timestamps are identical. It caches
the latest pair and publishes it to the UR5 only after a true message on
`/grasp/ur5/vision_trigger`. Object and grasp quaternions stay independent:
the former rotates the Gazebo/MoveIt object and the latter drives the UR5 TCP
candidate. The bridge deliberately ignores camera XYZ for simulation
placement; the executor keeps using configured Gazebo XY/contact Z.

Vision computes base-frame rotations on the physical system using the
OpenMANIPULATOR eye-in-hand camera TF. The simulation does not publish a
camera mount TF. Physical XYZ never contributes to the simulated grasp point.

For the complete physical fallback workflow, `domain_bridge_node` forwards
`/grasp/ur5/candidate` and `/grasp/ur5/reset` from the physical domain to
simulation domain 44. It returns `/grasp/ur5/result` and
`/grasp/ur5/reset_done` in the opposite direction. Set
`GRASP_PHYSICAL_DOMAIN_ID` if the physical system does not use domain 4. The
physical Router remains responsible for the OpenMANIPULATOR-X feasibility
decision; no camera stream, TF, joint state, or MoveIt action crosses domains.

For camera-only testing, `offline_router.launch.py` runs the original router
against the raw paired vision topics and an explicit `offline_omx_node`
fixture. The fixture acknowledges preparation and returns NO for every
request; it does not run 4DOF IK. Run this launch only on the camera domain
without the physical controller. The normal domain bridge then exercises
the same fallback candidate path into the isolated UR5 simulation. Camera
poses still require a known table/base-to-camera transform in the camera
domain, independent of the UR5 TF tree.

## Continuous pick reset

Before every keyboard `1` sequence, the physical Router enters `RESETTING`
and waits for `/grasp/ur5/reset_done`. The simulation executor serializes this
with candidate execution, detaches a held Gazebo/MoveIt object when needed,
opens the gripper, plans and executes the configured six-joint HOME target,
and asks `object_spawn_node` to delete the old model. Recognition starts only
after all reset stages succeed.

For a routed candidate, `object_spawn_node` publishes the candidate's exact
header on `/grasp/ur5/object_ready` only after Gazebo acknowledges the new
model spawn. The executor waits for that matching header before planning, so
replacement of the previous object cannot race the next grasp.
