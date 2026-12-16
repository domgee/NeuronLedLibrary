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

#include "LEDEffect-BatteryPercent-Defy.h"

#include "keyboard_config.h"
#include "LEDLayers.h"
#include "LEDPalette.h"
#include "LedModeSerializable-Layer.h"
#include "LedModeCommunication.h"

#define LED_BATTERY_PERCENT_LAYER       ( APP_LAYERS_CNT - 1 )
#define LED_BATTERY_PERCENT_COLOR_CNT   16
#define LED_BATTERY_PERCENT_NONE        0xFF

/* Use this translation unit's own copy of the static Layer serializable, so LEDLayers keeps its layer and fade settings */
class LEDBatteryPercentSender : public LedModeCommunication
{
  public:
    static void send( LedModeSerializable & led_mode )
    {
        sendLedMode( led_mode );
    }
};

void LEDBatteryPercentEffect::init( LEDPalette * p_LEDPalette )
{
    p_LEDPalette_ = p_LEDPalette;
}

void LEDBatteryPercentEffect::set( uint8_t percent, const led_battery_percent_t & view )
{
    percent_ = ( percent > 100 ) ? 100 : percent;
    view_ = view;
}

void LEDBatteryPercentEffect::activate( void )
{
    uint8_t map[APP_LEDS_CNT];
    uint8_t background = view_.background;
    uint8_t blank = LED_BATTERY_PERCENT_NONE;
    uint8_t tens_digit;
    uint8_t ones_digit;
    uint16_t i;

    if( p_LEDPalette_ == nullptr )
    {
        return;
    }

    /* Show Off through a palette index the digits do not use, black already or blanked on the keyscanner */
    if( background >= LED_BATTERY_PERCENT_BACKGROUND_OFF )
    {
        background = LED_BATTERY_PERCENT_NONE;

        for( i = LED_BATTERY_PERCENT_COLOR_CNT; i-- > 0; )
        {
            if( i == view_.tens || i == view_.ones || i == view_.both )
            {
                continue;
            }

            if( blank == LED_BATTERY_PERCENT_NONE )
            {
                blank = i;
            }

            if( p_LEDPalette_->color_is_black( i ) == true )
            {
                background = i;
                blank = LED_BATTERY_PERCENT_NONE;
                break;
            }
        }

        if( background == LED_BATTERY_PERCENT_NONE )
        {
            background = blank;
        }
    }

    for( i = 0; i < APP_LEDS_CNT; i++ )
    {
        map[i] = background;
    }

    /* Always show two digits, with 100 as tens 1 and both 0 */
    if( percent_ >= 100 )
    {
        tens_digit = 1;
        ones_digit = 0;
    }
    else
    {
        tens_digit = percent_ / 10;
        ones_digit = percent_ % 10;
    }

    if( tens_digit == ones_digit )
    {
        if( view_.led[tens_digit] < APP_LEDS_CNT )
        {
            map[view_.led[tens_digit]] = view_.both;
        }
    }
    else
    {
        if( view_.led[tens_digit] < APP_LEDS_CNT )
        {
            map[view_.led[tens_digit]] = view_.tens;
        }

        if( view_.led[ones_digit] < APP_LEDS_CNT )
        {
            map[view_.led[ones_digit]] = ( percent_ >= 100 ) ? view_.both : view_.ones;
        }
    }

    /* Put back a color blanked earlier that is no longer the one to blank */
    if( blanked_ != LED_BATTERY_PERCENT_NONE && blanked_ != blank )
    {
        Packet packet{};
        packet.header.device = UNKNOWN;
        p_LEDPalette_->update_palette_piece( packet, blanked_, 1 );

        blanked_ = LED_BATTERY_PERCENT_NONE;
    }

    /* Send the blank every time, since palette writes and reconnects send the stored color again */
    if( blank != LED_BATTERY_PERCENT_NONE )
    {
        Packet packet{};
        packet.header.device = UNKNOWN;
        p_LEDPalette_->send_color_black( packet, blank );

        blanked_ = blank;
    }

    LEDLayers.send_map_backlight_layer( LED_BATTERY_PERCENT_LAYER, map );

    LedModeSerializable_Layer & led_mode = ledModeSerializableLayer;

    led_mode.layer = LED_BATTERY_PERCENT_LAYER;
    led_mode.fade_is_on = 0;

    LEDBatteryPercentSender::send( led_mode );

    overlay_sent_ = true;
}

void LEDBatteryPercentEffect::restore( void )
{
    if( overlay_sent_ == false && blanked_ == LED_BATTERY_PERCENT_NONE )
    {
        return;
    }

    if( blanked_ != LED_BATTERY_PERCENT_NONE && p_LEDPalette_ != nullptr )
    {
        Packet packet{};
        packet.header.device = UNKNOWN;
        p_LEDPalette_->update_palette_piece( packet, blanked_, 1 );
    }

    blanked_ = LED_BATTERY_PERCENT_NONE;

    /* Send the stored colors of the borrowed layer slot, then the caller activates the effect underneath */
    LEDLayers.send_map_backlight_layer( LED_BATTERY_PERCENT_LAYER, LEDLayers.layer_colormap_get( LED_BATTERY_PERCENT_LAYER )->data() );

    overlay_sent_ = false;
}

bool_t LEDBatteryPercentEffect::overlay_sent( void )
{
    return overlay_sent_;
}

class LEDBatteryPercentEffect LEDBatteryPercentEffect;
