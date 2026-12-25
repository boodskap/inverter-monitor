// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include "../firmware/inverter_monitor/battery_logic.h"

using namespace battery;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static const Limits limits = {11500, 15500, 12400, 500, 5 * kMinute};

// A watch with a clock: each step is one reading, one minute apart.
struct Bench {
  Watch w;
  uint32_t now;
  explicit Bench(uint32_t start = 0) : now(start) {}
  void hold(int32_t mv, int minutes, int16_t tenths = 300) {
    for (int i = 0; i < minutes; i++) {
      w.voltage(mv, now, limits);
      w.temperature(tenths, now, limits);
      now += kMinute;
    }
  }
};

int main() {
  CHECK(tenths(0x0191) == 251 && tenths(static_cast<int16_t>(0xFF5E)) == -101);  // from its data sheet

  // 12 V over 220 k + 33 k + 220 k leaves 837 mV at the pin
  CHECK(atBattery(837, 440000, 33000, 1000) == 11997);
  CHECK(atBattery(837, 440000, 33000, 1010) == 12117);
  CHECK(atBattery(3000, 440000, 33000, 1000) == 43000);  // no overflow, and above every limit

  // The end of a power cut must not depend on when the clock starts again
  for (const uint32_t start : {0u, 0xFFFFFFFFu - 3 * kMinute}) {
    Bench b(start);
    b.hold(13500, 30);
    CHECK(!b.w.alarm() && !b.w.fault() && b.w.batteries() == 1);
    b.hold(11400, 5);
    CHECK(!b.w.low());
    b.hold(11400, 1);
    CHECK(b.w.low() && beepsFor(b.w) == kLowBeeps);
    b.hold(11600, 3);  // just above the limit is not over yet
    CHECK(b.w.low());
    b.hold(11800, 1);
    CHECK(!b.w.alarm());
  }
  {  // A motor that starts pulls the voltage down for a moment: no warning
    Bench b;
    for (int i = 0; i < 20; i++) {
      b.hold(11000, 1);
      b.hold(12200, 1);
    }
    CHECK(!b.w.low());
  }
  {  // A 24 V pair is judged by half its voltage, also when it runs flat
    Bench b;
    b.hold(27000, 10);
    CHECK(b.w.batteries() == 2 && b.w.perBattery() == 13500 && !b.w.alarm());
    b.hold(22800, 6);
    CHECK(b.w.low());
    b.hold(17000, 6);
    CHECK(b.w.low() && b.w.batteries() == 2 && b.w.perBattery() == 8500);
  }
  {  // The charger does not stop
    Bench b;
    b.hold(15700, 60);
    CHECK(!b.w.overcharged());
    b.hold(15700, 1);
    CHECK(b.w.overcharged() && beepsFor(b.w) == kHotBeeps);
    b.hold(14400, 1);
    CHECK(!b.w.alarm());
  }
  {  // Far too high: still the loudest warning, for one battery and for a pair
    Bench one, pair;
    one.hold(13500, 10);
    one.hold(18500, 61);
    CHECK(one.w.batteries() == 1 && one.w.overcharged() && !one.w.fault());
    pair.hold(27000, 10);
    pair.hold(34500, 61);
    CHECK(pair.w.batteries() == 2 && pair.w.overcharged() && !pair.w.fault());
    pair.hold(41000, 3);
    CHECK(pair.w.fault());
  }
  {  // Not charged for a day. An hour of charging in between starts the day again
    Bench b;
    b.hold(12200, 23 * 60);
    CHECK(!b.w.uncharged());
    b.hold(14400, 60);
    b.hold(12200, 24 * 60);
    CHECK(!b.w.uncharged());
    b.hold(12200, 1);
    CHECK(b.w.uncharged() && beepsFor(b.w) == kUnchargedBeeps);
  }
  {  // A hot battery
    Bench b;
    b.hold(13500, 6, 505);
    CHECK(b.w.hot() && beepsFor(b.w) == kHotBeeps);
    b.hold(13500, 1, 485);
    CHECK(b.w.hot());
    b.hold(13500, 1, 480);
    CHECK(!b.w.hot());
  }
  {  // A blown fuse, swapped leads, a larger bank or an uncut D0 pin: never "all is well"
    for (const int32_t mv : {0, 4000, 34000, 40000}) {
      Bench b;
      b.hold(11000, 10);
      CHECK(b.w.low());
      b.hold(mv, 2);
      CHECK(!b.w.voltageKnown() && !b.w.fault());
      b.hold(mv, 1);
      CHECK(b.w.fault() && !b.w.low() && beepsFor(b.w) == kFaultBeeps);
      b.hold(13000, 1);
      CHECK(!b.w.fault() && b.w.voltageKnown());
    }
  }
  {  // A probe that stops answering, or never did
    Bench b;
    b.hold(13500, 6, 600);
    for (int i = 0; i < 3; i++) b.w.noTemperature();
    CHECK(b.w.fault() && !b.w.hot() && !b.w.temperatureKnown());
    Watch fresh;
    for (int i = 0; i < 3; i++) fresh.noTemperature();
    CHECK(fresh.fault());
  }
  {  // Beeps: ten minutes of often, then seldom
    Beeper p;
    int low = 0, fault = 0;
    for (uint32_t t = 0; t < 60 * kMinute; t += 2000) low += p.beeps(kLowBeeps, t) > 0;
    CHECK(low == 15);
    CHECK(p.beeps(kQuiet, 60 * kMinute) == 0);
    for (uint32_t t = 0; t < 24 * kHour; t += 2000) fault += p.beeps(kFaultBeeps, t) > 0;
    CHECK(fault >= 13 && fault <= 15);
    CHECK(p.beeps(kHotBeeps, 24 * kHour) == kHotBeeps);  // something worse is told at once
  }

  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
