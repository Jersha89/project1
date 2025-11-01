// Lane 1 (North), Lane 2 (East), Lane 3 (South), Lane 4 (West)
int redLeds[1] = {13};
int greenLeds[1] = {12};

int vehicleCount[4] = {0};  // Simulated vehicle counts
bool ambulanceDetected[4] = {false};  

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(redLeds[i], OUTPUT);
    pinMode(greenLeds[i], OUTPUT);
  }
}

void loop() {
  simulateVehicleCount();       // Replace this with camera input later
  simulateAmbulanceDetection(); // Replace this with real ESP32-CAM check

  int ambLane = getAmbulanceLane();
  if (ambLane != -1) {
    Serial.printf("Ambulance detected in lane %d\n", ambLane + 1);
    giveGreenTo(ambLane);
    delay(8000);  // Let ambulance pass
  } else {
    int maxLane = getMaxVehicleLane();
    Serial.printf("Lane %d has most vehicles\n", maxLane + 1);
    giveGreenTo(maxLane);
    delay(10000);
  }
}

// Simulated function — replace with actual image processing logic
void simulateVehicleCount() {
  for (int i = 0; i < 4; i++) {
    vehicleCount[i] = random(1, 10);
  }
}

// Simulated ambulance detection — replace with camera logic
void simulateAmbulanceDetection() {
  for (int i = 0; i < 4; i++) {
    ambulanceDetected[i] = false;  // Set any lane to true to test
  }
  ambulanceDetected[1] = true;  // Simulate ambulance in lane 2
}

int getAmbulanceLane() {
  for (int i = 0; i < 4; i++) {
    if (ambulanceDetected[i]) return i;
  }
  return -1;  // No ambulance
}

int getMaxVehicleLane() {
  int maxIndex = 0;
  for (int i = 1; i < 4; i++) {
    if (vehicleCount[i] > vehicleCount[maxIndex]) {
      maxIndex = i;
    }
  }
  return maxIndex;
}

void giveGreenTo(int lane) {
  for (int i = 0; i < 4; i++) {
    digitalWrite(redLeds[i], HIGH);
    digitalWrite(greenLeds[i], LOW);
  }
  digitalWrite(redLeds[lane], LOW);
  digitalWrite(greenLeds[lane], HIGH);
}
