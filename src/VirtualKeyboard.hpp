// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0

#ifndef OVK_VIRTUAL_KEYBOARD_HPP
#define OVK_VIRTUAL_KEYBOARD_HPP

#include <Arduino.h>

#include "KeyBoard/KeyBoard.hpp"
#include "Cursor.h"

namespace ovk {

namespace detail {

constexpr size_t       kDefaultMaxCharacters = 30;  // Default maximum length of the typed text
constexpr uint16_t     kCharWidth            = 6;   // Pixels in X used to display 1 character
constexpr uint16_t     kCharHeight           = 8;   // Pixels in Y used to display 1 character
constexpr uint16_t     kTextScale            = 1;   // Multiplier of the character size

// UI
constexpr int32_t      kMaxColumns           = 9;   // Last column of the keyboard (special options)
constexpr int32_t      kMaxRows              = 4;   // Text row + 3 layout rows
constexpr unsigned int kCharsPerRow          = 21;  // Characters shown per row of the text box

} // namespace detail

/*! \brief On-screen keyboard for 128x64 monochrome displays, driven by six keys.
    \tparam DisplayType Display class. It must have the same methods as the Adafruit OLED drivers
            (e.g. `Adafruit_SSD1306`, `Adafruit_SH1106G`):
    - `display()`                                     -> to push the frame buffer to the screen
    - `clearDisplay()`                                -> to clear the frame buffer
    - `setCursor(int16_t x, int16_t y)`               -> to set the text position
    - `setTextSize(uint8_t)`                          -> to set the scale of the characters
    - `setTextColor(uint16_t)`                        -> to set the text colour
    - `print(...)` / `println(...)`                   -> to print text and numbers (`Print` interface)
    - `drawLine(x0, y0, x1, y1, colour)`              -> to draw the layout lines and the text cursor
    - `drawRect(x, y, width, height, colour)`         -> to draw the selection box
*/
template <typename DisplayType>
class VirtualKeyboard {

public:

  /*! \brief Constructor
      \param display        Display object (e.g. `Adafruit_SSD1306` or `Adafruit_SH1106G`)
      \param _keyboard      Keys used to control the keyboard (UP, DOWN, LEFT, RIGHT, ENTER, BACK)
      \param enabledColour  Colour used to draw (e.g. `SSD1306_WHITE` or `SH110X_WHITE`)
      \param maxCharacters  Maximum length of the text. `0` means no limit (only limited by free RAM).
  */
  VirtualKeyboard(  DisplayType&        display ,
                    KeyBoard&           _keyboard,
                    const uint16_t      enabledColour,
                    const size_t        maxCharacters  =  detail::kDefaultMaxCharacters);

  /*! \brief Shows the keyboard and waits until the user sends the text (`snd`) or cancels it (BACK key).
      \return The text typed by the user, or an empty `String` if it was cancelled.
      \note It blocks until the user finishes. Every call starts with an empty text. */
  String run      ( void );

  /*! \brief Tells if the last `run()` was cancelled.
      \return `true` if the user pressed BACK (or there was not enough RAM for the text), `false` otherwise. */
  bool isCancelled( void ) const;


private:

  /*! \brief Resets the state, because the keyboard can be reused */
  void init( void );

  /*! \brief Draws a complete frame */
  void handlerFrame     ( void );

  /*! \brief Handles the pressed keys
      \return `true` if any key was pressed, else `false`
      \details Sets the flags used by the `ENTER` and `BACK` keys */
  bool handlerKeys      ( void );

  /*! \brief Draws the keyboard */
  void drawUI         ( void );

  /*! \brief Draws the current text */
  void drawStringBuffer ( void );

  /*! \brief Draws the number of characters of the text
      \details Without `\0` */
  void drawQuantityOfChars ( void );

  /*! \brief Draws the "FULL" indicator */
  void drawBufferisFulled ( void );

  /*! \brief Draws the vertical bar after the last character of the text
      \param positionBar Length of the text (the bar is drawn after that character) */
  void drawVerticalBar      ( const size_t positionBar );

