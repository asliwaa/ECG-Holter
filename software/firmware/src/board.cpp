// Pin-level access to the device.
#include <Arduino.h>
#include <driver/gpio.h>
#include "board.h"

namespace board 
{
// GPIO numbers from the schematic
constexpr uint8_t PIN_BOOT = 0;     // BOOT button
constexpr uint8_t PIN_ECG = 4;      // ECG module output
constexpr uint8_t PIN_LO_LA = 7;    // ECG module LO+
constexpr uint8_t PIN_VBAT = 9;     // Battery voltage
constexpr uint8_t PIN_VBUS = 10;    // USB voltage
constexpr uint8_t PIN_LO_RA = 15;   // ECG module LO-
constexpr uint8_t PIN_SDN = 16;     // ECG module SDN (shutdown, active low)
constexpr uint8_t PIN_LED = 21;     // status LED (D3)

// prepareSleep() holds these pins in deep sleep using gpio_hold_en()
// which doeas that only on RTC pins (0-21).
static_assert(PIN_SDN <= 21 && PIN_LED <= 21, "SDN and LED must be RTC GPIOs (0-21)");

void gpioInit() 
{
    // Released button is not connected to anything.
    pinMode(PIN_BOOT, INPUT_PULLUP);    
    // Push-pull output from ECG module, no pull-up needed.
    pinMode(PIN_LO_LA, INPUT);          
    pinMode(PIN_LO_RA, INPUT);
    // pinMode() comes first, Arduino 3.x ignores digitalWrite()
    // if a pin is not yet set as GPIO.
    pinMode(PIN_SDN, OUTPUT);
    digitalWrite(PIN_SDN, LOW);
    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);
}

bool bootPressed() 
{
    return digitalRead(PIN_BOOT) == LOW;
}

uint16_t ecgRaw()
{
    return analogRead(PIN_ECG);
}

bool leadOffLa() 
{
    return digitalRead(PIN_LO_LA) == HIGH;
}

bool leadOffRa() 
{
    return digitalRead(PIN_LO_RA) == HIGH;
}

void ecgPower(bool on)
{
    digitalWrite(PIN_SDN, on ? HIGH : LOW);
}

void statusLed(bool on)
{
    digitalWrite(PIN_LED, on ? HIGH : LOW);
}

// Divider factors measured using a multimeter.
// Battery: Least squares over 5 points -> 2.0226, error within +-6mV.
// USB: one point -> 2.050, one point is enough, vbus only decides if usb is present.
constexpr uint32_t BATTERY_FACTOR_PER_MILLE = 2023;
constexpr uint32_t USB_FACTOR_PER_MILLE = 2050;

uint16_t batteryMillivolts()
{
    return analogReadMilliVolts(PIN_VBAT) * BATTERY_FACTOR_PER_MILLE / 1000;
}

uint16_t usbMillivolts()
{
    return analogReadMilliVolts(PIN_VBUS) * USB_FACTOR_PER_MILLE / 1000;
}

void prepareSleep()
{
    ecgPower(false);
    statusLed(false);
    // Latch both pins low to prevent floating in deep sleep
    gpio_hold_en(static_cast<gpio_num_t>(PIN_SDN));
    gpio_hold_en(static_cast<gpio_num_t>(PIN_LED));
}

} // namespace board
