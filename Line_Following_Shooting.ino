// === Motor Driver Pins ===
#define enA 6
#define in1 9   // Left Motor
#define in2 8
#define in3 7   // Right Motor
#define in4 10
#define enB 5
#include <Servo.h>
Servo myservo;


// === IR Sensor Pins ===
#define RIGHT_SENSOR A4      // Far right
#define MID_RIGHT_SENSOR A3  // Mid-right
#define CENTER_SENSOR A2     // Center
#define MID_LEFT_SENSOR A1   // Mid-left
#define LEFT_SENSOR A0       // Far left
// === Motor Speeds ===
int baseSpeed = 115;
int turnSpeed = 110;
int softTurn = 87;
int stopCounter = 0;
int count = 0;
bool lastAllBlack = false;


void setup() {
  // Motor setup
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);

  // Sensor setup
  pinMode(RIGHT_SENSOR, INPUT);
  pinMode(MID_RIGHT_SENSOR, INPUT);
  pinMode(CENTER_SENSOR, INPUT);
  pinMode(MID_LEFT_SENSOR, INPUT);
  pinMode(LEFT_SENSOR, INPUT);
  myservo.attach(A5);
  
  Serial.begin(9600);
}

void loop() {
  // Read sensor values
  int right = digitalRead(RIGHT_SENSOR);
  int midRight = digitalRead(MID_RIGHT_SENSOR);
  int center = digitalRead(CENTER_SENSOR);
  int midLeft = digitalRead(MID_LEFT_SENSOR);
  int left = digitalRead(LEFT_SENSOR);

  // Debug output
  Serial.print("L:"); Serial.print(left);
  Serial.print(" ML:"); Serial.print(midLeft);
  Serial.print(" C:"); Serial.print(center);
  Serial.print(" MR:"); Serial.print(midRight);
  Serial.print(" R:"); Serial.println(right);

  // === Detect All Sensors on Black (Cross-junction) ===
  if (left == 1 && midLeft == 1 && center == 1 && midRight == 1 && right == 1) {
    if (!lastAllBlack) {
      stopCounter++;
      Serial.print("Stop Point Reached: ");
      Serial.println(stopCounter);
      if (stopCounter == 4) {
        stopMotors();
        delay(7000);  // Temporary stop at 4
      } else if (stopCounter == 5) {
        moveForward(baseSpeed - 2, baseSpeed - 2 );
        delay(50);
        shootBall();
      } 
      else if (stopCounter == 6) {
        stopMotors();
        while (true);  // Permanent stop at 6
      }
      lastAllBlack = true;
    }
    moveForward(baseSpeed + 15, baseSpeed + 15);  // Go forward through junction
    delay(200);
    return;
  } else {
    lastAllBlack = false;
  }


  // === Sharp corner handling ===
  if (left == 1 ) {
    turnLeft();
    
  }else if (right == 1 ) {
    turnRight();
  }
    
  

  // === Regular line following ===
  if (left == 0 && midLeft == 0 && center == 1 && midRight == 0 && right == 0) {
    moveForward(baseSpeed, baseSpeed);
  } else if (midLeft == 1||(left == 1 && midLeft == 1)) {
    softLeft();
  } else if (midRight == 1 || (right == 1 && midRight == 1)) {
    softRight();
  } 
  delay(5);
}


void shootBall() {
  myservo.write(70);    // Rotate to shoot/drop ball
  delay(50);           // Wait for the mechanism to move
  myservo.write(0);     // Return to 0 degree
  delay(50);           // Wait to stabilize
}

// === Movement Functions ===
void moveForward(int leftPWM, int rightPWM) {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);  // Left forward
  analogWrite(enA, leftPWM);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);  // Right forward
  analogWrite(enB, rightPWM);
}

void softLeft() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  analogWrite(enA, softTurn);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
  analogWrite(enB, softTurn + 7);
}

void softRight() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  analogWrite(enA, softTurn + 7);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
  analogWrite(enB, softTurn);
}

void turnLeft() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);  // Left reverse
  analogWrite(enA, turnSpeed);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);  // Right forward
  analogWrite(enB, turnSpeed + 20);
}

void turnRight() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);  // Left forward
  analogWrite(enA, turnSpeed + 20);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);  // Right reverse
  analogWrite(enB, turnSpeed);
}

void stopMotors() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}
