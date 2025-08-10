#ifndef VIRTUALKEYBOARD_H
#define VIRTUALKEYBOARD_H

#include <Arduino.h>

#include "Keyboard/KeyBoard.hpp"
#include "Cursor.h"

#define FINISHED                    true  //the buffered string is in FINISHED state
#define NOT_FINISHED                false //the buffered string is not in FINISHED state

#define CANCELLED                   true  //the execution of the keyboard was cancelled
#define NOT_CANCELLED               false //the execution of the keyboard was not cancelled

#define X_DISPLACEMENT_LAYOUT       1     // Just draw the layout with a short space between screen border
#define Y_DISPLACEMENT_LAYOUT       35    // Just draw the layout with a short space between screen border


#define DEFAULT_MAXIMUM_CHARACTERS  30    // By default is pushed to a maximum characters in string buffer

#define DEFAULT_CHARACTER_SIZE_X    6     // Pixels in X used to display 1 character
#define DEFAULT_CHARACTER_SIZE_Y    8     // Pixels in Y used to display 1 character
#define DEFAULT_CHARACTER_SCALE     1     // Multiplier of scale of characetwrs


// UI
#define MAX_COLUMNS                 9     // Maximum columns
#define MAX_ROWS                    4     // Maximum rows
#define MAX_CHAR_TO_SHOW_PER_ROW    21    // Only 21 chars shown in a row in the virtual keyboard (calculated to be in his position)

/*! \brief Writer of string in a virtual keyboard managed by the user
    \note The keys are used for the movement in the keyboard.
    \note Light powerfull design for keyboard controlled by user with keys controlled by him
    \note The object of DisplayType received, must have: (Like ADAFRUIT_SSD1306, ADAFRUIT_SH110X libraries, same methods)
    \note
    - displayOBJ.display( void )                                                    -> to push buffered instruction

    - displayOBJ.clearDisplay( void )                                               -> to clear the complete display

    - displayOBJ.setCursor(int,int)                                                 -> to force a position of the cursor

    - displayOBJ.println(char || int || char* || String || __FlashStringHelper)     -> to print an entire line of characters

    - displayOBJ.setTextSize(int)                                                   -> to set a scale of characters

    - display.drawLine(int(coord), int(coord), int(coord), int(coord), int(colour)) -> to set a scale of characters in the correct colour to be shown

    - display.setTextColor( int(colour) );                                          -> to set the right colour to be shown
*/
template <typename DisplayType> 
class VirtualKeyboard {

public:

  /*! \brief Constructor 
      \param display        Display object (e.g. SSD1306 or SH110X)
      \param _keyboard      Keyboard with the set of keys needed (UP, DOWN, LEFT, RIGHT, ENTER, BACK)
      \param enabledColour  Colour that needs the screen to show all features
      \param MAX_CHARACTERS Set a maximum of characters permitted for the string to be return by the keyboard. If its `0` it works (by default it's limited to `DEFAULT_MAXIMUM_CHARACTERS`)
      
  */
  VirtualKeyboard(  DisplayType&        display , 
                    KeyBoard&           _keyboard,
                    const uint16_t      enabledColour,
                    const uintmax_t     MAX_CHARACTERS  =  DEFAULT_MAXIMUM_CHARACTERS);

  /*! \brief Execute the process to be handled with user
      \return string selected by the user
      \note If the execution is cancelled (by the user or by another thing), returns 'NULL' */
  String run      ( void );

  ~VirtualKeyboard( void );
   
  /*! \brief To know about if this string was cancelled writting or not
      \return `NOT_CANCELLED` if it was cancelled, `CANCELLED` if not*/
  bool isCancelled( void );


private:        

  /*! \brief Just set up some settings, because it can be reused the utility of the keyboard */
  void init( void );

  /*! \brief handler of frames*/
  void handlerFrame     ( void );

  /*! \brief handler of pressed keys
      \return `PRESSED` if anyone was pressed. If not: `NOT_PRESSED` 
      \details manipulates flags to know about `ENTER` and `BACK` keys*/
  bool handlerKeys      ( void );

  /*! \brief Draws in screen the keyboard */
  void drawUI         ( void );

  /*! \brief Draws in screen the current string in screen */
  void drawStringBuffer ( void );

