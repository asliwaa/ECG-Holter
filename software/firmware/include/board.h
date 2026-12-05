/// @file board.h
/// @brief Pin-level access to the device.
///
/// The only module that knows direct GPIO numbers.

#pragma once
#include <cstdint>

namespace board 
{
/// @brief Initializes all pins. ECG module and status LED are off.
void gpioInit();

/// @brief BOOT button state (IO0).
/// @return True while button is pressed.
bool bootPressed();

/// @brief Reads raw ECG sample (IO4).
/// @return ADC value (0-4095), not millivolts. 
uint16_t ecgRaw();

/// @brief State of the LA electrode (IO7).
/// @return True when electrode is disconnected.
bool leadOffLa();

/// @brief State of the RA electrode (IO15).
/// @return True when electrode is disconnected.
bool leadOffRa();

/// @brief Turn the ECG module on/off (IO16, active low).
/// @param on True: ECG module runs. False: ECG module shutdown.
void ecgPower(bool on);

/// @brief Switches the green status LED (IO21).
/// @param on True: LED is on. False: LED is off.
void statusLed(bool on);

/// @brief Battery voltage through a 100k/100k divider (IO9).
/// @return Millivolts.
uint16_t batteryMillivolts();

/// @brief USB voltage through a 100k/100k divider (IO10).
/// @return Millivolts.
uint16_t usbMillivolts();

/// @brief Prepares pins for deep sleep: ECG module shut down and status LED off,
/// both held during sleep (pins lose their state otherwise).
void prepareSleep();

} //namespace board