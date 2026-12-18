#include <KiwisIoT.h>

// Wi-Fi configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT topic
const char* topic = "YOUR_KIWISIOT_TOPIC";

// Initialize KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// SW-420 vibration sensor
#define VIBRATION_SENSOR D5

// Monitoring configuration
const unsigned long monitoringWindow = 10000;
const unsigned long sendInterval = 1000;

// Example threshold: 20 events per 10 seconds
const unsigned long faultThreshold = 20;

// Interrupt debounce time
const unsigned long debounceMicros = 20000;

// Interrupt variables
volatile unsigned long vibrationCount = 0;
volatile unsigned long lastPulseMicros = 0;

// Timing variables
unsigned long windowStartTime = 0;
unsigned long lastSendTime = 0;

// Monitoring values
unsigned long currentVibrationCount = 0;
float vibrationRate = 0.0;

// Equipment status
String equipmentStatus = "NORMAL";

// Interrupt service routine
void IRAM_ATTR vibrationISR() {

  unsigned long currentMicros = micros();

  if (currentMicros - lastPulseMicros >= debounceMicros) {

    vibrationCount++;

    lastPulseMicros = currentMicros;
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(VIBRATION_SENSOR, INPUT);

  // Assumes the module produces a falling edge
  // when a vibration event is detected.
  attachInterrupt(
    digitalPinToInterrupt(VIBRATION_SENSOR),
    vibrationISR,
    FALLING
  );

  windowStartTime = millis();
  lastSendTime = millis();

  kiwisiot.begin();

  Serial.println("Industrial Equipment Fault Detection Started");
}

void loop() {

  // Maintain KiwisIoT communication
  kiwisiot.run();

  unsigned long currentTime = millis();

  // Process each 10-second monitoring window
  if (currentTime - windowStartTime >= monitoringWindow) {

    unsigned long elapsedTime =
      currentTime - windowStartTime;

    // Safely copy and reset interrupt counter
    noInterrupts();

    currentVibrationCount = vibrationCount;

    vibrationCount = 0;

    interrupts();

    // Calculate vibration activity
    vibrationRate =
      (currentVibrationCount * 60000.0) / elapsedTime;

    // Evaluate equipment condition
    if (currentVibrationCount > faultThreshold) {

      equipmentStatus = "VIBRATION ALERT";

    } else {

      equipmentStatus = "NORMAL";
    }

    // Start next monitoring window
    windowStartTime = currentTime;

    // Serial Monitor output
    Serial.println("-------------------------");

    Serial.print("Vibration Events: ");
    Serial.println(currentVibrationCount);

    Serial.print("Vibration Activity: ");
    Serial.print(vibrationRate);
    Serial.println(" events/min");

    Serial.print("Equipment Status: ");
    Serial.println(equipmentStatus);
  }

  // Send information periodically
  if (currentTime - lastSendTime >= sendInterval) {

    lastSendTime = currentTime;

    // Channel 0: Vibration event count
    kiwisiot.send("0", (int)currentVibrationCount);

    // Channel 1: Vibration activity
    kiwisiot.send("1", vibrationRate);

    // Channel 2: Equipment monitoring status
    kiwisiot.send("2", equipmentStatus);
  }
}