// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0

#ifndef OVK_CURSOR_H
#define OVK_CURSOR_H

#include <stdint.h>

namespace ovk {
namespace detail {

/*! \brief Position of the selection box, in pixels. Converts between pixels and keyboard rows/columns.
    \note Internal to the library. */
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

} // namespace detail
} // namespace ovk

#endif // OVK_CURSOR_H
