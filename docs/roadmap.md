# Roadmap

This file is the source of truth for the plan: what is being built and why. See [progress.md](progress.md) for where the work stands.

## Goal

A robot takes an order (item and table), fetches the item and hands it over. The same mission runs on different robots by changing one argument:

```bash
ros2 launch serving_bringup demo.launch.py robot:=simple_mobile_manipulator mission:=cafe
```

Changing `robot:=` must not require any change to the core C++ packages.

A robot can be plugged in if it already has a URDF, `ros2_control` controllers, a MoveIt config and a camera. Adding it then means writing a small profile package.

This is a ROS 2 redesign of an earlier ROS 1 university project with a TIAGo robot in a simulated cafe.

## Decisions

| Topic | Choice | Reason |
|---|---|---|
| ROS 2 release | Jazzy, Ubuntu 24.04 | LTS until May 2029, and the planned second robot is released for it |
| Language | C++ for nodes, Python for launch files and node tests | |
| First robot | Our own simple mobile base and arm | Full control and easy to understand |
| Second robot | `turtlebot3_manipulation` | Proves that robots can be swapped |
| Long-running skills | Actions, never services | Feedback, cancel and a clear result |
| Mission logic | BehaviorTree.CPP v4 | Retries, timeouts and recovery |
| Containers | `sim` and `robot`, not one per node | Shared memory between nodes, simpler operation |
| Development setup | One Docker image for all milestones, on Linux or on Windows with WSL 2 | Same environment on every machine |

## Architecture

```mermaid
flowchart TD
    Client["Order: item and table"] --> Mission["serving_mission: behavior tree"]
    Mission --> Nav["Nav2: NavigateToPose"]
    Mission --> Align["AlignToTarget"]
    Mission --> Detect["DetectObject"]
    Mission --> Pick["PickObject"]
    Mission --> Handover["HandOver"]
    Profile["Robot profile: YAML, URDF, Nav2 and MoveIt config"] --> Nav
    Profile --> Align
    Profile --> Detect
    Profile --> Pick
    Profile --> Handover
```

The mission only knows skills. Joint names, frames, topics and controllers live in the robot profile.

## Packages

```text
src/
├── serving_interfaces/     # actions and messages only
├── serving_mission/        # order action server, behavior tree, mission YAML
├── serving_navigation/     # AlignToTarget
├── serving_perception/     # DetectObject, using apriltag_ros
├── serving_manipulation/   # PickObject and HandOver, using MoveIt Task Constructor
├── serving_simulation/     # Gazebo world, models, bridge
├── serving_bringup/        # launch files, profile loading, system tests
└── robots/
    ├── simple_mobile_manipulator/
    └── turtlebot3_manipulation_profile/
```

Each C++ package keeps its logic in classes without ROS dependencies, so it can be tested without starting a node.

Example `robot.yaml`:

```yaml
frames: {base: base_footprint, camera: camera_optical_frame, tool: tool_link}
topics: {cmd_vel: /cmd_vel, image: /camera/image_raw, camera_info: /camera/camera_info}
manipulation: {arm_group: arm, gripper_group: gripper, max_reach_m: 0.8}
named_poses: {stow: stow, observe: observe, carry: carry}
```

## Milestones

### 1. Mission without a robot

Topics: actions, executors, callback groups, cancellation, behavior trees, gtest, CI.

- [x] `serving_interfaces` with typed error codes
- [x] Mock skill servers that can succeed, fail or hang
- [ ] [Exercise 1](exercises/01_mission_server.md): mission action server that accepts or rejects a goal, runs without blocking the executor and handles cancel
- [ ] Exercise: behavior tree nodes that call the skills
- [ ] CI that builds and tests every pull request
- [ ] Debugging lab: a cancel that never arrives

**Done when:** tests cover success, unknown order, skill failure, timeout and cancel, all without Gazebo.

### 2. Robot profile and simulation

Topics: URDF, TF, `ros2_control`, launch files, validated parameters.

- [ ] Differential-drive base, 6-joint arm, gripper, lidar and camera, built from basic shapes
- [ ] Gazebo cafe world, with camera simulation speed checked early
- [ ] GPU graphics in the container on Windows, if CPU rendering is too slow
- [ ] Profile loading and validation, checked against `turtlebot3_manipulation` as well
- [ ] Debugging lab: a controller that does not activate, and a broken TF tree

**Done when:** base and arm move through `ros2_control`, and a bad profile fails at startup with a clear message.

### 3. Navigation

Topics: Nav2, costmaps, QoS, lifecycle nodes, control logic.

- [ ] Nav2 and a saved cafe map
- [ ] Exercise: `AlignToTarget` controller with angle wrapping, reverse driving and a timeout
- [ ] Debugging lab: a subscriber that receives nothing

**Done when:** the robot reaches every station, and an unreachable goal reports failure.

### 4. Perception and manipulation

Topics: pose filtering, MoveIt 2, MoveIt Task Constructor.

- [ ] Marker detection with stale-data checks
- [ ] Exercise: pose filtering
- [ ] Exercise: pick stages, grasp check and handover
- [ ] Debugging lab: a marker pose that is wrong only while moving

**Done when:** both items can be picked, and a missed grasp is detected.

### 5. Full mission

Topics: recovery, fault injection, diagnostics, sanitizers, tracing.

- [ ] Real skills replace the mocks
- [ ] Recovery and diagnostics
- [ ] Debugging lab: an order that fails only sometimes

**Done when:** an order completes in simulation, and each injected fault ends in recovery or a clear error.

### 6. Second robot and release

Topics: configurable design, Docker, versioning, deployment, rollback.

- [ ] `turtlebot3_manipulation` profile without core C++ changes
- [ ] Small runtime image, release workflow and rollback exercise
- [ ] Nightly simulation test
- [ ] "Add your robot" guide and demo recording
- [ ] Debugging lab: works locally but not in the container

**Done when:** the second robot completes the mission with no core C++ changes.

## How the work is done

For each exercise, the structure, interfaces, configuration and failing tests are prepared first. The core C++ logic is then written by hand until the tests pass, and reviewed.

## Debugging labs

Each lab plants a realistic bug on a practice branch and describes only the symptom.

1. Reproduce it.
2. Find the failing layer: process, graph, data, timing or logic.
3. Test one guess at a time.
4. Fix it and add a regression test.
5. Record symptom, cause and fix in `docs/debugging.md`.

## Known risks

- Grasping in Gazebo can slip. If tuning friction is not enough, use a simulation-only attachment and document it.
- Camera simulation can be slow without a strong GPU.
- The TurtleBot3 arm is small, so table height and object size must be configurable.
