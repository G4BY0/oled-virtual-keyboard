// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0
//
// Implementation of the VirtualKeyboard class template.
// This file is included at the end of VirtualKeyboard.hpp: don't include it directly.

namespace ovk {

template <typename DisplayType>
VirtualKeyboard<DisplayType>::VirtualKeyboard(DisplayType &display,
                                              KeyBoard &_keyboard,
                                              const uint16_t enabledColour,
                                              const size_t maxCharacters) : display(display), keyboard(_keyboard), maxCharacters_(maxCharacters),
                                                                            limitedToMaximum(maxCharacters != 0),
                                                                            cursor(detail::kCharWidth, detail::kCharHeight, detail::kTextScale),
                                                                            amountOfPixels(detail::kCharWidth * 2,                             // PIXELS_ONE_COLUMN
                                                                                           detail::kCharHeight + detail::kCharWidth / 3),      // PIXELS_ONE_ROW
                                                                            characterPrintableSettings(detail::kCharWidth, detail::kCharHeight,
                                                                                                       detail::kTextScale, enabledColour)
{

  // Reserve the text buffer early to reduce heap fragmentation.
  // `init()` checks it again before every `run()`.
  if (limitedToMaximum)
  {
    string.reserve(maxCharacters_);
  }
}

template <typename T>
bool VirtualKeyboard<T>::handlerKeys(void)
{

  int32_t &x = cursor.x;
  int32_t &y = cursor.y;

  // Checkin keys:
  if (keyboard.isPressed(keyboard.UP))
  {

    y -= amountOfPixels.PIXELS_ONE_ROW;
    return true;

  } // UP

  if (keyboard.isPressed(keyboard.DOWN))
  {

    y += amountOfPixels.PIXELS_ONE_ROW;
    return true;

  } // DOWN

  if (keyboard.isPressed(keyboard.LEFT))
  {

    x -= amountOfPixels.PIXELS_ONE_COLUMN;
    return true;

  } // LEFT

  if (keyboard.isPressed(keyboard.RIGHT))
  {

    x += amountOfPixels.PIXELS_ONE_COLUMN;
    return true;

  } // RIGHT

  if (keyboard.isPressed(keyboard.ENTER))
  {

    select = true;
    return true;

  } // ENTER

  if (keyboard.isPressed(keyboard.BACK))
  {

    finishProcess = true; // Means that the user wants to quit from `Virtual_Keyboard`
    cancelled = true;    // Finishing right now
    return true;

  } // BACK

  return false; // No one was activated
}

template <typename T>
bool VirtualKeyboard<T>::isCancelled(void) const
{

  return cancelled;
}

template <typename T>
void VirtualKeyboard<T>::drawUI(void)
{

  display.setTextSize(characterPrintableSettings.CHARACTER_SCALE);

  drawUIRectangle();
  drawUILayout();
  drawUISpecialOption();

  drawStringBuffer();    // Shows about the current string
  drawQuantityOfChars(); // Shows about the quantity of chars (without '\0')

  if (isFulled())
  { // Check about if buffer is fulled or not
    drawBufferisFulled();
  }
}

template <typename T>
void VirtualKeyboard<T>::drawUIRectangle(void)
{

  const auto enabledColour = characterPrintableSettings.ENABLED_COLOUR;

  display.drawLine(0, 31, 105, 31, enabledColour);   //(x1, y1, x2, y2) horizontal
  display.drawLine(105, 21, 105, 64, enabledColour); //(x1, y1, x2, y2) verticle
  display.drawLine(0, 21, 128, 21, enabledColour);   //(x1, y1, x2, y2) horizontal
}

template <typename T>
void VirtualKeyboard<T>::drawUISpecialOption(void)
{

  display.setCursor(109, 25);
  display.println(F("snd"));

  display.setCursor(109, 35);
  display.println(F("ext"));

  display.setCursor(109, 45);
  display.println(F("cap"));

  display.setCursor(109, 55);
  display.println(F("del"));
}

template <typename T>
void VirtualKeyboard<T>::drawUILayout(void)
{

  if (letters == true && capitalize == false)
  {
    display.setCursor(1, 35);

    display.println(F("a b c d e f g h i"));
    display.setCursor(1, 45);
    display.println(F("j k l m n o p q r"));
    display.setCursor(1, 55);
    display.println(F("s t u v w x y z  ")); // '_' is the last
  }
  if (letters == true && capitalize == true)
  {
    display.setCursor(1, 35);
    display.println(F("A B C D E F G H I"));
    display.setCursor(1, 45);
    display.println(F("J K L M N O P Q R"));
    display.setCursor(1, 55);
    display.println(F("S T U V W X Y Z  ")); // '_' is the last
  }
  if (letters == false)
  {
    display.setCursor(1, 35);
    display.println(F("1 2 3 4 5 6 7 8 9"));
    display.setCursor(1, 45);
    display.println(F("0 # & % + - = / *"));
    display.setCursor(1, 55);
    display.println(F(". , ? ! ' : ; ( )"));
  }
}

template <typename T>
void VirtualKeyboard<T>::cursorLimit(void)
{

  // limit cursor movement: stablished limits to work on the keyboard.

  const auto column = cursor.getColumn();
  const auto row = cursor.getRow();

  // Horizontal limits:
  if (column < 0)
  { // Cursor goes to the final of the sentence
    cursor.setColumn(detail::kMaxColumns);
  }
  if (column > detail::kMaxColumns)
  { // Cursor goes to the beggining of the sentence
    cursor.setColumn(0);
  }

  // Vertical limits:
  if (column == detail::kMaxColumns)
  { // only if cursor stays in special options. This options are in the last column

    // Going Up limit:
    if (row < 0)
    {
      cursor.setRow(detail::kMaxRows - 1);
    }

    // Going Down limit:
    if (row > detail::kMaxRows - 1)
    {
      cursor.setRow(0);
    }
  }

  else
  { // Cursor is not in special options, It is in the layout

    // Going Up limit:
    if (row < 1)
    {
      cursor.setRow(detail::kMaxRows - 1);
    }

    // Going Down limit:
    if (row > detail::kMaxRows - 1)
    {
      cursor.setRow(1);
    }
  }
}

template <typename T>
void VirtualKeyboard<T>::drawCursorBox(void)
{
  // change rectangle size based on location. Like shows where is the cursor at
  // At first i need to know where is the cursor at. Because the size of the box change.

  struct _Box
  {
    unsigned width;
    unsigned height;
  } box;

  const auto column = cursor.getColumn();
  const auto row = cursor.getRow();

  const auto charSizeX = characterPrintableSettings.CHARACTER_SIZE_X;
  const auto charSizeY = characterPrintableSettings.CHARACTER_SIZE_Y;
  const auto enabledColour = characterPrintableSettings.ENABLED_COLOUR;

  box.height = charSizeY + charSizeX / 2;

  if (column == detail::kMaxColumns)
  { // The cursor is in the last column (special options)
    box.width = charSizeX * 3 + (charSizeX / 2);
  }
  else if (row == 0)
  { // The cursor is on the current string writting (Need to skip a row because the keyboard has character counter)

    box.width = (detail::kCharsPerRow * 2) * charSizeX;
  }
  else
  { // The cursor is in the layout (not special options, in the layout)
    box.width = charSizeX + 1;
  }

  display.drawRect(cursor.x, cursor.y, box.width, box.height, enabledColour); // draw rectangle
}

template <typename T>
bool VirtualKeyboard<T>::isFulled()
{

  const auto stringLength = string.length();

  if (limitedToMaximum)
  {

    return (maxCharacters_ <= stringLength ? true : false);
  }

  return false;
}

template <typename T>
void VirtualKeyboard<T>::bufferManager(void)
{

  if (!select) // Only works when it was pressed by `ENTER`
    return;

  select = false;

  // LowerCase letters
  if (capitalize == false && letters == true)
  {

    lowerCaseLettersManagement();
  }

  // UPPERCASE LETTERS
  else if (capitalize == true && letters == true)
  {

    upperCaseLettersManagement();
  }

  // NUMBERS AND SYMBOLS
  else if (letters == false)
  {

    symbolsAndNumbersManagement();
  }
}

template <typename T>
void VirtualKeyboard<T>::lowerCaseLettersManagement(void)
{

  const auto column = cursor.getColumn(); // Location of what column is the cursor at
  const auto row = cursor.getRow();       // Location of what row    is the cursor at

  const char asciiDisplacement = static_cast<char>(column);

  switch (row)
  {

  case 0:

    finishProcess = true;
    return;

    break;

  case 1: // from 'a' to 'i'

    if ((column) == 9)
    { // The cursor is at: `ext` (Turn layout to numbers and symbols)
      letters = !letters;
    }
    else
    {

      // Know about if the buffer is fulled or not
      if (isFulled())
        return;

      if (!string.concat(static_cast<char>('a' + asciiDisplacement))) // It means that was not correctly allocated that char
        cancelled = true;                                        // Finishing right now
    }

    break;

  case 2: // from 'j' to 'r'

    if ((column) == 9)
    { // The cursor is at: `cap` (Turn layout to upper case)
      capitalize = !capitalize;
    }
    else
    {

      // Know about if the buffer is fulled or not
      if (isFulled())
        return;

      if (!string.concat(static_cast<char>('j' + asciiDisplacement))) // It means that was not correctly allocated that char
        cancelled = true;                                        // Finishing right now
    }

    break;

  case 3:

    if ((column) == 9)
    { // The Cursor is at: `del`
      if (string.length() > 0)
        string.remove(string.length() - 1);
    }
    else if (isFulled())
    { // Know about if the buffer is fulled or not
      return;
    }
    else if ((column) == 8)
    { // The Cursor is at: ` ` (Space)
      string.concat(' ');
    }
    else
    {
      if (!string.concat(static_cast<char>('s' + asciiDisplacement))) // It means that was not correctly allocated that char
        cancelled = true;                                        // Finishing right now
    }

    break;
  }
}

template <typename T>
void VirtualKeyboard<T>::upperCaseLettersManagement(void)
{

  const auto column = cursor.getColumn(); // Location of what column is the cursor at
  const auto row = cursor.getRow();       // Location of what row    is the cursor at

  const char asciiDisplacement = static_cast<char>(column);

  switch (row)
  {

  case 0:

    finishProcess = true;
    return;

    break;

  case 1: // from 'A' to 'I'

    if ((column) == 9)
    {
      letters = !letters;
    }
    else
    {

      // Know about if the buffer is fulled or not
      if (isFulled())
        return;

      if (!string.concat(static_cast<char>('A' + asciiDisplacement))) // It means that was not correctly allocated that char
        cancelled = true;                                        // Finishing right now
    }

    break;

  case 2: // from 'J' to 'R'

    if ((column) == 9)
    {
      capitalize = !capitalize;
    }
    else
    {

      // Know about if the buffer is fulled or not
      if (isFulled())
        return;

      if (!string.concat(static_cast<char>('J' + asciiDisplacement))) // It means that was not correctly allocated that char
        cancelled = true;                                        // Finishing right now
    }

    break;

  case 3: // from 'S' to '_'

    if ((column) == 9)
    { // The Cursor is at: `del`
      if (string.length() > 0)
        string.remove(string.length() - 1);
    }
    else if (isFulled())
    { // Know about if the buffer is fulled or not
      return;
    }
    else if ((column) == 8)
    { // The Cursor is at: ` ` (Space)
      string.concat(' ');
    }
    else
    {
      if (!string.concat(static_cast<char>('S' + asciiDisplacement))) // It means that was not correctly allocated that char
        cancelled = true;                                        // Finishing right now
    }

    break;
  }
}

template <typename T>
void VirtualKeyboard<T>::symbolsAndNumbersManagement( void ){

  const auto column = cursor.getColumn(); // Location of what column is the cursor at
  const auto row = cursor.getRow();       // Location of what row    is the cursor at

  const char asciiDisplacement = static_cast< char >( column );
  
    switch (row) {

      case 0: // SPECIAL OPTION: `snd`

        finishProcess = true;
        return;

      break;

      case 1: // LAYOUT:          from '1' to '9'
      
        if( ( column ) == 9 ){  // SPECIAL OPTION: `ext`
          letters = !letters;   // LAYOUT: switched
        }
        else{

          // Know about if the buffer is fulled or not
          if ( isFulled() ) return;

          if (! string.concat( static_cast<char>( '1' + asciiDisplacement ) ) ) // It means that was not correctly allocated that char
            cancelled = true;
        }
          
      break;

      case 2: // from '0' to 'Simbols'

        // Know about if the buffer is fulled or not
        if ( isFulled() ) return;

        switch ( column ) { // if someone fails doing concat, then it means that was an error
          case 0: if( !string.concat('0') ) cancelled = true; break;
          case 1: if( !string.concat('#') ) cancelled = true; break;
          case 2: if( !string.concat('&') ) cancelled = true; break;
          case 3: if( !string.concat('%') ) cancelled = true; break;
          case 4: if( !string.concat('+') ) cancelled = true; break;
          case 5: if( !string.concat('-') ) cancelled = true; break;
          case 6: if( !string.concat('=') ) cancelled = true; break;
          case 7: if( !string.concat('/') ) cancelled = true; break;
          case 8: if( !string.concat('*') ) cancelled = true; break;

          case 9: break;    // LAYOUT: None because it can't be UpperCase in symbols.

        }

      break;

      case 3: // LAYOUT: from 'Simbols' to 'Simbols'

        switch ( column ) { // if someone fails doing concat, then it means that was an error

          case 9:           // The Cursor is at: `del`
            if (string.length() > 0) // If the buffer is not empty
              string.remove( string.length() - 1 );
          break;

          case 0:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat('.'))
              cancelled = true;
          break;

          case 1:
          
            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat(','))
              cancelled = true;
            
          break;

          case 2:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat('?'))
              cancelled = true;

