//
// Created by libor on 18.2.18.
//
#include <Arduino.h>

#include "config_hw.h"
#include "config_sw.h"

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <Adafruit_MCP23017.h>
#include <EEPROM.h>

#include "Kajli_Frequency.h"
#include "Keyboard.h"

// vytvoření objektu dispeje HW SPI
Adafruit_ST7735 lcd = Adafruit_ST7735(cs, dc, rst);

Kajli_Frequency mainFrequency(FREQUENCY_MIN, FREQUENCY_MAX, FREQUENCY_STEP);

// vytvoreni MCP expanderu pro klavesnici
Adafruit_MCP23017 klavesniceExpander = Adafruit_MCP23017();

// vytvoreni MCP expanderu pro radio nastaveni frekvence
Adafruit_MCP23017 frqExpander = Adafruit_MCP23017();


// vytvoreni klavesnice
Keyboard klavesnice = Keyboard();

void obnovZPameti(uint8_t cislo);
void ulozDoPameti(uint8_t cislo);

uint32_t prepisCisloOdzaduCislem(uint32_t cislo, int delka, uint32_t prepis);

void zobrazFrekvenci(uint16_t barvaPozadi, int pocet, uint32_t zadano);
void setFrequeny();
void obsluhaModulaceButton();
void obsluhaSqButton();
void zobrazHodnotuS();
void zobrazHodnotuZ(uint8_t hodnota);
void zobrazModButton();

void nactiS();
void nactiSplus();
void nactiZ();
void nactiDigiStavy();

void startScreen();
void mainScreen();

void nacteniKonfigurace();
void ulozeniKonfigurace();

struct PametStruct {
    uint32_t frequency;
    byte stavModulace;
};


/* globalni promenne */
PametStruct tmpPamet;
uint8_t cisloPameti = 0;
uint8_t pocetZadanychCislicPameti = 0;
unsigned long tmpCas;
uint32_t scanFrqMin = 0;
uint32_t scanFrqMax = 0;

byte stavModulace = MODULACE_FM;
byte stavSq = SQ_ON;
byte stavMod = MOD_NORMAL;
byte stavRx = RX_OFF;

uint8_t hodnotaS10 = 0;
uint8_t hodnotaSplus = 0;
uint8_t hodnotaZ10 = 0;

uint32_t old_frequency = 0;
byte old_stavModulace = stavModulace;
byte old_stavSq = stavSq;
byte old_stavMod = stavMod;
byte old_stavRx = stavRx;

uint8_t old_hodnotaS10 = 0;
uint8_t old_hodnotaSplus = 0;
uint8_t old_hodnotaZ10 = 0;

uint8_t klavesa = Key_null;

uint32_t zadanaHodnota = 0;
uint8_t zadanaHodnotaDelka = 0;
uint8_t old_zadanaHodnotaDelka = 0;

uint8_t pocetPrumerovaniZInc = 0;
uint8_t pocetPrumerovaniSInc = 0;

uint16_t configScanTime = 100;   // ms - jak dlouho ceka na jednom kanale, nez skoci na dalsi
uint8_t configScanStop = 5;  // s*10 (5 ==> S 0.5) prah signalu pro zastaveni skenovani
int32_t configOdskok = 0;  // velikost odskoku v Hz


/* -- globalni promenne -- */

void setup(void) {

    nacteniKonfigurace();

    // init klavesnice
    klavesniceExpander.begin();  // adresa = 0
    klavesnice.init(klavesniceExpander);

    //init expanderu pro frekvenci
    frqExpander.begin(1);   // adresa = 1
    frqExpander.pinMode(0, OUTPUT);
    frqExpander.pinMode(1, OUTPUT);
    frqExpander.pinMode(2, OUTPUT);
    frqExpander.pinMode(3, OUTPUT);
    frqExpander.pinMode(4, OUTPUT);
    frqExpander.pinMode(5, OUTPUT);
    frqExpander.pinMode(6, OUTPUT);
    frqExpander.pinMode(7, OUTPUT);
    frqExpander.pinMode(8, OUTPUT);
    frqExpander.pinMode(9, OUTPUT);
    frqExpander.pinMode(10, OUTPUT);
    frqExpander.pinMode(11, OUTPUT);
    frqExpander.pinMode(12, OUTPUT);
    frqExpander.pinMode(13, OUTPUT);
    frqExpander.pinMode(14, OUTPUT);
    frqExpander.pinMode(15, OUTPUT);

    pinMode(HW_PIN_IN_TX, INPUT_PULLUP);
    pinMode(HW_PIN_IN_STOP_SCAN, INPUT_PULLUP);
    pinMode(HW_PIN_MODULACE, OUTPUT);
    pinMode(HW_PIN_SQ, OUTPUT);
    pinMode(HW_PIN_TX, OUTPUT);

    // inicializace displeje
    lcd.initR(INITR_BLACKTAB);
    lcd.setRotation(1);

    // init radia na def. hodnoty
    obsluhaSqButton();  // tady se radio zablokuje
    obnovZPameti(0);
    obsluhaModulaceButton();
    setFrequeny();

    startScreen();
    delay(1000);
    mainScreen();
    stavRx = RX_ON;
    obsluhaSqButton();
    obsluhaModulaceButton();
    setFrequeny();
}



