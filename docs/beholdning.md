# Beholdning — det, vi har

Oversigt over udstyr, der er købt eller allerede findes. Hvad der mangler at
blive købt, står i [`indkob.md`](indkob.md).

Modelnavne har en forklaring i parentes, hver gang de nævnes.

## Købt

### 22. november 2026 — Ardustore (fase 1: plantevægt, temperaturboard og mini-klimastation)

Status: **bestilt**, afventer levering til DAO pakkeshop (2–4 dage). Betalt
med EAN-betaling (elektronisk faktura til skolen).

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

## Mangler stadig

* **Byggemarked:** afloddefletning, bolte og skiver til vejecellerne (typisk M4
  i den ene ende og M5 i den anden — tjek cellerne, når de kommer), evt.
  krympeflex. Ca. 45 kr ex moms.
* **Ledning til faste forbindelser:** brug et gammelt netværkskabel (CAT5/6)
  eller afklippede jumperkabler. Ikke installationskabel.

## Budget

| Post | Ex moms |
|---|---|
| Raspberry Pi-gateway (købt) | 1.028 kr |
| Ardustore med fragt (købt) | 949,60 kr |
| Byggemarked: afloddefletning og bolte (ikke købt) | ca. 45 kr |
| **Købt indtil nu** | **1.977,60 kr** (2.472,00 kr inkl. moms) |
| **I alt med byggemarked** | **ca. 2.023 kr** (loft: 2.000 kr, ca. 23 kr over) |
