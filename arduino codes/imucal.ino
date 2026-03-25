/***************************************************************************
  This is an example for the Adafruit SensorLab library
  It will look for a supported magnetometer and output
  PJRC Motion Sensor Calibration Tool-compatible serial data

  PJRC & Adafruit invest time and resources providing this open source code,
  please support PJRC and open-source hardware by purchasing products
  from PJRC!

  Written by PJRC, adapted by Limor Fried for Adafruit Industries.
  Modified for LIS2MDL compatibility.
 ***************************************************************************/

#include <Wire.h>
#include <Adafruit_SensorLab.h>
#include <Adafruit_Sensor_Calibration.h>
#include <Adafruit_LIS2MDL.h>

Adafruit_SensorLab lab;

// Uncomment one of these based on your board:
#if defined(ADAFRUIT_SENSOR_CALIBRATION_USE_EEPROM)
  Adafruit_Sensor_Calibration_EEPROM cal;
#elif defined(ADAFRUIT_SENSOR_CALIBRATION_USE_SDFAT)
  Adafruit_Sensor_Calibration_SDFat cal;
#else
  // For most boards, use EEPROM
  Adafruit_Sensor_Calibration_EEPROM cal;
#endif

Adafruit_LIS2MDL lis2mdl = Adafruit_LIS2MDL();

Adafruit_Sensor *mag = NULL, *gyro = NULL, *accel = NULL;
sensors_event_t mag_event, gyro_event, accel_event;

int loopcount = 0;
bool mag_found = false;
bool gyro_found = false;
bool accel_found = false;

void scanI2C() {
  Serial.println("Scanning I2C bus...");
  byte error, address;
  int nDevices = 0;
  
  for(address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
    
    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println("  !");
      
      nDevices++;
      
      // Common sensor addresses
      if (address == 0x1E) Serial.println("  --> LIS2MDL/LIS3MDL magnetometer?");
      if (address == 0x6A || address == 0x6B) Serial.println("  --> LSM6DS accelerometer/gyro?");
      if (address == 0x68) Serial.println("  --> MPU6050?");
    }
  }
  
  if (nDevices == 0) {
    Serial.println("No I2C devices found");
  } else {
    Serial.println("I2C scan complete");
  }
}

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);  // Wait for serial console to open
  
  Serial.println(F("\n\nSensor Lab - IMU Calibration for LIS2MDL"));
  Serial.println(F("==========================================="));
  
  // Initialize I2C bus
  Wire.begin();
  Wire.setClock(400000);  // I2C fast mode
  
  // Scan I2C bus first
  scanI2C();
  delay(100);
  
  Serial.println(F("\nInitializing SensorLab..."));
  lab.begin();
  
  // Initialize calibration system
  Serial.println("Calibration filesystem test");
  if (!cal.begin()) {
    Serial.println("Failed to initialize calibration helper");
    while (1) delay(10);
  }
  if (!cal.loadCalibration()) {
    Serial.println("No calibration loaded/found... will start with defaults");
  } else {
    Serial.println("Loaded existing calibration");
    cal.printSavedCalibration();
  }
  
  // Try to find magnetometer (LIS2MDL)
  Serial.println("\nLooking for magnetometer...");
  
  // Try direct LIS2MDL initialization
  if (!lis2mdl.begin()) {
    Serial.println(F("Failed to find LIS2MDL chip using direct init!"));
    // Try via SensorLab
    mag = lab.getMagnetometer();
    if (!mag) {
      Serial.println(F("Could not find any magnetometer via SensorLab either!"));
    } else {
      mag_found = true;
      Serial.println(F("Found magnetometer via SensorLab"));
      mag->printSensorDetails();
    }
  } else {
    // Direct LIS2MDL init succeeded
    // Note: These functions might not exist in older library versions
    // Try-catch or check for existence would be good here
    
    // Set data rate if function exists - different library versions have different APIs
    // Older versions might use setDataRate(), newer ones might have different functions
    
    mag = &lis2mdl;
    mag_found = true;
    Serial.println(F("LIS2MDL initialized successfully!"));
    
    // Try to configure the sensor (optional, will work without these)
    // Some library versions might support these:
    // lis2mdl.setDataRate(LIS2MDL_DATARATE_50_HZ);
    // lis2mdl.setPerformanceMode(LIS2MDL_ULTRAHIGHMODE);
    // lis2mdl.setOperationMode(LIS2MDL_CONTINUOUSMODE);
    
    // Print sensor details
    sensor_t sensor;
    mag->getSensor(&sensor);
    Serial.print("Sensor: ");
    Serial.println(sensor.name);
    Serial.print("Driver Ver: ");
    Serial.println(sensor.version);
    Serial.print("Unique ID: ");
    Serial.println(sensor.sensor_id);
    Serial.print("Min Delay: ");
    Serial.println(sensor.min_delay);
    Serial.print("Max Value: ");
    Serial.print(sensor.max_value); Serial.println(" uT");
    Serial.print("Min Value: ");
    Serial.print(sensor.min_value); Serial.println(" uT");
    Serial.print("Resolution: ");
    Serial.print(sensor.resolution); Serial.println(" uT");
  }
  
  // Try to find gyroscope
  Serial.println("\nLooking for gyroscope...");
  gyro = lab.getGyroscope();
  if (!gyro) {
    Serial.println(F("Could not find a gyroscope, skipping!"));
  } else {
    gyro_found = true;
    Serial.println(F("Found gyroscope"));
    gyro->printSensorDetails();
  }
  
  // Try to find accelerometer
  Serial.println("\nLooking for accelerometer...");
  accel = lab.getAccelerometer();
  if (!accel) {
    Serial.println(F("Could not find an accelerometer, skipping!"));
  } else {
    accel_found = true;
    Serial.println(F("Found accelerometer"));
    accel->printSensorDetails();
  }
  
  Serial.println(F("\n\nSetup complete! Starting data output..."));
  Serial.println(F("Open MotionCal tool to begin calibration."));
  Serial.println(F("Format: Raw:<accelX>,<accelY>,<accelZ>,<gyroX>,<gyroY>,<gyroZ>,<magX>,<magY>,<magZ>"));
  Serial.println(F("Units: accel in m/s^2, gyro in rad/s, mag in uT\n"));
  
  delay(1000);
}

