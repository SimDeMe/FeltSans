# Indkøbsliste — fase 1: Plantevægten (slank version)

Alle priser er **ex moms** (butikkernes priser inkl. moms er delt med 1,25
og rundet af).

Mål: **ca. 665 kr** til plantevægten, **ca. 875 kr** med temperaturboardet
(loft: 2.000 kr). Begge tal er med fragt. Raspberry Pi-gatewayen (lille
Linux-computer, der samler data) er købt for 1.028 kr ex moms, så fase 1 og
Pi'en tilsammen lander på ca. 1.905 kr. Se [`beholdning.md`](beholdning.md). Delene skal bruges inden
juleferien 2026. Priser, lager og fragt er kontrolleret på produktsiderne og i
kurven den 21. november 2026 — tjek igen før køb. «ca.» = skøn. Se [`priser.md`](priser.md) for alle priser og
analysen bag listen.

Fase 1 er **én enhed med to vægte**: en potte med plante og en kontrolpotte
side om side, ét sæt klimasensorer. Se [`plan.md`](plan.md).

Kabinet og vægtplatforme printes på skolens 3D-printere.

Ordforklaring: modelnavne har en forklaring i parentes, hver gang de nævnes.

## Hvorfor kun én butik

Ardustore har alt det elektroniske på lager og er billigst på næsten hver
vare. Hver ekstra butik koster en fragt mere: 52 kr hos Let Elektronik og 99 kr
ex moms hos RS. Ardustore tager 39 kr inkl. moms til DAO pakkeshop (PostNord
pakkeshop 45 kr), og ordren kan også hentes gratis efter aftale. Bestilt før
kl. 15 sendes samme dag.

**Bestil snart:** flere varer er der kun få af (se «Lager», tjekket igen 21/11 om eftermiddagen). Der er præcis 3 DS18B20-prober på 3 m tilbage, og Ardustores
sidste pakkedage før jul er 22. og 23. december.

## Ardustore (ardustore.dk) — plantevægten

