# ros_project

Simple ROS 2 project that simulates a robot going to a point position requested by the user.

This package contains three simple nodes that demonstrate publishing/subscribing, parameters, qos, custom messages and services.

A future rqt plugin dashboard is currently under development.

## Ros Graph

![Ros graph](image/rosgraph.png)
 
## Contents

- Nodes
  - `waypoint_publisher` — publishes waypoints / user request (geometry_msgs/Point)
  - `patrol_controller` — consumes waypoints and robot position, publishes targets and patrol status to a future dasbboard.
  - `motion_node` — simulates robot motion by following target points and publishing robot position
- Messages
  - `msg/PatrolStatus.msg` — moving (bool), x (float32), y (float32), current_target (string) - use for future dashboard.
- Services
  - `srv/TogglePause.srv` — request: bool pause; response: bool success, string message
  - `srv/ToggleResetPosition.srv` — request: bool reset; response: bool success, string message

## Topics

- `/waypoints` (geometry_msgs/Point) — published by `waypoint_publisher` (transient_local QoS)
- `/target_point` (geometry_msgs/Point) — published by `patrol_controller`, subscribed by `motion_node`
- `/robot_position` (geometry_msgs/Point) — published by `motion_node`, subscribed by `patrol_controller`
- `/patrol_status` (`ros_project/msg/PatrolStatus`) — published by `patrol_controller` (status for monitoring)


## Services

- `/toggle_pause` (ros_project/srv/TogglePause) — pause or resume the controller
- `/reset_pos` (ros_project/srv/ToggleResetPosition) — reset the simulated robot position in `motion_node`

## Parameters

Default parameters (see `config/params.yaml`):

- `motion_node`:
  - `speed` (double) — default 0.5 — motion simulation speed multiplier
- `patrol_controller`:
  - `tolerance` (double) — default 0.2 — distance threshold to consider a waypoint reached
- `waypoint_publisher`:
  - `command_x` (double) — X coordinate to publish as waypoint
  - `command_y` (double) — Y coordinate to publish as waypoint


## Message & Service definitions

- `msg/PatrolStatus.msg`:

```
bool moving
float32 x
float32 y
string current_target
```

- `srv/TogglePause.srv`:

```
bool pause
---
bool success
string message
```

- `srv/ToggleResetPosition.srv`:

```
bool reset
---
bool success
string message
```

## Notes and tips

- `waypoint_publisher` uses a transient_local QoS for `/waypoints` so late-joining subscribers will receive the last published waypoint.
- The package is intentionally small and educational.
