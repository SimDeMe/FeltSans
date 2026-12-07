# Udviklingsplan og designbeslutninger

Modelnavne har en forklaring i parentes, hver gang de nævnes.

## Fase 1: Plantevægten (vinter 2026–27)

En lille **lysimeter** (vægt, der måler en plantes vandforbrug) til
potteplanter: to vægte måler, hvor meget vand der forlader potterne time for
time, og sensorer viser hvorfor.

```
   ┌─────────── ESP32-C6 (mikrocontrollerbræt) ──────────────────┐
   │  OLED (skærm) · BMP280 (lufttryk) · data → Raspberry Pi 5    │
   └──┬───────────┬─────────────┬─────────────────┬──────────────┘
      │ I²C       │ 2 ben hver  │ analog          │ senere
    SHT40       HX711 A       2 × jordfugt        AS7341
  (luft)       HX711 B                            (PAR + spektrum)
                  │ │
         vejecelle A  vejecelle B
        (potte MED plante)  (kontrol: bar jord / anden plante)

   Selvstændigt tillæg: ESP32-C6 + 3 × DS18B20 (temperaturprober)
```

* **I²C** er en to-leder-forbindelse, som skærmen og SHT40
  (temperatur- og fugtsensor) deler. HX711 (vægtforstærker, der omsætter
  vejecellens signal til et tal) bruger i stedet to almindelige ben
  (GPIO) hver, så ingen af dem skal deles via en I²C-omskifter.
* **AS7341** (lyssensor, der måler flere farver hver for sig) er ikke med i
  første version. Den kommer til i trin 5.

Data: brættene sender målingerne til en Raspberry Pi 5 (lille Linux-computer),
som gemmer dem og sender dem online, så målingerne kan følges hjemmefra (se
«Gateway» nedenfor). Brættene har derfor hverken SD-kort eller ur. Til en
enkelt lektion uden Pi'en kan et bræt stadig vise data live på smbi.dk via
USB (Web Serial) eller Bluetooth (Web Bluetooth).

**Firmware lige nu** (4. december 2026): [`feltsans.ino`](../firmware/feltsans/feltsans.ino) (programmet til brættet)
læser SHT40 (fugtsensor) og BMP280 (lufttrykssensor), viser dem på OLED
(skærmen) og laver sit eget wifi med en webside til graf og CSV-eksport. Den
sender endnu ikke til Pi'en.

> **Ændret 22. november 2026:** Pi'en blev købt, og SD-kort, SD-modul og
> DS3231 (ur) på ESP32-brættet er droppet. Planen er vejledende, så nye veje
> er velkomne undervejs.

### Gateway: Raspberry Pi

En Raspberry Pi 5 (lille Linux-computer) samler data fra begge ESP32-C6-bræt
(mikrocontrollerbræt), gemmer dem lokalt på skolen og sender dem videre online
(fx til smbi.dk). Den lokale kopi gør, at intet går tabt, hvis internettet er
nede. Hvilken online-tjeneste data sendes til, er ikke besluttet.

```
  Plantevægt (ESP32-C6) ──────┐   USB-kabel
                              ├─ eller wifi/MQTT ─→ Raspberry Pi 5 ─→ online
  Temperaturboard (ESP32-C6) ─┘                     Mosquitto → InfluxDB → Grafana
                                                    (også eget wifi, hvis skolens net driller)
```

* **Mosquitto**: MQTT-broker (et «postkontor», der modtager sensorbeskeder og
  sender dem videre). MQTT er en let protokol til sensordata.
* **InfluxDB**: tidsseriedatabase (database bygget til målinger med
  tidsstempel). Gemmer hele vinterens historik.
* **Grafana**: dashboard-værktøj (flotte, live grafer i browseren).
* **Node-RED** (valgfrit): visuel programmering, hvor eleverne trækker kasser
  og streger, fx «send besked, når jorden er for tør».