void loop(void) {

    klavesnice.tick();

    if(klavesnice.isKeyPressed() || klavesnice.isKeyLongPressed()){
        klavesa = klavesnice.getKey();
        if(stavMod < 20 ){
            if(stavMod == MOD_REVERS) {
                mainFrequency.add(configOdskok * -1);
            }
            stavMod = MOD_NORMAL;
        }
        if(klavesnice.isKeyShifted(klavesa)){
            klavesa = KEYBOARD_GET_BASE_KEY_FROM_SHIFTED(klavesa);
            switch (klavesa){
                case Key_D:
                    if(stavMod == MOD_MEMORY_WRITE){
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_MEMORY_WRITE;
                        cisloPameti = 0;
                        pocetZadanychCislicPameti = 0;
                    }
                    break;
                case Key_A:
                    if(stavMod == MOD_SCAN_MEMORY){
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_SCAN_MEMORY;
                        cisloPameti = 1;
                        tmpCas = millis();
                        obnovZPameti(cisloPameti);
                    }
                    break;
                case Key_C:
                    if(stavMod == MOD_DUAL_SET) {
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_DUAL_SET;
                        cisloPameti = 0;
                        pocetZadanychCislicPameti = 0;
                    }
                    break;
                case Key_B:
                    if(stavMod == MOD_SCAN_INTERVAL){
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_SCAN_INTERVAL;
                        EEPROM.get(98 * sizeof(PametStruct), tmpPamet);
                        scanFrqMin = tmpPamet.frequency;
                        stavModulace = tmpPamet.stavModulace;
                        EEPROM.get(99 * sizeof(PametStruct), tmpPamet);
                        scanFrqMax = tmpPamet.frequency;
                        if(scanFrqMin > scanFrqMax){
                            old_frequency = scanFrqMax;
                            scanFrqMax = scanFrqMin;
                            scanFrqMin = old_frequency;
                        }
                        mainFrequency.set(scanFrqMin);
                        setFrequeny();
                        zobrazFrekvenci(BARVA_MAIN_POZADI, 0, 0);
                        old_frequency = mainFrequency._frekvence;
                        tmpCas = millis();
                    }
                    break;
                case Key_1:
                    if(stavMod == MOD_CONFIG_SET_SCAN_TIME){
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_CONFIG_SET_SCAN_TIME;
                        configScanTime = 0;
                        pocetZadanychCislicPameti = 0;
                    }
                    break;
                case Key_2:
                    if(stavMod == MOD_CONFIG_SET_SCAN_STOP){
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_CONFIG_SET_SCAN_STOP;
                        configScanStop = 0;
                        pocetZadanychCislicPameti = 0;
                    }
                    break;
                case Key_4:
                    if(stavMod == MOD_CONFIG_ODSKOK_MINUS){
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_CONFIG_ODSKOK_MINUS;
                        configOdskok = 0;
                    }
                    break;
                case Key_5:
                    if(stavMod == MOD_CONFIG_ODSKOK_PLUS){
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_CONFIG_ODSKOK_PLUS;
                        configOdskok = 0;
                    }
                    break;
            }
        } else {
            switch (klavesa){
                case Key_A:
                    old_stavModulace = stavModulace;
                    if(stavModulace == MODULACE_FM){
                        stavModulace = MODULACE_AM;
                    } else {
                        stavModulace = MODULACE_FM;
                    }
                    break;
                case Key_B:
                    old_stavSq = stavSq;
                    if(stavSq == SQ_ON){
                        stavSq = SQ_OFF;
                    } else {
                        stavSq = SQ_ON;
                    }
                    break;
                case Key_C:
                    stavMod = MOD_REVERS;
                    mainFrequency.add(configOdskok);
                    break;
                case Key_enter:
                    setFrequeny();
                    if(stavMod == MOD_CONFIG_SET_SCAN_TIME || stavMod == MOD_CONFIG_SET_SCAN_STOP || stavMod == MOD_CONFIG_ODSKOK_PLUS || stavMod == MOD_CONFIG_ODSKOK_MINUS){
                        ulozeniKonfigurace();
                        stavMod = MOD_NORMAL;
                    }
                    break;
                case Key_D:
                    if(stavMod == MOD_MEMORY_READ) {
                        stavMod = MOD_NORMAL;
                    } else {
                        stavMod = MOD_MEMORY_READ;
                        cisloPameti = 0;
                        pocetZadanychCislicPameti = 0;
                    }
                    break;
            }
            if(klavesa >= Key_0 && klavesa <= Key_9 ){
                if(stavMod == MOD_MEMORY_READ || stavMod == MOD_MEMORY_WRITE) {
                    cisloPameti = cisloPameti * 10 + KEYBOARD_GET_NUMBER_FROM_KEY(klavesa);
                    pocetZadanychCislicPameti++;
                } else if(stavMod == MOD_CONFIG_SET_SCAN_TIME && configScanTime <= 5999){
                    configScanTime = configScanTime * 10 + KEYBOARD_GET_NUMBER_FROM_KEY(klavesa);
                } else if(stavMod == MOD_CONFIG_SET_SCAN_STOP &&  pocetZadanychCislicPameti < 2){
                    configScanStop = configScanStop * 10 + KEYBOARD_GET_NUMBER_FROM_KEY(klavesa);
                    pocetZadanychCislicPameti++;
                } else if(stavMod == MOD_CONFIG_ODSKOK_MINUS && configOdskok >= -199999){
                    configOdskok = configOdskok * 10 - KEYBOARD_GET_NUMBER_FROM_KEY(klavesa);
                } else if(stavMod == MOD_CONFIG_ODSKOK_PLUS && configOdskok <= 199999){
                    configOdskok = configOdskok * 10 + KEYBOARD_GET_NUMBER_FROM_KEY(klavesa);
                } else if(stavMod == MOD_DUAL_SET) {
                    cisloPameti = cisloPameti * 10 + KEYBOARD_GET_NUMBER_FROM_KEY(klavesa);
                    pocetZadanychCislicPameti++;
                }
                else if(zadanaHodnotaDelka < 6) {
                    zadanaHodnotaDelka++;
                    zadanaHodnota = (zadanaHodnota * 10) + KEYBOARD_GET_NUMBER_FROM_KEY(klavesa);
                }
            }
        }
    }


/**  obsluha ukazatelu hodnot  */

    nactiS();
    nactiSplus();
    nactiZ();
    nactiDigiStavy();

    pocetPrumerovaniZInc++;
    hodnotaZ10 = (old_hodnotaZ10 + hodnotaZ10) / 2;

    if(old_hodnotaZ10 != hodnotaZ10 && pocetPrumerovaniZInc > AVR_COUNT_Z){        
        zobrazHodnotuZ(hodnotaZ10);
        pocetPrumerovaniZInc = 0;
    }
    old_hodnotaZ10 = hodnotaZ10;

    if(old_hodnotaS10 != hodnotaS10 || old_hodnotaSplus != hodnotaSplus){
        old_hodnotaSplus = hodnotaSplus;
        old_hodnotaS10 = hodnotaS10;
        zobrazHodnotuS();
    }

/**   OBSLUHA AKCI   */

    // scan interval
    if(stavMod == MOD_SCAN_INTERVAL){
        if( hodnotaS10 <= configScanStop && tmpCas + configScanTime <= millis() && digitalRead(HW_PIN_IN_STOP_SCAN) == 1 ) {
            mainFrequency.stepInc();
            if(mainFrequency._frekvence > scanFrqMax){
                mainFrequency.set(scanFrqMin);
            }
            setFrequeny();
            zobrazFrekvenci(BARVA_MAIN_POZADI, 0, 0);
            old_frequency = mainFrequency._frekvence;
            tmpCas = millis();
        }
    }

    // scan pameti
    if(stavMod == MOD_SCAN_MEMORY){
        if(hodnotaS10 <= configScanStop && tmpCas + configScanTime <= millis() && digitalRead(HW_PIN_IN_STOP_SCAN) == 1){
            cisloPameti++;
            if(cisloPameti >=10){
                cisloPameti = 1;
            }
            obnovZPameti(cisloPameti);
            tmpCas = millis();
        }
    }

    //scan dual
    if(stavMod == MOD_DUAL){
        if(hodnotaS10 <= configScanStop && tmpCas + configScanTime <= millis() && digitalRead(HW_PIN_IN_STOP_SCAN) == 1){
            if(cisloPameti == 0){
                mainFrequency.set(scanFrqMin);
                cisloPameti = 1;
            } else {
                mainFrequency.set(scanFrqMax);
                cisloPameti = 0;
            }
            tmpCas = millis();
        }
    }

    //start SCAN DUAL
    if(stavMod == MOD_DUAL_SET && pocetZadanychCislicPameti >=2 ){
        stavMod = MOD_DUAL;
        scanFrqMin = mainFrequency._frekvence;
        EEPROM.get(cisloPameti * sizeof(PametStruct), tmpPamet);
        scanFrqMax = tmpPamet.frequency;
        tmpCas = millis();
        pocetZadanychCislicPameti = 0;
        cisloPameti = 0;
    }

    // nacteni z pameti
    if(stavMod == MOD_MEMORY_READ && pocetZadanychCislicPameti >=2 ){
        stavMod = MOD_NORMAL;
        pocetZadanychCislicPameti = 0;
        obnovZPameti(cisloPameti);
        cisloPameti = 0;
    }

    //ukladani do pameti
    if(stavMod == MOD_MEMORY_WRITE && pocetZadanychCislicPameti >=2 ){
        stavMod = MOD_NORMAL;
        pocetZadanychCislicPameti = 0;
        ulozDoPameti(cisloPameti);
        cisloPameti = 0;
    }

    // mod
    if(old_stavMod != stavMod){
        old_stavMod = stavMod;
        zobrazModButton();
    }

    // modulace
    if(old_stavModulace != stavModulace){
        old_stavModulace = stavModulace;
        obsluhaModulaceButton();
    }

    // skvelc
    if(old_stavSq != stavSq || old_stavRx != stavRx){
        old_stavSq = stavSq;
        old_stavRx = stavRx;
        obsluhaSqButton();
    }

    // zadavani frekvence
    if(zadanaHodnotaDelka > 0 && old_zadanaHodnotaDelka != zadanaHodnotaDelka ){
        old_zadanaHodnotaDelka = zadanaHodnotaDelka;
        zobrazFrekvenci(BARVA_MAIN_POZADI, zadanaHodnotaDelka, zadanaHodnota);
    }
    // nastaveni frekvence
    if(old_frequency != mainFrequency._frekvence){
        old_frequency = mainFrequency._frekvence;
        setFrequeny();
        zobrazFrekvenci(BARVA_MAIN_POZADI, 0, 0);
    }


}
void ulozeniKonfigurace(){
    EEPROM.put(100 * sizeof(PametStruct) , configScanTime);
    EEPROM.put(100 * sizeof(PametStruct) + sizeof(uint16_t) , configScanStop);
    EEPROM.put(100 * sizeof(PametStruct) + sizeof(uint16_t) + sizeof(uint8_t) , configOdskok);
}

