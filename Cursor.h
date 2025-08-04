#ifndef CURSOR_VIRTUAL_KEYBOARD_H
#define CURSOR_VIRTUAL_KEYBOARD_H

#include <stdint.h>
#include <math.h>

class Cursor{   



public:

    Cursor( const uint16_t characterSizeX, const uint16_t characterSizeY, const uint16_t fontSize );

    int32_t x;                    // is used to move in `axis of abscissas`, `X-axis`
    int32_t y;                    // is used to move in `axis of ordinates`, `Y-axis`

    void setRow       ( const int32_t row          );
    void setColumn    ( const int32_t column       );
    void setCharSizeX ( const int32_t charSizeX    );
    void setCharSizeY ( const int32_t charSizeY    );
    void setFontSize  ( const int32_t fontSize     );

    int32_t getRow       ( void ) const;
    int32_t getColumn    ( void ) const;
    int32_t getCharSizeY ( void ) const;
    int32_t getCharSizeX ( void ) const;
    int32_t getFontSize  ( void ) const;

private:


    uint32_t _charSizeX;                // Number of pixels in `axis of abscissas` used to screen a character
    uint32_t _charSizeY;                // Number of pixels in `axis of ordinates` used to screen a character
    uint32_t _fontSize;                 // Multiplier of characters size

    using _type_x = decltype(x);
    using _type_y = decltype(y);

};

#endif // CURSOR_VIRTUAL_KEYBOARD_H