#pragma once

struct SensorReading {
  float temperatureC;
  int soilMoisturePercent;
  bool waterReservoirOk;
};

struct ActuatorState {
  bool pumpOn;
  bool fanOn;
  bool alarmOn;
};

class ControlPolicy {
 public:
  static constexpr float FAN_ON_AT_C = 30.0F;
  static constexpr float FAN_OFF_AT_C = 27.0F;
  static constexpr int SOIL_DRY_AT_PERCENT = 35;

  ActuatorState evaluate(const SensorReading& reading, bool fanWasOn) const {
    if (!isValid(reading)) {
      return {false, true, true};
    }

    const bool fanOn = fanWasOn
        ? reading.temperatureC > FAN_OFF_AT_C
        : reading.temperatureC >= FAN_ON_AT_C;
    const bool pumpOn = reading.soilMoisturePercent <= SOIL_DRY_AT_PERCENT
        && reading.waterReservoirOk;
    const bool alarmOn = !reading.waterReservoirOk;
    return {pumpOn, fanOn, alarmOn};
  }

 private:
  bool isValid(const SensorReading& reading) const {
    return reading.temperatureC >= -20.0F && reading.temperatureC <= 70.0F
        && reading.soilMoisturePercent >= 0 && reading.soilMoisturePercent <= 100;
  }
};
