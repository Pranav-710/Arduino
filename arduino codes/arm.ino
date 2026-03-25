//LEFT motor:
#define ENA 23
#define IN1 21
#define IN2 22
//RIGHT motor:
#define ENB 33
#define IN3 26
#define IN4 27

//analaog signals
const int leftChannel = 2;
const int rightChannel = 4;
const int freq = 5000;
const int resolution = 8;
int threshold = 2000;

//SENSORS:
#define MIDRIGHT 39 //vp
#define MIDDLE 35
#define MIDLEFT 36 //vn
#define LEFT 34
#define RIGHT 32


void setup(){
 
 pinMode(IN1,OUTPUT);
 pinMode(IN2,OUTPUT);
 pinMode(IN3,OUTPUT);
 pinMode(IN4,OUTPUT);
  
 Serial.begin(115200);


 ledcSetup(leftChannel, freq, resolution);
 ledcAttachPin(ENA, leftChannel);

 ledcSetup(rightChannel, freq, resolution);
 ledcAttachPin(ENB, rightChannel);

}

void slightLeft(){
  
 ledcWrite(leftChannel, 150);
  
 digitalWrite(IN1,HIGH);
 digitalWrite(IN2,LOW);
 
 ledcWrite(rightChannel, 250);
  
 digitalWrite(IN4,HIGH);
 digitalWrite(IN3,LOW);
}

void slightRight(){
  
 ledcWrite(leftChannel, 250); 
  
 digitalWrite(IN1,HIGH);
 digitalWrite(IN2,LOW);
 
 ledcWrite(rightChannel, 150);
  
 digitalWrite(IN4,HIGH);
 digitalWrite(IN3,LOW);
}





void moveForward(){
  
  ledcWrite(leftChannel, 250);
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);

  //RIGHT forward:
  ledcWrite(rightChannel, 150);
  digitalWrite(IN4,HIGH);
  digitalWrite(IN3,LOW);
}

void moveBackward(){
  ledcWrite(leftChannel, 250);
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);

  ledcWrite(rightChannel, 150);
  digitalWrite(IN4,LOW);
  digitalWrite(IN3,HIGH);
}

void turnRight() {
  
  ledcWrite(leftChannel, 250);
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);

  //RIGHT Back:
  ledcWrite(rightChannel, 150);
  digitalWrite(IN4,LOW);
  digitalWrite(IN3,HIGH);
}

void turnLeft() {
 //LEFT: backard
  ledcWrite(leftChannel, 250);
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);

  //RIGHT forward:
  ledcWrite(rightChannel, 150);
  digitalWrite(IN4,HIGH);
  digitalWrite(IN3,LOW);
}

void stopMotors(){
  // LEFT MOTOR: STOP
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  ledcWrite(leftChannel, 0); 

  // RIGHT MOTOR: STOP
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(rightChannel, 0); 
}

void loop(){
  int M = analogRead(MIDDLE) > threshold ? 1 : 0 ;  // black-1 , white - 0
  int ML = analogRead(MIDLEFT) > threshold ? 1 : 0 ;
  int RM = analogRead(MIDRIGHT) > threshold ? 1: 0; // Corrected variable name
  int L = analogRead(LEFT) > threshold ? 1 : 0;
  int R = analogRead(RIGHT)> threshold ? 1 : 0;
  int flag = 1;

  if (L) {
    if (ML) {
        if (M) {
            if (RM) {
                if (R) {
                    moveForward(); // 1 1 1 1 1 (Full Black / Intersection)
                } else { 
                    turnLeft();    // 1 1 1 1 0 (Left T-junction)
                }
            } else {
                if (R) {
                     flag = 0;     // 1 1 1 0 1 (Unrealistic gap)
                } else { 
                    turnLeft();    // 1 1 1 0 0 (Sharp Left)
                }
            }
        } else {
            if (RM) {
                if (R) { 
                    flag = 0;      // 1 1 0 1 1 (Unrealistic gap)
                } else { 
                    flag = 0;      // 1 1 0 1 0 (Unrealistic gap)
                }
            } else {
                if (R) {
                    flag = 0;      // 1 1 0 0 1 (Unrealistic gap)
                } else { 
                    turnLeft();    // 1 1 0 0 0 (Hard Left)
                }
            }
        }
    } else {
        if (M) {
            if (RM) {
                if (R) { 
                    turnRight();   // 1 0 1 1 1 (Sharp Right / Anomaly)
                } else { 
                    flag = 0;      // 1 0 1 1 0 (Unrealistic gap)
                }
            } else {
                if (R) { 
                    flag = 0;      // 1 0 1 0 1 (Unrealistic gap)
                } else { 
                    flag = 0;      // 1 0 1 0 0 (Unrealistic gap)
                }
            }
        } else {
            if (RM) {
                if (R) { 
                    turnRight();   // 1 0 0 1 1 (Sharp Right)
                } else {
                    flag = 0;      // 1 0 0 1 0 (Unrealistic gap)
                }
            } else {
                if (R) { 
                    flag = 0;      // 1 0 0 0 1 (Unrealistic gap)
                } else { 
                    turnLeft();    // 1 0 0 0 0 (Outer Left Sensor)
                }
            }
        }
    }
} else {
    if (ML) {
        if (M) {
            if (RM) {
                if (R) {
                    turnRight();   // 0 1 1 1 1 (Right T-junction)
                } else { 
                    moveForward(); // 0 1 1 1 0 (Centered / Wide Line)
                }
            } else {
                if (R) { 
                    flag = 0;      // 0 1 1 0 1 (Unrealistic gap)
                } else { 
                    slightLeft();  // 0 1 1 0 0 (Slight Left Deviation)
                }
            }
        } else {
            if (RM) {
                if (R) {           // 0 1 0 1 1 
                    flag = 0;      
                } else {           // 0 1 0 1 0
                    flag = 0;      
                }
            } else {
                if (R) {           // 0 1 0 0 1
                    flag = 0;      
                } else {           // 0 1 0 0 0
                    slightLeft();  // Correcting back to line
                }
            }
        }
    } else {
        if (M) {
            if (RM) {
                if (R) {           // 0 0 1 1 1 (Sharp Right)
                    turnRight();
                } else {           // 0 0 1 1 0 (Slight Right Deviation)
                    slightRight();
                }
            } else {
                if (R) {           // 0 0 1 0 1
                    flag = 0;      
                } else {           // 0 0 1 0 0 (Perfect Center)
                    moveForward();
                }
            }
        } else {
            if (RM) {
                if (R) {           // 0 0 0 1 1 (Hard Right)
                    turnRight();
                } else {           // 0 0 0 1 0 (Slightly off right)
                    slightRight();
                }
            } else {
                if (R) {           // 0 0 0 0 1 (Outer Right Sensor)
                    turnRight();
                } else {           // 0 0 0 0 0 (Lost Line)
                    turnLeft();
                    flag = 0;      // Disable loop delay as Uturn has its own delay
                }
            }
        }
    }
}

if(flag) delay(200);
}