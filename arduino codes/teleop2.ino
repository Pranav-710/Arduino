#include <micro_ros_arduino.h>
#include <stdio.h>
#include <rcl/rcl.h>
#include <rcl/error_handling.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <geometry_msgs/msg/twist.h>

// Motor Control Pins
#define MOTOR1_PWM_PIN 21
#define MOTOR1_DIR_PIN 19
#define MOTOR2_PWM_PIN 32
#define MOTOR2_DIR_PIN 33 
#define MOTOR3_PWM_PIN 22
#define MOTOR3_DIR_PIN 23
#define MOTOR4_PWM_PIN 13
#define MOTOR4_DIR_PIN 12
#define MOTOR5_PWM_PIN 25
#define MOTOR5_DIR_PIN 26

// ROS 2 variables
rcl_subscription_t twist_subscription;
rclc_executor_t executor;
rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;

// Geometry Twist Message
geometry_msgs__msg__Twist twist_msg;

// Helper Macros
#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){}}

// Map a value from one range to another
int mapValue(float x, float in_min, float in_max, int out_min, int out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// Control motor speed and direction
void motorControl(int pwm_pin, int dir_pin, int speed) {
  if (speed >= 0) {
    digitalWrite(dir_pin, HIGH);   // Set direction to forward
    analogWrite(pwm_pin, speed);   // Set the PWM value (speed)
    Serial.print("Motor PWM: ");
    Serial.print("Pin: ");
    Serial.print(pwm_pin);
    Serial.print(" | Direction: Forward | Speed: ");
    Serial.println(speed);         // Print the speed value
  } else {
    digitalWrite(dir_pin, LOW);    // Set direction to reverse
    analogWrite(pwm_pin, -speed);  // Set the PWM value (speed)
    Serial.print("Motor PWM: ");
    Serial.print("Pin: ");
    Serial.print(pwm_pin);
    Serial.print(" | Direction: Reverse | Speed: ");
    Serial.println(-speed);        // Print the speed value (absolute value)
  }
}

void error_loop() {
  while (1) {
    delay(100);
  }
}

// Callback for the Twist subscription
void twist_callback(const void *msg_in) {
  const geometry_msgs__msg__Twist *msg = (const geometry_msgs__msg__Twist *)msg_in;

  // Map Axes 1 (linear.x) and Axes 2 (linear.y) to PWM values
  int speed_axes1 = mapValue(msg->linear.x, -1.0, 1.0, -255, 255);
  int speed_axes2 = mapValue(msg->linear.y, -1.0, 1.0, -255, 255);

  // Control motors based on button states
  if (msg->angular.z > 0.5) { // "X" button
    motorControl(MOTOR1_PWM_PIN, MOTOR1_DIR_PIN, speed_axes1);
    Serial.println("Controlling Motor 1 (X button)");
  } else {
    analogWrite(MOTOR1_PWM_PIN, 0); // Stop Motor 1 if "X" is not pressed
  }

  if (msg->angular.x > 0.5) { // "Y" button
    motorControl(MOTOR2_PWM_PIN, MOTOR2_DIR_PIN, speed_axes1);
    Serial.println("Controlling Motor 2 (Y button)");
  } else {
    analogWrite(MOTOR2_PWM_PIN, 0); // Stop Motor 2 if "Y" is not pressed
  }

  if (msg->linear.z > 0.5) { // "A" button
    motorControl(MOTOR3_PWM_PIN, MOTOR3_DIR_PIN, speed_axes1);
    Serial.println("Controlling Motor 3 (A button)");
  } else {
    analogWrite(MOTOR3_PWM_PIN, 0); // Stop Motor 3 if "A" is not pressed
  }

  if (msg->angular.y > 0.5) { // "B" button
    motorControl(MOTOR4_PWM_PIN, MOTOR4_DIR_PIN, speed_axes1);
    Serial.println("Controlling Motor 4 (B button)");
  } else {
    analogWrite(MOTOR4_PWM_PIN, 0); // Stop Motor 4 if "B" is not pressed
  }

  // Control the 5th motor based on Axes 2 (linear.y)
  motorControl(MOTOR5_PWM_PIN, MOTOR5_DIR_PIN, speed_axes2);
  Serial.print("Controlling Motor 5 with Axes 2: ");
  Serial.println(speed_axes2);
}

void setup() {
  // Initialize serial for debugging
  Serial.begin(115200);

  // Set up Micro-ROS
  set_microros_transports();

  // Initialize motor pins
  pinMode(MOTOR1_PWM_PIN, OUTPUT);
  pinMode(MOTOR1_DIR_PIN, OUTPUT);

  pinMode(MOTOR2_PWM_PIN, OUTPUT);
  pinMode(MOTOR2_DIR_PIN, OUTPUT);

  pinMode(MOTOR3_PWM_PIN, OUTPUT);
  pinMode(MOTOR3_DIR_PIN, OUTPUT);

  pinMode(MOTOR4_PWM_PIN, OUTPUT);
  pinMode(MOTOR4_DIR_PIN, OUTPUT);

  pinMode(MOTOR5_PWM_PIN, OUTPUT);
  pinMode(MOTOR5_DIR_PIN, OUTPUT);

  delay(2000);

  // Initialize ROS 2
  allocator = rcl_get_default_allocator();

  // Create init options
  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));

  // Create node
  RCCHECK(rclc_node_init_default(&node, "motor_control_node", "", &support));

  // Create subscriber for geometry_msgs/Twist
  RCCHECK(rclc_subscription_init_default(
      &twist_subscription,
      &node,
      ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Twist),
      "cmd_vel"));

  // Create executor
  RCCHECK(rclc_executor_init(&executor, &support.context, 1, &allocator));
  RCCHECK(rclc_executor_add_subscription(&executor, &twist_subscription, &twist_msg, twist_callback, ON_NEW_DATA));
}

void loop() {
  // Spin the executor
  RCSOFTCHECK(rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100)));
  delay(10);
}