#include <MFRC522.h>
#include <SPI.h>
#include <Servo.h>
#include "src/AccessPolicy.h"

constexpr byte SS_PIN = 10;
constexpr byte RST_PIN = 9;
constexpr byte SERVO_PIN = 3;
constexpr byte BUZZER_PIN = 5;
constexpr unsigned long UNLOCK_DURATION_MS = 5000;

MFRC522 reader(SS_PIN, RST_PIN);
Servo lockServo;
AccessPolicy policy;
unsigned long unlockUntil = 0;

void lockDoor() { lockServo.write(0); }
void unlockDoor() { lockServo.write(90); }

void toneFor(bool granted) {
  tone(BUZZER_PIN, granted ? 1200 : 300, granted ? 120 : 400);
}

String currentUid() {
  String uid;
  for (byte i = 0; i < reader.uid.size; i++) {
    if (reader.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(reader.uid.uidByte[i], HEX);
    if (i + 1 < reader.uid.size) uid += " ";
  }
  uid.toUpperCase();
  return uid;
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  reader.PCD_Init();
  pinMode(BUZZER_PIN, OUTPUT);
  lockServo.attach(SERVO_PIN);
  lockDoor();
  Serial.println("RFID access controller ready");
}

void loop() {
  if (unlockUntil && millis() >= unlockUntil) {
    lockDoor();
    unlockUntil = 0;
    Serial.println("event=door_locked");
  }
  if (!reader.PICC_IsNewCardPresent() || !reader.PICC_ReadCardSerial()) return;

  const String uid = currentUid();
  const AccessDecision decision = policy.evaluate(uid.c_str());
  if (decision.granted) {
    unlockDoor();
    unlockUntil = millis() + UNLOCK_DURATION_MS;
  }
  toneFor(decision.granted);
  Serial.print("event=access uid="); Serial.print(uid);
  Serial.print(" result="); Serial.println(decision.reason);
  reader.PICC_HaltA();
  reader.PCD_StopCrypto1();
}
