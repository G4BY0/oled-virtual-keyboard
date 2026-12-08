// oled-virtual-keyboard - https://github.com/G4BY0/oled-virtual-keyboard
// SPDX-License-Identifier: Apache-2.0

#include "Cursor.h"

namespace ovk {
namespace detail {

Cursor::Cursor( const uint16_t characterSizeX, const uint16_t characterSizeY, const uint16_t fontSize ) :
x(0),
y(0),
_charSizeX(characterSizeX),
_charSizeY(characterSizeY),
_fontSize(fontSize) {}


void Cursor::setRow( const int32_t row ){

    y = row * ( _charSizeY * 2 - _charSizeX ) + ( _charSizeY * 3 - 1 );

}

void Cursor::setColumn( const int32_t column ){

    x = column * static_cast< int32_t >( _charSizeX * 2 );

}


void Cursor::setCharSizeY ( const int32_t charSizeY ){

    this->_charSizeY = charSizeY;

}


void Cursor::setCharSizeX ( const int32_t charSizeX ){

    this->_charSizeX = charSizeX;

}

void Cursor::setFontSize( const int32_t fontSize ){

    this->_fontSize = fontSize;

}


int32_t Cursor::getColumn( void ) const {

    return x / static_cast< _type_x >( _charSizeX * 2 );

}


int32_t Cursor::getRow( void ) const {

    return ( y - static_cast< _type_y >( _charSizeY * 3 - 1 ) ) / static_cast< _type_y >( _charSizeY * 2 - _charSizeX );

}

int32_t Cursor::getCharSizeY ( void ) const {

    return _charSizeY;

}


int32_t Cursor::getCharSizeX ( void ) const {

    return _charSizeX;

}


int32_t Cursor::getFontSize ( void ) const {

    return _fontSize;

}

} // namespace detail
} // namespace ovk
