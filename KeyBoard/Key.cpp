#include "Key.h"

Key::Key(Type key, ReadFunc readFunc, unsigned long debounceDelay)
        : type_(key), readFunc_(readFunc), delay_(debounceDelay), lastPressTime_(0) {}

bool Key::push() {
    if (readFunc_ && readFunc_()) {
        unsigned long now = micros();
        if (now - lastPressTime_ >= delay_) {
            lastPressTime_ = now;
            return true;
        }
    }
    return false;
}

Key::Type Key::getType( void ) const {
    return type_;
}



void Key::setDelay(unsigned long long delay) {
    delay_ = delay;
}


double Key::getDelayMilliSeconds( void ) const {
    return ( delay_/1000U ); // Convertion from microseconds to milliseconds
}

double Key::getDelayMicroSeconds( void ) const {
    return delay_;
}



#undef DEFAULT_DELAY_KEY