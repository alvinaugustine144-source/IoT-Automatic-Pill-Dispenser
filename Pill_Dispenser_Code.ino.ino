#include <Wire.h>
#include <RTClib.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <ESP32Servo.h>
#include <Firebase_ESP_Client.h>

#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>

// ================= CREDENTIALS =================
#define API_KEY "REPLACE_WITH_YOUR_API_KEY"
#define DATABASE_URL "REPLACE_WITH_YOUR_DATABASE_URL"
#define USER_EMAIL "REPLACE_WITH_YOUR_EMAIL_ID"
#define USER_PASSWORD "REPLACE_WITH_YOUR_PASS"

// ============ PIN DEFINITIONS ============
#define M1_IN1 25
#define M1_IN2 26
#define M2_IN1 27
#define M2_IN2 14
#define M3_IN1 18
#define M3_IN2 19
#define M4_IN1 23
#define M4_IN2 5
#define USER_IN1 16
#define USER_IN2 17
#define SERVO_PIN 4
#define PIEZO_PIN 34
#define BUZZER_PIN 13
#define TRIG_PIN 32
#define ECHO_PIN 33

RTC_DS3231 rtc;
Servo binServo;
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

int lastMin = -1;

// ================= FIREBASE SAFE UPDATE =================
void updateStatus(String cat, String statusValue) {

  int retry = 0;
  bool success = false;

  while (!success && retry < 5) {

    if (Firebase.ready()) {

      success = Firebase.RTDB.setString(&fbdo,
               "/Schedules/" + cat + "/status",
               statusValue);

      if (success) {
        Serial.println("Firebase Updated: " + statusValue);
        return;
      }
    }

    Serial.println("Retry Firebase Write...");
    retry++;
    delay(500);
  }

  Serial.println("Firebase Update FAILED!");
}

// ================= ULTRASONIC =================
long getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration <= 0) return 999;

  long distance = duration * 0.034 / 2;
  return distance;
}

// ================= BEEP PATTERN =================
void beepPattern(int totalTimeMs) {

  unsigned long start = millis();

  while (millis() - start < totalTimeMs) {

    for (int i = 0; i < 3; i++) {
      digitalWrite(BUZZER_PIN, HIGH);
      delay(200);
      digitalWrite(BUZZER_PIN, LOW);
      delay(200);
    }

    delay(800);

    long d = getDistance();
    if (d > 2 && d < 15) break;
  }
}

// ================= SLOT DISPENSE =================
void dispenseFromSlot(int in1, int in2) {

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  unsigned long startTime = millis();
  while (millis() - startTime < 8000) {
    if (digitalRead(PIEZO_PIN) == HIGH) break;
    delay(10);
  }

  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(800);
}

void setup() {

  Serial.begin(115200);

  Wire.begin(21, 22);
  rtc.begin();

  binServo.attach(SERVO_PIN);
  binServo.write(0);

  pinMode(PIEZO_PIN, INPUT);

  int outPins[] = {
    M1_IN1, M1_IN2,
    M2_IN1, M2_IN2,
    M3_IN1, M3_IN2,
    M4_IN1, M4_IN2,
    USER_IN1, USER_IN2,
    BUZZER_PIN,
    TRIG_PIN
  };

  for (int p : outPins) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }

  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  WiFiManager wm;
  wm.autoConnect("Pill-Dispenser-Setup");

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {

  // WiFi safety
  if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();

  if (!Firebase.ready()) return;

  DateTime now = rtc.now();
  char clockTime[6];
  sprintf(clockTime, "%02d:%02d", now.hour(), now.minute());

  if (now.minute() == lastMin) {
    delay(1000);
    return;
  }

  String categories[] = {"Morning", "Afternoon", "Night"};

  for (String cat : categories) {

    String path = "/Schedules/" + cat + "/time";

    if (Firebase.RTDB.getString(&fbdo, path)) {

      String target = fbdo.stringData();
      target.trim();

      if (target == String(clockTime)) {

        lastMin = now.minute();

        if (cat == "Morning") binServo.write(0);
        else if (cat == "Afternoon") binServo.write(60);
        else if (cat == "Night") binServo.write(120);

        delay(1500);

        int med1 = 0, med2 = 0, med3 = 0, med4 = 0;

        if (Firebase.RTDB.getInt(&fbdo, "/Schedules/" + cat + "/med1"))
          med1 = fbdo.intData();

        if (Firebase.RTDB.getInt(&fbdo, "/Schedules/" + cat + "/med2"))
          med2 = fbdo.intData();

        if (Firebase.RTDB.getInt(&fbdo, "/Schedules/" + cat + "/med3"))
          med3 = fbdo.intData();

        if (Firebase.RTDB.getInt(&fbdo, "/Schedules/" + cat + "/med4"))
          med4 = fbdo.intData();

        if (med1 > 0) dispenseFromSlot(M1_IN1, M1_IN2);
        if (med2 > 0) dispenseFromSlot(M2_IN1, M2_IN2);
        if (med3 > 0) dispenseFromSlot(M3_IN1, M3_IN2);
        if (med4 > 0) dispenseFromSlot(M4_IN1, M4_IN2);

        bool taken = false;

        unsigned long startTime = millis();
        while (millis() - startTime < 10000) {
          beepPattern(1500);
          long d = getDistance();
          if (d > 2 && d < 15) {
            taken = true;
            break;
          }
        }

        if (!taken) {
          unsigned long waitTime = millis();
          while (millis() - waitTime < 40000) {
            long d = getDistance();
            if (d > 2 && d < 15) {
              taken = true;
              break;
            }
            delay(300);
          }
        }

        if (!taken) {
          unsigned long secondBeep = millis();
          while (millis() - secondBeep < 30000) {
            beepPattern(1500);
            long d = getDistance();
            if (d > 2 && d < 15) {
              taken = true;
              break;
            }
          }
        }

        digitalWrite(BUZZER_PIN, LOW);

        if (taken) {
          updateStatus(cat, "TAKEN");
        } else {

          digitalWrite(USER_IN1, HIGH);
          digitalWrite(USER_IN2, LOW);
          delay(7000);
          digitalWrite(USER_IN1, LOW);
          digitalWrite(USER_IN2, LOW);

          delay(500);

          updateStatus(cat, "MISSED");
        }

        binServo.write(0);
        break;
      }
    }
  }

  delay(1000);
}