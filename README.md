# Arduino and ESP32 experiments

A collection of sketches for rover motors, IMUs, stepper motors and micro-ROS communication.

## Sketches

All older sketches are in [arduino codes](arduino%20codes).

| Sketch | Purpose |
| --- | --- |
| 6wheel, teleop, teleop2 | Drive control |
| arm, bevel_arm | Line follower and arm-related experiments (historical filenames) |
| step, stepdepp, stepper_drive | Stepper motor experiments |
| bno085microros, bnomicroros | IMU data over micro-ROS |
| bnocompass, compass | Heading experiments |
| imucal, motioncal | Sensor calibration |

## Running the sketches

Copy the sketch into its own folder with the same name as the .ino file. Select the ESP32 board and install the libraries used in its includes. Some older sketches use the ESP32 2.x PWM API.

For micro-ROS, match the library version to the ROS 2 distribution and board core. Check pin assignments, power and motor direction before running. See [bench testing notes](docs/bench-testing.md).

## Related projects

- [ESP32 line follower](https://github.com/Pranav-710/esp32-line-follower)
- [Differential drive controller](https://github.com/Pranav-710/differential-drive-controller)
- [NOIR-26](https://github.com/Pranav-710/NOIR-26)