**Hvorfor en Pi og ikke en ESP32 som gateway:** plantevægten står indendørs med
strøm, så Pi'ens strømforbrug (2–5 W) er ligegyldigt. Til gengæld får man en
rigtig database, færdige grafer og Python-programmering, og Pi'en klarer
skolens wifi med personligt login (WPA2-Enterprise) langt nemmere end en
ESP32. Ude i felten (fase 2) er en ESP32-gateway bedre, fordi den kan køre på
batteri.

**Skolens wifi:** spørg IT, om der er et IoT-net (net til udstyr med fælles
adgangskode). Ellers kan Pi'en lave sit eget wifi-netværk, som ESP32-brættene
forbinder til, og selv være forbundet til skolens net med kabel.

**SD-kort og strømsvigt:** Pi'en kører fra et microSD-kort, som kan blive
ødelagt, hvis strømmen pludselig forsvinder. Luk den ned ordentligt, og tag
jævnligt en kopi af databasen. Senere kan den opgraderes med en SSD
(solid state-drev, mere holdbart end SD-kort).

**USB-kabel eller wifi:** står brættene ved siden af Pi'en, er et USB-kabel
det enkleste. Pi 5 har USB-A-porte, og kablet giver både strøm og data, så
wifi ikke kan svigte. Wifi med MQTT bruges, hvis brættene skal stå længere væk.

**Ingen SD-log på brættene, men en buffer:** hvis forbindelsen til Pi'en
falder ud, gemmer brættet målingerne i sin indbyggede flash-hukommelse
(ESP32-C6 har 4 MB) og sender dem bagefter. En måling i minuttet fylder ca.
115 kB i døgnet, så bufferen rækker over en uge.

**Tid:** Pi'en har et indbygget ur med RTC-batteri (holder uret kørende uden
strøm) og henter tiden fra internettet. Brættene får tiden fra Pi'en, eller
Pi'en sætter tidsstempel, når målingen modtages.

### Mini-klimastation (tillæg)

Et tredje ESP32-C6-bræt (mikrocontrollerbræt) med SHT40 (temperatur- og
fugtsensor) og BMP280 (lufttrykssensor). Det sender over wifi til Pi'en og kan
stå et andet sted end planterne: i vindueskarmen, i et andet lokale eller ude
under et printet strålingsskjold. Lufttrykket gør det muligt at følge
vejrfronter, og to stationer kan sammenlignes (inde mod ude, sol mod skygge).
DHT22 (ældre, billigere fugtsensor) er fravalgt for at holde budgettet, men
kan lægges til senere som sammenligning af måleusikkerhed.

### Måler

| Størrelse | Sensor | Bruges til |
|---|---|---|
| Masse, 2 potter | 2 × YZC-133 10 kg (vejecelle, metalbjælke der bøjer en my under vægt) + 2 × HX711 (vægtforstærker) | vandtab (g/h) = fordampning + transpiration |
| Lufttemperatur, luftfugtighed | SHT40 (lille temperatur- og fugtsensor) | damptryksunderskud (VPD; hvor tør luften er for planten) |
| Jordfugtighed, 2 potter | kapacitiv sensor (pind, der måler fugt uden kontakt med vandet) | kalibreres mod vægten |
| Temperatur flere steder | 3 × DS18B20 (vandtæt temperaturprobe) på eget board | jordtemperatur i begge potter og luften ved siden af |
| Lufttryk | BMP280 (lufttrykssensor) på plantevægten og på mini-klimastationen | vejrfronter; fugt og tryk bruges til VPD og luftens massefylde |
| Klima et andet sted | SHT40 + BMP280 (lufttrykssensor) på mini-klimastationen | vejrfronter, inde mod ude, dugpunkt |
| Lys (senere) | AS7341 (lyssensor med flere farvekanaler) | PAR (µmol/m²/s; det lys planten kan bruge) og spektrum |

