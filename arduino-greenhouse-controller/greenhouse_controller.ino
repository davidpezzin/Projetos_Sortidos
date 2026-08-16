#include <DHT.h>
#include "src/ControlPolicy.h"

constexpr byte DHT_PIN = 2;
constexpr byte DHT_TYPE = DHT22;
constexpr byte SOIL_PIN = A0;
constexpr byte RESERVOIR_PIN = 4;
constexpr byte PUMP_RELAY_PIN = 7;
constexpr byte FAN_RELAY_PIN = 8;
constexpr byte ALARM_PIN = 9;
constexpr unsigned long SAMPLE_INTERVAL_MS = 5000;

DHT dht(DHT_PIN, DHT_TYPE);
ControlPolicy policy;
bool fanIsOn = false;
unsigned long lastSampleAt = 0;

int readSoilMoisturePercent() {
  const int raw = analogRead(SOIL_PIN);
  // Calibre estes limites com o sensor seco e mergulhado no seu substrato.
  return constrain(map(raw, 850, 350, 0, 100), 0, 100);
}

void apply(const ActuatorState& state) {
  digitalWrite(PUMP_RELAY_PIN, state.pumpOn ? LOW : HIGH); // relé ativo em LOW
  digitalWrite(FAN_RELAY_PIN, state.fanOn ? LOW : HIGH);
  digitalWrite(ALARM_PIN, state.alarmOn ? HIGH : LOW);
  fanIsOn = state.fanOn;
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(RESERVOIR_PIN, INPUT_PULLUP);
  pinMode(PUMP_RELAY_PIN, OUTPUT);
  pinMode(FAN_RELAY_PIN, OUTPUT);
  pinMode(ALARM_PIN, OUTPUT);
  apply({false, false, false});
}

void loop() {
  if (millis() - lastSampleAt < SAMPLE_INTERVAL_MS) return;
  lastSampleAt = millis();

  const float temperature = dht.readTemperature();
  const SensorReading reading = {
      temperature,
      readSoilMoisturePercent(),
      digitalRead(RESERVOIR_PIN) == HIGH,
  };
  const ActuatorState state = policy.evaluate(reading, fanIsOn);
  apply(state);

  Serial.print("temp="); Serial.print(reading.temperatureC);
  Serial.print("C soil="); Serial.print(reading.soilMoisturePercent);
  Serial.print("% pump="); Serial.print(state.pumpOn);
  Serial.print(" fan="); Serial.print(state.fanOn);
  Serial.print(" alarm="); Serial.println(state.alarmOn);
}
