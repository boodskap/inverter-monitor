// Inverter battery monitor: Seeed XIAO nRF52840 + Wio-SX1262 + a resistor divider on the battery's
// two terminals + one DS18B20 probe on the battery's side + a buzzer. It runs from its own cell and
// only looks at the battery: nothing here can switch or charge anything. Sleeping, radio, LoRaWAN
// and settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "battery_logic.h"
#include "sensor_node.h"

constexpr uint8_t PIN_SENSE = A0;   // D0: middle of the divider. The XIAO's own D0 pin must be cut
constexpr uint8_t PIN_BUZZER = D6;  // signal pin of the buzzer board
constexpr uint8_t PIN_PROBE = D7;   // temperature probe, with 4.7 k to 3V3

constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C
constexpr uint32_t LISTEN_MS = 100;      // five waves of 50 Hz, so that the charger's ripple cancels

OneWire bus(PIN_PROBE);
battery::Watch watch;
battery::Beeper beeper;
uint32_t sampledAt = 0;
bool sampledOnce = false;
bool ownBatteryEmpty = false;

struct Told {
  bool alarm, fault;
  int32_t perBatteryMv;  // 0 when the voltage was not known
};
Told told = {}, measured = {};  // what the last report that arrived said, and what the newest one says
bool toldOnce = false;

battery::Limits limitsNow() {
  battery::Limits l;
  l.lowMv = setting(sensorlink::kLowMv);
  l.overchargeMv = OVERCHARGE_MV;
  l.unchargedMv = UNCHARGED_MV;
  l.hotTenths = setting(sensorlink::kHighC) * 10;
  l.delayMs = setting(sensorlink::kAlarmDelayMin) * battery::kMinute;
  return l;
}

int32_t readBatteryUnderWatchMv() {
  uint64_t sum = 0;
  uint32_t count = 0;
  const uint32_t start = millis();
  while (millis() - start < LISTEN_MS) {
    sum += analogRead(PIN_SENSE);
    count++;
    delay(1);
  }
  // 3.0 V reference, 12 bits, as set in sensor_node.h
  const int32_t pinMv = static_cast<int32_t>((sum * 3000 + count * 2048ULL) / (count * 4096ULL));
  return battery::atBattery(pinMv, LEADS_OHM, INPUT_OHM, setting(sensorlink::kScale));
}

// Reads the probe. Returns false if it did not answer properly.
bool readProbe(int16_t& tenths) {
  if (!bus.reset()) return false;
  // 11 bits: write the scratchpad (two spare bytes and the resolution), then start
  bus.skip();
  bus.write(0x4E);
  bus.write(0);
  bus.write(0);
  bus.write(0x5F);
  bus.reset();
  bus.skip();
  bus.write(0x44);
  delay(CONVERSION_MS);
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  uint8_t data[9];
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) return false;
  const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  if (raw == 0x0550) return false;  // 85 °C: it lost power and has not measured
  tenths = battery::tenths(raw);
  return true;
}

void sample() {
  const battery::Limits limits = limitsNow();
  watch.voltage(readBatteryUnderWatchMv(), millis(), limits);
  int16_t tenths;
  if (readProbe(tenths)) watch.temperature(tenths, millis(), limits);
  else watch.noTemperature();
  sampledAt = millis();
  sampledOnce = true;
}

void beep(int times, uint32_t ms) {
  for (int i = 0; i < times; i++) {
    if (i > 0) delay(120);
    digitalWrite(PIN_BUZZER, BUZZER_ON);
    delay(ms);
    digitalWrite(PIN_BUZZER, !BUZZER_ON);
  }
}

// Something the receiver should hear about before the next regular report.
bool news() {
  if (!toldOnce || watch.alarm() != told.alarm || watch.fault() != told.fault) return true;
  if (!watch.voltageKnown() || told.perBatteryMv == 0) return false;
  const int32_t step = watch.perBattery() - told.perBatteryMv;
  return step >= STEP_MV || step <= -STEP_MV;
}

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  digitalWrite(PIN_BUZZER, !BUZZER_ON);
  pinMode(PIN_BUZZER, OUTPUT);
  beep(1, 60);  // the buzzer works
}

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  const uint32_t now = millis();
  bool looked = false;
  if (!sampledOnce || now - sampledAt >= SAMPLE_EVERY_MS) {
    ownBatteryEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (ownBatteryEmpty) {
      sampledAt = now;  // look again later
      sampledOnce = true;
    } else {
      sample();
      looked = true;
    }
  }
  if (ownBatteryEmpty) return false;
  const int beeps = beeper.beeps(battery::beepsFor(watch), millis());
  if (beeps && setting(sensorlink::kBuzzer)) beep(beeps, 150);
  // Only right after a look, so at most once a minute
  return looked && news();
}

void measure(sensorlink::Report& report, float) {
  // Normally reportNow() has a recent reading. This is for the first round, where three looks
  // show at once whether the leads and the probe are there.
  if (!sampledOnce) for (int i = 0; i < battery::kFaultReadings; i++) sample();
  else if (millis() - sampledAt > 2 * SAMPLE_EVERY_MS) sample();

  // The receiver takes the first value as the main one.
  measured = {watch.alarm(), watch.fault(), watch.voltageKnown() ? watch.perBattery() : 0};
  if (watch.voltageKnown()) report.values.add(sensorlink::kVoltage, watch.mv());
  if (watch.temperatureKnown()) report.values.add(sensorlink::kTemperature, watch.tenths());
  report.values.add(sensorlink::kAlarm, measured.alarm);
  report.values.add(sensorlink::kSensorFault, measured.fault);
}

void reported(bool delivered) {
  if (!delivered) return;
  told = measured;
  toldOnce = true;
}

void setup() { beginNode(); }
void loop() { runNode(); }
