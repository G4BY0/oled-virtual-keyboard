#include "KeyBoard.hpp"


KeyBoard::KeyBoard( Key& up, Key& down, Key& left, Key& right, Key& enter, Key& back) :  
    UP(up), DOWN(down),                                                                                             
    LEFT(left), RIGHT(right),                                                                                                       
    ENTER(enter), BACK(back) {

}


bool KeyBoard::isPressed(Key& key){

    switch ( key.getType() ){

        case Key::BACK   : 
        return debounceTimeManager( key, lastCheckpointTime.BACK    );

        case Key::ENTER  :
        return debounceTimeManager( key, lastCheckpointTime.ENTER   );

        case Key::RIGHT  :
        return debounceTimeManager( key, lastCheckpointTime.RIGHT   );

        case Key::LEFT   :
        return debounceTimeManager( key, lastCheckpointTime.LEFT    );

        case Key::UP     :
        return debounceTimeManager( key, lastCheckpointTime.UP      );

        case Key::DOWN   :
        return debounceTimeManager( key, lastCheckpointTime.DOWN    );

    }

    return false; //Needed for compiling esp8266

}

bool KeyBoard::debounceTimeManager( Key& key , micros_t& lastCheckpointTime ) { 

  const micros_t now = micros();

  if( key.push() && ( ( now - lastCheckpointTime ) >= key.getDelayMicroSeconds() ) ){ // IT MEANTS THAT IS PRESSED!!!
    lastCheckpointTime = now;
    return PRESSED;
  }

  else{                                                                               // IT MEANTS THAT IS NOT PRESSED!!!
    return NOT_PRESSED;
  }

}


#undef PRESSED    
#undef NOT_PRESSED 