**Hvorfor to vægte på ét board:** potterne står i samme lys og luft, så
forskellen mellem dem skyldes planten — samme dag, samme vejr.

**Forventet præcision:** opløsning ca. 0,1–0,5 g; en stueplante taber typisk
20–100 g/døgn. Billige vejeceller kan drive nogle gram over døgnet (krybning,
temperatur) → mål afdriften med en sten i et døgn først. Afdriftstesten
afgør også, om HX711 (den billige vægtforstærker) er støjsvag nok, eller om
man skal opgradere til NAU7802 (nyere, mere støjsvag vægtforstærker).

**DS18B20 (temperaturføler) mod luft:** proben sidder i en metalspids og reagerer langsomt
(et minut eller to) — god til jord og vand, mindre god til hurtige
luftændringer. Dem måler SHT40 (fugtsensor) bedre.

**Billig kapacitiv jordfugtsensor (ca. 25 kr) i stedet for GoDirect:** Verniers
Go Direct Soil Moisture Sensor (GDX-SM, ca. 2.258 kr ekskl. moms; måler 0–45 %
volumetrisk vandindhold, altså andel af jordens rumfang, der er vand) måler
efter samme princip som den billige pind, men koster ca. 90 gange mere. Prisen
betaler for fabrikskalibrering, app og tætnet probe — ikke for en bedre måling
til vores formål. Vi bruger de billige og kalibrerer selv mod vægten (forsøg 6),
hvilket giver en kalibrering tilpasset netop vores jord og potte.
Billige pinde har dog to kendte svagheder:
* **Fugt og korrosion:** kanten af printpladen suger vand, og kobberet kan
  korrodere. Lakér kanten og elektronikdelen (neglelak eller konformlak,
  beskyttende lak til printplader), og lad kun den nederste del stå i jorden.
  Vælg gerne den "korrosionsbestandige" variant (HW-390).
* **Kvalitetsspredning:** to pinde af samme model kan give forskellige
  råværdier. Køb 1–2 ekstra, kalibrér hver pind for sig, og sorter dem fra, der
  afviger meget.
Hvis vi vil have et facit at tjekke mod, kan vi låne en GoDirect — det er ikke
nødvendigt for at komme i gang.

**PAR med AS7341 (lyssensor):** sensoren er ikke en kvantesensor (en rigtig PAR-måler);
PAR beregnes fra 8 farvekanaler (415–685 nm) og skal kalibreres mod en rigtig
PAR-måler (Vernier/Apogee — lån evt.). Kalibreringen afhænger af lyskilden
(sol gennem rude ≠ LED-plantelys).

### Forsøg

1. **Døgnrytme i transpiration** — vandtab pr. time følger lyset
   (spalteåbninger).
2. **CAM-planter** — kalanchoe eller pengetræ (*Crassula*) taber vand om
   natten.
3. **Fordampning vs. transpiration** — plante mod bar jord, eller jorden
   dækket med plastfolie.
4. **VPD** — plastpose over planten → højere luftfugtighed → mindre
   transpiration.
5. **Jordens vandkapacitet** — mætning → markkapacitet → visnegrænse;
   plantetilgængeligt vand.
6. **Kalibrering af jordfugtsensoren** mod vægten (vandindhold i g).
7. **Jordtemperatur** (med temperaturboardet) — hvordan potternes
   temperatur følger døgnet, og om den påvirker vandtabet.

Beregninger eleverne laver: vandtab (g/h), transpiration pr. bladareal,
VPD ud fra temperatur og RF (Magnus-formlen), vandindhold (vægt-%).

### Trin

1. Breadboard (stikbræt uden lodning): SHT40 (fugtsensor) + OLED (skærm) virker.
2. Én vægt (HX711 (vægtforstærker) + celle) kalibreret med kendte lodder; afdriftstest.
3. Begge vægte (HX711 (vægtforstærker) på hver sine to ben); målingerne sendes til Pi'en (se trin 8), med buffer i flash, hvis forbindelsen falder ud.
4. Jordfugt; temperaturboard med 3 × DS18B20 (temperaturføler); printet kabinet og
   vægtplatforme.
