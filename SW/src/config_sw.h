//
// Created by libor on 18.2.18.
//

#ifndef SW_CONFIG_SW_H
#define SW_CONFIG_SW_H

#define FREQUENCY_MIN   110700000
#define FREQUENCY_MAX   277287500
#define FREQUENCY_STEP   12500

#define AVR_COUNT_Z     5
#define AVR_COUNT_S     5

//0xFFE0 - zluta
//0xFFFF - bila
//0x07E0 - zelena
//0x0000 - cerna
//0x001F - modra
//0xDDDD - seda
//0xF800 - cervena
//0xF81F - fialova

//0xFF00 - okrova
//0xF000 - tmave cervena
//0xEEEE - svetle seda
//0x000F - tmave modra

#define BARVA_MAIN_POZADI    0x0000
#define BARVA_MAIN_FREQUENCY    0xFFE0
#define BARVA_TMP_FREQUENCY    0xFFFF
#define BARVA_PREPIS_FREQUENCY    0xF81F
#define BARVA_JEDNOTA_FREQUENCY    0x07E0
#define BARVA_BORDER_INFO   0x001F
#define BARVA_DISABLED      0x001F
#define BARVA_BUTTON    0x07E0
#define BARVA_BUTTON_ALERT  0xF800

#define BARVA_S_MALO    0x07E0
#define BARVA_S_HODNE    0xF81F
#define BARVA_S_PLUS    0xF800
#define S_HODNE10     50
#define S_PLUS10      90

#define BARVA_Z_MALO    0x07E0
#define BARVA_Z_HODNE    0xF800
#define BARVA_Z_OK    0xF81F
#define Z_MALO10    20
#define Z_HODNE10    50

#define MODULACE_FM     1
#define MODULACE_AM     0

#define SQ_ON   1
#define SQ_OFF  0

#define RX_ON   1
#define RX_OFF   0

#define MOD_NORMAL          0
#define MOD_REVERS          1

#define MOD_SCAN_MEMORY     10
#define MOD_SCAN_INTERVAL   11
#define MOD_DUAL            12

#define MOD_MEMORY_READ     20
#define MOD_MEMORY_WRITE    21

#define MOD_CONFIG_SET_SCAN_STOP   22
#define MOD_CONFIG_SET_SCAN_TIME   23

#define MOD_CONFIG_ODSKOK_MINUS   24
#define MOD_CONFIG_ODSKOK_PLUS   25
#define MOD_DUAL_SET            26


// nastaveni prevodni tabulky pro zdvih

#define ZDVIH_0KHZ    10
#define ZDVIH_1KHZ    115
#define ZDVIH_2KHZ    410
#define ZDVIH_3KHZ    424
#define ZDVIH_4KHZ    571
#define ZDVIH_5KHZ    713
#define ZDVIH_6KHZ    860
#define ZDVIH_7KHZ    952
#define ZDVIH_8KHZ    981
#define ZDVIH_9KHZ    983

// konec

// nastaveni prevodni tabulky pro Splus

#define SPLUS_0   59
#define SPLUS_10  133
#define SPLUS_20  232
#define SPLUS_30  300
#define SPLUS_40  314
#define SPLUS_50  319
#define SPLUS_60  322

// konec

// nastaveni prevodni tabulky pro S

#define S_0     24
#define S_1     25
#define S_2     26
#define S_3     27
#define S_4     36
#define S_5     63
#define S_6     149
#define S_7     189
#define S_8     210
#define S_9     224

// konec


#endif //SW_CONFIG_SW_H