void nacteniKonfigurace(){
    EEPROM.get(100 * sizeof(PametStruct) , configScanTime);
    EEPROM.get(100 * sizeof(PametStruct) + sizeof(uint16_t) , configScanStop);
    EEPROM.get(100 * sizeof(PametStruct) + sizeof(uint16_t) + sizeof(uint8_t) , configOdskok);
}

void obnovZPameti(uint8_t cislo){
    EEPROM.get(cislo * sizeof(PametStruct), tmpPamet);
    mainFrequency.set(tmpPamet.frequency);
    stavModulace = tmpPamet.stavModulace;
    setFrequeny();
    obsluhaModulaceButton();
    zobrazFrekvenci(BARVA_MAIN_POZADI, 0, 0);
    old_frequency = mainFrequency._frekvence;
    old_stavModulace = stavModulace;
}

void ulozDoPameti(uint8_t cislo){
    tmpPamet.frequency = mainFrequency._frekvence;
    tmpPamet.stavModulace = stavModulace;
    EEPROM.put(cislo * sizeof(PametStruct), tmpPamet);
}

void setFrequeny(){
    uint16_t set = 0;
    uint32_t f = 0;
    mainFrequency.set( prepisCisloOdzaduCislem(mainFrequency._frekvence, zadanaHodnotaDelka +3 , zadanaHodnota * 1000) );
    zadanaHodnotaDelka = 0;
    zadanaHodnota = 0;
    f = mainFrequency._frekvence;
    old_frequency = f;
    f = static_cast<uint32_t>(f - 110700000);
    if(f >= 80000000){
        bitSet(set, 14);
        f = static_cast<uint32_t>(f - 80000000);
    }
    if(f >= 40000000){
        bitSet(set, 13);
        f = static_cast<uint32_t>(f - 40000000);
    }
    if(f >= 20000000){
        bitSet(set, 12);
        f = static_cast<uint32_t>(f - 20000000);
    }
    if(f >= 10000000){
        bitSet(set, 11);
        f = static_cast<uint32_t>(f - 10000000);
    }
    if(f >= 8000000){
        bitSet(set, 10);
        f = static_cast<uint32_t>(f - 8000000);
    }
    if(f >= 4000000){
        bitSet(set, 9);
        f = static_cast<uint32_t>(f - 4000000);
    }
    if(f >= 2000000){
        bitSet(set, 8);
        f = static_cast<uint32_t>(f - 2000000);
    }
    if(f >= 1000000){
        bitSet(set, 7);
        f = static_cast<uint32_t>(f - 1000000);
    }
    if(f >= 800000){
        bitSet(set, 6);
        f = static_cast<uint32_t>(f - 800000);
    }
    if(f >= 400000){
        bitSet(set, 5);
        f = static_cast<uint32_t>(f - 400000);
    }
    if(f >= 200000){
        bitSet(set, 4);
        f = static_cast<uint32_t>(f - 200000);
    }
    if(f >= 100000){
        bitSet(set, 3);
        f = static_cast<uint32_t>(f - 100000);
    }
    if(f >= 50000){
        bitSet(set, 2);
        f = static_cast<uint32_t>(f - 50000);
    }
    if(f >= 25000){
        bitSet(set, 1);
        f = static_cast<uint32_t>(f - 25000);
    }
    if(f >= 12500){
        bitSet(set, 0);
    }

    frqExpander.writeGPIOAB(set);

    zobrazFrekvenci(BARVA_MAIN_POZADI, 0, 0);
}

