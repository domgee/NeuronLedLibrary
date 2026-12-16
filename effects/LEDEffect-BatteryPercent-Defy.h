/* LEDEffect-BatteryPercent-Defy - LED effect that shows the battery percentage on ten digit keys.
 * Copyright (C) 2026  DygmaLabs, S. L.
 *
 * This program is free software: you can redistribute it and/or modify it under
 * the terms of the GNU General Public License as published by the Free Software
 * Foundation, version 3.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program. If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <stdint.h>

#include "kbd_core.h"
#include "LEDEffect.h"

/* Keep this header free of keyscanner communication includes, like LEDEffect-Custom-Defy.h */

#define LED_BATTERY_PERCENT_DIGITS          10
#define LED_BATTERY_PERCENT_BACKGROUND_OFF  16      /* Background value that shows unused keys as off */

typedef struct
{
    uint8_t led[LED_BATTERY_PERCENT_DIGITS];    /* Backlight LED index of each digit 0..9 */
    uint8_t tens;                               /* Palette index 0..15 */
    uint8_t ones;                               /* Palette index 0..15 */
    uint8_t both;                               /* Palette index 0..15, for a tens digit equal to the ones digit */
    uint8_t background;                         /* Palette index 0..15, or LED_BATTERY_PERCENT_BACKGROUND_OFF */
} led_battery_percent_t;

class LEDPalette;

/* Shows the percentage through the last layer slot on the keyscanner, which restore() puts back */
class LEDBatteryPercentEffect : public LEDEffect
{
  public:
    LEDBatteryPercentEffect( void ) : LEDEffect( LED_EFFECT_TYPE_BATTERY_PERCENT ) {}

    void init( LEDPalette * p_LEDPalette );
    void set( uint8_t percent, const led_battery_percent_t & view );

    void activate() final;
    void restore( void );
    bool_t overlay_sent( void );

  private:
    LEDPalette * p_LEDPalette_ = nullptr;

    uint8_t percent_ = 0;
    led_battery_percent_t view_ = {};

    uint8_t blanked_ = 0xFF;            /* Palette index sent as black to the keyscanner, 0xFF for none */
    bool_t overlay_sent_ = false;
};

extern class LEDBatteryPercentEffect LEDBatteryPercentEffect;
