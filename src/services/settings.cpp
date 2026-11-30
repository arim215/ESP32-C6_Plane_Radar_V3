#include "services/settings.h"

#include <Preferences.h>

#include <algorithm>

#include "config.h"

namespace services::settings {

namespace {

constexpr char kPrefsNamespace[] = "planeradar";
constexpr char kKeyGround[] = "showGnd";
constexpr char kKeySource[] = "feedSrc";
constexpr char kKeyLabels[] = "maxLbl";
constexpr char kKeySwap[] = "swapRB";
constexpr char kKeyPower[] = "wifiPwr";
constexpr char kKeyType[] = "showTyp";
constexpr char kKeyAlt[] = "showAlt";
constexpr char kKeySpeed[] = "spdMode";
constexpr char kKeyBright[] = "bright";

bool s_show_ground = false;
FeedSource s_source = FeedSource::kAuto;
uint8_t s_max_labels = kDefaultMaxLabels;
bool s_swap_red_blue = config::kDisplayRgbOrder;
WifiPower s_wifi_power = WifiPower::kAuto;
bool s_show_type = true;
bool s_show_alt = true;
SpeedMode s_speed_mode = SpeedMode::kOff;
uint8_t s_brightness = kBrightnessMax;

}  // namespace

void init() {
  Preferences prefs;
  if (!prefs.begin(kPrefsNamespace, true)) {
    return;
  }
  s_show_ground = prefs.getBool(kKeyGround, false);
  const uint8_t src = prefs.getUChar(kKeySource, 0);
  s_source = src < kFeedSourceCount ? static_cast<FeedSource>(src)
                                    : FeedSource::kAuto;
  const uint8_t labels = prefs.getUChar(kKeyLabels, kDefaultMaxLabels);
  s_max_labels = labels <= kMaxLabelsLimit ? labels : kDefaultMaxLabels;
  s_swap_red_blue = prefs.getBool(kKeySwap, config::kDisplayRgbOrder);
  const uint8_t power = prefs.getUChar(kKeyPower, 0);
  s_wifi_power = power < kWifiPowerCount ? static_cast<WifiPower>(power)
                                         : WifiPower::kAuto;
  s_show_type = prefs.getBool(kKeyType, true);
  s_show_alt = prefs.getBool(kKeyAlt, true);
  const uint8_t spd = prefs.getUChar(kKeySpeed, 0);
  s_speed_mode = spd < kSpeedModeCount ? static_cast<SpeedMode>(spd)
                                       : SpeedMode::kOff;
  const uint8_t bright = prefs.getUChar(kKeyBright, kBrightnessMax);
  s_brightness = std::min<uint8_t>(std::max<uint8_t>(bright, kBrightnessMin),
                                   kBrightnessMax);
  prefs.end();
}

uint8_t brightness() { return s_brightness; }

void setBrightness(uint8_t percent) {
  percent = std::min<uint8_t>(std::max<uint8_t>(percent, kBrightnessMin),
                              kBrightnessMax);
  if (percent == s_brightness) {
    return;
  }
  s_brightness = percent;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putUChar(kKeyBright, percent);
    prefs.end();
  }
}

bool showType() { return s_show_type; }

void setShowType(bool show) {
  if (show == s_show_type) {
    return;
  }
  s_show_type = show;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putBool(kKeyType, show);
    prefs.end();
  }
}

bool showAltitude() { return s_show_alt; }

void setShowAltitude(bool show) {
  if (show == s_show_alt) {
    return;
  }
  s_show_alt = show;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putBool(kKeyAlt, show);
    prefs.end();
  }
}

SpeedMode speedMode() { return s_speed_mode; }

void setSpeedMode(SpeedMode mode) {
  if (mode == s_speed_mode ||
      static_cast<uint8_t>(mode) >= kSpeedModeCount) {
    return;
  }
  s_speed_mode = mode;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putUChar(kKeySpeed, static_cast<uint8_t>(mode));
    prefs.end();
  }
}

bool showGround() { return s_show_ground; }

void setShowGround(bool show) {
  if (show == s_show_ground) {
    return;
  }
  s_show_ground = show;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putBool(kKeyGround, show);
    prefs.end();
  }
}

FeedSource feedSource() { return s_source; }

void setFeedSource(FeedSource source) {
  if (source == s_source ||
      static_cast<uint8_t>(source) >= kFeedSourceCount) {
    return;
  }
  s_source = source;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putUChar(kKeySource, static_cast<uint8_t>(source));
    prefs.end();
  }
}

uint8_t maxLabels() { return s_max_labels; }

void setMaxLabels(uint8_t count) {
  if (count > kMaxLabelsLimit) {
    count = kMaxLabelsLimit;
  }
  if (count == s_max_labels) {
    return;
  }
  s_max_labels = count;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putUChar(kKeyLabels, count);
    prefs.end();
  }
}

bool swapRedBlue() { return s_swap_red_blue; }

void setSwapRedBlue(bool swap) {
  if (swap == s_swap_red_blue) {
    return;
  }
  s_swap_red_blue = swap;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putBool(kKeySwap, swap);
    prefs.end();
  }
}

WifiPower wifiPower() { return s_wifi_power; }

void setWifiPower(WifiPower power) {
  if (power == s_wifi_power ||
      static_cast<uint8_t>(power) >= kWifiPowerCount) {
    return;
  }
  s_wifi_power = power;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.putUChar(kKeyPower, static_cast<uint8_t>(power));
    prefs.end();
  }
}

void reset() {
  s_show_ground = false;
  s_source = FeedSource::kAuto;
  s_max_labels = kDefaultMaxLabels;
  s_swap_red_blue = config::kDisplayRgbOrder;
  s_wifi_power = WifiPower::kAuto;
  s_show_type = true;
  s_show_alt = true;
  s_speed_mode = SpeedMode::kOff;
  s_brightness = kBrightnessMax;
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.remove(kKeyType);
    prefs.remove(kKeyAlt);
    prefs.remove(kKeySpeed);
    prefs.remove(kKeyBright);
    prefs.remove(kKeyPower);
    prefs.remove(kKeySwap);
    prefs.remove(kKeyGround);
    prefs.remove(kKeySource);
    prefs.remove(kKeyLabels);
    prefs.end();
  }
}

}  // namespace services::settings