void nactiS(){
    int tmp, vystup = 0;
    tmp = analogRead(HW_PIN_S);
    tmp = tmp + analogRead(HW_PIN_S);
    tmp = tmp / 2;
    if(tmp < S_0){
        vystup = 0;
    } else if(tmp < S_1){
        vystup = static_cast<int>(map(tmp, S_0, S_1, 0, 10));
    } else if(tmp < S_2){
        vystup = static_cast<int>(map(tmp, S_1, S_2, 10, 20));
    } else if(tmp < S_3){
        vystup = static_cast<int>(map(tmp, S_2, S_3, 20, 30));
    } else if(tmp < S_4){
        vystup = static_cast<int>(map(tmp, S_3, S_4, 30, 40));
    } else if(tmp < S_5){
        vystup = static_cast<int>(map(tmp, S_4, S_5, 40, 50));
    } else if(tmp < S_6){
        vystup = static_cast<int>(map(tmp, S_5, S_6, 50, 60));
    } else if(tmp < S_7){
        vystup = static_cast<int>(map(tmp, S_6, S_7, 60, 70));
    } else if(tmp < S_8){
        vystup = static_cast<int>(map(tmp, S_7, S_8, 70, 80));
    } else if(tmp < S_9){
        vystup = static_cast<int>(map(tmp, S_8, S_9, 80, 90));
    } else if(tmp >= S_9){
        vystup = 90;
    }
    hodnotaS10 = static_cast<uint8_t>(vystup);
}

