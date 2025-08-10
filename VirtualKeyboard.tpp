//Copyright Grupo 11, Inc. All Rights Reserved.
/***********************************************
 * * * * * * * * * * * * * * * * * * * * * * * *
 * \file
 * Writter (escritor de strings)
 * usa los botones como perisfericos
 * Permiten: Mayusculas, Minusculas y signos (EL ESPACIO SE MUESTRA ASI -> ' ' Y EN REALIDAD SE ALMACENA COMO '_')
 * 
 * * * * * * * * * * * * * * * * * * * * * * * *
***********************************************/
#include "VirtualKeyboard.hpp"

template <typename DisplayType>
VirtualKeyboard<DisplayType>::VirtualKeyboard(DisplayType &display,
                                              KeyBoard &_keyboard,
                                              const uint16_t enabledColour,
                                              const uintmax_t MAX_CHARACTERS) : display(display), keyboard(_keyboard), MAX_CHARACTERS(MAX_CHARACTERS), 
                                                                                limitedToMaximum(MAX_CHARACTERS != 0),
                                                                                cursor(DEFAULT_CHARACTER_SIZE_X, DEFAULT_CHARACTER_SIZE_Y, DEFAULT_CHARACTER_SCALE),
                                                                                amountOfPixels(DEFAULT_CHARACTER_SIZE_X * 2,                             // PIXELS_ONE_COLUMN
                                                                                               DEFAULT_CHARACTER_SIZE_Y + DEFAULT_CHARACTER_SIZE_X / 3), // PIXELS_ONE_ROW
                                                                                characterPrintableSettings(DEFAULT_CHARACTER_SIZE_X, DEFAULT_CHARACTER_SIZE_Y,
                                                                                                           DEFAULT_CHARACTER_SCALE, enabledColour)
                                                                                
{

  if (limitedToMaximum)
  {

    if (!string.reserve(MAX_CHARACTERS))
    {

      Serial.println("String not allocated successfully! ");
      cancelled = CANCELLED; // Finishing right now
    }
  }
}

template <typename T>
VirtualKeyboard<T>::~VirtualKeyboard() {}

template <typename T>
bool VirtualKeyboard<T>::handlerKeys(void)
{

  int32_t &x = cursor.x;
  int32_t &y = cursor.y;

  // Checkin keys:
  if (keyboard.isPressed(keyboard.UP))
  {

    y -= amountOfPixels.PIXELS_ONE_ROW;
    return PRESSED;

  } // UP

  if (keyboard.isPressed(keyboard.DOWN))
  {

    y += amountOfPixels.PIXELS_ONE_ROW;
    return PRESSED;

  } // DOWN

  if (keyboard.isPressed(keyboard.LEFT))
  {

    x -= amountOfPixels.PIXELS_ONE_COLUMN;
    return PRESSED;

  } // LEFT

  if (keyboard.isPressed(keyboard.RIGHT))
  {

    x += amountOfPixels.PIXELS_ONE_COLUMN;
    return PRESSED;

  } // RIGHT

  if (keyboard.isPressed(keyboard.ENTER))
  {

    select = PRESSED;
    return PRESSED;

  } // ENTER

  if (keyboard.isPressed(keyboard.BACK))
  {

    finishProcess = FINISHED; // Means that the user wants to quit from `Virtual_Keyboard`
    cancelled = CANCELLED;    // Finishing right now
    return PRESSED;

  } // BACK

  return NOT_PRESSED; // No one was activated
}

template <typename T>
bool VirtualKeyboard<T>::isCancelled(void)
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

  Serial.println(isFulled());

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
    cursor.setColumn(MAX_COLUMNS);
  }
  if (column > MAX_COLUMNS)
  { // Cursor goes to the beggining of the sentence
    cursor.setColumn(0);
  }

  // Vertical limits:
  if (column == MAX_COLUMNS)
  { // only if cursor stays in special options. This options are in the last column

    // Going Up limit:
    if (row < 0)
    {
      cursor.setRow(MAX_ROWS - 1);
    }

    // Going Down limit:
    if (row > MAX_ROWS - 1)
    {
      cursor.setRow(0);
    }
  }

  else
  { // Cursor is not in special options, It is in the layout

    // Going Up limit:
    if (row < 1)
    {
      cursor.setRow(MAX_ROWS - 1);
    }

    // Going Down limit:
    if (row > MAX_ROWS - 1)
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

  if (column == MAX_COLUMNS)
  { // The cursor is in the last column (special options)
    box.width = charSizeX * 3 + (charSizeX / 2);
  }
  else if (row == 0)
  { // The cursor is on the current string writting (Need to skip a row because the keyboard has character counter)

    box.width = (MAX_CHAR_TO_SHOW_PER_ROW * 2) * charSizeX;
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

    return (MAX_CHARACTERS <= stringLength ? true : false);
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
        cancelled = CANCELLED;                                        // Finishing right now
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
        cancelled = CANCELLED;                                        // Finishing right now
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
        cancelled = CANCELLED;                                        // Finishing right now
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
        cancelled = CANCELLED;                                        // Finishing right now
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
        cancelled = CANCELLED;                                        // Finishing right now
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
        cancelled = CANCELLED;                                        // Finishing right now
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
            cancelled = CANCELLED;
        }
          
      break;

      case 2: // from '0' to 'Simbols'

        // Know about if the buffer is fulled or not
        if ( isFulled() ) return;

        switch ( column ) { // if someone fails doing concat, then it means that was an error
          case 0: if( !string.concat( 0 ) ) cancelled = CANCELLED; break;
          case 1: if( !string.concat('#') ) cancelled = CANCELLED; break;
          case 2: if( !string.concat('&') ) cancelled = CANCELLED; break;
          case 3: if( !string.concat('%') ) cancelled = CANCELLED; break;
          case 4: if( !string.concat('+') ) cancelled = CANCELLED; break;
          case 5: if( !string.concat('-') ) cancelled = CANCELLED; break;
          case 6: if( !string.concat('=') ) cancelled = CANCELLED; break;
          case 7: if( !string.concat('/') ) cancelled = CANCELLED; break;
          case 8: if( !string.concat('*') ) cancelled = CANCELLED; break;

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
              cancelled = CANCELLED;
          break;

          case 1:
          
            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat(','))
              cancelled = CANCELLED;
            
          break;

          case 2:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat('?'))
              cancelled = CANCELLED;

          break;

          case 3:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          
            if (!string.concat('!'))
              cancelled = CANCELLED;
          break;

          case 4:
          
            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          
            if (!string.concat('\''))
              cancelled = CANCELLED;

          break;

          case 5:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat(':'))
              cancelled = CANCELLED;

          break;
          case 6:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          

            if (!string.concat(';'))
              cancelled = CANCELLED;

          break;

          case 7:
          
            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;

            if (!string.concat('('))
              cancelled = CANCELLED;
              
          break;

          case 8:

            // Know about if the buffer is fulled or not
            if ( isFulled() ) return;
          
            if (!string.concat(')'))
              cancelled = CANCELLED;

          break;

        }

      break;

    }

  
}

