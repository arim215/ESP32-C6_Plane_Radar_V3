#include "hardware/display.h"

#include <cmath>

#include "hardware/display_font.h"

LGFX tft;

namespace {
bool s_swap_red_blue = config::kDisplayRgbOrder;
uint8_t s_brightness_pct = 100;
bool s_display_ready = false;

/** Percent -> PWM duty. Squared, because the eye is far more sensitive to
 *  small changes at the dim end than at the bright end. */
uint8_t brightnessToDuty(uint8_t pct) {
  const float f = static_cast<float>(pct) / 100.0f;
  const long duty = lroundf(255.0f * f * f);
  return static_cast<uint8_t>(duty < 1 ? 1 : (duty > 255 ? 255 : duty));
}
}

void displayInit() {
  tft.init();
  tft.setRotation(0);
  tft.setBrightness(brightnessToDuty(s_brightness_pct));
  s_display_ready = true;
  tft.setTextWrap(false);
  displayFontInit();
}

void displaySetBrightness(uint8_t percent) {
  s_brightness_pct = percent > 100 ? 100 : (percent < 1 ? 1 : percent);
  if (s_display_ready) {
    tft.setBrightness(brightnessToDuty(s_brightness_pct));
  }
}

void displaySetSwapRedBlue(bool swap) { s_swap_red_blue = swap; }

bool displaySwapRedBlue() { return s_swap_red_blue; }

uint16_t displayColor(uint8_t r, uint8_t g, uint8_t b) {
  return s_swap_red_blue ? tft.color565(b, g, r) : tft.color565(r, g, b);
}