5. AS7341 (lyssensor) og kalibrering mod en lånt PAR-måler — først når 1–4 virker.
6. smbi.dk-side: forbind via USB/Bluetooth, live-graf, hent log, eksport
   (også dansk Excel-venlig CSV: semikolon og decimalkomma).
7. Første rigtige forsøg + vejledning til `smbi/Øvelser`.
8. Raspberry Pi-gateway (lille Linux-computer): ESP32-brættene sender via
   USB-kabel eller over wifi med MQTT (let protokol til sensordata) til
   Mosquitto (MQTT-broker) på Pi'en; data gemmes i InfluxDB
   (tidsseriedatabase), vises i Grafana (dashboard-værktøj) og sendes videre
   online. Kan bygges sideløbende med trin 3–7, så snart Pi'en er leveret.

Hvis afdriftstesten i trin 2 viser for meget støj med HX711 (vægtforstærker), skiftes til
NAU7802 (vægtforstærker) med TCA9548A (omskifter, der lader to ens sensorer dele I²C-ledninger).
Se opgraderingen i [`indkob.md`](indkob.md).

## Fase 2: Geostationer

To ens udendørs stationer til naturgeografi:
SHT40 (fugtsensor; under printet strålingsskjold, så solen ikke varmer sensoren op),
BMP280 (lufttrykssensor), 3 × DS18B20 (temperaturprober; kan genbruge
temperaturboardet fra fase 1), 2 solceller + ADS1115 (præcis
analog-til-digital-omsætter, der måler solcellernes strøm: indstråling og
albedo), SD, ur, OLED (skærm), LiPo (genopladeligt batteri).

Forsøg: jordens varmebølge (prober i 0–40 cm), albedo, energibalance,
byens varmeø, mikroklima, lagdeling i sø, vejrfronter, højde og tryk,
dugpunkt og tåge.

**Indstråling med solcelle:** mål kortslutningsstrømmen (lille shunt,
1–5 Ω) — ikke tomgangsspændingen, som er logaritmisk. Kalibrér mod skolens
W/m²-måler. Spektralt begrænset (Si: 400–1100 nm), ±5–10 %.

## Fase 3 og videre

* Noder med ESP-NOW (trådløs kommunikation mellem ESP32-bræt uden router)
  til en fælles central (én ESP32 pr. målested).
* LoRa (langtrækkende radio med lavt strømforbrug) til fjerne stationer, med
  en ESP32-gateway i felten. Data ender i samme database på Raspberry Pi'en
  (lille Linux-computer) fra fase 1. Pi'en kan ikke selv tale ESP-NOW, så
  stationer med ESP-NOW kræver en ESP32 i Pi'ens USB-port som modtager.
* Modulstandard (stik, EEPROM-ID), robuste kabinetter, solcelle.
* Undervisningsmateriale og byggesæt.

## Beslutninger