          break;

          case 3:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          
            if (!string.concat('!'))
              cancelled = true;
          break;

          case 4:
          
            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          
            if (!string.concat('\''))
              cancelled = true;

          break;

          case 5:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat(':'))
              cancelled = true;

          break;
          case 6:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          

            if (!string.concat(';'))
              cancelled = true;

          break;

          case 7:
          
            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat('('))
              cancelled = true;
              
          break;

          case 8:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          
            if (!string.concat(')'))
              cancelled = true;

          break;

        }

      break;

    }

  
}

template <typename T>
void VirtualKeyboard<T>::drawVerticalBar(const size_t positionBar) {

  // Working with vertical bar
  auto &x = verticalBarCoordinates.x;
  auto &y = verticalBarCoordinates.y;

  // needed to know about scales and pixels for characters
  const auto charSizeX = characterPrintableSettings.CHARACTER_SIZE_X;
  const auto charSizeY = characterPrintableSettings.CHARACTER_SIZE_Y;
  const auto colourForWriting = characterPrintableSettings.ENABLED_COLOUR;

  // length of string
  const auto stringLength = positionBar;

  uint32_t pixelsforBar =
      charSizeY; // how many pixels are busy for a vertical Bar

  // Set up for Writing in first row (`<` and not `<=` because the user need to
  // know that the next character will be written in the next row)
  if (stringLength < detail::kCharsPerRow) {

    x = (stringLength * charSizeX) + 1;

    y = 0; // Lower `y` coordinate pixel to draw the beggining of vertical bar
  }
  // Set up for Writing in second row
  else if (stringLength < detail::kCharsPerRow * 2) {

    x = charSizeX * (string.length() - detail::kCharsPerRow) + 1;

    y = pixelsforBar + charSizeY; // Lower `y` coordinate pixel to draw the
                                  // beggining of vertical bar
  }
  // When buffer is too large for the second row
  else {

    // Limit of coordenates for vertical Bar
    const uint16_t maxPositionBar = detail::kCharsPerRow;

    x = charSizeX * maxPositionBar;

    y = pixelsforBar + charSizeY; // Lower `y` coordinate pixel to draw the
                                  // beggining of vertical bar
  }

  display.drawLine(x, y, x, pixelsforBar,
                   colourForWriting); //(x1, y1, x2, y2) "|" caracter blinking
}

