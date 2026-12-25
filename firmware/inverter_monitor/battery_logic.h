// What the inverter battery monitor decides: whether the reading makes sense, how many batteries
// are in series, when to warn and when to beep. It uses no Arduino code, so it can also be tested
// on a computer. Times are millis(), and only differences are used, so it does not matter that
// they start again after 49 days.
#pragma once
#include <stdint.h>

namespace battery {

constexpr uint32_t kMinute = 60000;
constexpr uint32_t kHour = 60 * kMinute;
constexpr int32_t kLeastMv = 5000;      // below this there is no battery on the leads, or they are swapped
constexpr int32_t kMostMv = 33000;      // above this it is a larger bank, or the D0 pin was not cut
constexpr int32_t kPairAboveMv = 20000;  // a pair is above this unless it is quite flat, one battery never
constexpr int32_t kMostPairMv = 40000;  // a known pair with a runaway charger. The input reads up to 43 V
constexpr int32_t kBackByMv = 200;      // a warning about the voltage ends only this far inside its limit
constexpr int16_t kBackByTenths = 20;   // and one about the temperature 2 degrees inside
constexpr uint8_t kFaultReadings = 3;   // so many bad readings in a row are a fault
constexpr uint32_t kOverchargeTime = kHour;
constexpr uint32_t kUnchargedTime = 24 * kHour;

// Volts at the battery from volts at the pin. scale is in thousandths.
inline int32_t atBattery(int32_t pinMv, uint32_t leadsOhm, uint32_t inputOhm, int32_t scale) {
  const int64_t mv = static_cast<int64_t>(pinMv) * (leadsOhm + inputOhm) / inputOhm;
  return static_cast<int32_t>((mv * scale + 500) / 1000);
}

// True once something has been so for long enough. It ends as soon as `over` says so.
class Lasting {
 public:
  bool update(bool begins, bool over, uint32_t now, uint32_t delayMs) {
    if (!running_ && begins) {
      running_ = true;
      since_ = now;
    } else if (running_ && over) {
      running_ = on_ = false;
    }
    if (running_ && now - since_ >= delayMs) on_ = true;  // stays on when millis() starts again
    return on_;
  }
  void clear() { running_ = on_ = false; }
  bool on() const { return on_; }

 private:
  bool running_ = false, on_ = false;
  uint32_t since_ = 0;
};

struct Limits {
  int32_t lowMv, overchargeMv, unchargedMv;  // for one 12 V battery
  int16_t hotTenths;
  uint32_t delayMs;
};

class Watch {
 public:
  void voltage(int32_t mv, uint32_t now, const Limits& l) {
    // Above 33 V is a fault at first sight, but a danger once a pair has been seen: so keep warning.
    if (mv < kLeastMv || mv > (pair_ ? kMostPairMv : kMostMv)) {
      if (badReadings_ < kFaultReadings) badReadings_++;
      if (badReadings_ < kFaultReadings) return;
      // Nothing is known about the battery any more. The fault itself is the warning.
      known_ = pair_ = false;
      low_.clear();
      overcharged_.clear();
      uncharged_.clear();
      return;
    }
    badReadings_ = 0;
    known_ = true;
    mv_ = mv;
    if (mv > kPairAboveMv) pair_ = true;  // it stays a pair when it runs flat
    const int32_t one = perBattery();
    low_.update(one < l.lowMv, one >= l.lowMv + kBackByMv, now, l.delayMs);
    overcharged_.update(one > l.overchargeMv, one <= l.overchargeMv - kBackByMv, now, kOverchargeTime);
    uncharged_.update(one < l.unchargedMv, one >= l.unchargedMv + kBackByMv, now, kUnchargedTime);
  }

  void temperature(int16_t tenths, uint32_t now, const Limits& l) {
    probeSeen_ = true;
    badProbe_ = 0;
    tenths_ = tenths;
    hot_.update(tenths > l.hotTenths, tenths <= l.hotTenths - kBackByTenths, now, l.delayMs);
  }
  // Call this instead when the probe did not answer.
  void noTemperature() {
    if (badProbe_ < kFaultReadings) badProbe_++;
    if (badProbe_ >= kFaultReadings) hot_.clear();
  }

  bool voltageKnown() const { return known_ && badReadings_ == 0; }
  bool temperatureKnown() const { return probeSeen_ && badProbe_ == 0; }
  int32_t mv() const { return mv_; }
  int16_t tenths() const { return tenths_; }
  int batteries() const { return pair_ ? 2 : 1; }
  int32_t perBattery() const { return mv_ / batteries(); }

  bool low() const { return low_.on(); }
  bool overcharged() const { return overcharged_.on(); }
  bool uncharged() const { return uncharged_.on(); }
  bool hot() const { return hot_.on(); }
  bool alarm() const { return low() || overcharged() || uncharged() || hot(); }
  // A missing probe counts too: the monitor is meant to have one.
  bool fault() const { return badReadings_ >= kFaultReadings || badProbe_ >= kFaultReadings; }

 private:
  Lasting low_, overcharged_, uncharged_, hot_;
  bool known_ = false, pair_ = false, probeSeen_ = false;
  uint8_t badReadings_ = 0, badProbe_ = 0;
  int32_t mv_ = 0;
  int16_t tenths_ = 0;
};

// How many beeps, so that people know what is wrong without the receiver. The worst comes first.
enum Beeps : int { kQuiet = 0, kFaultBeeps = 1, kUnchargedBeeps = 2, kLowBeeps = 3, kHotBeeps = 4 };
inline int beepsFor(const Watch& w) {
  if (w.hot() || w.overcharged()) return kHotBeeps;
  if (w.low()) return kLowBeeps;
  if (w.uncharged()) return kUnchargedBeeps;
  return w.fault() ? kFaultBeeps : kQuiet;
}

// When to beep: every minute at first, then seldom, so that the monitor's own battery lasts.
class Beeper {
 public:
  static constexpr uint32_t kOftenFor = 10 * kMinute;
  // Hot may be dangerous. A fault or a battery that is not charged can wait for the morning.
  static uint32_t seldom(int kind) { return kind >= kLowBeeps ? 10 * kMinute : 6 * kHour; }

  // Returns how many times to beep now, 0 for not now.
  int beeps(int kind, uint32_t now) {
    if (kind == kQuiet) {
      kind_ = kQuiet;
      return 0;
    }
    if (kind != kind_) {
      kind_ = kind;
      since_ = now;
      often_ = true;
    } else {
      if (now - since_ >= kOftenFor) often_ = false;
      if (now - lastAt_ < (often_ ? kMinute : seldom(kind))) return 0;
    }
    lastAt_ = now;
    return kind;
  }

 private:
  int kind_ = kQuiet;
  bool often_ = false;
  uint32_t since_ = 0, lastAt_ = 0;
};

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

}  // namespace battery
