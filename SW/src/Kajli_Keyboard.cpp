/**
* Created by libor on 16.10.16.
*/

#include "Kajli_Keyboard.h"

Kajli_Keyboard::Kajli_Keyboard() {
    _key = _tmpKey = Key_null;
    _stav = 0;
    _timeStartKeyDown = 0;
}

boolean Kajli_Keyboard::isPressed() {
    return (_timeStartKeyDown == 0 && bitRead(_stav, KEYBOARD_STAV_PRESSED) == 1 && bitRead(_stav, KEYBOARD_STAV_LONG_PRESSED) == 0 );
}

boolean Kajli_Keyboard::isLongPressed() {
    return (_timeStartKeyDown == 0 && bitRead(_stav, KEYBOARD_STAV_LONG_PRESSED) == 1 );
}

boolean Kajli_Keyboard::isKeyPressed() {
    if(bitRead(_stav, KEYBOARD_STAV_DED_KEY_PRESSED) == 0){
        return isPressed();
    } else {
        return false;
    }
}

boolean Kajli_Keyboard::isKeyLongPressed() {
    if(bitRead(_stav, KEYBOARD_STAV_DED_KEY_PRESSED) == 0){
        return isLongPressed();
    } else {
        return false;
    }
}

uint8_t Kajli_Keyboard::getKey() {
    byte pom = Key_null;
    pom = _key;
    _key = _tmpKey = Key_null;
    _stav = 0;
    _timeStartKeyDown = 0;
    return pom;
}

uint8_t Kajli_Keyboard::readKey() {
    return _key;
}

void Kajli_Keyboard::handleClick() {}

void Kajli_Keyboard::handleLongClick() {}

void Kajli_Keyboard::tick() {
    unsigned long t;
    uint8_t hwRead;
    t = millis();
    if (_timeStartKeyDown > t) {
        _timeStartKeyDown = t;
    }

    hwRead =_readHwKey();
    if(hwRead != Key_null){
        // neco je zrovna zmackle
        _tmpKey = hwRead;
        bitSet(_stav, KEYBOARD_STAV_PRESS);
        if ((t - KEYBOARD_MIN_TIME_CLICK) > _timeStartKeyDown && _timeStartKeyDown != 0){
            bitSet(_stav, KEYBOARD_STAV_PRESSED);
        }
        if ((t - KEYBOARD_MIN_LONG_TIME_CLICK) > _timeStartKeyDown && _timeStartKeyDown != 0){
            bitSet(_stav, KEYBOARD_STAV_LONG_PRESSED);
        }
        if (_timeStartKeyDown == 0) {
            _timeStartKeyDown = t;
        }
    } else {
        bitClear(_stav, KEYBOARD_STAV_PRESS);
    }
    // vyhodnoceni zmacknuti
    if (_timeStartKeyDown != 0 && bitRead(_stav, KEYBOARD_STAV_PRESS) == 0 && bitRead(_stav, KEYBOARD_STAV_PRESSED) == 1) {
        _key =_tmpKey;
        _timeStartKeyDown = 0;
        if(_tmpKey == Key_ded_key){
            if(bitRead(_stav, KEYBOARD_STAV_DED_KEY_PRESSED) == 1){
                bitClear(_stav, KEYBOARD_STAV_DED_KEY_PRESSED);
            } else {
                bitSet(_stav, KEYBOARD_STAV_DED_KEY_PRESSED);
            }
        } else if ( bitRead(_stav, KEYBOARD_STAV_DED_KEY_PRESSED) == 1){
            bitClear(_stav, KEYBOARD_STAV_DED_KEY_PRESSED);
            _key = _key + KEYBOARD_DED_KEY_PREFIX;
        }
        if (bitRead(_stav, KEYBOARD_STAV_LONG_PRESSED) == 1) {
            handleLongClick();
        } else {
            handleClick();
        }
    }

}

boolean Kajli_Keyboard::isKeyShifted(uint8_t key) {
    return (key >= KEYBOARD_DED_KEY_PREFIX);
}

uint8_t Kajli_Keyboard::getBaseKeyFromShifted(uint8_t key) {
    if(key >= KEYBOARD_DED_KEY_PREFIX){
        return key - KEYBOARD_DED_KEY_PREFIX;
    }
    return key;
}

uint8_t Kajli_Keyboard::getNumberFromKey(uint8_t key) {
    return key - Key_nuber_shift;
}

