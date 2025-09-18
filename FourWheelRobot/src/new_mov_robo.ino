// Pin definitions
const int irSense = A3;
const int Forward = 12;
const int PWMA = 3;
const int left = 4;
const int right = 5;
const int leftSwitch = 6;
const int rightSwitch = 7;

// Threshold for obstacle detection
const int obstacleThreshold = 500; // Adjust based on sensor readings

void setup() {
  Serial.begin(9600);
  pinMode(irSense, INPUT);
  pinMode(Forward, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(left, OUTPUT);
  pinMode(right, OUTPUT);
  pinMode(leftSwitch, INPUT);
  pinMode(rightSwitch, INPUT);
}

void loop() {
  int obstacleDistance = analogRead(irSense);
  int leftSwitchValue = digitalRead(leftSwitch);
  int rightSwitchValue = digitalRead(rightSwitch);

  Serial.print("IR Sensor: ");
  Serial.println(obstacleDistance);
  Serial.print("Left Switch: ");
  Serial.println(leftSwitchValue);
  Serial.print("Right Switch: ");
  Serial.println(rightSwitchValue);

  // Obstacle detected
  if (obstacleDistance < obstacleThreshold) {
    stopMotors();
    delay(500);
    moveBackward();
    delay(500);
    moveRight(); // Try turning away from obstacle
    delay(1000);
    stopMotors();
  } else {
    // No obstacle, check wall switches
    if (leftSwitchValue == HIGH) {
      moveRight();
      delay(1000);
      stopMotors();
    } else if (rightSwitchValue == HIGH) {
      moveLeft();
      delay(1000);
      stopMotors();
    } else {
      moveForward();
    }
  }

  delay(200); // Small delay for stability
}

// Movement functions
void moveForward() {
  digitalWrite(Forward, HIGH);
  analogWrite(PWMA, 150);
  digitalWrite(left, LOW);
  digitalWrite(right, LOW);
}

void moveBackward() {
  digitalWrite(Forward, LOW);
  analogWrite(PWMA, 150);
  digitalWrite(left, LOW);
  digitalWrite(right, LOW);
}

void moveLeft() {
  digitalWrite(Forward, LOW);
  analogWrite(PWMA, 0);
  digitalWrite(left, HIGH);
  digitalWrite(right, LOW);
}

void moveRight() {
  digitalWrite(Forward, LOW);
  analogWrite(PWMA, 0);
  digitalWrite(left, LOW);
  digitalWrite(right, HIGH);
}

void stopMotors() {
  digitalWrite(Forward, LOW);
  analogWrite(PWMA, 0);
  digitalWrite(left, LOW);
  digitalWrite(right, LOW);
}