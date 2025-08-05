/**
* Created by libor on 16.10.16.
 * Obecna abstraktni trida pro praci s klavesnici
*/

#ifndef KAJLI_KEYBOARD_H
#define KAJLI_KEYBOARD_H

#include <Arduino.h>

#ifndef KEYBOARD_MIN_TIME_CLICK
    #define KEYBOARD_MIN_TIME_CLICK 10
#endif
#ifndef KEYBOARD_MIN_LONG_TIME_CLICK
    #define KEYBOARD_MIN_LONG_TIME_CLICK 2000
#endif

#define KEYBOARD_DED_KEY_PREFIX     128

/**
 * definice kodu klaves
 *
 * Klavesy mohou mit kod MAX 127 !!!!!
 * pokud je zmacknuta pred klavesou tgz. mrtva klavesa , tak nazledujici klavesa je  zvysena o KEYBOARD_DED_KEY_PREFIX
 */
#define Key_null        0
#define Key_ded_key     26
#define Key_bell        7

#define Key_enter       13
#define Key_esc         27
#define Key_ok          6
#define Key_delete      127

#define Key_up          1
#define Key_down        3
#define Key_Pup         2
#define Key_Pdown       4
#define Key_left        15
#define Key_right       14


#define Key_plus        43
#define Key_minus       45
#define Key_point       46

#define Key_menu		16
#define Key_user1		17
#define Key_user2		18
#define Key_user3		19
#define Key_user4		20

#define Key_nuber_shift 48
#define Key_0           48
#define Key_1           49
#define Key_2           50
#define Key_3           51
#define Key_4           52
#define Key_5           53
#define Key_6           54
#define Key_7           55
#define Key_8           56
#define Key_9           57

#define Key_A           65
#define Key_B           66
#define Key_C           67
#define Key_D           68
#define Key_E           69
#define Key_F           70
#define Key_G           71
#define Key_H           72
#define Key_I           73
#define Key_J           74
#define Key_K           75
#define Key_L           76
#define Key_M           77
#define Key_N           78
#define Key_O           79
#define Key_P           80
#define Key_Q           81
#define Key_R           82
#define Key_S           83
#define Key_T           84
#define Key_U           85
#define Key_V           86
#define Key_W           87
#define Key_X           88
#define Key_Y           89
#define Key_Z           90


/* -------------------------------- */

#define KEYBOARD_STAV_PRESS 0
#define KEYBOARD_STAV_PRESSED 1
#define KEYBOARD_STAV_LONG_PRESSED 2
#define KEYBOARD_STAV_DED_KEY_PRESSED 3

#define KEYBOARD_GET_NUMBER_FROM_KEY(k) ((k) - Key_nuber_shift)
#define KEYBOARD_GET_BASE_KEY_FROM_SHIFTED(k)  ((k) - KEYBOARD_DED_KEY_PREFIX)

class Kajli_Keyboard{
public:
    Kajli_Keyboard();
    void tick();
    boolean isPressed();
    boolean isLongPressed();
    boolean isKeyPressed();
    boolean isKeyLongPressed();
    boolean isKeyShifted(uint8_t key);
    uint8_t getBaseKeyFromShifted(uint8_t key);
    uint8_t getNumberFromKey(uint8_t key);
    uint8_t getKey();
    uint8_t readKey();
    void handleClick();
    void handleLongClick();

protected:
    virtual uint8_t _readHwKey() = 0;

private:
    byte _stav;
    uint8_t _key , _tmpKey;
    unsigned long _timeStartKeyDown;
};

#endif //KAJLI_KEYBOARD_H
