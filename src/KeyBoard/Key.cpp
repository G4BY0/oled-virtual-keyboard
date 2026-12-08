// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0

#include "Key.h"

namespace ovk {

Key::Key(Type key, ReadFunc readFunc, unsigned long debounceDelay)
        : type_(key), readFunc_(readFunc), delay_(debounceDelay), lastPressTime_(0) {}

bool Key::push() {
    if (readFunc_ && readFunc_()) {
        const unsigned long now = micros();
        if (now - lastPressTime_ >= delay_) { // Unsigned math: safe when micros() overflows
            lastPressTime_ = now;
            return true;
        }
    }
    return false;
}

Key::Type Key::getType( void ) const {
    return type_;
}

void Key::setDelay(unsigned long delay) {
    delay_ = delay;
}

unsigned long Key::getDelayMilliSeconds( void ) const {
    return delay_ / 1000UL; // Conversion from microseconds to milliseconds
}

unsigned long Key::getDelayMicroSeconds( void ) const {
    return delay_;
}

} // namespace ovk