void nactiSplus(){
    int tmp, vystup = 0;
    tmp = analogRead(HW_PIN_SPLUS);
    tmp = tmp + analogRead(HW_PIN_SPLUS);
    tmp = tmp /2;
    if(tmp < SPLUS_0){
        vystup = 0;
    } else if(tmp < SPLUS_10){
        vystup = static_cast<int>(map(tmp, SPLUS_0, SPLUS_10, 0, 10));
    } else if(tmp < SPLUS_20){
        vystup = static_cast<int>(map(tmp, SPLUS_10, SPLUS_20, 10, 20));
    } else if(tmp < SPLUS_30){
        vystup = static_cast<int>(map(tmp, SPLUS_20, SPLUS_30, 20, 30));
    } else if(tmp < SPLUS_40){
        vystup = static_cast<int>(map(tmp, SPLUS_30, SPLUS_40, 30, 40));
    } else if(tmp < SPLUS_50){
        vystup = static_cast<int>(map(tmp, SPLUS_40, SPLUS_50, 40, 50));
    } else if(tmp < SPLUS_60){
        vystup = static_cast<int>(map(tmp, SPLUS_50, SPLUS_60, 50, 60));
    } else if(tmp >= SPLUS_60){
        vystup = 60;
    }
    hodnotaSplus = static_cast<uint8_t>(vystup);
}

