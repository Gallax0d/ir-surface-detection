/*
  IR-Based Surface Detection System
  Board: Arduino Uno
  Sensor: TCRT5000 analog reflectance sensor module
  Output: LED on digital pin 9

  The sensor is sampled every 100 ms. Adjust the threshold and detection
  direction after checking your module's readings in the Serial Monitor.
*/

const byte SENSOR_PIN = A0;
const byte LED_PIN = 9;

// Starting value only. Calibrate this for your sensor and lighting.
const int DETECTION_THRESHOLD = 500;

// Set true when the detected surface gives a HIGHER analog reading.
// Set false when the detected surface gives a LOWER analog reading.
const bool DETECT_WHEN_ABOVE_THRESHOLD = true;

const unsigned long SAMPLE_INTERVAL_MS = 100;
unsigned long previousSampleTime = 0;

bool isSurfaceDetected(int sensorValue) {
  if (DETECT_WHEN_ABOVE_THRESHOLD) {
    return sensorValue >= DETECTION_THRESHOLD;
  }
  return sensorValue <= DETECTION_THRESHOLD;
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(9600);
  Serial.println(F("IR surface detection system started"));
  Serial.println(F("Open this monitor at 9600 baud to view sensor readings."));
}

void loop() {
  const unsigned long currentTime = millis();

  if (currentTime - previousSampleTime >= SAMPLE_INTERVAL_MS) {
    previousSampleTime = currentTime;

    const int sensorValue = analogRead(SENSOR_PIN);
    const bool detected = isSurfaceDetected(sensorValue);

    digitalWrite(LED_PIN, detected ? HIGH : LOW);

    Serial.print(F("Sensor value: "));
    Serial.print(sensorValue);
    Serial.print(F(" | Surface: "));
    Serial.print(detected ? F("DETECTED") : F("NOT DETECTED"));
    Serial.print(F(" | LED: "));
    Serial.println(detected ? F("ON") : F("OFF"));
  }
}
