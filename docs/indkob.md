# Indkøbsliste — fase 1: Plantevægten (slank version)

Alle priser er **ex moms** (butikkernes priser inkl. moms er delt med 1,25
og rundet af).

Mål: **ca. 800 kr** til plantevægten, **ca. 970 kr** med temperaturboardet
nederst (loft: 2.000 kr). Danske forhandlere, skal bruges inden
juleferien 2026. Priser er fra november 2026 og vejledende — tjek i kurven.
«ca.» = skøn.

**Status:** det meste er købt i ordre #62602 (22. november 2026, ca. 950 kr
ex moms). Se afsnittet «Købt» længere nede for den faktiske indkøbsliste og
hvad der stadig mangler. Tabellerne herunder er den oprindelige plan.

Fase 1 er **én enhed med to vægte**: en potte med plante og en kontrolpotte
side om side, ét sæt klimasensorer. Se [`plan.md`](plan.md).

Kabinet og vægtplatforme printes på skolens 3D-printere.

Ordforklaring: modelnavne har en forklaring i parentes, hver gang de nævnes.

## Let Elektronik (let-elektronik.dk)

| Vare | Antal | Pris ex moms |
|---|---|---|
| [FireBeetle 2 ESP32-C6](https://let-elektronik.dk/firebeetle-2-esp32-c6-iot-development-board-supports-wi-fi-6.-bluetooth-5.-solar-powered) (mikrocontrollerbræt, altså «hjernen», der læser sensorerne og gemmer data). **Erstattet af ESP32-C6 Super Mini, se «Købt» nedenfor** — næsten samme pris | 1 | 74 kr |
| [Vejecelle 5 kg, stangtype (SparkFun TAL220B)](https://let-elektronik.dk/load-cell-5kg.-straight-bar-tal220b) (metalbjælke, der bøjer en my under vægt og giver et lille elektrisk signal) | 2 | ca. 2 × 100 = 200 kr |
| [SHT40 temperatur/luftfugtighed](https://let-elektronik.dk/fermion-sht40-temperature-and-humidity-sensor-breakout) (lille sensor, der måler lufttemperatur og luftfugtighed) | 1 | 79 kr |
| [microSD-breakout (SparkFun, 3,3 V)](https://let-elektronik.dk/shop/1000-hukommelse/544--microsd-transflash-breakout) (lille print, der lader boardet skrive til et SD-kort) | 1 | 48 kr |
| | **Delsum** | **ca. 400 kr** |

Findes 5 kg-cellen ikke på lager: SparkFun 10 kg TAL220 (en tilsvarende
vejecelle til 10 kg, ca. 99 kr ex moms hos Let Elektronik) virker også —
halv opløsning, stadig under 1 g.

## Ardustore (ardustore.dk)

| Vare | Antal | Pris ex moms |
|---|---|---|
| HX711-modul (vægtforstærker: forstærker vejecellens svage signal og omsætter det til et tal, som boardet kan læse) | 2 | ca. 2 × 32 = 64 kr (skøn) |
| [Kapacitiv jordfugtsensor](https://ardustore.dk/produkt/capacitive-jord-fugtighedsmaaler-module) (pind, der måler, hvor våd jorden er, uden at komme i kontakt med vandet) | 2 | 40 kr |
| [DS3231 realtidsur](https://ardustore.dk/produkt/ds3231-rtc-realtidsur-module) (lille ur med batteri, så tidsstemplerne stemmer, også efter strømafbrydelse) | 1 | ca. 32 kr |
| [OLED 0,96" I²C](https://ardustore.dk/produkt/display-oled-0-96-i2c-128x64-module-blaa) (lille skærm, der viser aktuelle målinger) | 1 | 36 kr |
| [SD-kort 16 GB](https://ardustore.dk/produkt/sd-memory-card-16gb-class-10-adapter) | 1 | ca. 40 kr |
| Breadboard (stikbræt uden lodning), jumperkabler, stiftlister | – | ca. 80 kr |
| | **Delsum** | **ca. 290 kr** |

## Byggemarked / elektronikbutik

| Vare | Pris ex moms |
|---|---|
| Loddetin 0,6–0,8 mm m. flusmiddelkerne og afloddefletning (fletning, der suger tin op, hvis man fejllodder) | ca. 80 kr |
| Bolte og skiver til vejecellerne (M4/M5 — se cellens datablad) | ca. 24 kr |
| | **ca. 105 kr** |

Har allerede: bidetang, multimeter, loddestation (Parkside PLSD 48 B2 —
mejselspidsen ved 330–350 °C), 3D-printere, USB-lader.

Droppet fra den første liste: Wago 221-samlemuffer (klemmer til at samle
ledninger), messinguld-spidsrenser og ekstra flusmiddel. Kan købes, hvis
der viser sig behov.

## Købt: ordre #62602 (22. november 2026)

Ordren er sandsynligvis fra Ardustore (varenavnene passer til deres
webshop). Betalt med EAN-betaling, reference «geo-ekstra». Linjepriserne i
ordren er **inkl. moms**; kolonnen ex moms er delt med 1,25 og rundet af.

| Vare | Antal | Inkl. moms | Ex moms | Bruges til |
|---|---|---|---|---|
| ESP32-C6 Zigbee WiFi6 Udviklingsboard (= **ESP32-C6 Super Mini**, [Ardustore varenr. 5274](https://ardustore.dk/produkt/esp32-c6-zigbee-wifi6-udviklingsboard), nu udsolgt) | 3 | 285 kr | 228 kr | Plantevægt, temperaturboard og ét i reserve |
| YZC-133 vejecelle 10 kg (bjælke) | 2 | 100 kr | 80 kr | Plantevægt (i stedet for TAL220B 5 kg) |
| HX711 vægtforstærker | 2 | 50 kr | 40 kr | Plantevægt |
| SHT40 luftfugtighed/temperatur, I²C-modul | 2 | 150 kr | 120 kr | Plantevægt (luft); nr. 2 er ekstra, til fase 2 |
| Kapacitiv jordfugtsensor | 2 | 50 kr | 40 kr | Plantevægt |
| OLED 0,96" I²C 128×64, blå | 1 | 45 kr | 36 kr | Plantevægt |
| Breadboard 830 (MB-102) | 1 | 45 kr | 36 kr | Opbygning |
| Jumperkabler M-F, 15 cm, 20 stk | 1 | 19 kr | 15 kr | Opbygning |
| Jumperkabler F-F, 15 cm, 20 stk | 1 | 19 kr | 15 kr | Opbygning |
| Stiftliste (male header) 1 × 10 | 2 | 8 kr | 6 kr | Lodning af moduler |
| DS18B20 temperaturprobe, 3 m kabel | 3 | 165 kr | 132 kr | Temperaturboard |
| Metalfilm-modstand 10 kΩ | 2 | 2 kr | 2 kr | Til DS18B20, se note |
| Loddetin 0,6 mm, 20 g, blyfri | 1 | 75 kr | 60 kr | Lodning |
| USB-A/USB-C datakabel, 30 cm | 2 | 30 kr | 24 kr | Programmering og strøm |
| Raspberry Pi Micro HDMI–HDMI-adapter, 1 m | 1 | 65 kr | 52 kr | Til Raspberry Pi 5 (se nedenfor) |
| BMP280 lufttryk/temperatur, I²C-modul | 2 | 40 kr | 32 kr | Fase 2 (lufttryk, højde) |
| Delsum | | 1.148 kr | 918 kr | |
| Forsendelse (DAO pakkeshop) | | 39 kr | 31 kr | |
| **I alt** (heraf moms 237,40 kr) | | **1.187 kr** | **ca. 950 kr** | |

Fordelt omtrent: plantevægt ca. 490 kr, temperaturboard ca. 210 kr,
ekstra til fase 2 og reserve ca. 220 kr, forsendelse ca. 30 kr.

### Hvad afviger fra den oprindelige plan?

* **Vejeceller:** YZC-133 10 kg i stedet for TAL220B 5 kg. Meget billigere
  (40 kr ex moms pr. stk. mod ca. 100 kr), men en anden celle. Tjek
  databladet for monteringshuller/bolte og ledningsfarver, før den
  monteres og kobles til HX711. 10 kg giver halv opløsning, hvilket stadig
  er rigeligt til en potte.
* **DS18B20-prober:** 3 m kabel i stedet for ca. 1 m. Praktisk til jord og
  vand, men en længere ledning er mere følsom over for støj.
* **Modstand:** der er købt 10 kΩ, men DS18B20 skal normalt bruge **4,7 kΩ**
  mellem datalinjen og 3,3 V. 10 kΩ kan virke på korte ledninger, men er
  usikkert med tre prober og 3 m kabel. Prøv to 10 kΩ **parallelt**
  (≈ 5 kΩ), eller køb en 4,7 kΩ (ca. 4 kr).
* **Mikrocontroller:** Super Mini i stedet for FireBeetle (se afsnittet
  nedenfor). 3 stk. dækker plantevægt, temperaturboard og reserve.
* **SHT40:** købt som almindeligt I²C-modul hos samme forhandler i stedet
  for DFRobot Fermion hos Let Elektronik. 2 stk.: det ene er reserve eller
  til fase 2.
* **Raspberry Pi 5 (4 GB):** købt separat, ikke i denne ordre (pris og
  forhandler er ikke noteret). Micro HDMI–HDMI-adapteren i ordren er til
  den. Pi'en står ikke i den oprindelige plan. Den kan fx være central, der
  samler data fra boardsene (se fase 3 i [`plan.md`](plan.md)), eller en
  almindelig computer til opsætning. Husk at en Pi 5 skal have en
  USB-C-strømforsyning på 5 V / 5 A (27 W) og et microSD-kort (eller SSD)
  til styresystemet — de er ikke med i ordren.

### Hvad mangler stadig fra fase 1?

Ikke i denne ordre (kan ligge i en anden):

| Vare | Cirka ex moms |
|---|---|
| DS3231 realtidsur | 32 kr |
| microSD-breakout (3,3 V) | 48 kr |
| microSD-kort 16 GB | 40 kr |
| Bolte og skiver til vejecellerne (tjek YZC-133-databladet) | 24 kr |
| Afloddefletning | ? |
| Modstand 4,7 kΩ (valgfri, se ovenfor) | 4 kr |

Det er ca. 150 kr, så fase 1 lander på ca. 1.100 kr ex moms inklusive de
ekstra dele til fase 2 — stadig langt under loftet på 2.000 kr.

### Identificeret ud fra fotos af poserne (4. december 2026)

Ordren rettede en del af mine gæt fra fotoet:

| Pose | Hvad det er |
|---|---|
| Grønt print med HX711-chip og 10 løse ben | **HX711** (vægtforstærker). Silketrykket viser E+, E−, A−, A+, B−, B+ og GND, DT, SCK, VCC. Ordren har 2; kun 1 ses på fotoet. |
| To små print med benene VCC, GND, SCL, SDA, CSB, SDO (det ene lilla) | **De to BMP280** fra ordren. Silketrykket «E/P 280» betyder, at printet er lavet til både BME280 og BMP280, men der er bestilt BMP280. |
| Lille print set bagfra med monteringshuller i hjørnerne og spejlvendt tekst | Mest sandsynligt **SHT40-modulet** (der er bestilt 2). Vend printet om for at bekræfte. |
| Sort liste med guldkontakter | Formentlig en af de to **stiftlister (male header) 1 × 10** fra ordren. Min første gæt, hunstiftliste, var forkert. |

### Super Mini og I²C

**Super Mini har ikke faste SDA- og SCL-ben.** I²C (to-leder-bussen) lægges
på vilkårlige GPIO-ben i koden. Forslag: SDA = GPIO6 og SCL = GPIO7
(`Wire.begin(6, 7);`) — jeg mener, det er Arduino-standarden til ESP32-C6, men
det er ikke slået op. GPIO4–9 og GPIO15 er JTAG- eller strapping-ben (ben der
afgør opstartstilstand) og markeret «use with care», GPIO12–13 er USB og
GPIO16–17 er seriel.

BMP280-modulets ben mod Super Mini:

| Modul | Super Mini |
|---|---|
| VCC | 3V3 (ikke 5V) |
| GND | GND |
| SCL | GPIO7 |
| SDA | GPIO6 |
| CSB | 3V3 (vælger I²C) |
| SDO (trykt «SDD») | GND → adresse 0x76 (3V3 → 0x77); lad den ikke hænge løst |

Tjek chippens ID i register 0xD0: 0x58 = BMP280 (0x60 ville være BME280).

**Opbygning 4. december 2026:** SHT40 og OLED-displayet er begge koblet til
GPIO6 og GPIO7, altså samme to ledninger (en delt I²C-bus). Det er rigtigt: alle
I²C-moduler deler SDA og SCL. Forudsat SDA = GPIO6 og SCL = GPIO7 skal modulernes
SDA-ben alle til GPIO6 og SCL-ben alle til GPIO7. Adresserne kolliderer ikke:
SHT40 0x44, OLED typisk 0x3C (eller 0x3D), BMP280 0x76/0x77, DS3231 0x68.

## Plantevægten i alt: ca. 800 kr ex moms

Strøm fra USB-lader — intet batteri nødvendigt, da enheden står indendørs.

## Tillæg: temperaturboard med 3 prober (ca. 175 kr ex moms)

Et ekstra, selvstændigt board med tre vandtætte temperaturprober. Det
bruges til at måle temperatur flere steder ad gangen, fx i jorden i
planteforsøgene (potte A, potte B og luften ved siden af) eller i forskellige
dybder i jord eller vand.

| Vare | Antal | Pris ex moms |
|---|---|---|
| ESP32-C6 Super Mini (endnu et mikrocontrollerbræt) — **allerede købt**, se «Købt» (oprindelig plan: FireBeetle, 74 kr) | 1 | ca. 76 kr |
| DS18B20-probe (vandtæt temperaturføler på ca. 1 m ledning, kan stikkes i jord eller vand; præcision ca. ±0,5 °C) — tjek Ardustore eller Let Elektronik | 3 | ca. 3 × 32 = 96 kr (skøn) |
| Modstand 4,7 kΩ (lille komponent, der gør, at prober og board kan «tale sammen» på samme ledning) | 1 | ca. 4 kr |
| | **Delsum** | **ca. 175 kr** |

* **Kun ét ben på boardet:** DS18B20 (temperaturføler) bruger et såkaldt
  1-Wire-system (en fælles ledning, som alle tre prober deles om, hver med
  sit unikke nummer). Derfor er tre prober ikke sværere end én.
* **Uden SD-kort og ur:** boardet kan til at starte med sende data live til
  smbi.dk via USB (Web Serial), mens computeren står tændt. Skal det logge
  selv, lægges SD-breakout (ca. 48 kr), SD-kort (ca. 40 kr) og DS3231
  (ur, ca. 32 kr) til, altså ca. 120 kr ekstra.
* **Brug til andet end planter:** det samme board kan i fase 2 bruges til
  jordens varmebølge (prober i 0–40 cm dybde) eller lagdeling i en sø.

**I alt med temperaturboard: ca. 970 kr ex moms.** Med det tredje Super Mini
som reserve (ca. 76 kr) bliver det ca. 1.050 kr, stadig langt under loftet på
2.000 kr.

## Hvad er sparet væk — og hvornår skal det med?

| Udeladt | Pris ex moms | Hvornår |
|---|---|---|
| AS7341 (lyssensor, der måler flere farver hver for sig, så man kan regne ud, hvor meget lys planten kan bruge, kaldet PAR) | ca. 176 kr | Til trin 5 i planen. Kræver desuden en lånt rigtig lysmåler (Vernier/Apogee) til kalibrering. [Fermion AS7341 hos Let Elektronik](https://let-elektronik.dk/fermion-as7341-11-channel-visible-light-sensor-breakout). |
| Reservebræt (ekstra mikrocontrollerbræt) | ca. 76 kr | **Allerede købt:** det tredje Super Mini er reserve. Det er ikke med i totalerne ovenfor. |
| Opgradering til NAU7802 (nyere, mere støjsvag vægtforstærker, her som [Qwiic Scale](https://let-elektronik.dk/qwiic-scale-nau7802) med stik uden lodning) | netto ca. 280–400 kr ekstra | Hvis afdriftstesten viser for meget støj eller drift med HX711. Kræver også TCA9548A (omskifter, der lader to ens sensorer dele ledninger, ca. 24 kr hos [Ardustore](https://ardustore.dk/produkt/tca9548a-i2c-multiplexer-expansion-module)) og Qwiic-kabler (ca. 40 kr), fordi de to NAU7802 har samme adresse på I²C (to-leder-forbindelsen, sensorerne taler over). |
| 1 kg hvid PETG (3D-printmateriale, der tåler sol og vejr) til geostationernes kabinetter | – | Fase 2. |

## Husk

* **HX711 (vægtforstærker) frem for NAU7802 (vægtforstærker) — men med
  forbehold:** HX711 (den billige vægtforstærker) kører ifølge databladet på
  2,6–5,5 V, så den fungerer normalt fint på boardets 3,3 V. NAU7802 (den
  dyrere) har mindre støj og læser hurtigere (80 målinger i sekundet mod 10),
  men det er en opgradering og ikke et krav. Afdriftstesten afgør, om HX711
  (vægtforstærker) er god nok. Tjek at det indkøbte modul kan køre på 3,3 V.
* **Ben på boardet:** HX711 (vægtforstærker) bruger to almindelige ben (GPIO)
  hver — i alt 4 til de to vægte, plus ben til SD-kortet og
  jordfugtsensorerne. Tjek boardets benplacering, før der loddes.
* **Vejecellens retning:** pilen på cellen skal pege i belastningens retning,
  og cellen monteres som en udkraget bjælke (fast i den ene ende, platform på
  den anden). Overbelast den ikke — tjek databladet for YZC-133 (10 kg) for, hvor meget den tåler.
* **Afdrift:** lad begge vægte veje en sten i et døgn, før det første forsøg.
* **DS18B20 (temperaturføler) mod luft:** proben sidder i en metalspids og
  reagerer langsomt (et minut eller to). Til hurtige luftændringer er SHT40
  (fugtsensor) bedre.