void nactiZ(){
    int tmp, vystup = 0;
    tmp = analogRead(HW_PIN_Z);
    tmp = tmp + analogRead(HW_PIN_Z);
    tmp = tmp /2;
    if(tmp < ZDVIH_0KHZ){
        vystup = 0;
    } else if(tmp < ZDVIH_1KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_0KHZ, ZDVIH_1KHZ, 0, 10));
    } else if(tmp < ZDVIH_2KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_1KHZ, ZDVIH_2KHZ, 10, 20));
    } else if(tmp < ZDVIH_3KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_2KHZ, ZDVIH_3KHZ, 20, 30));
    } else if(tmp < ZDVIH_4KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_3KHZ, ZDVIH_4KHZ, 30, 40));
    } else if(tmp < ZDVIH_5KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_4KHZ, ZDVIH_5KHZ, 40, 50));
    } else if(tmp < ZDVIH_6KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_5KHZ, ZDVIH_6KHZ, 50, 60));
    } else if(tmp < ZDVIH_7KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_6KHZ, ZDVIH_7KHZ, 60, 70));
    } else if(tmp < ZDVIH_8KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_7KHZ, ZDVIH_8KHZ, 70, 80));
    } else if(tmp < ZDVIH_9KHZ){
        vystup = static_cast<int>(map(tmp, ZDVIH_8KHZ, ZDVIH_9KHZ, 80, 90));
    } else if(tmp >= ZDVIH_9KHZ){
        vystup = 90;
    }
    hodnotaZ10 = static_cast<uint8_t>(vystup);
}

void nactiDigiStavy(){
    int tmp;
    tmp = digitalRead(HW_PIN_IN_TX);
    if(tmp == 0){
        stavRx = RX_OFF;
    } else {
        stavRx = RX_ON;
    }
}

void zobrazFrekvenci(uint16_t barvaPozadi, int pocet = 0, uint32_t zadano = 0){
    int tmp, x = 2, y = 3;
    uint32_t tmpl, f;

    lcd.fillRect(x, y, 139, 21, barvaPozadi);
    lcd.setCursor(x, y);
    lcd.setTextSize(3);
    f = mainFrequency._frekvence;
    if(pocet > 0 ){
        f = prepisCisloOdzaduCislem(f, pocet +3, zadano * 1000);
        lcd.setTextColor(BARVA_TMP_FREQUENCY);
    } else {
        lcd.setTextColor(BARVA_MAIN_FREQUENCY);
    }
    f = f / 100;
    tmp = 1;
    for(uint32_t i = 1000000; i > 0; i = i/10){
        tmpl = f / i;
        f = f - (tmpl * i);
        lcd.setCursor(x, y);
        if(pocet > 0 && 7 - pocet == tmp){
            lcd.setTextColor(BARVA_PREPIS_FREQUENCY);
        }
        lcd.print(tmpl);
        x = x + 18;
        if(tmp == 3 ){
            x = x + 9;
        }
        if(tmp == 6){
            y = y + 6;
            x = x - 3;
            lcd.setCursor(x, y);
            lcd.setTextSize(2);
            if(pocet > 0){
                lcd.setTextColor(BARVA_TMP_FREQUENCY);
            } else {
                lcd.setTextColor(BARVA_MAIN_FREQUENCY);
            }
            lcd.print(F("."));
            x = x + 12;
        }
        tmp++;
    }
}

void obsluhaModulaceButton(){
    lcd.fillRect(134, 33, 24, 14, BARVA_MAIN_POZADI);
    lcd.setTextColor(BARVA_BUTTON);
    lcd.setCursor(134, 33);
    lcd.setTextSize(2);
    if(stavModulace == MODULACE_FM){
        lcd.print(F("FM"));
        digitalWrite(HW_PIN_MODULACE, MODULACE_FM);
    } else {
        lcd.print(F("AM"));
        digitalWrite(HW_PIN_MODULACE, MODULACE_AM);
    }
}

