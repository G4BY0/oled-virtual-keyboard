// example_01, with external keys

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <VirtualKeyboard.hpp>

//-------------------------------
//Common display SSD1306 settings
//-------------------------------

/* Uncomment the initialize the I2C address , uncomment only one, If you get a totally blank screen try the other*/
#define i2c_Address 0x3c //initialize with the I2C addr 0x3C Typically eBay OLED's
//#define i2c_Address 0x3d //initialize with the I2C addr 0x3D Typically Adafruit OLED's
#define SERIAL_BAUD_RATE 115200

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET -1    // QT-PY / XIAO
Adafruit_SSD1306 display = Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


//---------------------------------------------------------------------------
//  HERE!! DEFINE YOUR FUNCTIONS TO KNOW HOW TO CALL THE KEYS!!!
//---------------------------------------------------------------------------


// ARDUINO UNO PINOUT
namespace PIN{
  namespace BUTTON{
    #if defined( ARDUINO_AVR_UNO )
    const uint8_t UP    = 7;
    const uint8_t DOWN  = 6;
    const uint8_t LEFT  = 5;
    const uint8_t RIGHT = 4;
    const uint8_t ENTER = 3;
    const uint8_t BACK  = 2;
    #elif defined( ARDUINO_AVR_MEGA2560 ) || defined( ARDUINO_AVR_MEGA1280 )
    const uint8_t UP    = 7;
    const uint8_t DOWN  = 6;
    const uint8_t LEFT  = 5;
    const uint8_t RIGHT = 4;
    const uint8_t ENTER = 3;
    const uint8_t BACK  = 2;
    #elif defined( ESP32 ) 
    const uint8_t UP    = 7;
    const uint8_t DOWN  = 6;
    const uint8_t LEFT  = 5;
    const uint8_t RIGHT = 4;
    const uint8_t ENTER = 3;
    const uint8_t BACK  = 2;
    #elif defined( ESP8266 )
    const uint8_t UP    = 7;
    const uint8_t DOWN  = 6;
    const uint8_t LEFT  = 5;
    const uint8_t RIGHT = 4;
    const uint8_t ENTER = 3;
    const uint8_t BACK  = 2;
    #elif defined(STM32F1) || defined(STM32F103xB)                            
    const uint8_t UP    = PA0;
    const uint8_t DOWN  = PA1;
    const uint8_t LEFT  = PA2;
    const uint8_t RIGHT = PA3;
    const uint8_t ENTER = PA4;
    const uint8_t BACK  = PA5;
    #elif defined(ARDUINO_AVR_LEONARDO) || defined(ARDUINO_AVR_MICRO) || defined(ARDUINO_AVR_PROMICRO)
    const uint8_t UP    = 7;
    const uint8_t DOWN  = 6;
    const uint8_t LEFT  = 5;
    const uint8_t RIGHT = 4;
    const uint8_t ENTER = 9;
    const uint8_t BACK  = 8;

    #elif defined(ARDUINO_TEENSY41)
    const uint8_t UP    = 2;
    const uint8_t DOWN  = 3;
    const uint8_t LEFT  = 4;
    const uint8_t RIGHT = 5;
    const uint8_t ENTER = 6;
    const uint8_t BACK  = 7;

    #elif defined(ARDUINO_RASPBERRY_PI_PICO)
    const uint8_t UP    = 6;
    const uint8_t DOWN  = 7;
    const uint8_t LEFT  = 8;
    const uint8_t RIGHT = 9;
    const uint8_t ENTER = 10;
    const uint8_t BACK  = 11;

    #elif defined(SEEED_XIAO_SAMD21)
    const uint8_t UP    = 0;
    const uint8_t DOWN  = 1;
    const uint8_t LEFT  = 2;
    const uint8_t RIGHT = 3;
    const uint8_t ENTER = 4;
    const uint8_t BACK  = 5;

    #elif defined(ARDUINO_XIAO_ESP32C3)
    const uint8_t UP    = 2;
    const uint8_t DOWN  = 3;
    const uint8_t LEFT  = 4;
    const uint8_t RIGHT = 5;
    const uint8_t ENTER = 0;
    const uint8_t BACK  = 1;

    #elif // DEFINE YOUR PINOUTS!!!
    const uint8_t UP    = ;
    const uint8_t DOWN  = ;
    const uint8_t LEFT  = ;
    const uint8_t RIGHT = ;
    const uint8_t ENTER = ;
    const uint8_t BACK  = ;
    #endif

  }
  namespace I2C{
    #if defined( ARDUINO_AVR_UNO )                                            
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;
    #elif defined( ARDUINO_AVR_MEGA2560 ) or defined( ARDUINO_AVR_MEGA1280 )  
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;
    #elif defined( ESP32 )                                                    
    //TODO: CHECK THIS VALUES BUT REAL
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;
    #elif defined( ESP8266 )                                                  
    //TODO: CHECK THIS VALUES BUT REAL
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;
    #elif defined(STM32F1) || defined(STM32F103xB)                         
    const uint8_t SDA = PB7;
    const uint8_t SCL = PB6;
    #elif defined(ARDUINO_AVR_LEONARDO) || defined(ARDUINO_AVR_MICRO) || defined(ARDUINO_AVR_PROMICRO)
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;

    #elif defined(ARDUINO_TEENSY41)
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;