template <typename T> void VirtualKeyboard<T>::init(void) {

  // initial value for this flags to start with lowerCase layout in keyboard
  letters       = true;         // It's in letters mode by beggining
  capitalize    = false;        // It's not UpperCase for beggining

  select        = false;        // Because `ENTER` key initially is not pressed in the beggining.
  cancelled     = false;        // Because `BACK`  key initially is not pressed and there
                                // are not errors in the beggining.

  // initial value is `false` because it's not finished by beggining
  finishProcess = false;


  // initial value for cursor and select because `ENTER` key isn't pressed yet
  cursor.x      = 0;            // Cursor in First Column
  cursor.y      = 33;           // Cursor in Second Row, because in First it`s the string showed.

  
  // initial value for vertical bar coordinates (In the beggining, there is no
  // character in buffered string)
  verticalBarCoordinates.x = 0;
  verticalBarCoordinates.y = 0;

  // Get a reset buffer.
  string.remove(0);

  // Make sure the whole text fits in RAM before starting.
  if (limitedToMaximum && !string.reserve(maxCharacters_)) {
    cancelled = true; // Not enough memory: `run()` returns an empty text
  }
}

template <typename T> void VirtualKeyboard<T>::drawStringBuffer(void) {

  const auto stringLength = string.length();

  String showString;

  // Start writing in first row (also display moves cursor to next rows if it's
  // too large)
  display.setCursor(0, 0);

  if (stringLength <
      detail::kCharsPerRow) { // Draws up to first completed row

    showString = string;
  } else if (stringLength < detail::kCharsPerRow * 2) { // string unlocks to write in second row.

    showString = string;
  } else { // Draws last chars of string with `...` appended in the string
           // showed (when second row is too short to show buffered string)

    // Used for substraction face right down this lines
    const auto finalCharPosition = stringLength;
    const auto initialCharPosition =
        stringLength - detail::kCharsPerRow * 2;

    // First, substract from buffer
    showString = string.substring(initialCharPosition, finalCharPosition);

    // Second, remove first 3 chars to place for: `...` (Its used to show that
    // is longer than before)
    showString.remove(0, 3); // First 3 chars removes to place for: `...` (Its
                             // used to show that is longer than before)

    // Third, add `...` in the beggining
    showString = "..." + showString;
  }

  // Print that in display
  display.print(showString);
}