void loop() {
  // Read magnetometer
  if (mag_found && mag) {
    if (!mag->getEvent(&mag_event)) {
      Serial.println("Failed to read magnetometer!");
      delay(100);
      return;
    }
  } else {
    // Dummy magnetometer data if not found
    mag_event.magnetic.x = 0;
    mag_event.magnetic.y = 0;
    mag_event.magnetic.z = 0;
  }
  
  // Read gyroscope
  if (gyro_found && gyro) {
    if (!gyro->getEvent(&gyro_event)) {
      Serial.println("Failed to read gyroscope!");
      delay(100);
      return;
    }
  } else {
    // Dummy gyroscope data if not found
    gyro_event.gyro.x = 0;
    gyro_event.gyro.y = 0;
    gyro_event.gyro.z = 0;
  }
  
  // Read accelerometer
  if (accel_found && accel) {
    if (!accel->getEvent(&accel_event)) {
      Serial.println("Failed to read accelerometer!");
      delay(100);
      return;
    }
  } else {
    // Dummy accelerometer data if not found
    accel_event.acceleration.x = 0;
    accel_event.acceleration.y = 0;
    accel_event.acceleration.z = 9.8;  // Earth's gravity
  }
  
  // Output Raw format for MotionCal
  // MotionCal expects specific scaling:
  // - Accelerometer: 8192 counts = 1g (9.8 m/s^2)
  // - Gyroscope: 16 counts = 1 degree/s
  // - Magnetometer: 10 counts = 1 uT
  
  Serial.print("Raw:");
  Serial.print(int(accel_event.acceleration.x * 8192 / 9.8)); Serial.print(",");
  Serial.print(int(accel_event.acceleration.y * 8192 / 9.8)); Serial.print(",");
  Serial.print(int(accel_event.acceleration.z * 8192 / 9.8)); Serial.print(",");
  Serial.print(int(gyro_event.gyro.x * Adafruit_SensorLab::DEGREES_PER_RADIAN * 16)); Serial.print(",");
  Serial.print(int(gyro_event.gyro.y * Adafruit_SensorLab::DEGREES_PER_RADIAN * 16)); Serial.print(",");
  Serial.print(int(gyro_event.gyro.z * Adafruit_SensorLab::DEGREES_PER_RADIAN * 16)); Serial.print(",");
  Serial.print(int(mag_event.magnetic.x * 10)); Serial.print(",");
  Serial.print(int(mag_event.magnetic.y * 10)); Serial.print(",");
  Serial.print(int(mag_event.magnetic.z * 10)); Serial.println("");
  
  // Also output unified format for debugging
  Serial.print("Uni:");
  Serial.print(accel_event.acceleration.x, 4); Serial.print(",");
  Serial.print(accel_event.acceleration.y, 4); Serial.print(",");
  Serial.print(accel_event.acceleration.z, 4); Serial.print(",");
  Serial.print(gyro_event.gyro.x, 4); Serial.print(",");
  Serial.print(gyro_event.gyro.y, 4); Serial.print(",");
  Serial.print(gyro_event.gyro.z, 4); Serial.print(",");
  Serial.print(mag_event.magnetic.x, 2); Serial.print(",");
  Serial.print(mag_event.magnetic.y, 2); Serial.print(",");
  Serial.print(mag_event.magnetic.z, 2); Serial.println("");
  
  loopcount++;
  
  // Check for incoming calibration data from MotionCal
  receiveCalibration();
  
  // Occasionally print current calibration values
  if (loopcount % 100 == 0) {
    Serial.print("Current Cal1:");
    for (int i = 0; i < 3; i++) {
      Serial.print(cal.accel_zerog[i], 3);
      Serial.print(",");
    }
    for (int i = 0; i < 3; i++) {
      Serial.print(cal.gyro_zerorate[i], 3);
      Serial.print(",");
    }
    for (int i = 0; i < 3; i++) {
      Serial.print(cal.mag_hardiron[i], 3);
      Serial.print(",");
    }
    Serial.println(cal.mag_field, 3);
    
    // Print sensor values for debugging
    Serial.print("Mag (uT): ");
    Serial.print(mag_event.magnetic.x, 1);
    Serial.print(", ");
    Serial.print(mag_event.magnetic.y, 1);
    Serial.print(", ");
    Serial.println(mag_event.magnetic.z, 1);
    
    if (loopcount % 500 == 0) {
      Serial.print("Cal2:");
      for (int i = 0; i < 9; i++) {
        Serial.print(cal.mag_softiron[i], 4);
        if (i < 8) Serial.print(',');
      }
      Serial.println();
    }
  }
  
  delay(20);  // 50 Hz update rate
}

