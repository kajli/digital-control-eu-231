//
// Created by libor on 18.2.18.
//


#include "Kajli_Frequency.h"


Kajli_Frequency::Kajli_Frequency() {
    _frekvence = 0;
    _frq_min = 0;
    _frq_max = 0xFFFFFFFF;
    _frq_step = 1;
}

Kajli_Frequency::Kajli_Frequency(uint32_t frq_step) {
    _frekvence = 0;
    _frq_min = 0;
    _frq_max = 0xFFFFFFFF;
    _frq_step = frq_step;
}

Kajli_Frequency::Kajli_Frequency(uint32_t frq_min, uint32_t frq_max) {
    _frekvence = frq_min;
    _frq_min = frq_min;
    _frq_max = frq_max;
    _frq_step = 1;
}

Kajli_Frequency::Kajli_Frequency(uint32_t frq_min, uint32_t frq_max, uint32_t frq_step) {
    _frekvence = frq_min;
    _frq_min = frq_min;
    _frq_max = frq_max;
    _frq_step = frq_step;
}

void Kajli_Frequency::set(uint32_t frq) {
    _frekvence = frq;
    validateFrq();
}

void Kajli_Frequency::validateFrq() {
    uint32_t tmp;
    if(_frekvence < _frq_min){
        _frekvence = _frq_min;
    }
    if(_frekvence > _frq_max){
        _frekvence = _frq_max;
    }
    if(_frq_step >1 ) {
        tmp = _frekvence / _frq_step;
        tmp = tmp * _frq_step;
        if(_frekvence > tmp + (_frq_step / 2) ){
            _frekvence = tmp + _frq_step;
        } else {
            _frekvence = tmp;
        }
    }
}

uint32_t Kajli_Frequency::get() {
    return _frekvence;
}

uint32_t Kajli_Frequency::add(long freq) {
    _frekvence += freq;
    validateFrq();
    return _frekvence;
}

uint32_t Kajli_Frequency::stepDec() {
    return add(_frq_step * -1);
}

uint32_t Kajli_Frequency::stepAdd(int pocet) {
    return add(_frq_step * pocet);
}

uint32_t Kajli_Frequency::stepInc() {
    return add(_frq_step);
}

