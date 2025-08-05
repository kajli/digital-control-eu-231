
#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "Adafruit_MCP23017.h"
#include "Kajli_Keyboard.h"

/**
 * HW zapojeni
 *
 * klavesnice 4x4 pres MCP23017
 * port A: sloupce A0 -> sloupec1 , .... A3
 * poret B: radky B0 -> radek1, ... B3
 *
 * 1 2 3 A
 * 4 5 6 B
 * 7 8 9 C
 * * 0 # D
 *
 * klavesa # ---> enter
 * klavesa * ---> ded key
 *
 */

class Keyboard: public Kajli_Keyboard {
public:
    void init(Adafruit_MCP23017 &expander);

protected:
    uint8_t _readHwKey();

private:
    Adafruit_MCP23017 _expander;

};

#endif //KEYBOARD_H