template <typename T> void VirtualKeyboard<T>::drawQuantityOfChars(void) {

  const auto stringLength = string.length();

  // Shows how many characters the string has. (IN NUMBERS)
  display.setCursor(0, 23);
  display.println(stringLength);
}

template <typename T> void VirtualKeyboard<T>::drawBufferisFulled(void) {

  // Shows how many characters the string has. (IN NUMBERS)
  display.setCursor(15, 23);
  display.println(F("FULL"));
}

template <typename T> void VirtualKeyboard<T>::handlerFrame(void) {

  display.clearDisplay(); // Clear last frame

  // Making sure about to write in the right color
  display.setTextColor(characterPrintableSettings.ENABLED_COLOUR);

  // UI           Features
  drawUI(); // Draws all the UI

  // Cursor       Features
  cursorLimit();   // Puts limits to the cursor when is moving in the keyboard
  drawCursorBox(); // Draws a box on which char is the cursor at
  drawVerticalBar(string.length()); // Draws the cursor blinking in the final
                                    // position of the string

  // Refresh
  display.display(); // Writtes the output buffer of the screen and if is
}

template <typename T> String VirtualKeyboard<T>::run(void) {

  init();

  // Finished when the `BACK` key is pressed, an error happened or the `snd`
  // option is selected
  while (!(finishProcess || cancelled)) {

    handlerFrame(); // Draws a new frame

    while (!handlerKeys()) { // Waits for input information of keys.
      yield();               // Keeps the ESP8266/ESP32 watchdogs and background tasks running
    }

    bufferManager(); // Handles the string (only working when `ENTER` was
                     // pressed)
  }

  // Wait a period of time. Because when it's finished, it needs to wait for
  // debounce time of Enter key
  const unsigned long timeStamp = micros(); // Same type and resolution as `micros()`
  while (micros() - timeStamp <= keyboard.ENTER.getDelayMicroSeconds()) {
    yield();
  }

  // Means that `BACK` key was pressed or an error happened
  if (cancelled) {

    // Delete all information that has inside
    // FORSAFE: because it could be corrupted because of an error.
    string.remove(0);
  }

  return string;
}

} // namespace ovk