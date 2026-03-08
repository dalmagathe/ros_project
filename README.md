# 🤖 ros_project

<p align="center">
  <img src="https://img.shields.io/badge/ROS%202-Humble-blue?style=for-the-badge&logo=ros" alt="ROS 2">
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B" alt="C++">
</p>


## 📝 Overview
A clean ROS 2 simulation where a robot navigates to user-defined waypoints. This package contains three simple nodes that demonstrate **publishing/subscribing**, **QoS (Quality of Service)**, **Custom Messages/Services**, and **Parameters**.


## 📊 Ros Graph
System architecture visualisation :

<p align="center">
  <img src="image/rosgraph.png" alt="Ros Graph Architecture" width="800">
</p>


## 📦 Contents

### ⚙️ Nodes
* **`waypoint_publisher`** : Publishes waypoints / user request.
* **`patrol_controller`** : Consumes waypoints and robot position, publishes targets and patrol status.
* **`motion_node`** : Simulates robot motion by following target points and publishing robot position.

### 📩 Custom Interface Definitions and Services
<details>
<summary><b>Patrol Status</b></summary>

**`msg/PatrolStatus.msg`**
Use for dashboard
```python
bool moving
float32 x
float32 y
string current_target
```
</details>

<details>
<summary><b>Toggle Pause service</b></summary>

**`srv/TogglePause.srv`**
Pause or resume the controller
```python
bool pause
---
bool success
string message
```
</details>

<details>
<summary><b>Toggle Reset Position service</b></summary>

**`srv/ToggleResetPosition.srv`**
Reset the simulated robot position in motion_node
```python
bool reset
---
bool success
string message
```
</details>

### 🛰️ Topics

| Topic | Message Type | Publisher | Subscriber | Description |
| :--- | :--- | :--- | :--- | :--- |
| `/waypoints` | `geometry_msgs/Point` | `waypoint_publisher` | `patrol_controller` | User-defined waypoints (Transient Local QoS) |
| `/target_point` | `geometry_msgs/Point` | `patrol_controller` | `motion_node` | The current active goal for the robot |
| `/robot_position`| `geometry_msgs/Point` | `motion_node` | `patrol_controller` | Real-time simulated robot coordinates |
| `/patrol_status` | `ros_project/msg/PatrolStatus` | `patrol_controller` | Dashboard / External | Status updates for monitoring |


---

### 🛠️ Parameters

Configuration values are managed via `config/params.yaml`.

#### `motion_node`
* **`speed`** (`double`) — *Default: `0.5`*
    * Multiplier for the motion simulation speed.

#### `patrol_controller`
* **`tolerance`** (`double`) — *Default: `0.2`*
    * The distance threshold (in meters) to consider a waypoint reached.

#### `waypoint_publisher`
* **`command_x`** (`double`)
    * The X coordinate to be dispatched as a new waypoint.
* **`command_y`** (`double`)
    * The Y coordinate to be dispatched as a new waypoint.

## Notes and tips

- `waypoint_publisher` uses a transient_local QoS for `/waypoints` so late-joining subscribers will receive the last published waypoint.
- The package is intentionally small and educational.
