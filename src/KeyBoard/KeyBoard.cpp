// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0

#include "KeyBoard.hpp"

namespace ovk {

KeyBoard::KeyBoard( Key& up, Key& down, Key& left, Key& right, Key& enter, Key& back) :
    UP(up), DOWN(down),
    LEFT(left), RIGHT(right),
    ENTER(enter), BACK(back) {

}

bool KeyBoard::isPressed(Key& key){

    // Each key keeps its own debounce timer (see `Key::push()`).
    return key.push();

}

} // namespace ovk
