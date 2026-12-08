// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0

#ifndef OVK_KEYBOARD_HPP
#define OVK_KEYBOARD_HPP

#include <Arduino.h>

#include "Key.h"

namespace ovk {

/*! \brief The six keys used to drive a `VirtualKeyboard`. */
class KeyBoard {
public:
    /*! \brief Groups the keys needed by `VirtualKeyboard`.
        \param up       Key that moves the cursor up
        \param down     Key that moves the cursor down
        \param left     Key that moves the cursor left
        \param right    Key that moves the cursor right
        \param enter    Key that types the selected character or runs the selected option
        \param back     Key that cancels the keyboard
    */
    KeyBoard(Key& up, Key& down, Key& left, Key& right, Key& enter, Key& back);

    Key& UP;
    Key& DOWN;
    Key& LEFT;
    Key& RIGHT;
    Key& ENTER;
    Key& BACK;

    /*! \brief Checks a key, applying its debounce time.
        \return `true` if it was pressed, else `false` */
    bool isPressed(Key& key);
};

} // namespace ovk

#endif // OVK_KEYBOARD_HPP
