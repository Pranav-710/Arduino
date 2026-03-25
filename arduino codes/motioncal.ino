/*
 * LIS2MDL Magnetometer Calibration for MotionCal
 * Compatible with Adafruit LIS2MDL Library
 */

#include <Wire.h>
#include <Adafruit_LIS2MDL.h>
#include <Adafruit_Sensor.h>

Adafruit_LIS2MDL mag = Adafruit_LIS2MDL();

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  
  Serial.println("LIS2MDL Magnetometer Calibration");
  Serial.println("=================================");
  
  // Initialize I2C
  Wire.begin();
  
  // Try to initialize magnetometer
  if (!mag.begin()) {
    Serial.println("ERROR: Failed to find LIS2MDL chip!");
    Serial.println("Check wiring:");
    Serial.println("  VCC -> 3.3V");
    Serial.println("  GND -> GND");
    Serial.println("  SDA -> SDA (A4 on Uno)");
    Serial.println("  SCL -> SCL (A5 on Uno)");
    Serial.println();
    Serial.println("Trying I2C scan...");
    
    // Scan I2C bus
    byte error, address;
    int nDevices = 0;
    
    Serial.println("Scanning I2C bus...");
    for(address = 1; address < 127; address++) {
      Wire.beginTransmission(address);
      error = Wire.endTransmission();
      
      if (error == 0) {
        Serial.print("I2C device found at 0x");
        if (address < 16) Serial.print("0");
        Serial.println(address, HEX);
        nDevices++;
      }
    }
    
    if (nDevices == 0) {
      Serial.println("No I2C devices found!");
    }
    
    while (1) {
      delay(1000);
    }
  }
  
  Serial.println("SUCCESS: LIS2MDL initialized!");
  
  // Configure data rate - Use LIS2MDL_RATE_100_HZ
  mag.setDataRate(LIS2MDL_RATE_100_HZ);
  
  // Optional: Print sensor info
  sensor_t sensor;
  mag.getSensor(&sensor);
  Serial.println("------------------------------------");
  Serial.print("Sensor:       "); Serial.println(sensor.name);
  Serial.print("Driver Ver:   "); Serial.println(sensor.version);
  Serial.print("Max Value:    "); Serial.print(sensor.max_value); Serial.println(" uT");
  Serial.print("Min Value:    "); Serial.print(sensor.min_value); Serial.println(" uT");
  Serial.print("Resolution:   "); Serial.print(sensor.resolution); Serial.println(" uT");
  Serial.println("------------------------------------");
  
  delay(2000);
  
  Serial.println();
  Serial.println("=== CALIBRATION INSTRUCTIONS ===");
  Serial.println("1. Open MotionCal application");
  Serial.println("2. Select this serial port (baud: 115200)");
  Serial.println("3. Slowly rotate sensor in figure-8 patterns");
  Serial.println("4. Rotate 360° on all axes");
  Serial.println("5. Continue until all spheres turn green");
  Serial.println("================================");
  Serial.println();
  Serial.println("Starting data output in MotionCal format...");
  Serial.println();
  
  delay(1000);
}

void loop() {
  // Read magnetometer data
  sensors_event_t event;
  mag.getEvent(&event);
  
  // Output in MotionCal format: Raw:x,y,z
  Serial.print("Raw:");
  Serial.print(event.magnetic.x, 4);  // 4 decimal places
  Serial.print(",");
  Serial.print(event.magnetic.y, 4);
  Serial.print(",");
  Serial.print(event.magnetic.z, 4);
  Serial.println();
  
  // Optional: Show human-readable output every second
  static unsigned long lastDebug = 0;
  if (millis() - lastDebug > 1000) {
    lastDebug = millis();
    Serial.print("[Debug] X: ");
    Serial.print(event.magnetic.x, 2);
    Serial.print(" uT  Y: ");
    Serial.print(event.magnetic.y, 2);
    Serial.print(" uT  Z: ");
    Serial.print(event.magnetic.z, 2);
    Serial.println(" uT");
  }
  
  // 100Hz update rate
  delay(10);
}