| Vare | Antal | Pris ex moms | Lager 21/11 |
|---|---|---|---|
| [ESP32-C6 Zigbee WiFi6](https://ardustore.dk/produkt/esp32-c6-zigbee-wifi6-udviklingsboard) (mikrocontrollerbræt, altså «hjernen», der læser sensorerne og gemmer data) | 1 | 76 kr | 7 |
| [Vejecelle YZC-133, 10 kg, stangtype](https://ardustore.dk/produkt/yzc-133-vejecelle-vaegtsensor-bjaelke-10kg) (metalbjælke, der bøjer en my under vægt og giver et lille elektrisk signal) | 2 | 2 × 40 = 80 kr | 7 |
| [HX711-modul](https://ardustore.dk/produkt/hx711-vaegtsensor-vejecelle-module) (vægtforstærker: forstærker vejecellens svage signal og omsætter det til et tal, som boardet kan læse) | 2 | 2 × 20 = 40 kr | 12 |
| [SHT40 temperatur/luftfugtighed](https://ardustore.dk/produkt/sht40-luftfugtigheds-temperatur-i2c-module) (lille sensor, der måler lufttemperatur og luftfugtighed) | 1 | 60 kr | 7 |
| [microSD-modul, SPI](https://ardustore.dk/produkt/micro-sd-kort-hukommelse-spi-module) (lille print, der lader boardet skrive til et SD-kort) | 1 | 20 kr | **2** |
| [Kapacitiv jordfugtsensor](https://ardustore.dk/produkt/capacitive-jord-fugtighedsmaaler-module) (pind, der måler, hvor våd jorden er, uden at komme i kontakt med vandet) | 2 | 2 × 20 = 40 kr | 71 |
| [DS3231 realtidsur](https://ardustore.dk/produkt/ds3231-rtc-realtidsur-module) (lille ur med batteri, så tidsstemplerne stemmer, også efter strømafbrydelse) | 1 | 28 kr | 68 |
| [OLED 0,96" I²C](https://ardustore.dk/produkt/display-oled-0-96-i2c-128x64-module-blaa) (lille skærm, der viser aktuelle målinger) | 1 | 36 kr | 99 |
| [SD-kort 16 GB](https://ardustore.dk/produkt/sd-memory-card-16gb-class-10-adapter) — spring over, hvis skolen har et | 1 | 76 kr | 9 |
| [Breadboard 830 huller](https://ardustore.dk/produkt/breadboard-830-mb-102) (stikbræt uden lodning) | 1 | 36 kr | 55 |
| Jumperkabler ([M-F](https://ardustore.dk/produkt/adafruit-dupont-jumperkabel-m-f-28awg-15cm-20-stk) og [F-F](https://ardustore.dk/produkt/adafruit-dupont-jumperkabel-f-f-28awg-15cm-20-stk), 20 stk. pr. pakke) og [stiftlister](https://ardustore.dk/produkt/pin-header-male-single-row-1x10) | – | 37 kr | 46 / 46 |
| | **Delsum** | **ca. 530 kr** | |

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

## Plantevægten i alt: ca. 665 kr ex moms

530 kr fra Ardustore + 105 kr fra byggemarkedet + 31 kr fragt til DAO
pakkeshop (0 kr ved afhentning). Strøm fra USB-lader — intet batteri nødvendigt, da enheden står
indendørs.

## Tillæg: temperaturboard med 3 prober (ca. 210 kr ex moms)

Et ekstra, selvstændigt board med tre vandtætte temperaturprober. Det
bruges til at måle temperatur flere steder ad gangen, fx i jorden i
planteforsøgene (potte A, potte B og luften ved siden af) eller i forskellige
dybder i jord eller vand. Lægges i samme ordre hos Ardustore, så der ikke
kommer ekstra fragt.

| Vare | Antal | Pris ex moms | Lager 21/11 |
|---|---|---|---|
| [ESP32-C6 Zigbee WiFi6](https://ardustore.dk/produkt/esp32-c6-zigbee-wifi6-udviklingsboard) (endnu et mikrocontrollerbræt, som ovenfor) | 1 | 76 kr | 7 |
| [DS18B20-probe, 3 m](https://ardustore.dk/produkt/ds18b20-temperatur-sensor-3-meter) (temperaturføler på ledning, kan stikkes i jord eller vand; præcision ca. ±0,5 °C) | 3 | 3 × 44 = 132 kr | **3 — præcis nok** |
| [Modstand 10 kΩ](https://ardustore.dk/produkt/metal-film-resistor) (lille komponent, der gør, at prober og board kan «tale sammen» på samme ledning). 4,7 kΩ er udsolgt, så to 10 kΩ sættes parallelt (= 5 kΩ, virker lige så godt) | 2 | ca. 2 kr | 545 |
| | **Delsum** | **ca. 210 kr** | |

* **Vandtæt:** produktsiden bekræfter, at proben er vandtæt og kører på
  3–5,5 V. Er de 4 på lager væk: 2 m-proben hos
  [Let Elektronik](https://let-elektronik.dk/ds18b20-waterproof-temperature-probe-sensor)
  (40 kr/stk. ved 2 stk. eller flere), men det giver 52 kr i fragt.
* **Kun ét ben på boardet:** DS18B20 (temperaturføler) bruger et såkaldt
  1-Wire-system (en fælles ledning, som alle tre prober deles om, hver med
  sit unikke nummer). Derfor er tre prober ikke sværere end én.
* **Uden SD-kort og ur:** boardet kan til at starte med sende data live til
  smbi.dk via USB (Web Serial), mens computeren står tændt. Skal det logge
  selv, lægges SD-modul (20 kr), SD-kort (76 kr) og DS3231 (ur, 28 kr) til,
  altså ca. 125 kr ekstra.
* **Brug til andet end planter:** det samme board kan i fase 2 bruges til
  jordens varmebølge (prober i 0–40 cm dybde) eller lagdeling i en sø.

**I alt med temperaturboard: ca. 875 kr ex moms.**

## Tillæg: Raspberry Pi-gateway (ca. 1.050–1.210 kr ex moms)

> **Købt 22. november 2026** for 1.028 kr ex moms med fragt: Pi 5 4 GB,
> kabinet, strømforsyning og RTC-batteri (holder Pi'ens ur kørende uden
> strøm). Intet SD-kort; vi bruger et 64 GB A1-kort, vi har i forvejen. Se
> [`beholdning.md`](beholdning.md). Tabellen nedenfor er den oprindelige
> plan.

En Raspberry Pi 5 (lille Linux-computer) samler data fra begge ESP32-bræt over
wifi og viser historik og grafer lokalt. Se «Gateway» i [`plan.md`](plan.md).
Ardustore har ikke Pi 5 i vores opslag, så den købes hos raspberrypi.dk (én
fragt mere). Priser fra opslaget 21. november 2026, se [`priser.md`](priser.md).

| Vare | Antal | Pris ex moms | Lager 21/11 |
|---|---|---|---|
| [Raspberry Pi 5, 4 GB](https://raspberrypi.dk/produkt/raspberry-pi-5-4-gb/) (lille Linux-computer; 4 GB hukommelse er rigeligt til database og grafer) | 1 | 759 kr | På lager |
| [Officiel 27 W USB-C-strømforsyning](https://raspberrypi.dk/produkt/raspberry-pi-stroemforsyning-usb-c-eu-5v-5a-hvid/) (Pi 5 kræver 5 V, 5 A; en almindelig USB-lader er ikke nok) | 1 | 95 kr | På lager |
| [Officielt Pi 5-kabinet med blæser](https://raspberrypi.dk/produkt/raspberry-pi-5-case-roed-hvid/) (beskytter og køler, så den kan køre døgnet rundt) | 1 | 87 kr | På lager |
| [microSD 64 GB, Class A2](https://raspberrypi.dk/produkt/64gb-micro-sd-class-a2-raspberry-pi-os/) (hurtigt kort med Raspberry Pi OS (styresystemet) forudinstalleret; 32 GB-udgaven er udsolgt) | 1 | 239 kr | På lager |
| Fragt, pakkeshop | – | 31 kr | |
| | **I alt** | **ca. 1.210 kr** | |

**Billigere variant (ca. 1.050 kr):** læg et ekstra [SD-kort 16 GB](https://ardustore.dk/produkt/sd-memory-card-16gb-class-10-adapter)
(76 kr) i Ardustore-ordren i stedet for 64 GB-kortet. 16 GB rækker til
Raspberry Pi OS Lite (styresystemet uden skrivebord) og flere års målinger,
men kortet er langsommere, og man skal selv installere styresystemet med
Raspberry Pi Imager (gratis program). Ardustore har kun 9 af kortet.

**Budget:** fase 1 (ca. 875 kr) plus den anbefalede Pi (ca. 1.210 kr) giver ca.
2.085 kr og går **ca. 85 kr over loftet** på 2.000 kr. Med den billige variant
bliver det ca. 1.925 kr, altså under loftet. Pi'en kan også vente til efter
jul, da den først skal bruges i trin 8.

* **Ikke nødvendigt:** skærm, tastatur og micro-HDMI-kabel. Pi'en sættes op
  med Raspberry Pi Imager (wifi og SSH, fjernadgang fra en anden computer,
  indstilles før første opstart) og styres derefter fra en bærbar.
* **Netværkskabel:** forbind gerne Pi'en til skolens net med kabel, hvis IT
  tillader det. Så kan den lave sit eget wifi til ESP32-brættene.
* **Pi Zero 2 W** (meget lille og billig Pi) er ikke prissat i opslaget. Den
  kan køre Mosquitto (MQTT-broker) og en lille database, men er sløv til
  Grafana (dashboard-værktøj).
* **Senere opgradering:** en SSD (solid state-drev, mere holdbart end SD-kort)
  via USB, hvis SD-kortet giver problemer. Ikke prissat.

## Endnu billigere, hvis det er nødvendigt

| Tiltag | Sparer ex moms |
|---|---|
| Sæt de tre DS18B20 (temperaturføler) på plantevægtens board, og køb det ekstra board i fase 2 | 76 kr |
| Brug et microSD-kort, som skolen allerede har | 76 kr |
| Hent ordren hos Ardustore i stedet for DAO pakkeshop | 31 kr |

Med alle tre: ca. **690 kr ex moms** for hele fase 1.

## Hvad er sparet væk — og hvornår skal det med?

| Udeladt | Pris ex moms | Hvornår |
|---|---|---|
| AS7341 (lyssensor, der måler flere farver hver for sig, så man kan regne ud, hvor meget lys planten kan bruge, kaldet PAR) | ca. 168 kr | Til trin 5 i planen. Kræver desuden en lånt rigtig lysmåler (Vernier/Apogee) til kalibrering. [Fermion AS7341 hos Let Elektronik](https://let-elektronik.dk/fermion-as7341-11-channel-visible-light-sensor-breakout). |
| FireBeetle 2 ESP32-C6 (mikrocontrollerbræt med batteristik, lader og solcelleindgang) | 62 kr/stk. ved 6 stk. hos Let Elektronik | Fase 2, hvor geostationerne skal køre på batteri og solcelle. Ikke nødvendigt indendørs på USB-strøm. |
| Reservebræt (ekstra mikrocontrollerbræt) | 76 kr | Hvis et board går i stykker. Midlertidigt kan temperaturboardet fungere som reserve. |
| SparkFun TAL220 10 kg (vejecelle af kendt mærke) | 105 kr/stk. hos [RS](https://dk.rs-online.com/web/p/strain-gauges/2836585) | Hvis afdriftstesten viser, at YZC-133 (vejecelle) driver for meget. |
| Opgradering til NAU7802 (nyere, mere støjsvag vægtforstærker, her som SparkFun Qwiic Scale med stik uden lodning, 138,75 kr hos [RS](https://dk.rs-online.com/web/c/?searchTerm=NAU7802); Let Elektronik har den ikke længere) | netto ca. 280–400 kr ekstra | Hvis afdriftstesten viser for meget støj eller drift med HX711. Kræver også TCA9548A (omskifter, der lader to ens sensorer dele ledninger, 20 kr hos [Ardustore](https://ardustore.dk/produkt/tca9548a-i2c-multiplexer-expansion-module)) og Qwiic-kabler (ca. 40 kr), fordi de to NAU7802 har samme adresse på I²C (to-leder-forbindelsen, sensorerne taler over). |
| 1 kg hvid PETG (3D-printmateriale, der tåler sol og vejr) til geostationernes kabinetter | – | Fase 2. |

## Husk

* **Tjek boardets benplacering før køb:** ESP32-C6 Zigbee WiFi6
  (mikrocontrollerbræt) er en «ESP32-C6 Super Mini», et meget lille bræt.
  Produktteksten er delvist forkert (den lover 5 GHz Wi-Fi og analog udgang,
  som chippen ikke har), og antallet af frie ben er ikke oplyst. Super Mini har
  typisk et 5 V-ben og ca. 20 frie ben (GPIO). Fase 1 bruger ca. 12: to HX711
  (vægtforstærker), SD-modulet, I²C og to jordfugtsensorer. Kig på billederne.
* **SD-modulet får 5 V:** produktsiden kræver 4,5–5,5 V, så det skal have
  strøm fra boardets 5 V-ben (fra USB), ikke fra 3,3 V. Signalerne
  kan stadig gå direkte til boardet.
* **HX711 (vægtforstærker) frem for NAU7802 (vægtforstærker) — men med
  forbehold:** HX711 (den billige vægtforstærker) kører ifølge databladet på
  2,6–5,5 V, så den fungerer normalt fint på boardets 3,3 V. NAU7802 (den
  dyrere) har mindre støj og læser hurtigere (80 målinger i sekundet mod 10),
  men det er en opgradering og ikke et krav. Afdriftstesten afgør, om HX711
  (vægtforstærker) er god nok.
* **Ben på boardet:** HX711 (vægtforstærker) bruger to almindelige ben (GPIO)
  hver — i alt 4 til de to vægte, plus ben til SD-kortet og
  jordfugtsensorerne. Tjek boardets benplacering, før der loddes.
* **Vejecellens retning:** pilen på cellen skal pege i belastningens retning,
  og cellen monteres som en udkraget bjælke (fast i den ene ende, platform på
  den anden). 10 kg-cellen giver halv opløsning i forhold til 5 kg, men stadig
  under 1 g.
* **Afdrift:** lad begge vægte veje en sten i et døgn, før det første forsøg.
  YZC-133 (vejecelle) er et billigt mærke, så testen er ekstra vigtig.
* **DS18B20 (temperaturføler) mod luft:** proben sidder i en metalspids og
  reagerer langsomt (et minut eller to). Til hurtige luftændringer er SHT40
  (fugtsensor) bedre.
