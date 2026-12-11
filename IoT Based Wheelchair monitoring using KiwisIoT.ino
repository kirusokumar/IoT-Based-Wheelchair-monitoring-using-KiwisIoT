
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);

// HC-SR04 Pins
#define TRIG_PIN D5
#define ECHO_PIN D6

// Buzzer Pin
#define BUZZER_PIN D7

// Obstacle Detection Threshold
const float obstacleThreshold = 100.0;

// Timing
unsigned long lastSensorRead = 0;
unsigned long lastCloudUpdate = 0;

const unsigned long sensorInterval = 100;
const unsigned long cloudInterval = 5000;

// Sensor Data
float distance = -1;
String obstacleStatus = "Sensor Error";

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  kiwisiot.begin();

  Serial.println("Smart Wheelchair Monitoring Started");
}

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  float measuredDistance = duration * 0.0343 / 2.0;

  return measuredDistance;
}

void readUltrasonicSensor() {

  distance = getDistance();

  if (distance < 0) {

    obstacleStatus = "Sensor Error";
    digitalWrite(BUZZER_PIN, LOW);

  }
  else if (distance <= obstacleThreshold) {

    obstacleStatus = "Obstacle Detected";
    digitalWrite(BUZZER_PIN, HIGH);

  }
  else {

    obstacleStatus = "No Obstacle";
    digitalWrite(BUZZER_PIN, LOW);
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Obstacle Status: ");
  Serial.println(obstacleStatus);
}

void sendToKiwisIoT() {

  // Channel 0: Numeric distance
  if (distance >= 0) {
    kiwisiot.send("0", distance);
  }

  // Channel 1: String obstacle status
  kiwisiot.send("1", obstacleStatus);

  Serial.println("Data Sent to KiwisIoT");
}

void loop() {

  kiwisiot.run();

  unsigned long currentMillis = millis();

  // Read ultrasonic sensor
  if (currentMillis - lastSensorRead >= sensorInterval) {

    lastSensorRead = currentMillis;
    readUltrasonicSensor();
  }

  // Send data to KiwisIoT
  if (currentMillis - lastCloudUpdate >= cloudInterval) {

    lastCloudUpdate = currentMillis;
    sendToKiwisIoT();
  }
}
