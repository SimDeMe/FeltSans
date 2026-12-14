# Beholdning — det, vi har

Oversigt over udstyr, der er købt eller allerede findes. Hvad der mangler at
blive købt, står i [`indkob.md`](indkob.md).

Modelnavne har en forklaring i parentes, hver gang de nævnes.

## Købt

### 22. november 2026 — Ardustore (fase 1: plantevægt, temperaturboard og mini-klimastation)

Status: **leveret** (set 4. december 2026; ikke alle dele er krydset af).
Ordre #62602, betalt med EAN-betaling (elektronisk faktura til skolen),
reference «geo-ekstra».

| Vare | Antal | Bruges til | Pris inkl. moms | Ex moms |
|---|---|---|---|---|
| ESP32-C6 Zigbee WiFi6 Udviklingsboard («Super Mini», mikrocontrollerbræt) | 3 | Plantevægt, temperaturboard, mini-klimastation | 285,00 kr | 228,00 kr |
| YZC-133 vejecelle 10 kg (metalbjælke, der bøjer en my under vægt) | 2 | Plantevægt | 100,00 kr | 80,00 kr |
| HX711-modul (vægtforstærker) | 2 | Plantevægt | 50,00 kr | 40,00 kr |
| SHT40-modul (temperatur- og fugtsensor) | 2 | Plantevægt, mini-klimastation | 150,00 kr | 120,00 kr |
| BMP280-modul (lufttryk og temperatur) | 2 | Plantevægt, mini-klimastation | 40,00 kr | 32,00 kr |
| Kapacitiv jordfugtsensor | 2 | Plantevægt | 50,00 kr | 40,00 kr |
| OLED 0,96" I²C, blå (lille skærm) | 1 | Plantevægt | 45,00 kr | 36,00 kr |
| DS18B20, 3 m (vandtæt temperaturføler) | 3 | Temperaturboard | 165,00 kr | 132,00 kr |
| Modstand 10 kΩ, metalfilm | 2 | Temperaturboard (to parallelt = 5 kΩ til 1-Wire) | 2,00 kr | 1,60 kr |
| Breadboard 830 huller (stikbræt uden lodning) | 1 | Afprøvning | 45,00 kr | 36,00 kr |
| Jumperkabler Adafruit M-F, 15 cm, 20 stk. | 1 | Afprøvning | 19,00 kr | 15,20 kr |
| Jumperkabler Adafruit F-F, 15 cm, 20 stk. | 1 | Afprøvning | 19,00 kr | 15,20 kr |
| Stiftliste han 1×10 | 2 | Reserve til modulerne | 8,00 kr | 6,40 kr |
| Loddetin 0,6 mm, 20 g, blyfri | 1 | Lodning (brug 350 °C) | 75,00 kr | 60,00 kr |
| USB-A/USB-C-datakabel, 30 cm | 2 | Bræt til Pi eller Mac | 30,00 kr | 24,00 kr |
| Officielt Raspberry Pi micro-HDMI til HDMI, 1 m, hvid | 1 | Skærm til Pi'en ved fejlfinding | 65,00 kr | 52,00 kr |
| Fragt, DAO pakkeshop | – | | 39,00 kr | 31,20 kr |
| **I alt** | | | **1.187,00 kr** (heraf moms 237,40 kr) | **949,60 kr** |

Afvigelser fra den første indkøbsliste:
* **Ingen SD-modul, SD-kort eller DS3231 (ur):** Pi'en gemmer data og
  sender dem online.
* **Lagt til:** mini-klimastationen (bræt, SHT40, BMP280), en BMP280 til
  plantevægten, micro-HDMI-kabel til Pi'en og et ekstra USB-kabel.
* **Modstand:** 4,7 kΩ var udsolgt, så der er købt 2 × 10 kΩ.

Tjek ved levering: at alle 3 DS18B20-prober er med (der var præcis 3 på
lager), og at loddetinnet har flusmiddelkerne.

### 22. november 2026 — raspberrypi.dk (Raspberry Pi-gateway)

Status: **bestilt**, afventer levering til DAO pakkeshop. Betalt med
EAN-betaling (elektronisk faktura til skolen).

