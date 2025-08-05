# Digitalni ovladani RX radia Rohde & Schwarz EU-231


> Digital control of the RX radio Rohde & Schwarz EU-231
>
> This is about controlling the EU-231 receiving radio module, which is normally set to one frequency with "thumb" switches. The radio has no display where the frequency would be visible and the frequency cannot be changed on its front panel.
>
>This project adds comfortable keyboard control and a clear display, where the frequency and modes are displayed, as well as information about the strength of the received signal (s-meter) and its amplitude.
>
>It is built using "Arduino nano" (atmel atmega328)

Jedna se o ovladani modulu prijimaciho radia EU-231, ktere se normalne nastavuje "palcovymi" prepinaci na jednu frekvenci. Radio nema zaden display, kde by byla frekvence videt a zmena frekvence se neda provest na jeho celnim panelu.

Tento projekt pridava komfortni ovladani pomoci klavecnice a prehledny display, kde je zobrazena frekvence a mody, dale informace o sile prijimaneho signalu (s-meter) a jeho zdvihu.

Je postaven pomoci "Arduino nano" (atmel atmega328)


# Popis ovladani:

## Provozni mody:

znak zobrazeny na displeji   --  vyznam

*     S  -- provadi se scan pameti
*     s  -- provadi se scan od do
*     R  -- revers frekvence skokove nastavena na - velikost odskoku
*     m  -- cteni ulozene frekvence z pameti
*     M  -- zapis aktualni frekvence do pameti
*     d  -- zadavani cisla pameti pro dual watch
*     D  -- provadi se scan dual watch
*     1  -- nastaveni casu skenovani
*     2  -- nastaveni prahove urovne skenovani
*     4  -- nastaveni velikosti odskoku ( - hodnota)
*     5  -- nastaveni velikosti odskoku ( + hodnota)
*        -- normalni mod (nic neni zobrazeno)


## Popis pameti

* Celkovy pocet pameti je 100, od 00 do 99
* Cislovani pameti je VZDY 2 MISTNE ( 00, 01, 02, 03, ..... 99)
* Specialni vyznamy nekterych pameti:

### cislo pameti  ---  vyznam

*    00        ---  zde ulozena frekvence se nastavi vzdy po zapnuti
*    01 az 09  ---  v modu skenovani pameti se skemuji vsechny tyto pameti
*    98        ---  v modu skenovani od do je ulozena hodnota zacatek skenovaciho intervalu
*    99        ---  v modu skenovani od do je ulozena hodnota konec skenovaciho intervalu


## Popis klavesnice:

tlacitko / sekvence tlacitek   ---  operace

*    `A`       --- prepinani mezi modulaci AM / FM
*    `B`       --- vyp. zap. SQ
*    `C`       --- reverz, frekvence se zmeni o nastaveny odskok
*    `D`       --- nacteni ulozene frekvence z pameti
*    `* D`     --- ulozeni aktualni frekvence do pameti
*    `* A`     --- skenovani pameti
*    `* B`     --- skenovani intervalu
*    `* C`     --- skenovani dual watch
*    `* 1`     --- nastaveni casu skenovani
*    `* 2`     --- nastaveni prahove urovne skenovani
*    `* 4`     --- nastaveni velikosti odskoku ( - hodnota)
*    `* 5`     --- nastaveni velikosti odskoku ( + hodnota)
*    `#`       --- Enter , potrvzeni menene frekvence, nebo zadavaneho ciselneho udaje
*    `0 az 9`  --- cislice


## Mod NORMALNI

zadanim cisla a potvrzenim `#` --- zmeni aktualni frekvence. Zadavane cislo postupne prepisuje aktualni hodnotu frekvece od zadu.

pr.:

```
    aktualni frekvence je: 145 525.0
    zadanim: 1 2 5 #
    se zmeni frekvence na: 145 125.0

    aktualni frekvence je: 145 125.0
    zadanim: 2 1 8 0 0 #
    se zmeni frekvence na: 121 800.0
```


## Mod ZAPIS DO PAMETI

aktualne nastavena frekvence a modulace se ulozi do zvolene pameti.

Priklady:

```
    pro vlozeni do pameti 06, se musi postupne zmacknout:
      * D 0 6
    pro vlozeni do pameti 73, se musi postupne zmacknout:
      * D 7 3
```      


