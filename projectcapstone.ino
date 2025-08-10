#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* WIFI_SSID = "VIT";
const char* WIFI_PASS = "12345679";

const char* serverName = "http://http://127.0.0.1:5010/upload";

#define IR_SENSOR_PIN     D8  
#define TRIGGER_PIN       D6  
#define ECHO_PIN          D7  

const float DISTANCE_THRESHOLD = 15.0; 
const unsigned long COOLDOWN_PERIOD = 5000; 

unsigned long lastTriggerTime = 0;

void setup() {
  Serial.begin(9600);

  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
}

float measureDistance() {
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;

  float distance = duration * 0.034 / 2;
  if (distance > 400 || distance < 2) return -1;

  return distance;
}

void sendSensorAlert(float distance) {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    http.begin(client, serverName);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{\"distance\": " + String(distance) + ", \"ir_detected\": true}";
    int httpCode = http.POST(jsonData);

    if (httpCode > 0) {
      Serial.printf("HTTP Response code: %d\n", httpCode);
      String response = http.getString();
      Serial.println("Server response: " + response);
    } else {
      Serial.printf("HTTP POST failed: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
  } else {
    Serial.println("WiFi not connected");
  }
}

void loop() {
  if (digitalRead(IR_SENSOR_PIN) == HIGH) {
    float distance = measureDistance();
    if (distance > 0 && distance <= DISTANCE_THRESHOLD) {
      unsigned long currentTime = millis();
      if (currentTime - lastTriggerTime > COOLDOWN_PERIOD) {
        Serial.printf("IR + Object detected! Distance: %.2f cm\n", distance);
        sendSensorAlert(distance);
        lastTriggerTime = currentTime;
      }
    }
  }

delay(200);
}