| Emne | Valg | Begrundelse |
|---|---|---|
| Board | Fase 1: billigt ESP32-C6-bræt (mikrocontrollerbræt) fra Ardustore. Fase 2: FireBeetle 2 ESP32-C6 (mikrocontrollerbræt med batteristik) | Fase 1 står indendørs på USB-strøm, så et almindeligt ESP32-C6-bræt (76 kr ex moms) er nok og kan købes i samme ordre som resten. Samme chip, så firmwaren kan flyttes. FireBeetle 2 ESP32-C6 (batteristik + lader, solcelleindgang, batterimåling; 62 kr ved 6 stk.) købes til geostationerne i fase 2. Fase 1 bruger to bræt: plantevægten og temperaturboardet. Det købte bræt er en ESP32-C6 Super Mini; tjek dets batterilader, før det eventuelt bruges i fase 2. |
| Indkøb | Danske butikker, helst én ordre (Ardustore i fase 1) | Hver ekstra butik koster 40–100 kr i fragt. Ægte dele, 1–3 dages levering, faktura. AliExpress er 3–5× billigere på moduler, men med told (3 €/varetype fra 1/7-2026) og risiko for kopier er besparelsen lille ved små ordrer. Relevant senere til klassesæt. |
| Budget | Slank liste først, ca. 580 kr plus ca. 210 kr til temperaturboardet og 152 kr til mini-klimastationen (ex moms, med fragt), plus Pi'en (1.028 kr) | Det dyre springes over, til det er nødvendigt: AS7341 (lyssensor) venter til trin 5, og NAU7802 (vægtforstærker) kommer kun med, hvis afdriftstesten kræver det. Se [`indkob.md`](indkob.md). |
| Gateway | Raspberry Pi 5 4 GB (lille Linux-computer) i fase 1; ESP32 som gateway i felten i fase 2 | Pi'en giver lokal database (InfluxDB) og grafer (Grafana), sender data online og klarer skolens wifi bedre. Den erstatter SD-kort og ur på ESP32-brættene. Købt 22/11-2026 for 1.028 kr ex moms (se [`beholdning.md`](beholdning.md)). Strømforbruget er uden betydning indendørs, men udelukker den i felten. |
| Vægtforstærker | HX711 (billig vægtforstærker); NAU7802 (dyrere, mere støjsvag) som opgradering | HX711-chippen (vægtforstærker) kører på 2,6–5,5 V og virker normalt på 3,3 V, koster ca. en tiendedel og kræver ingen omskifter. NAU7802 (vægtforstærker) har mindre støj og læser hurtigere (80 mod 10 målinger i sekundet) — men kun afdriftstesten viser, om det er nødvendigt. Tjek, at det indkøbte HX711-modul kan køre på 3,3 V. |
| Lys | PAR (lyssensor AS7341) og W/m² (solcelle) — ikke lux | Lux er vægtet efter øjet; omregning til W/m² (≈ lux/110) er usikker, især under trækroner. AS7341 (lyssensor) udsættes til trin 5. |
| Til smbi.dk | Via Pi'en; Web Serial (USB) og Web Bluetooth direkte fra brættet, når Pi'en ikke er med | Live-graf uden app. Chrome/Edge på Windows, Mac, Chromebook, Android. iPhone kun via Bluefy. |
| Tid | Fra Pi'en (internettid og RTC-batteri), gemt i UTC | Undgår sommertidsfejl. DS3231 (ur) er droppet på brættene. |
| Kabinetter | 3D-print på skolen | PETG/ASA udendørs (PLA bliver blød ~55 °C); hvidt strålingsskjold. |
| Firmware | Arduino-rammen via PlatformIO | Modne biblioteker til alle sensorer. |

## Dataformat (udkast)

CSV, én række pr. tidspunkt, enheder i kolonnenavne:

```
tid_utc,masse_A_g,masse_B_g,luft_temp_C,rf_pct,par_umol,jordfugt_A,jordfugt_B
2026-12-10T09:00:00Z,1834.6,1702.1,21.4,38.2,,0.62,0.58
```

`par_umol` er tom, indtil AS7341 (lyssensor) er monteret (trin 5).

Temperaturboardet sender i egen serie med samme tidsformat:

```
tid_utc,temp_1_C,temp_2_C,temp_3_C
2026-12-10T09:00:00Z,20.6,20.9,21.3
```

Metadata (sensorer, kalibrering, interval, hvad der står i potte A og B, og
hvor de tre prober sidder) i en lille fil ved siden af.

## Inspiration

senseBox (Münster), DFRobot SCI DAQ, Bäumker m.fl. 2021 (PAR fra AS7341 (lyssensor),
*Sensors* 21:3390).
