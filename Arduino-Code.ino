/*
  SCS0009 Position Control using SCServo Library (SCSCL class for SCS series)
  
  Moves servo to 180 degrees and back to 0 degrees at the same speed.
*/

#include <SCServo.h>

// ESP32 pins for servo communication
#define SERVO_TX 27
#define SERVO_RX 26

// Servo settings
#define SERVO_ID 1
#define SERVO_BAUD 1000000

// Position values: SCS0009 has 0-1023 range for 0-300 degrees
// 0 degrees = position 0
// 180 degrees = position 614 (1023 * 180/300)
#define POS_0_DEG 0
#define POS_180_DEG 614
#define MOVE_TIME 1000   // Time in ms to complete move
#define MOVE_SPEED 500   // Speed value

SCSCL sc;  // Use SCSCL class for SCS series (SCS0009, SCS15, etc.)

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n\nSCS0009 Position Control - SCSCL Class");

  // Initialize serial for servo
  Serial1.begin(SERVO_BAUD, SERIAL_8N1, SERVO_RX, SERVO_TX);
  sc.pSerial = &Serial1;
  delay(500);

  // Ping the servo
  int ping = sc.Ping(SERVO_ID);
  Serial.printf("Ping servo ID %d: result=%d\n", SERVO_ID, ping);

  // Read current position
  int pos = sc.ReadPos(SERVO_ID);
  Serial.printf("Current position: %d\n", pos);

  // Unlock EEPROM for mode change
  Serial.println("Setting servo mode...");
  sc.unLockEprom(SERVO_ID);
  delay(50);
  
  // Write mode = 0 (position servo mode) to register 33
  sc.writeByte(SERVO_ID, 33, 0);
  delay(50);
  
  sc.LockEprom(SERVO_ID);
  delay(100);

  Serial.println("Moving to 0 degrees...");
  // WritePos(ID, Position, Time, Speed)
  sc.WritePos(SERVO_ID, POS_0_DEG, MOVE_TIME, MOVE_SPEED);
  delay(MOVE_TIME + 500);

  Serial.println("Starting sweep 0 to 180 degrees...");
}

void loop() {
  // Read current position
  int currentPos = sc.ReadPos(SERVO_ID);
  Serial.printf("Current pos: %d\n", currentPos);

  // Move to 180 degrees
  Serial.println("Moving to 180 degrees...");
  sc.WritePos(SERVO_ID, POS_180_DEG, MOVE_TIME, MOVE_SPEED);
  delay(MOVE_TIME + 500);

  // Read position again
  currentPos = sc.ReadPos(SERVO_ID);
  Serial.printf("Current pos: %d\n", currentPos);

  // Move back to 0 degrees
  Serial.println("Moving to 0 degrees...");
  sc.WritePos(SERVO_ID, POS_0_DEG, MOVE_TIME, MOVE_SPEED);
  delay(MOVE_TIME + 500);
}