void obsluhaSqButton(){
    lcd.fillRect(99, 33, 24, 14, BARVA_MAIN_POZADI);
    lcd.setCursor(99, 33);
    lcd.setTextSize(2);
    if(stavRx == RX_OFF){
        lcd.setTextColor(BARVA_BUTTON_ALERT);
        lcd.print(F("TX"));
        digitalWrite(HW_PIN_TX, 1);
    } else if(stavSq == SQ_ON){
        lcd.setTextColor(BARVA_BUTTON);
        lcd.print(F("SQ"));
        digitalWrite(HW_PIN_TX, 0);
        digitalWrite(HW_PIN_SQ, 0);
    } else {
        lcd.setTextColor(BARVA_DISABLED);
        lcd.print(F("SQ"));
        digitalWrite(HW_PIN_TX, 0);
        digitalWrite(HW_PIN_SQ, 1);
    }
}

void zobrazModButton(){
    char z;
    lcd.fillRect(77, 33, 12, 14, BARVA_MAIN_POZADI);
    lcd.setCursor(77, 33);
    lcd.setTextSize(2);
    lcd.setTextColor(BARVA_BUTTON);
    switch (stavMod){
        case MOD_SCAN_MEMORY:
            z = 'S';
            break;
        case MOD_SCAN_INTERVAL:
            z = 's';
            break;
        case MOD_DUAL_SET:
            z = 'd';
            break;
        case MOD_DUAL:
            z = 'D';
            break;
        case MOD_REVERS:
            z = 'R';
            break;
        case MOD_MEMORY_READ:
            z = 'm';
            break;
        case MOD_MEMORY_WRITE:
            z = 'M';
            break;
        case MOD_CONFIG_SET_SCAN_TIME:
            z = '1';
            break;
        case MOD_CONFIG_SET_SCAN_STOP:
            z = '2';
            break;
        case MOD_CONFIG_ODSKOK_MINUS:
            z = '4';
            break;
        case MOD_CONFIG_ODSKOK_PLUS:
            z = '5';
            break;
        default:
            z = ' ';
    }
    lcd.print(z);
}

void zobrazHodnotuS(){
    int sirka = 0;
    float ftmp;
    uint16_t barva = BARVA_S_MALO;
    if(hodnotaS10 >= S_HODNE10){
        barva = BARVA_S_HODNE;
    }
    if(hodnotaS10 >= S_PLUS10 || hodnotaSplus > 0){
        barva = BARVA_S_PLUS;
    }
    lcd.fillRect(20, 42, 48, 14, BARVA_MAIN_POZADI);
    lcd.setTextColor(barva);
    lcd.setCursor(20, 42);
    lcd.setTextSize(2);
    if(hodnotaSplus > 0 ){
        lcd.print(F("9+"));
        lcd.print(hodnotaSplus);
    } else {
        ftmp = hodnotaS10;
        ftmp = ftmp / 10;
        lcd.print(ftmp, 1);
    }
    lcd.fillRect(1, 74, 158, 7, BARVA_MAIN_POZADI);
    sirka = static_cast<int>(map(hodnotaS10, 0, 90, 7, 89));
    lcd.fillRect(1, 74, sirka, 7, barva);
    if(hodnotaSplus > 0 ){
        sirka = static_cast<int>(map(hodnotaSplus, 0, 60, 0, 69));
        lcd.fillRect(90, 74, sirka, 7, barva);
    }
}


void zobrazHodnotuZ(uint8_t hodnota){
    int sirka = 0;
    double dtmp;
    uint16_t barva = BARVA_Z_MALO;

    if(hodnota >= Z_MALO10){
        barva = BARVA_Z_OK;
    }
    if(hodnota > Z_HODNE10){
        barva = BARVA_Z_HODNE;
    }
    lcd.fillRect(48, 87, 38, 14, BARVA_MAIN_POZADI);
    lcd.setTextColor(barva);
    lcd.setCursor(48, 87);
    lcd.setTextSize(2);
    dtmp = hodnota;
    dtmp = dtmp / 10;
    lcd.print(dtmp, 1);
    lcd.fillRect(1, 119, 158, 7, BARVA_MAIN_POZADI);
    if(hodnota >= 10){
        dtmp = log10(hodnota);
        dtmp = ( (dtmp -1) * 138) + 21;
        sirka = static_cast<int>(dtmp);
    } else if(hodnota > 0){
        dtmp = log10(hodnota);
        dtmp = (dtmp * 20);
        sirka = static_cast<int>(dtmp);
    }
    if(sirka > 158){ sirka = 1558; }
    lcd.fillRect(1, 119, sirka, 7, barva);
}