## Mod CTENI Z PAMETI

aktualni frekvence a modulace bude nastavena na hodnotu ulozenou ve zvolene pameti.

Priklady:

```
    pro cteni z pameti 00, se musi postupne zmacknout:
      D 0 0
    pro cteni z pameti 98, se musi postupne zmacknout:
      D 9 8
```      


## Mod SKENOVANI PAMETI

Pro spusteni skenu se musi zmacknout:

`* A`

* Frekvence a modulace se postupne nastavuje devet hodnot ulozenych v pametech 01 az 09.
* Pri zjisteni signalu na dane frekvenci se sken zastavi do doby nez se signal strati.
* Cas mezi zmenami je dle nastaveni konfigurace
* Prahova hodnata signalu je dle nastaveni konfigurace

### Zruseni skenu:
zmacknuti libovolne klavesy. (POZOR zmackla klavesa provede svou normalni akci. Dopokuceni pouzij klavesu # (enter).)



## Mod SKENOVANI OD DO

Pro spusteni skenu se musi zmacknout:

`* B`

* Frekvence se postupne nastavuje po kroku 12.5kHz od hodnoty ulozene v pameti cislo 98 do hodnoty v pameti 99.
* Pri zjisteni signalu na dane frekvenci se sken zastavi do doby nez se signal strati.
* Cas mezi zmenami je dle nastaveni konfigurace
* Prahova hodnata signalu je dle nastaveni konfigurace

### Zruseni skenu:
zmacknuti libovolne klavesy. (POZOR zmackla klavesa provede svou normalni akci. Dopokuceni pouzij klavesu # (enter).)


## Mod skenovani DUAL WATCH

Skenuje dokola 2 frekvence, aktualni frekvenci a frekvenci z vybrane pameti

### Zapnuti:
`* C (cislo pameti)`

Priklad: pro spusteni DW mezi aktualni frekvenci a frkvenci v pameti 08 se zada:

`* C 0 8`

* Pri zjisteni signalu na dane frekvenci se sken zastavi do doby nez se signal strati.
* Cas mezi zmenami je dle nastaveni konfigurace
* Prahova hodnata signalu je dle nastaveni konfigurace

### Zruseni skenu:
zmacknuti libovolne klavesy. (POZOR zmackla klavesa provede svou normalni akci. Dopokuceni pouzij klavesu `#` (enter).)



## Mod REVERS

* Aktualni frekvence je skokove zmenena o nastaveny odskok (viz konfigurace).
* Opusteni modu reverse, se provede zmacknutim jakekoli klavesy kromne C. POZOR zmackla klavesa provede svou normalni akci. Dopokuceni pro opusteni modu reverse pouzij klavesu `#` (enter).
* Po opusteni modu reverse se aktualni frekvence nsatavi zpet na frekvence pred zapnutim reverse.


## MODY nastavovani konfiguraci

`1`  -- nastaveni casu skenovani (cas mezi zmenou frekvence), cas se zadava v ms a muze byt v rozsahu (0 - 60000 ms)

```
   prikad nastaveni 500ms:
     * 1 5 0 0 #
   prikad nastaveni 1s:
     * 1 1 0 0 0 #
```

`2`  -- nastaveni prahove urovne signalu pro skenovani, hodnota je v 10*S ( S1 = 10, S2 = 20 .... ) rozsah (S 0 - 9 )

```
   priklad nastaveni S 1:
     * 2 1 0 #
   priklad nastaveni S 2.5:
     * 2 2 5 #
   priklad nastaveni S 0.5:
     * 2 5 #
```
     
`4,5`  -- nastaveni odskoku je jen jeden a muze nabyvat hodnot (-1 000 000Hz az +1 000 000Hz)

`4`  -- nastaveni pro zapornou hodnotu

```
   priklad nastaveni odskoku -600kHz:
     * 4 6 0 0 0 0 0 #
   priklad nastaveni odskoku -12.5kHz:
     * 4 1 2 5 0 0 #
```     
     
`5`  -- nastaveni pro kladnou hodnotu

```
   priklad nastaveni odskoku +100kHz:
     * 5 1 0 0 0 0 0 #
   priklad nastaveni odskoku +25kHz:
     * 5 2 5 0 0 0 #
```