/********************************************************/
/* Calibration Data Receive Handler                     */
/********************************************************/

byte caldata[68];  // Buffer to receive magnetic calibration data
byte calcount = 0;

void receiveCalibration() {
  uint16_t crc;
  byte b, i;

  while (Serial.available()) {
    b = Serial.read();
    
    if (calcount == 0 && b != 117) {
      // First byte must be 117 (0x75)
      return;
    }
    if (calcount == 1 && b != 84) {
      // Second byte must be 84 (0x54)
      calcount = 0;
      return;
    }
    
    // Store this byte
    caldata[calcount++] = b;
    
    if (calcount < 68) {
      // Full calibration message is 68 bytes
      return;
    }
    
    // Verify the CRC16 check
    crc = 0xFFFF;
    for (i = 0; i < 68; i++) {
      crc = crc16_update(crc, caldata[i]);
    }
    
    if (crc == 0) {
      // Data is good, use it
      Serial.println("\n\n*** Received new calibration data! ***");
      
      float offsets[16];
      memcpy(offsets, caldata + 2, 16 * 4);
      
      // Apply the new calibration values
      cal.accel_zerog[0] = offsets[0];
      cal.accel_zerog[1] = offsets[1];
      cal.accel_zerog[2] = offsets[2];
      
      cal.gyro_zerorate[0] = offsets[3];
      cal.gyro_zerorate[1] = offsets[4];
      cal.gyro_zerorate[2] = offsets[5];
      
      cal.mag_hardiron[0] = offsets[6];
      cal.mag_hardiron[1] = offsets[7];
      cal.mag_hardiron[2] = offsets[8];
      
      cal.mag_field = offsets[9];
      
      // Soft iron matrix (3x3 stored as 9 elements)
      cal.mag_softiron[0] = offsets[10];  // 0,0
      cal.mag_softiron[1] = offsets[13];  // 0,1
      cal.mag_softiron[2] = offsets[14];  // 0,2
      cal.mag_softiron[3] = offsets[13];  // 1,0 (symmetric)
      cal.mag_softiron[4] = offsets[11];  // 1,1
      cal.mag_softiron[5] = offsets[15];  // 1,2
      cal.mag_softiron[6] = offsets[14];  // 2,0 (symmetric)
      cal.mag_softiron[7] = offsets[15];  // 2,1 (symmetric)
      cal.mag_softiron[8] = offsets[12];  // 2,2
      
      // Save the calibration
      if (!cal.saveCalibration()) {
        Serial.println("** WARNING ** Couldn't save calibration to storage!");
      } else {
        Serial.println("Calibration saved successfully!");
      }
      
      // Print the new calibration
      cal.printSavedCalibration();
      
      calcount = 0;
      return;
    }
    
    // CRC failed - look for the header in the data
    for (i = 2; i < 67; i++) {
      if (caldata[i] == 117 && caldata[i + 1] == 84) {
        // Found possible start within data
        calcount = 68 - i;
        memmove(caldata, caldata + i, calcount);
        return;
      }
    }
    
    // Look for 117 in last byte
    if (caldata[67] == 117) {
      caldata[0] = 117;
      calcount = 1;
    } else {
      calcount = 0;
    }
  }
}

uint16_t crc16_update(uint16_t crc, uint8_t a) {
  int i;
  crc ^= a;
  for (i = 0; i < 8; i++) {
    if (crc & 1) {
      crc = (crc >> 1) ^ 0xA001;
    } else {
      crc = (crc >> 1);
    }
  }
  return crc;
}