  /*! \brief Draws the frame lines */
  void drawUIRectangle      ( void );

  /*! \brief Draws the special options */
  void drawUISpecialOption  ( void );

  /*! \brief Draws the current layout */
  void drawUILayout         ( void );

  /*! \brief Keeps the cursor inside the keyboard */
  void cursorLimit          ( void );

  /*! \brief Draws a box around the selected key */
  void drawCursorBox        ( void );

  /*! \brief Applies the selected key to the text */
  void bufferManager        ( void );

  /*! \brief Handles the text in the lowercase layout */
  void lowerCaseLettersManagement( void );

  /*! \brief Handles the text in the uppercase layout */
  void upperCaseLettersManagement( void );

  /*! \brief Handles the text in the numbers and symbols layout */
  void symbolsAndNumbersManagement( void );

  /*! \brief Checks if the text reached the maximum length
      \details Only works when it's limited. If it isn't limited, it always returns `false`
      \return `true`  if it's full.
      \return `false` if not. */
  bool isFulled             ( void );

  /*! \brief object used to work with display*/
  DisplayType& display;

  // Keys used to move in the keyboard
  KeyBoard keyboard;

  // Maximum characters of the text (`0` = no limit)
  size_t maxCharacters_;

  //-------------------FLAGS---------------------

  // Flag to know about if it's in letters mode (else numbers and symbols)
  bool letters      = true;

  // Flag to know about if it's in UpperCase mode
  bool capitalize   = false;

  // Flag to know about if `Enter` key was pressed
  bool select       = false;

  // Flag to know about if the process was cancelled or not
  bool cancelled    = false;

  // Flag to know about if the text is limited to a maximum of characters or not
  bool limitedToMaximum    = false;

  // Selection box controlled by the user
  detail::Cursor cursor;

  // Text typed by the user while `run()` is running
  String string;

  // Flag used to know about if it's already finished or not
  bool finishProcess = false;

  /*! \brief How many pixels the cursor moves*/
  struct AmountOfPixels{

    const uint16_t PIXELS_ONE_COLUMN; // Number of pixels to skip per column
    const uint16_t PIXELS_ONE_ROW;    // Number of pixels to skip per row

    AmountOfPixels(const uint16_t pixelsOneColumn, const uint16_t pixelsOneRow)
      : PIXELS_ONE_COLUMN(pixelsOneColumn), PIXELS_ONE_ROW(pixelsOneRow) {}

  } amountOfPixels;

  /*! \brief Settings of the characters to display*/
  struct CharacterPrintableSettings{

    const uint16_t CHARACTER_SIZE_X;  // Number of pixels in X used to screen a character
    const uint16_t CHARACTER_SIZE_Y;  // Number of pixels in Y used to screen a character
    const uint16_t CHARACTER_SCALE;   // Multiplier of characters size
    const uint16_t ENABLED_COLOUR;    // colour to successfully print

    CharacterPrintableSettings(const uint16_t charSizeX,const uint16_t charSizeY,const uint16_t charScale, const uint16_t enabledColour)
      : CHARACTER_SIZE_X(charSizeX), CHARACTER_SIZE_Y(charSizeY), CHARACTER_SCALE(charScale), ENABLED_COLOUR(enabledColour)  {}

  } characterPrintableSettings;

  /*! \brief Coordinates of the vertical bar (text cursor)*/
  struct VerticalBarCoordinates{
    int32_t x;
    int32_t y;
  } verticalBarCoordinates;

};

} // namespace ovk

#include "VirtualKeyboard.tpp"

// Everything lives in the `ovk` namespace. It is imported by default so sketches can write
// `Key`, `KeyBoard` and `VirtualKeyboard`. If another library uses the same names, define
// OVK_NO_USING_NAMESPACE before including this file and write `ovk::Key`, `ovk::KeyBoard`...
#ifndef OVK_NO_USING_NAMESPACE
using namespace ovk;
#endif

#endif // OVK_VIRTUAL_KEYBOARD_HPP