    #elif defined(ARDUINO_RASPBERRY_PI_PICO)
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;

    #elif defined(SEEED_XIAO_SAMD21)
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;

    #elif defined(ARDUINO_XIAO_ESP32C3)
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;
    #elif // DEFINE YOUR PINOUTS!!!
    .
    const uint8_t SDA = SDA;
    const uint8_t SCL = SCL;
    #endif
  }
}



//* You can define as you like, If you want to set different functinons you can
//! By default is set: `1`. For only one function: `2`
#define FUNCTION_DEFINITION 1 // This settups all the buttoms with the same debounce time
//#define FUNCTION_DEFINITION 2 // This settups all the buttoms with different debounce time

bool read_buttom_UP()   { return !digitalRead( PIN::BUTTON::UP    ); }

bool read_button_DOWN() { return !digitalRead( PIN::BUTTON::DOWN  ); }

bool read_button_LEFT() { return !digitalRead( PIN::BUTTON::LEFT  ); }

bool read_button_RIGHT(){ return !digitalRead( PIN::BUTTON::RIGHT ); }

bool read_button_ENTER(){ return !digitalRead( PIN::BUTTON::ENTER ); }

bool read_button_BACK() { return !digitalRead( PIN::BUTTON::BACK  ); }

#if (FUNCTION_DEFINITION == 1)

//* If you want to set diferent delay debounce time, you also can
#define DEBOUNCE_TIME 250000L // 250000 Microseconds == 250 Miliseconds

#define MAXIMUM_CHARACTERS 50
Key up    (Key::UP,     read_buttom_UP,          DEBOUNCE_TIME);
Key down  (Key::DOWN,   read_button_DOWN,        DEBOUNCE_TIME);
Key left  (Key::LEFT,   read_button_LEFT,        DEBOUNCE_TIME);
Key right (Key::RIGHT,  read_button_RIGHT,       DEBOUNCE_TIME);
Key enter (Key::ENTER,  read_button_ENTER,       DEBOUNCE_TIME);
Key back  (Key::BACK,   read_button_BACK,        DEBOUNCE_TIME);

#endif

#if (FUNCTION_DEFINITION == 2)

//* If you want to set diferent delay debounce time, you also can
#define DEBOUNCE_TIME_UP    240000L   // 240000 Microseconds == 240 Miliseconds
#define DEBOUNCE_TIME_DOWN  230000L   // 230000 Microseconds == 230 Miliseconds
#define DEBOUNCE_TIME_LEFT  220000L   // 220000 Microseconds == 220 Miliseconds
#define DEBOUNCE_TIME_RIGHT 210000L   // 210000 Microseconds == 210 Miliseconds
#define DEBOUNCE_TIME_ENTER 200000L   // 200000 Microseconds == 200 Miliseconds
#define DEBOUNCE_TIME_BACK  190000L   // 190000 Microseconds == 190 Miliseconds

Key Up    (Key::UP,     read_buttom_UP,          DEBOUNCE_TIME_UP   );
Key Down  (Key::DOWN,   read_button_DOWN,        DEBOUNCE_TIME_DOWN );
Key Left  (Key::LEFT,   read_button_LEFT,        DEBOUNCE_TIME_LEFT );
Key Right (Key::RIGHT,  read_button_RIGHT,       DEBOUNCE_TIME_RIGHT);
Key Enter (Key::ENTER,  read_button_ENTER,       DEBOUNCE_TIME_ENTER);
Key Back  (Key::BACK,   read_button_BACK,        DEBOUNCE_TIME_BACK );

#endif

KeyBoard keyboard( up, down, left, right, enter, back );

VirtualKeyboard<Adafruit_SSD1306> virtualKeyboard(display, keyboard, WHITE, MAXIMUM_CHARACTERS);

void setup() {
 
  Serial.begin(SERIAL_BAUD_RATE);

  while (!Serial); // wait to be available

  pinMode(PIN::BUTTON::UP   , INPUT_PULLUP);
  pinMode(PIN::BUTTON::DOWN , INPUT_PULLUP);
  pinMode(PIN::BUTTON::LEFT , INPUT_PULLUP);
  pinMode(PIN::BUTTON::RIGHT, INPUT_PULLUP);
  pinMode(PIN::BUTTON::ENTER, INPUT_PULLUP);
  pinMode(PIN::BUTTON::BACK , INPUT_PULLUP);


  #if defined ( __AVR__ )
  // Not needed to init Wire
  #elif defined ( ESP32 ) ||defined ( ESP8266 )
  Wire.begin( PIN::I2C::SDA , PIN::I2C::SCL );

  #elif defined(STM32F1) || defined(STM32F103xB)                          
  Wire.begin( PIN::I2C::SDA , PIN::I2C::SCL );

  #elif // IF YOUR BOARD NEEDS TO BE INIT Wire, then do it!!!
  .
  #endif

  if (!display.begin(SSD1306_SWITCHCAPVCC, i2c_Address)) {
  
    Serial.println(F("SSD1306 allocation failed"));
  
    for (;;); // Don't proceed, loop forever
  
  }

  
}

void loop() {
  
  // Making sure about to write in the right color
  display.setTextColor( SSD1306_WHITE );

  Serial.print("Example of Writing with this keyboard: ");
  Serial.println(   virtualKeyboard.run()   );

}