| Vare | Antal | Pris inkl. moms | Ex moms |
|---|---|---|---|
| Raspberry Pi 5, 4 GB (lille Linux-computer, der samler og gemmer data) | 1 | 949,00 kr | 759,20 kr |
| RTC-batteri til Raspberry Pi 5 (holder Pi'ens indbyggede ur kørende, når strømmen er slukket) | 1 | 69,00 kr | 55,20 kr |
| Officielt Raspberry Pi 5-kabinet med blæser, rød/hvid | 1 | 109,00 kr | 87,20 kr |
| Officiel 27 W USB-C-strømforsyning, EU, 5 V 5 A, hvid | 1 | 119,00 kr | 95,20 kr |
| Fragt, DAO pakkeshop | – | 39,00 kr | 31,20 kr |
| **I alt** | | **1.285,00 kr** (heraf moms 257,00 kr) | **1.028,00 kr** |

Afvigelser fra indkøbslisten:
* **Intet SD-kort købt:** vi bruger et af de 64 GB A1-kort, vi har i forvejen
  (se nedenfor). Styresystemet installeres selv med Raspberry Pi Imager
  (gratis program).
* **RTC-batteriet er lagt til**, så tidsstemplerne stemmer efter strømsvigt,
  også hvis Pi'en kører uden internet.

### Identificeret ud fra fotos af poserne (4. december 2026)

| Pose | Hvad det er |
|---|---|
| Grønt print med HX711-chip og 10 løse ben | **HX711** (vægtforstærker). Silketrykket viser E+, E−, A−, A+, B−, B+ og GND, DT, SCK, VCC. Ordren har 2; kun 1 ses på fotoet. |
| To små print med benene VCC, GND, SCL, SDA, CSB, SDO (det ene lilla) | **De to BMP280** (lufttrykssensor). Silketrykket «E/P 280» betyder, at printet er lavet til både BME280 (med fugtmåling) og BMP280, men der er bestilt BMP280. |
| Lille print set bagfra med monteringshuller i hjørnerne og spejlvendt tekst | Mest sandsynligt **SHT40-modulet** (temperatur- og fugtsensor). Vend printet om for at bekræfte. |
| Sort liste med guldkontakter | Formentlig en af de to **stiftlister 1 × 10** (metalben til lodning) fra ordren. |

## Koblinger på ESP32-C6 Super Mini

Super Mini (mikrocontrollerbrættet) har ikke faste SDA- og SCL-ben. I²C
(to-leder-forbindelsen) lægges på vilkårlige GPIO-ben i koden. Vi bruger
**SDA = ben 6** og **SCL = ben 7** (`Wire.begin(6, 7);`). Ben 4–9 og 15 er
markeret «use with care» (de påvirker opstart eller fejlsøgning), ben 12–13 er
USB, og ben 16–17 er seriel.

BMP280-modulets (lufttrykssensor) ben:

| Modul | Super Mini |
|---|---|
| VCC | 3V3 (ikke 5V) |
| GND | GND |
| SCL | 7 |
| SDA | 6 |
| CSB | 3V3 (vælger I²C) |
| SDO (trykt «SDD») | GND → adresse 0x76 (3V3 → 0x77); lad den ikke hænge løst |

Tjek chippens ID i register 0xD0: 0x58 = BMP280 (0x60 ville være BME280).

**Opbygning 4. december 2026:** SHT40 (fugtsensor) og OLED (skærm) er begge
koblet til ben 6 og 7, altså samme to ledninger. Adresserne kolliderer ikke:
SHT40 0x44, OLED typisk 0x3C (eller 0x3D), BMP280 0x76/0x77.

## Har i forvejen

| Udstyr | Bemærkning |
|---|---|
| 2 × microSD 64 GB, A1 (hukommelseskort) | Det ene bruges til Pi'en, det andet er reserve. A1 er lidt langsommere end A2 til mange små skrivninger, men rigeligt til gatewayen |
| Loddestation Parkside PLSD 48 B2 | Mejselspidsen ved 330–350 °C |
| Multimeter (måler spænding, strøm og modstand) | |
| Bidetang | |
| 3D-printere | Kabinetter og vægtplatforme |
| USB-lader | Strøm til ESP32-brættene (mikrocontrollerbræt), når de ikke sidder i Pi'en. Ikke nok til Pi 5, som kræver 5 V 5 A |
| USB-C-til-USB-A-omformere | Til at sætte USB-A-datakablerne i Mac'en |
| Skydelære | Måling af moduler før print |
| Varmlimpistol | Fastgør OLED-skærmen i kassens låg |
| M4- og M5-bolte | Til vejecellerne. **Andet hoved end de DIN 912-cylinderskruer, tegningen er lavet til** (se nedenfor) |
| Krympeflex, smal kabelstrip og ledning til faste forbindelser | Samlinger og kabelaflastning |

## Mangler stadig

* **Afloddefletning** (flettet kobberbånd, der suger tin op ved fejllodninger).
  Byggemarked, ca. 20 kr ex moms.
* **Afisoleringstang** (valgfri; bidetangen kan klare det). Byggemarked,
  ca. 30–60 kr.

### Tjek før print af vejestationen

Cellerne har M4 i den ene ende og M5 i den anden. Vejestationen
([`hardware/plantevaegt`](../hardware/plantevaegt/)) er tegnet til
cylinderskruer (DIN 912) med fordybninger på 9,2 × 5,3 mm (M5) og 7,8 × 4,3 mm
(M4). Boltene her har et andet hoved: **mål hovedets bredde og højde med
skydelæren**, og ret `m5_hoved_d`, `m5_hoved_h`, `m4_hoved_d` og `m4_hoved_h` i
`plantevaegt.scad`, hvis hovedet er større. Skruerne skal stadig være 20 mm
lange.

## Budget

| Post | Ex moms |
|---|---|
| Raspberry Pi-gateway (købt) | 1.028 kr |
| Ardustore med fragt (købt) | 949,60 kr |
| Byggemarked: afloddefletning (ikke købt) | ca. 20 kr |
| **Købt indtil nu** | **1.977,60 kr** (2.472,00 kr inkl. moms) |
| **I alt med afloddefletning** | **ca. 1.998 kr** (loft: 2.000 kr). Afisoleringstang er ikke regnet med |
