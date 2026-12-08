// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0

#ifndef OVK_KEY_H
#define OVK_KEY_H

#include <Arduino.h>

namespace ovk {

/// Default time between two accepted presses of a key, in microseconds (200 ms).
constexpr unsigned long kDefaultKeyDelayUs = 200000UL;

/**
 * @brief A single input (button, joystick direction, encoder step...) with its own read
 *        function and debounce time.
 */
class Key {
public:

    /**
     * @brief Role of the key inside the virtual keyboard.
     */
    enum Type : uint8_t {
        UP,
        DOWN,
        LEFT,
        RIGHT,
        ENTER,
        BACK
    };

    /**
     * @brief Function that reads the input. It must return `true` while the key is pressed.
     *        Plain functions and lambdas without captures can be used.
     */
    typedef bool (*ReadFunc)();

    /**
     * @brief Constructs a Key object.
     *
     * @param key           Role of the key (UP, DOWN, LEFT, RIGHT, ENTER or BACK).
     * @param readFunc      Function that returns `true` while the key is pressed.
     * @param debounceDelay Minimum time between two accepted presses, in microseconds.
     *                      It works as debounce and as auto-repeat rate while the key is held.
     */
    Key(Type key, ReadFunc readFunc, unsigned long debounceDelay = kDefaultKeyDelayUs);

    /**
     * @brief Checks if the key has been pressed, respecting the debounce delay.
     *
     * @return `true` if the key is pressed and enough time has passed since the last accepted press.
     * @return `false` otherwise.
     */
    bool push();

    /**
     * @brief Returns the role of this key.
     */
    Type getType( void ) const;

    /**
     * @brief Sets the debounce delay.
     *
     * @param delay Time in microseconds between accepted presses.
     */
    void setDelay(unsigned long delay);

    /**
     * @brief Returns the debounce delay in milliseconds.
     */
    unsigned long getDelayMilliSeconds( void ) const;

    /**
     * @brief Returns the debounce delay in microseconds.
     */
    unsigned long getDelayMicroSeconds( void ) const;

private:
    Type type_;
    ReadFunc readFunc_;
    unsigned long delay_;
    unsigned long lastPressTime_;
};

} // namespace ovk

#endif // OVK_KEY_H
