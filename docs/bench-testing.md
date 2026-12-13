# Embedded bench-testing guide

Use an independent power cutoff, current-limited supply where appropriate, and keep the drivetrain clear of people.

- Record board model, Arduino ESP32 core version, micro-ROS release and firmware commit.
- Confirm GPIO assignments against the exact board and motor driver datasheet.
- Verify PWM and direction signals without energizing the motors.
- For micro-ROS sketches, inspect transport configuration and run the matching agent. Check node discovery, topic types and command reception.
- Confirm motor direction with low duty cycle; check safe stop behavior when commands cease or the link fails. Do not proceed to free-driving if a watchdog or independent emergency stop is absent.
- For IMUs, verify axis convention, units, sensor calibration, mounting orientation and magnetic interference.
- Record measurements and failures rather than reporting unverified performance.

Suggested record: sketch | hardware | input | expected output | measured output | pass/fail | notes.
