//
// Created by libor on 18.2.18.
//

#ifndef SW_CONFIG_HW_H
#define SW_CONFIG_HW_H

// nastavení, kde co máme připojeno

// LCD TFT 1.8'' 128x160
#define sclk 13
#define mosi 11
#define cs   10
#define dc   7
#define rst  8

// prevodniky
#define HW_PIN_S   A0
#define HW_PIN_SPLUS   A1
#define HW_PIN_Z   A2

// vstupy
#define HW_PIN_IN_TX        2
#define HW_PIN_IN_STOP_SCAN    3

// vystupy
#define HW_PIN_MODULACE     6
#define HW_PIN_SQ           5
#define HW_PIN_TX           4



#endif //SW_CONFIG_HW_H
