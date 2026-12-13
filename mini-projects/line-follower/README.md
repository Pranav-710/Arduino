# Five-sensor line follower

ESP32 robot using five analog IR sensors and PWM-controlled DC motors. The original implementation is [arm.ino](../../arduino%20codes/arm.ino), preserved under its historical filename.

## Files

- [Original implementation](../../arduino%20codes/arm.ino): nested sensor-state decisions, steering and intersection handling.
- [Sensor test](sensor_test/sensor_test.ino): newly prepared bench utility for reading all five sensors.
- [Line follower](line_follower/line_follower.ino): newly prepared compact rule-based variant, based on the original pinout and steering method. Not the historical competition code or a hardware-tested replacement.

## Wiring from original sketch

| Signal | ESP32 GPIO |
| --- | --- |
| Far left / left / center / right / far right | 34 / 36 / 35 / 39 / 32 |
| Left PWM / direction inputs | 23 / 21 / 22 |
| Right PWM / direction inputs | 33 / 26 / 27 |

The original threshold is 2000 ADC counts, with higher readings treated as black. Confirm actual sensor polarity and safe analog voltage (ESP32 inputs are not 5 V tolerant). Both control variants use the older Arduino ESP32 2.x LEDC API. Confirm board/core compatibility.

## Control logic

Read the sensor array from left to right. Convert each reading to black (1) or white (0) using the threshold. Centered line means forward motion; a line on the left means slow the left motor or turn left; a line on the right means the opposite. PWM controls duty cycle and direction pins set polarity.

The compact version deliberately stops on unrecognized states, a lost line, or an intersection. It uses lower starting PWM values and a shorter loop delay than the original; these are uncalibrated. It does not implement PID, maze solving or a global path planner.

## Bench procedure

1. Run the sensor test without motor power. Record white and black readings and set the threshold.
2. Verify left/right ordering, motor direction and driver wiring with wheels off the ground and an independent power cutoff.
3. Start at low PWM and test straight segments, gentle curves and line loss.
4. Tune speeds and threshold on the actual surface. Record results before describing performance.

## Interview notes

Explain IR reflectance, threshold calibration, PWM, differential steering, why the rule table works, and what happens when the line is lost. A proportional or PID controller is a possible improvement, not a claim about this original implementation.