void mainScreen(){
    lcd.fillScreen(BARVA_MAIN_POZADI);

    //frekvece
    lcd.drawRoundRect(0, 0, 160, 27, 5, BARVA_BORDER_INFO);
    lcd.setCursor(141, 2);
    lcd.setTextSize(1);
    lcd.setTextColor(BARVA_JEDNOTA_FREQUENCY);
    lcd.print(F("kHz"));

    //butony
    lcd.drawRoundRect(75, 30, 15, 20, 5, BARVA_BORDER_INFO);
    lcd.drawRoundRect(95, 30, 30, 20, 5, BARVA_BORDER_INFO);
    lcd.drawRoundRect(130, 30, 30, 20, 5, BARVA_BORDER_INFO);

    //S-meter
    lcd.setTextColor(ST7735_WHITE);
    lcd.setCursor(0, 42);
    lcd.setTextSize(2);
    lcd.print(F("S"));
    lcd.setCursor(0, 60);
    lcd.setTextSize(1);
    lcd.print(F("S 1  3  5  7  9   +30  +60"));
    lcd.drawRect(0, 73, 160, 9, ST7735_WHITE);

    lcd.drawFastVLine(14, 67, 7, ST7735_WHITE);
    lcd.drawFastVLine(24, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(33, 67, 7, ST7735_WHITE);
    lcd.drawFastVLine(43, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(52, 67, 7, ST7735_WHITE);
    lcd.drawFastVLine(62, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(71, 67, 7, ST7735_WHITE);
    lcd.drawFastVLine(81, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(90, 67, 7, ST7735_WHITE);

    lcd.drawFastVLine(101, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(112, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(125, 67, 7, ST7735_WHITE);
    lcd.drawFastVLine(136, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(147, 69, 5, ST7735_WHITE);
    lcd.drawFastVLine(159, 69, 7, ST7735_WHITE);

    //zdvich
    lcd.setTextColor(ST7735_WHITE);
    lcd.setCursor(0, 87);
    lcd.setTextSize(2);
    lcd.print(F("kHz"));
    lcd.setCursor(0, 105);
    lcd.setTextSize(1);
    lcd.print(F("   1          3    5     9"));
    lcd.drawRect(0, 118, 160, 9, ST7735_WHITE);

    lcd.drawFastVLine(20, 112, 7, ST7735_WHITE);
    lcd.drawFastVLine(62, 114, 5, ST7735_WHITE);
    lcd.drawFastVLine(87, 112, 7, ST7735_WHITE);
    lcd.drawFastVLine(104, 114, 5, ST7735_WHITE);
    lcd.drawFastVLine(117, 112, 7, ST7735_WHITE);
    lcd.drawFastVLine(128, 114, 5, ST7735_WHITE);
    lcd.drawFastVLine(137, 114, 5, ST7735_WHITE);
    lcd.drawFastVLine(145, 114, 5, ST7735_WHITE);
    lcd.drawFastVLine(152, 112, 7, ST7735_WHITE);

}

void startScreen(){
    lcd.fillScreen(0x2222);
    lcd.setTextColor(ST7735_GREEN);
    lcd.setTextSize(2);
    lcd.setCursor(0,0);
    lcd.print(F(".RX CONTROLL."));

    lcd.setTextColor(ST7735_RED);
    lcd.setTextSize(3);
    lcd.setCursor(25,50);
    lcd.print(F("OK2PZA"));

    lcd.setTextColor(ST7735_MAGENTA);
    lcd.setTextSize(1);
    lcd.setCursor(55,120);
    lcd.print(F("created by OK2JLD"));
}


uint32_t prepisCisloOdzaduCislem(uint32_t cislo, int delka, uint32_t prepis){
    uint32_t tmp, tmp2 = 1;
    if(delka > 0 ){
        for(int i = 0; i < delka; i++){
            tmp2 = tmp2 * 10;
        }
        tmp = cislo / tmp2;
        tmp = tmp * tmp2;
        tmp2 = tmp + prepis;
    } else {
        tmp2 = cislo;
    }
    return tmp2;
}