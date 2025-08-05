//
// Created by libor on 16.10.16.
//

#include "Keyboard.h"
#include "Adafruit_MCP23017.h"


void Keyboard::init(Adafruit_MCP23017 &expander)  {

    expander.begin();
    expander.pinMode(0, OUTPUT);
    expander.pinMode(1, OUTPUT);
    expander.pinMode(2, OUTPUT);
    expander.pinMode(3, OUTPUT);
    expander.pinMode(4, OUTPUT);
    expander.pinMode(5, OUTPUT);
    expander.pinMode(6, OUTPUT);
    expander.pinMode(7, OUTPUT);

    expander.digitalWrite(0, HIGH);
    expander.digitalWrite(1, HIGH);
    expander.digitalWrite(2, HIGH);
    expander.digitalWrite(3, HIGH);
    expander.digitalWrite(4, HIGH);
    expander.digitalWrite(5, HIGH);
    expander.digitalWrite(6, HIGH);
    expander.digitalWrite(7, HIGH);

    expander.pinMode(8, INPUT);
    expander.pinMode(9, INPUT);
    expander.pinMode(10, INPUT);
    expander.pinMode(11, INPUT);
    expander.pinMode(12, INPUT);
    expander.pinMode(13, INPUT);
    expander.pinMode(14, INPUT);
    expander.pinMode(15, INPUT);


    expander.pullUp(8, HIGH);
    expander.pullUp(9, HIGH);
    expander.pullUp(10, HIGH);
    expander.pullUp(11, HIGH);
    expander.pullUp(12, HIGH);
    expander.pullUp(13, HIGH);
    expander.pullUp(14, HIGH);
    expander.pullUp(15, HIGH);
    _expander=expander;
}

uint8_t Keyboard::_readHwKey() {
    uint8_t p = 255, k = Key_null;
    uint8_t i =0;
    _expander.digitalWrite(0, HIGH);
    _expander.digitalWrite(1, HIGH);
    _expander.digitalWrite(2, HIGH);
    _expander.digitalWrite(3, HIGH);
    for (i = 0; i < 4; i++) {
        _expander.digitalWrite(i, LOW);
        p = _expander.readGPIO(1);
        _expander.digitalWrite(i, HIGH);
        if (p != 255) { break; }
    }

    switch (i) {
        case 0:
            switch (p){
                case B11111110:
                    k = Key_1;
                    break;
                case B11111101:
                    k = Key_4;
                    break;
                case B11111011:
                    k = Key_7;
                    break;
                case B11110111:
                    k = Key_ded_key;
                    break;
            }
            break;
        case 1:
            switch (p){
                case B11111110:
                    k = Key_2;
                    break;
                case B11111101:
                    k = Key_5;
                    break;
                case B11111011:
                    k = Key_8;
                    break;
                case B11110111:
                    k = Key_0;
                    break;
            }
            break;
        case 2:
            switch (p){
                case B11111110:
                    k = Key_3;
                    break;
                case B11111101:
                    k = Key_6;
                    break;
                case B11111011:
                    k = Key_9;
                    break;
                case B11110111:
                    k = Key_enter;
                    break;
            }
            break;
        case 3:
            switch (p){
                case B11111110:
                    k = Key_A;
                    break;
                case B11111101:
                    k = Key_B;
                    break;
                case B11111011:
                    k = Key_C;
                    break;
                case B11110111:
                    k = Key_D;
                    break;
            }
            break;
    }
    return k;
}
