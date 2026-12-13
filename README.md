# Embedded Robotics Firmware | Arduino & ESP32

A collection of standalone microcontroller sketches for rover drive, arm actuation, inertial sensors and ROS 2 integration through micro-ROS.

## Sketch catalog

| Category | Examples |
| --- | --- |
| Drive and teleoperation | [6wheel.ino](arduino%20codes/6wheel.ino), [teleop.ino](arduino%20codes/teleop.ino), [teleop2.ino](arduino%20codes/teleop2.ino) |
| Arm experiments | [arm.ino](arduino%20codes/arm.ino), [bevel_arm.ino](arduino%20codes/bevel_arm.ino) |
| Stepper and combined drive | [step.ino](arduino%20codes/step.ino), [stepdepp.ino](arduino%20codes/stepdepp.ino), [stepper_drive.ino](arduino%20codes/stepper_drive.ino) |
| IMU and heading | [bno085microros.ino](arduino%20codes/bno085microros.ino), [bnomicroros.ino](arduino%20codes/bnomicroros.ino), [bnocompass.ino](arduino%20codes/bnocompass.ino), [compass.ino](arduino%20codes/compass.ino) |
| Calibration | [imucal.ino](arduino%20codes/imucal.ino), [motioncal.ino](arduino%20codes/motioncal.ino) |

## Mini-projects

- [Five-sensor line follower](https://github.com/Pranav-710/esp32-line-follower): original analog IR sensor and PWM steering sketch, plus a new sensor-test utility and a compact reference implementation.

## Architecture

```mermaid
flowchart LR
    H[ROS 2 host] --> A[micro-ROS agent]
    A <-->|Transport| E[ESP32]
    E --> D[PWM and direction]
    D --> M[Motor driver and motors]
    S[IMU] --> E
```

This diagram summarizes the concepts across sketches; individual sketches implement different subsets.

## Setup

1. Install Arduino IDE and the appropriate ESP32 board package.
2. Choose one sketch and copy it into its own directory with the same basename (Arduino IDE expects one primary sketch per folder).
3. Install dependencies indicated by its includes, such as micro_ros_arduino or Adafruit BNO08x.
4. Select the correct board, port and compatible ESP32 core version. Older PWM APIs may require adaptation for newer cores.
5. Review GPIO assignments, driver logic, supply voltage, transport and ROS message types.
6. Upload and verify with motors disconnected before conducting an energized test.

The sketches are historical experiments, not interchangeable drop-in firmware. Hardware and build verification must be performed for the selected board and library versions.

See [bench testing guide](docs/bench-testing.md) for a reproducible validation procedure.

## Related ROS 2 work

- [NOIR-26](https://github.com/Pranav-710/NOIR-26)
- [ROS 2 C++ examples](https://github.com/Pranav-710/Project)
