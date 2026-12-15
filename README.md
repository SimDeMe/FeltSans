# FeltSans

Et åbent, modulært sensorsystem til naturvidenskab og feltarbejde — billigt,
fleksibelt og lavet til undervisning i biologi og naturgeografi.

**Status:** Fase 1 — komponenter til **plantevægten** købes ind (november 2026).
Raspberry Pi-gatewayen (lille Linux-computer, der samler data) er købt.

## Fase 1: Plantevægten

To potter på hver sin vægt — én med plante, én til kontrol — plus sensorer
for luft og jordfugt (lys, PAR, kommer til senere). Vægttabet time for time viser
fordampning og transpiration; sensorerne viser hvorfor. Data sendes til en
Raspberry Pi 5 (lille Linux-computer), som gemmer dem og sender dem online. Se
[`docs/plan.md`](docs/plan.md).

## Den lange idé: målenetværk

```
 Node "Skov"      Node "Græs"     Node "Sø"
 (SHT40, lys,     (SHT40, lys,    (3 × DS18B20
  jordfugt)        jordfugt)       i dybder)
      \               |              /
       \---------- ESP-NOW ---------/
                      |
              Central (hub)
        skærm · SD-kort · ur
                      |
         Bluetooth/USB → smbi.dk (live-graf)
```

* **Én ESP32 pr. målested** (ikke pr. sensor). Noderne måler, sender og sover.
* **Centralen** sætter tidsstempler, logger alt på SD-kort, viser oversigt på
  skærmen og sender videre til en side på smbi.dk.
* **ESP-NOW** (radio) kræver hverken router eller internet og rækker typisk 50–200 m.
* Senere kan LoRa (langdistanceradio) erstatte ESP-NOW (radio) og en Raspberry Pi blive central, uden at
  noderne skal laves om.

## Dokumenter

* [`docs/indkob.md`](docs/indkob.md) — slank indkøbsliste til fase 1, én ordre hos Ardustore (ca. 665 kr, ca. 875 kr med temperaturboard, ex moms og med fragt)
* [`docs/beholdning.md`](docs/beholdning.md) — det, vi har: købt udstyr og ting, der fandtes i forvejen
* [`docs/priser.md`](docs/priser.md) — priser og lagerstatus fra butikkerne (opslag 21. november 2026)
* [`docs/plan.md`](docs/plan.md) — udviklingsplan og designbeslutninger
* [`docs/pi-kom-i-gang.md`](docs/pi-kom-i-gang.md) — kom i gang med Raspberry Pi 5 (lille Linux-computer): opsætning, sensorer direkte på GPIO-benene, programmering af ESP32-brættene og vejen mod gatewayen
* [`docs/vision.md`](docs/vision.md) — den lange vision for FeltSans
* [`docs/kursus.html`](docs/kursus.html) — tinkering-kurset som tjekliste og notesbog (åbnes i en browser), med fanen «Komponenter» med pinout og funktion for alt udstyr
* [`docs/komponenter.html`](docs/komponenter.html) — pinout, nøgletal, tegninger og funktion for alt udstyr (åbnes i en browser)
* [`docs/git-kommandoer.html`](docs/git-kommandoer.html) — gængse git- og GitHub-kommandoer (åbnes i en browser, med søgning og kopiér-knapper)
* [`kursus/`](kursus/) — tinkering-kurset, hvor FeltSans er første mesterstykke: kursusplan, fremskridt og logbog

## Platform

**ESP32-C6** (mikrocontrollerchip). Fase 1 står indendørs og bruger et billigt
ESP32-C6-bræt på USB-strøm. Fra fase 2 bruges DFRobot **FireBeetle 2 ESP32-C6**
(mikrocontrollerbræt) til både central og noder: batteristik (PH2.0) med lader,
solcelleindgang, batterispændingsmåling og ca. 36 µA i dyb søvn.

## Licens

Endnu ikke valgt. Forslag: CERN-OHL-S (hardware), MIT (firmware),
CC BY 4.0 (dokumentation og undervisningsmateriale).
