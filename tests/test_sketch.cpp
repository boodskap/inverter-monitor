// Runs the sketch itself against a pretend battery, probe and buzzer. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "inverter_monitor.ino"

uint32_t fakeMs = 0;
int fakePinCounts = 0;
int fakeBeeps = 0;
uint16_t fakeBatteryMv = 4000;
std::vector<FakeProbe> fakeProbes;
void digitalWrite(uint8_t pin, uint8_t level) { fakeBeeps += pin == PIN_BUZZER && level == BUZZER_ON; }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

// What the chip reads on D0. pinCut: whether the radio board's 10 k to 3V3 is out of the way.
static void wire(double batteryVolts, bool leadsOn, bool pinCut) {
  double conductance = 1 / 33000.0, current = 0;
  if (leadsOn) {
    conductance += 1 / 440000.0;
    current += batteryVolts / 440000.0;
  }
  const double source = 1 / conductance + 10000;  // the divider, then 10 k in front of the pin
  double volts = current / conductance;
  if (!pinCut) volts += (3.3 - volts) * source / (source + 10000);
  if (volts < 0) volts = 0;
  if (volts > 3) volts = 3;
  fakePinCounts = static_cast<int>(volts / 3 * 4096);
  if (fakePinCounts > 4095) fakePinCounts = 4095;
}
static void probe(float celsius) {
  FakeProbe p;
  const uint8_t a[8] = {0x28, 1, 1, 2, 3, 4, 5, 0};
  memcpy(p.address, a, 8);
  p.raw = static_cast<int16_t>(celsius * 16);
  fakeProbes = {p};
}

static int earlyReports = 0;
static sensorlink::Report round(bool delivered = true) {
  sensorlink::Report r;
  measure(r, 25);
  reported(delivered);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      earlyReports++;
      round();
    }
    delay(2000);
  }
}
static bool near(int32_t value, int32_t wanted, int32_t by) { return value >= wanted - by && value <= wanted + by; }

int main() {
  wire(13.5, true, true);
  probe(31.5f);
  setup();
  CHECK(fakeBeeps == 1);
  sensorlink::Report r = round();
  CHECK(r.values.list[0].code == sensorlink::kVoltage && near(r.values.list[0].value, 13500, 30));
  CHECK(r.values.get(sensorlink::kTemperature, 0) == 315);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 0 && r.values.get(sensorlink::kSensorFault, 9) == 0);
  sleepMinutes(60);
  CHECK(earlyReports == 0 && fakeBeeps == 1);

  // A power cut is told within a minute or so, and once
  wire(12.4, true, true);
  sleepMinutes(2);
  CHECK(earlyReports == 1);
  sleepMinutes(20);
  CHECK(earlyReports == 1 && fakeBeeps == 1);
  // The battery runs low: beeps, and a report
  wire(11.3, true, true);
  sleepMinutes(9);
  CHECK(earlyReports == 3 && fakeBeeps >= 4);
  CHECK(round().values.get(sensorlink::kAlarm, 0) == 1);
  wire(14.2, true, true);
  sleepMinutes(2);
  CHECK(round().values.get(sensorlink::kAlarm, 9) == 0);

  // A 24 V pair
  wire(27.4, true, true);
  sleepMinutes(2);
  CHECK(near(round().values.get(sensorlink::kVoltage, 0), 27400, 40));

  // Everything that is wrong with the wiring has to end as a fault, with no voltage
  const struct { double volts; bool leads, cut; } wrong[] = {
      {13.5, false, true},   // a fuse is blown or a lead is off
      {-13.5, true, true},   // the leads are swapped
      {52, true, true},      // a 48 V bank
      {12.0, true, false},   // the D0 pin was not cut
      {24.0, true, false},
      {12.0, false, false},
  };
  for (const auto& w : wrong) {
    wire(13.5, true, true);
    sleepMinutes(3);
    CHECK(round().values.get(sensorlink::kSensorFault, 9) == 0);
    wire(w.volts, w.leads, w.cut);
    earlyReports = 0;
    sleepMinutes(4);
    r = round();
    CHECK(earlyReports == 1);
    CHECK(r.values.get(sensorlink::kSensorFault, 0) == 1 && !r.values.find(sensorlink::kVoltage));
  }
  // The same at the very first start: the first report says it
  watch = battery::Watch();
  sampledOnce = false;
  CHECK(round().values.get(sensorlink::kSensorFault, 0) == 1);

  // No probe: the voltage still comes, with a fault
  wire(13.5, true, true);
  fakeProbes.clear();
  sleepMinutes(4);
  r = round();
  CHECK(!r.values.find(sensorlink::kTemperature) && r.values.find(sensorlink::kVoltage));
  CHECK(r.values.get(sensorlink::kSensorFault, 0) == 1);
  probe(30);
  sleepMinutes(2);

  // A report that did not arrive is tried again
  wire(12.0, true, true);
  delay(60000);
  CHECK(reportNow());
  round(false);
  delay(60000);
  CHECK(reportNow());
  round(true);
  delay(60000);
  CHECK(!reportNow());

  // The monitor's own cell is empty: it is left alone
  fakeBatteryMv = 3200;
  wire(11.0, true, true);
  fakeBeeps = earlyReports = 0;
  sleepMinutes(60);
  CHECK(fakeBeeps == 0 && earlyReports == 0);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