template <typename T>
void VirtualKeyboard<T>::drawVerticalBar(const uint64_t positionBar) {

  // Working with vertical bar
  auto &x = verticalBarCoordinates.x;
  auto &y = verticalBarCoordinates.y;

  // needed to know about scales and pixels for characters
  const auto charSizeX = characterPrintableSettings.CHARACTER_SIZE_X;
  const auto charSizeY = characterPrintableSettings.CHARACTER_SIZE_Y;
  const auto colourForWriting = characterPrintableSettings.ENABLED_COLOUR;

  // length of string
  const auto stringLength = string.length();

  uint32_t pixelsforBar =
      charSizeY; // how many pixels are busy for a vertical Bar

  // Set up for Writing in first row (`<` and not `<=` because the user need to
  // know that the next character will be written in the next row)
  if (stringLength < MAX_CHAR_TO_SHOW_PER_ROW) {

    x = (stringLength * charSizeX) + 1;

    y = 0; // Lower `y` coordinate pixel to draw the beggining of vertical bar
  }
  // Set up for Writing in second row
  else if (stringLength < MAX_CHAR_TO_SHOW_PER_ROW * 2) {

    x = charSizeX * (string.length() - MAX_CHAR_TO_SHOW_PER_ROW) + 1;

    y = pixelsforBar + charSizeY; // Lower `y` coordinate pixel to draw the
                                  // beggining of vertical bar
  }
  // When buffer is too large for the second row
  else {

    // Limit of coordenates for vertical Bar
    const uint16_t maxPositionBar = MAX_CHAR_TO_SHOW_PER_ROW;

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
}

template <typename T> void VirtualKeyboard<T>::drawStringBuffer(void) {

  const auto stringLength = string.length();

  String showString;

  // Start writing in first row (also display moves cursor to next rows if it's
  // too large)
  display.setCursor(0, 0);

  if (stringLength <
      MAX_CHAR_TO_SHOW_PER_ROW) { // Draws up to first completed row

    showString = string;
  } else if (stringLength < MAX_CHAR_TO_SHOW_PER_ROW * 2) { // string unlocks to write in second row.

    showString = string;
  } else { // Draws last chars of string with `...` appended in the string
           // showed (when second row is too short to show buffered string)

    // Used for substraction face right down this lines
    const auto finalCharPosition = stringLength;
    const auto initialCharPosition =
        stringLength - MAX_CHAR_TO_SHOW_PER_ROW * 2;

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

  do { // FIXME: I dont know why if only execute one `handlerFrame()` dont work
       // propertly `ENTER` key. then with `2` works

    handlerFrame(); // Draws a new frame

    while (!handlerKeys())
      ; // Waits for input information of keys.

    bufferManager(); // Handles the string (only working when `ENTER` was
                     // pressed)

  } while (
      !(finishProcess || cancelled)); // Finished when `BACK` key, an error
                                      // happened or `snd` option are selected

  // Wait a period of time. Because when it's finished, it needs to wait for
  // debounce time of Enter key
  [&]() {
    const auto timeStamp =
        micros(); // Needs to be the same type and resolution of `millis()`
    while (micros() - timeStamp <= keyboard.ENTER.getDelayMicroSeconds())
      ; // Wait the period of time mentioned
  }();

  // Means that `BACK` key was pressed or an error happened
  if (cancelled) {

    // Delete all information that has inside
    // FORSAFE: because it could be corrupted because of an error.
    string.remove(0);
  }

  return string;
}

#undef PRESSED
#undef NOT_PRESSED
#undef DEFAULT_MAXIMUM_CHARACTERS
#undef DELAY_TASKING_KEYBOARD
#undef DELAY_TASKING_FRAME
#undef DEFAULT_CHARACTER_SIZE_X
#undef DEFAULT_CHARACTER_SIZE_Y
#undef MAX_CHAR_TO_SHOW_PER_ROW