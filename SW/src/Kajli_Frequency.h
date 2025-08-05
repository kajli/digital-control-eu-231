//
// Created by libor on 18.2.18.
//

#ifndef KAJLI_FREQUENCY_H
#define KAJLI_FREQUENCY_H


#include <wiring_private.h>

class Kajli_Frequency {
protected:
    uint32_t _frq_min;
    uint32_t _frq_max;
    uint32_t _frq_step;
    void validateFrq();

public:
    /** POZOR pouzivat pouze pro nacteni !!! */
    uint32_t _frekvence;
    Kajli_Frequency(uint32_t frq_min, uint32_t frq_max, uint32_t frq_step);
    Kajli_Frequency(uint32_t frq_min, uint32_t frq_max);
    explicit Kajli_Frequency(uint32_t frq_step);
    Kajli_Frequency();

    void set(uint32_t frq);
    uint32_t get();
    /**
     *
     * @param freq  - pricte, nebo odecte k aktualni frekveci zadanou hodnotu
     * @return
     */
    uint32_t add(long freq);
    uint32_t stepInc();
    uint32_t stepDec();
    uint32_t stepAdd(int pocet);
};


#endif //KAJLI_FREQUENCY_H