  /*! \brief Draws in screen the current amount of charts that buffer has
      \details Without `\0` */
  void drawQuantityOfChars ( void );

  /*! \brief Draws in screen the current buffer is fulled  */
  void drawBufferisFulled ( void );

  /*! \brief Draws in screen the vertical bar next where the string buffer is showed
      \param positionBar Means where it will be the bar (right of the position of the current char) */
  void drawVerticalBar      ( const uint64_t positionBar );

  /*! \brief Draws in screen the page margins */
  void drawUIRectangle      ( void );

  /*! \brief Draws in screen the special options */
  void drawUISpecialOption  ( void );

  /*! \brief Draws in screen the layout */
  void drawUILayout         ( void );

  /*! \brief Limit cursor from edges of the keyboard */
  void cursorLimit          ( void );

  /*! \brief Draws in screen a box to recognize where the cursor at */
  void drawCursorBox        ( void );
  
  /*! \brief Handles the management of string */
  void bufferManager        ( void );

  /*! \brief Handles the management of string in Lower Case Layout */
  void lowerCaseLettersManagement( void );

  /*! \brief Handles the management of string in Upper Case Layout */
  void upperCaseLettersManagement( void );

  /*! \brief Handles the management of string in Symbols and Numbers Layout */
  void symbolsAndNumbersManagement( void );

  

  /*! \brief Check if's buffer fulled or not
      \details only works when it's limited. If it's limited, it always returns `false`
      \return `true`  if is already fulled.
      \return `false` if not. */
  bool isFulled             ( void );

  /*! \brief object used to work with display*/
  DisplayType& display;

  // Needed to know about displacement in screen
  KeyBoard keyboard;

  // Maximum characters for keyboard string
  uintmax_t MAX_CHARACTERS; 

  //-------------------FLAGS---------------------

  // Flag to know about if it's in lowerCase mode
  bool letters      = true;

  // Flag to know about if it's in UpperCase mode
  bool capitalize   = false;

  // Flag to know about if `Enter` key was pressed
  bool select       = false;

  // Flag to know about if the process was cancelled or not
  bool cancelled    = false;

  // Flag to know about if the buffer is limited to a maximum of bytes or not
  bool limitedToMaximum    = false;

  // Manage cursor controlled by user.
  Cursor cursor; 

  //Buffer string to know about changes that user do when it's running `VirtualKeyboard`
  String string;

  // Flag used to know about if it´s already finished or not
  bool finishProcess;
  
  /*! \brief Shows information about how many pixels skips the cursor*/
  struct AmountOfPixels{

    const uint16_t PIXELS_ONE_COLUMN; // Number of pixels to skip per column
    const uint16_t PIXELS_ONE_ROW;    // Number of pixels to skip per row

    AmountOfPixels(const uint16_t pixelsOneColumn, const uint16_t pixelsOneRow)
      : PIXELS_ONE_COLUMN(pixelsOneColumn), PIXELS_ONE_ROW(pixelsOneRow) {}

  } amountOfPixels;

  /*! \brief Shows information about characters to display*/
  struct CharacterPrintableSettings{

    using type = char;                // Type of character (example: UTF-8, UTF-16, etc) TODO: FUTURE TOOLS WILL BE MORE CUSTOM!!!
    const uint16_t CHARACTER_SIZE_X;  // Number of pixels in X used to screen a character
    const uint16_t CHARACTER_SIZE_Y;  // Number of pixels in Y used to screen a character
    const uint16_t CHARACTER_SCALE;   // Multiplier of characters size
    const uint16_t ENABLED_COLOUR;    // colour to successfully print

    CharacterPrintableSettings(const uint16_t charSizeX,const uint16_t charSizeY,const uint16_t charScale, const uint16_t enabledColour)
      : CHARACTER_SIZE_X(charSizeX), CHARACTER_SIZE_Y(charSizeY), CHARACTER_SCALE(charScale), ENABLED_COLOUR(enabledColour)  {}

  } characterPrintableSettings;
  
 

  /*! \brief indicates where the verticalBar is at in coordinates*/
  struct VerticalBarCoordinates{
    int32_t x;
    int32_t y;
  } verticalBarCoordinates;

};


#include "VirtualKeyboard.tpp"

#endif //VIRTUALKEYBOARD_HPP