#pragma once

#include <Arduino.h>

#include "Key.h"

#define PRESSED     true              //A key is in PRESSED state
#define NOT_PRESSED false             //A key is not in PRESSED state

/*! \brief Used to check if they are pressed or not*/
class KeyBoard{
public:
    /*! \brief Interface needed to interact with `VirtualKeyboard`
        \param up       Key for going UP
        \param down     Key for going Down
        \param left     Key for going Left
        \param right    Key for going Right
        \param enter    Key for going Enter
        \param back     Key for going back (In VirtualKeyboard for Exit)
    */
    KeyBoard(Key& up, Key& down, Key& left, Key& right, Key& enter, Key& back);

    Key& UP;
    Key& DOWN;
    Key& LEFT;
    Key& RIGHT;
    Key& ENTER;
    Key& BACK;

    /*! \brief Check if it's pressed or not
        \return `true` if it was pressed, else `false` */
    bool isPressed(Key& key);

private:
    // Just work with micros_type because is needed to know the resolution of that unsigned int. You can see in `debounceTimeManager( Key& key , micros_t& lastCheckpointTime)`
    using micros_t = decltype(micros());

    /*! \brief Used to handle debounceTime of keys in `debounceTimeManager( Key& key , micros_t& lastCheckpointTime)`
      \details needed vars defined of `constructor class`
    */ 
    struct lastCheckpointTime_t {

      micros_t UP;
      micros_t DOWN;
      micros_t LEFT;
      micros_t RIGHT;
      micros_t ENTER;
      micros_t BACK;

    } lastCheckpointTime{};

    /*! \brief Checks if the keys are correctly pressed or not
      \param key key about to check
      \param lastCheckpointTime last time when key was pressed. 
      \details If is pressed `true` and `lastCheckpointTime` will be replaced for NOW time. Else `false`.
      \details Compare between time of key and `millis()` from `Arduino.h` */
    bool debounceTimeManager( Key& key , micros_t& lastCheckpointTime);


};