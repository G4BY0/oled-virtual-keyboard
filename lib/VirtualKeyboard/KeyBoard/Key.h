#ifndef KEY_H
#define KEY_H

#include <Arduino.h>

#define DEFAULT_DELAY_KEY 200000


/**
 * @brief Represents a single button/key with customizable read logic and debouncing.
 */
class Key {
public:

    /**
     * @brief Enum representing the button type.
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
     * @brief Function pointer type for reading button state.
     * Should return true when the button is currently pressed.
     */
    typedef bool (*ReadFunc)();

    /**
     * @brief Constructs a Key object.
     * 
     * @param key The type of the key (e.g., UP, DOWN, ENTER...).
     * @param readFunc A function that returns true if the key is currently being pressed.
     * @param debounceDelay Time in microseconds to wait between valid presses (debouncing).
     */
    Key(Type key, ReadFunc readFunc, unsigned long debounceDelay = DEFAULT_DELAY_KEY);


    /**
     * @brief Checks if the key has been pressed, respecting the debounce delay.
     * 
     * @return `true` if the key is currently pressed and enough time has passed since the last valid press.
     * @return `false` otherwise.
     */
    bool push();

    /**
     * @brief Returns the type of this key.
     * 
     * @return Type Enum value representing the key type.
     */
    Type getType( void ) const;

    /**
     * @brief Sets the debounce delay.
     * 
     * @param delay Time in microseconds between accepted presses (debounce time).
     */
    void setDelay(unsigned long long delay);

    /**
     * @brief Gets the debounce delay in Miliseconds.
     * 
     * @param key key you are talking about.
     * @return delay of the `key` given.
     */
    double getDelayMilliSeconds( void ) const;

    /**
     * @brief Gets the debounce delay in Microseconds.
     * 
     * @param key key you are talking about.
     * @return delay of the `key` given.
     */
    double getDelayMicroSeconds( void ) const;


private:
    Type type_;
    ReadFunc readFunc_;
    unsigned long long delay_;
    unsigned long long lastPressTime_;
};

#endif // KEY_H
