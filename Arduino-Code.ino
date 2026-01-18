/*
  SCS0009 Serial Control - 8 Servos with Position Feedback
  Controlled via serial commands from HTML UI
  
  COMMANDS:
  S[id],[pos]  - Move servo to position (e.g., S1,500)
  SCAN         - Scan for all servos
  ID,[old],[new] - Change servo ID (only connect ONE servo!)
*/

#include <SCServo.h>

// ESP32 pins for servo communication
#define SERVO_TX 27
#define SERVO_RX 26
#define SERVO_BAUD 1000000

#define NUM_SERVOS 8
#define MOVE_TIME 300
#define MOVE_SPEED 500

SCSCL sc;

// Store which servos are detected
bool servoDetected[NUM_SERVOS + 1] = {false};

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("READY");

  // Initialize servo serial
  Serial1.begin(SERVO_BAUD, SERIAL_8N1, SERVO_RX, SERVO_TX);
  sc.pSerial = &Serial1;
  delay(500);

  Serial.println("8-Servo Controller Ready");
  Serial.println("To change ID: disconnect all but ONE servo, then send: ID,old,new");
}

unsigned long lastUpdate = 0;

void loop() {
  // Handle serial commands
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    // Move servo: S[id],[pos]
    if (cmd.startsWith("S") && cmd.indexOf(',') > 0) {
      int commaIdx = cmd.indexOf(',');
      int id = cmd.substring(1, commaIdx).toInt();
      int pos = cmd.substring(commaIdx + 1).toInt();
      
      if (id >= 1 && id <= NUM_SERVOS) {
        pos = constrain(pos, 0, 1023);
        sc.WritePos(id, pos, MOVE_TIME, MOVE_SPEED);
      }
    }
    // Change ID: ID,old,new
    else if (cmd.startsWith("ID,")) {
      int comma1 = cmd.indexOf(',');
      int comma2 = cmd.indexOf(',', comma1 + 1);
      if (comma2 > comma1) {
        int oldId = cmd.substring(comma1 + 1, comma2).toInt();
        int newId = cmd.substring(comma2 + 1).toInt();
        
        Serial.printf("Changing ID %d -> %d\n", oldId, newId);
        
        // Ping old ID
        int ping = sc.Ping(oldId);
        if (ping == oldId) {
          sc.unLockEprom(oldId);
          delay(50);
          sc.writeByte(oldId, 5, newId);  // Register 5 = ID
          delay(50);
          sc.LockEprom(newId);
          delay(100);
          
          // Verify
          ping = sc.Ping(newId);
          if (ping == newId) {
            Serial.printf("ID_OK:%d\n", newId);
          } else {
            Serial.println("ID_FAIL");
          }
        } else {
          Serial.printf("ID_NOTFOUND:%d\n", oldId);
        }
      }
    }
    // Scan: SCAN - use ReadPos to detect (Ping doesn't work reliably)
    else if (cmd == "SCAN") {
      Serial.println("Scanning IDs 1-8...");
      for (int id = 1; id <= NUM_SERVOS; id++) {
        delay(30);  // Delay between reads
        int pos = sc.ReadPos(id);
        Serial.printf("Read ID %d = %d\n", id, pos);
        if (pos >= 0 && pos <= 1023) {
          servoDetected[id] = true;
          Serial.printf("FOUND:%d\n", id);
          
          // Set position mode
          sc.unLockEprom(id);
          sc.writeByte(id, 33, 0);
          sc.LockEprom(id);
          delay(30);
        } else {
          servoDetected[id] = false;
        }
      }
      Serial.println("SCAN_DONE");
    }
  }
  
  // Send encoder data every 1000ms - only read from servos we know exist
  if (millis() - lastUpdate > 1000) {
    lastUpdate = millis();
    
    // For now, just report all as -1 (detected by movement, not by read)
    // The UI will still work - sliders control servos even without feedback
    Serial.println("E:-1,-1,-1,-1,-1,-1,-1,-1");
  }
}
