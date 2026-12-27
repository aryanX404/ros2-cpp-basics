# ROS 2 C++ Basics

Basic ROS 2 C++ nodes: publishers, subscribers, timers, and a cooling controller that does both. I built this as my first package while learning ROS 2.

## Highlight: engine cooling system

`engine_temperature_publisher` publishes the engine temperature to the `engine_temp` topic. `cooling_controller` subscribes to that topic, decides what the fan should do, and publishes the command to the `cooling_fan` topic.

engine_temperature_publisher → `engine_temp` → cooling_controller → `cooling_fan`

## Nodes

| Node | What it does |
|---|---|
| `engine_temperature_publisher` | Publishes the engine temperature to `engine_temp` |
| `engine_temperature_subscriber` | Subscribes to `engine_temp` |
| `cooling_controller` | Reads `engine_temp` and publishes a fan command to `cooling_fan` |
| `speed_monitor_node` | Prints a continuously changing speed |
| `heartbeat_node` | Prints a regular heartbeat with an "alive" status |
| `timer_node` | Prints a count every second |
| `hello_node` | Prints one hello message |
| `new_greet_node` | Prints one greeting message |
| `launch_countdown_node` | Counts down from 10, then prints Liftoff|
| `first_publisher` | Publishes Hello to `chatter`|
| `first_subscriber` | Subscribes to `chatter` |

## Build and run

Tested on Ubuntu 22.04 with ROS 2 Humble.

```bash
cd ~/ros2_ws
colcon build --packages-select my_first_pkg
source install/setup.bash
ros2 run my_first_pkg engine_temperature_publisher
```

In a second terminal:

```bash
source ~/ros2_ws/install/setup.bash
ros2 run my_first_pkg cooling_controller
```

## What I learned

- How to write ROS2 Nodes: Publishers, Subscriptions and Controllers
- How these nodes work.