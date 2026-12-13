# Tinkering-kursus for Simon

13. december 2026 · Simon

## Sådan er kurset bygget

Kurset består af 13 moduler fordelt på fem grene. Dine egne projekter er de afsluttende mesterstykker: FeltSans, tank turret og AI-optageren. Regn med 3–4 timer om ugen i cirka et år, fra januar til december 2027.

- **Dine projekter er øvebanerne.** Hvert modul slutter med en milepæl i et projekt, du allerede har i gang. Der er ingen opfundne øvelsesdimser.
- **Hurtigspor, hvor du har baggrunden.** Som marineingeniør og våben- og elektronikofficer kender du kredsløb, mekanik og systemtænkning. M1 og M8 starter derfor med en kort test. Består du den, springer du direkte til milepælen.
- **Forstå nok til at fejlsøge.** Claude Code skriver koden, men du skal selv kunne læse et pinout, måle med multimeter og tolke en fejl i Serial Monitor. Det er forskellen på en prototype, der virker på skrivebordet, og en, der virker i en 2.g-klasse.
- **Ét byggeprojekt ad gangen.** Kurset låser rækkefølgen: FeltSans først, tank turret senere, AI-optageren til sidst. Nye idéer skrives på en parkeringsliste i stedet for at blive startet.
- **Dokumentér undervejs.** Hvert projekt får et GitHub-repo med en README og en projektlog. Så kan du genoptage efter en travl eksamensperiode og senere dele med kolleger.

Hvert modul har fire dele: **læringsmål** (formuleret som "Du kan …"), **øvelser**, en **milepæl** og **ressourcer**.

## Skill tree: det skal du kunne

Alt starter i værkstedet (M0) og forgrener sig i fem grene: elektronik, ESP32 og kode, CAD og 3D-print, mekanik samt Linux og AI. Grenene mødes i dine tre projekter.

![Skill tree](billeder/skill-tree.png)

Inden for en gren tager du modulerne oppefra og ned. Pilene på tværs er de vigtigste krydsforudsætninger. Resten står ved hvert modul under "Forudsætninger".

## Udstyr: hvad du har, og hvad du mangler

Du har allerede det vigtigste til at komme i gang: printer, loddekolbe, ESP32'er, sensorer og servoer. Det, der mangler, er især måleudstyr og småting, der gør lodning sikrere og pænere. Tabellen er sorteret efter, hvornår du får brug for tingene, så du kan købe i takt med modulerne. Ret status-kolonnen, når du har tjekket værkstedet.

| Udstyr | Bruges til | Modul | Status |
| --- | --- | --- | --- |
| Skolens 3D-printer og billigt PLA | Kabinetter, beslag, mekaniske dele | M6 | Har |
| Loddekolbe, tinsuger og loddetin | Stiftlister og ledninger | M2 | Har |
| Breadboards, jumperwires, ESP32-C6/S3, sensorer, SG90-servoer | Alle prototyper | M3–M9 | Har |
| Multimeter: Parkside PDM 300 C3 (kontinuitet, diodetest, µA- og mA-område) | Fejlsøgning og måling af strømforbrug | M1 | Har |
| USB-C-strømmåler | Se strømforbrug fra USB direkte | M1, M5 | Køb nu |
| Flusmiddel-pen, messinguld, hjælpehånd | Pæne lodninger uden kolde samlinger | M2 | Køb nu |
| Lodderøgsudsug eller filter med blæser | Sundere lodning indendørs | M2 | Køb nu |
| Afbidertang, afisoleringstang, fladtang | Ledningsarbejde | M2 | Tjek om du har |
| Krympeflex og varmepistol | Isolering og trækaflastning | M2 | Køb nu |
| Digital skydelære | Mål til CAD og toleranceprøver | M6 | Køb nu |
| Krympetang til JST-XH og Dupont + stiksortiment | Stik, der kan skilles ad, i stedet for loddede ledninger | M2, M4 | Køb senere |
| Laboratoriestrømforsyning med strømbegrænsning | Første opstart af kredsløb uden at brænde noget af | M5, M9 | Køb senere |
| Brandsikker LiPo-pose | Opladning og opbevaring af batterier | M5 | Køb senere |
| 8-kanals logic analyzer (sigrok-kompatibel) | Se I2C- og SPI-trafik, når en sensor ikke svarer | M4 | Køb senere |
| Heat-set inserts M2/M3 og skruesortiment M2–M3 | Kabinetter, der kan skrues op og i mange gange | M7 | Køb senere |
| Temperaturstyret loddekolbe (fx Pinecil) | Finere arbejde, SMD og tykke ledninger | M11 | Har |
| Tandhjul, kugleleje-sortiment, fjedre, kæde eller bælter | Bevægelige dele til tank turret | M8, M9 | Køb senere |

**Gratis software:** VS Code med PlatformIO (ESP32-kode), Onshape eller Fusion (CAD), KiCad (printplader), slicer til skolens printer, Wokwi (simulér ESP32-kredsløb i browseren) og GitHub (projektlog og kode).

**Værksted i nærheden:** [FabLab Middelfart](https://fablabs.io/labs/fablabmiddelfart) ligger på Viaduktvej i Middelfart og hører sammen med et makerspace på biblioteket. Det er værd at besøge, når du får brug for laserskærer eller andet, skolen ikke har.

## Fundament og elektronik (M0–M2)

De første tre moduler giver dig et ordentligt værksted, en sikker måde at måle på og lodninger, der holder i en klasse med 28 elever.

### M0 · Værksted, sikkerhed og arbejdsgang

Gren: rod · Forudsætninger: ingen · Tid: 1 uge

**Læringsmål – du kan:**

- indrette en fast arbejdsplads med ventilation, varmefast underlag og orden i komponenterne
- forklare de tre største risici på et elektronikværksted: lodderøg, varme og lithiumbatterier
- oprette et GitHub-repo med README, projektlog og en pinout-fil
- bede Claude Code om kode, der kan testes: board, pins, biblioteker og ét trin ad gangen

**Øvelser**

1. Sortér komponenter i æsker med etiketter, og lav en inventarliste i repoet.
2. Opret repoet feltsans med mapperne firmware, cad og docs samt en pinout.md.
3. Skriv en parkeringsliste over idéer, du bevidst ikke starter nu.

**Milepæl:** FeltSans-repoet findes med README, pinout og første logindlæg.

**Ressourcer:** GitHubs "Hello World"-guide · Adafruits "Guide to Excellent Soldering" (afsnittet om sikkerhed).

### M1 · Kredsløb og måling (hurtigspor)

Gren: elektronik · Forudsætninger: M0 · Tid: 1–2 uger

**Hurtigspor-test:** Kan du uden hjælp beregne formodstanden til en LED på 3,3 V, forklare en spændingsdeler og måle strøm i serie med multimeteret? Så gå direkte til milepælen.

**Læringsmål – du kan:**

- bruge Ohms lov og effektformlen på typiske 3,3 V- og 5 V-kredsløb
- dimensionere en spændingsdeler, så ESP32'ens ADC kan måle en batterispænding
- forklare pull-up og pull-down, og hvorfor I2C-bussen kræver pull-ups
- måle spænding, strøm, modstand og gennemgang uden at skade måleren eller kredsløbet
- finde forsyningsspænding, strømforbrug, I2C-adresse og pinout i et datablad

**Øvelser**

1. Mål ESP32-C6'ens strømforbrug i tomgang og under WiFi-sending med USB-strømmåleren.
2. Byg en spændingsdeler til en LiPo-celle (op til 4,2 V), så spændingen holder sig inden for ADC'ens måleområde. Sammenlign måling og beregning.
3. Slå SHT40's I2C-adresse og driftsspænding op i databladet.

**Milepæl:** Et strømbudget for FeltSans-boksen i repoet, baseret på målinger, ikke gæt.

**Ressourcer:** Charles Platt: *Make: Electronics* · SparkFuns tutorials om spændingsdelere, pull-ups og multimeter · Falstad-kredsløbssimulatoren i browseren.

### M2 · Lodning og forbindelser

Gren: elektronik · Forudsætninger: M1 · Tid: 2–3 uger

**Læringsmål – du kan:**

- lodde stiftlister og gennemhulskomponenter med blanke, konkave samlinger og genkende en kold lodning
- aflodde med tinsuger og fletning uden at løfte printbaner
- splejse og isolere ledninger med krympeflex og trækaflastning
- krympe JST-XH- og Dupont-stik, så sensorer kan skiftes uden lodning
- flytte et breadboard-kredsløb over på perfboard efter en tegnet plan

**Øvelser**

1. Lod 20 stifter og 10 modstande på perfboard, og inspicér dem med mobilkameraets zoom.
2. Aflod tre af komponenterne igen.
3. Lav fem sensorkabler med JST-stik, og test dem med kontinuitetsbippet.

**Milepæl:** FeltSans-boksens rygrad på perfboard: ESP32, SHT40 og stik til to sensorer, som stadig virker efter en rystetest.

**Ressourcer:** Adafruits "Guide to Excellent Soldering" · SparkFuns "How to Solder: Through-Hole Soldering".

## ESP32, sensorer og strøm (M3–M5)

Her bliver FeltSans til et rigtigt måleinstrument: kode, du forstår, sensorer, du kan stole på, og strøm til en uge i felten.

### M3 · ESP32 og værktøjskæde

Gren: ESP32 og kode · Forudsætninger: M1 · Tid: 2–3 uger

**Læringsmål – du kan:**

- forklare forskellen på ESP32-C6 Super Mini og ESP32-S3 og vælge den rigtige til et projekt
- bygge, uploade og åbne Serial Monitor i VS Code med PlatformIO
- læse et boards pinout og undgå strapping-pins og pins, som USB eller flash optager
- bruge GPIO, PWM, ADC og interrupts i små testprogrammer, som Claude skriver, og som du kan forklare linje for linje
- fejlsøge i en fast rækkefølge: forsyning, ledninger, pins, kode

**Øvelser**

1. Byg fire småprogrammer: blink, knap med interrupt, PWM-dæmpet LED og ADC-læsning af et potentiometer.
2. Simulér kredsløbet i Wokwi først, og byg det bagefter.
3. Lav en fejl med vilje (forkert pin), og find den med Serial Monitor og multimeter.

**Milepæl:** FeltSans-firmware v0.1 læser SHT40 og skriver temperatur og luftfugtighed til Serial hvert 10. sekund.

**Ressourcer:** Random Nerd Tutorials' ESP32-guides · Espressifs datablade for ESP32-C6 og ESP32-S3 · Wokwi.

### M4 · Sensorer og protokoller

Gren: ESP32 og kode · Forudsætninger: M2, M3 · Tid: 3 uger

**Læringsmål – du kan:**

- forklare I2C, SPI, 1-Wire og analog måling, og hvornår man bruger hver
- scanne en I2C-bus, løse adressekonflikter og se, når der mangler pull-ups
- kalibrere en vejecelle med HX711 mod kendte masser og angive måleusikkerheden
- vurdere en sensors nøjagtighed, opløsning og drift ud fra databladet
- bruge en logic analyzer til at finde ud af, hvorfor en sensor ikke svarer

**Øvelser**

1. Kobl SHT40, BME280 og BH1750 på samme I2C-bus, og kør en I2C-scanner.
2. Kalibrér YZC-133-vejecellen med 3–5 kendte masser, og lav en kalibreringskurve.
3. Log temperatur fra DS18B20, SHT40 og BME280 side om side i et døgn, og forklar forskellene.

**Milepæl:** FeltSans-plantevægten: en potteplante i 10 cm-potte på vejecellen logger vandtab over flere dage, og kalibreringen er dokumenteret i repoet.

**I klassen:** Kalibrering og måleusikkerhed med plantevægten er næsten et færdigt forløb til biologi A.

**Ressourcer:** SparkFuns tutorials om I2C, SPI og serielle protokoller · Random Nerd Tutorials om HX711 · sensorernes egne datablade.

### M5 · Strøm og batterier

Gren: elektronik · Forudsætninger: M1, M3 · Tid: 2–3 uger

**Læringsmål – du kan:**

- vælge mellem USB, LiPo, 18650-celler og AA-batterier ud fra strømbudget og ønsket driftstid
- oplade og opbevare en LiPo-celle sikkert med et lademodul med beskyttelseskreds
- bruge buck- og boost-konvertere og LDO-regulatorer, og forklare effekttab og spændingsfald
- bruge deep sleep og wake-up-timer, så forbruget falder fra milliampere til mikroampere
- dimensionere en lille solcelle, der kan holde en logger kørende

**Øvelser**

1. Mål forbruget i aktiv tilstand (mA-området) og i deep sleep (µA-området). I µA-området giver måleren et spændingsfald, så ESP32'en kan genstarte, når den vågner: skift område eller kortslut måleren, mens den er vågen. Find ud af, hvor meget boardets LED og spændingsregulator bruger ud over selve chippen.
2. Beregn driftstiden på et batteri ved måleintervaller på 1, 5 og 15 minutter.
3. Log batterispændingen gennem spændingsdeleren fra M1 i en uge.

**Milepæl:** SMBI FieldLogger kører en uge på batteri og skriver målinger med tidsstempel fra DS3231-uret til SD-kortet.

**Ressourcer:** Random Nerd Tutorials om ESP32 deep sleep · Adafruits guide til Li-ion- og LiPo-batterier · Espressifs dokumentation om sleep modes.

## 3D-print, CAD og mekanik (M6–M9)

Denne del gør dig i stand til at designe dine egne dele i stedet for at lede efter dem på Printables. Mekanikken bygger på din baggrund og bruges mest i tank turret.

### M6 · 3D-print som værktøj

Gren: CAD og 3D-print · Forudsætninger: M0 · Tid: 2 uger

**Læringsmål – du kan:**

- kalibrere første lag, flow og temperatur på skolens printer
- vælge materiale: PLA indendørs, PETG til fugt og varme, TPU til bløde dele og ASA til udendørs brug i sol
- orientere en del efter styrke, overhæng og mindst mulig support
- forklare, hvorfor lagene er printets svage retning, og vælge vægtykkelse og infill efter belastning
- måle de tolerancer, skolens printer faktisk giver for huller, aksler og presning

**Øvelser**

1. Print en tolerancetest med huller og tapper i trin, og notér de mål, der passer.
2. Print den samme krog liggende og stående, og belast begge til brud.
3. Skriv en side i repoet med skolens printerindstillinger og dine tolerancer.

**Milepæl:** Et testkabinet til FeltSans-rygraden fra M2, printet uden support.

**Ressourcer:** CNC Kitchen på YouTube (styrketests af print) · Teaching Techs kalibreringsguide · Prusas vidensbase om materialer.

### M7 · Parametrisk CAD

Gren: CAD og 3D-print · Forudsætninger: M6 · Tid: 3–4 uger

**Læringsmål – du kan:**

- tegne fuldt definerede skitser med constraints og mål
- bygge dele med parametre som vægtykkelse og tolerance, så et kabinet kan ændres via én værdi
- samle printplade, kabinet og låg i en assembly og tjekke for kollisioner
- designe til heat-set inserts, snap-fits, kabelgennemføringer og pakninger mod regn
- eksportere STEP og STL og gemme CAD-filerne i repoet

**Valg af program:** Onshape kører i browseren på din Mac og kan også bruges af elever. Fusion er stærkere, men tungere. Prøv desuden kode-CAD (OpenSCAD eller build123d) på én del: Her beskrives delen i kode, så Claude kan skrive og rette modellen for dig.

**Øvelser**

1. Tegn et beslag til ESP32-boardet ud fra dine egne skydelære-mål.
2. Gør FeltSans-kabinettet parametrisk, så samme model kan laves i to størrelser.
3. Tegn en sensorholder med snap-fit.

**Milepæl:** FeltSans-kabinet v1 med heat-set inserts, sensorstik i siden og plads til batteri.

**Ressourcer:** Onshape Learning Center · Autodesks gratis Fusion-kurser · OpenSCAD-dokumentationen.

### M8 · Mekanik og bevægelse (hurtigspor)

Gren: mekanik · Forudsætninger: M7 · Tid: 2–3 uger

**Hurtigspor-test:** Kan du beregne en gearing, momentet på en arm og kraften fra en fjeder? Så gå direkte til milepælen.

**Læringsmål – du kan:**

- omsætte et servomoment til kraft gennem en arm og et led, og vælge den rigtige armlængde
- designe printbare tandhjul, kamme og stangforbindelser med den ønskede gearing
- bruge kuglelejer, aksler og bøsninger, så bevægelige dele ikke slides eller kører skævt
- bruge fjedre til at lagre energi, fx i en affyringsmekanisme
- vælge mellem bælte, kæde og tandhjul til et drivsystem

**Øvelser**

1. Mål SG90'ens reelle kraft med vejecellen fra M4 ved tre armlængder.
2. Print et tandhjulspar med gearing 3:1, og mål sløret.
3. Byg en fjederaffyring, og mål rækkevidden ved tre fjederspændinger. Brug sikkerhedsbriller.

**Milepæl:** Tank turret-tårnet drejer på én SG90 og har en fjederdrevet affyring, der kan lades manuelt.

**Ressourcer:** Onshapes gear-generator (Spur Gear-featuren) · *507 Mechanical Movements*, en klassisk opslagsbog med mekanismer, frit tilgængelig online.

### M9 · Aktuatorer og drivere

Gren: mekanik · Forudsætninger: M5, M8 · Tid: 3 uger

**Læringsmål – du kan:**

- styre servoer med PWM og give dem egen strømforsyning, så ESP32'en ikke genstarter
- tænde en pumpe eller motor med en logic-level MOSFET og en flyback-diode
- køre DC-motorer begge veje med en H-bro-motordriver
- dæmpe spændingsfald med kondensatorer, når motorer starter
- få Claude til at skrive en tilstandsmaskine for en sekvens som lade, sigte og affyre, og teste den

**Øvelser**

1. Kør fem SG90'er samtidig uden brown-out, og mål strømspidserne.
2. Byg den automatiske vanding fra FieldLogger-planen med MOSFET og 5 V-pumpe.
3. Kør to DC-motorer frem, tilbage og i drej via en H-bro.

**Milepæl:** Tank turret v1 på et printet chassis: kører, drejer tårnet og affyrer på kommando fra knapper.

**Ressourcer:** Random Nerd Tutorials om servoer, MOSFET og motordrivere · Adafruits guide til valg af motor.

## Netværk, produkt og AI (M10–M12)

De sidste moduler gør prototyperne til noget, andre kan bruge: data i skyen, rigtige printplader og en Pi, der kan lytte med.

### M10 · Netværk og data

Gren: ESP32 og kode · Forudsætninger: M4 · Tid: 3 uger

**Læringsmål – du kan:**

- forbinde ESP32 til WiFi og håndtere, at forbindelsen falder ud
- sende målinger via MQTT eller HTTP til en database i skyen og vise dem på en hjemmeside
- gemme målinger på SD-kort og sende dem senere, når der ikke er net
- opdatere firmware trådløst (OTA)
- bruge ESP-NOW til direkte kommunikation mellem to ESP32'er uden router
- holde adgangskoder og API-nøgler ude af et offentligt repo

**Afklar tidligt med skolens IT:** Skolenetværk kræver ofte personligt login (WPA2-Enterprise), som er besværligt på en ESP32. Spørg, om du kan få et separat netværk til udstyr.

**Øvelser**

1. Send SHT40-data til en gratis MQTT-broker, og se dem live.
2. Sluk routeren i en time, og tjek, at ingen målinger går tabt.
3. Lad to ESP32'er sende beskeder til hinanden med ESP-NOW. Det er forberedelsen til to tanks.

**Milepæl:** FeltSans-data vises på en simpel side på smbi.dk, hvor elever kan hente en CSV-fil.

**Ressourcer:** Random Nerd Tutorials om MQTT, ESP-NOW og OTA · HiveMQs "MQTT Essentials".

### M11 · PCB og robusthed

Gren: elektronik · Forudsætninger: M2, M5, M7 · Tid: 4 uger

**Læringsmål – du kan:**

- tegne diagram og printudlæg i KiCad ud fra dit perfboard-kredsløb
- placere afkoblingskondensatorer, brede strømbaner og testpunkter
- tjekke Gerber-filerne og bestille printplader hos en PCB-producent
- lodde enkle SMD-komponenter i 0805-størrelse med temperaturstyret kolbe
- beskytte elektronikken mod fugt og hårdhændede elever med trækaflastning, polaritetsbeskyttelse, sikring og coating
- skrive en kort vejledning, så en kollega kan bruge boksen uden dig

**Øvelser**

1. Tegn FeltSans-rygraden i KiCad, og bestil fem prototypeprint.
2. Lod et print med SMD-modstande og -kondensatorer.
3. Lad en kollega bruge en FeltSans-boks i en time efter vejledningen.

**Milepæl:** FeltSans v1 som klassesæt: fem bokse med eget print, kabinet og vejledning.

**Ressourcer:** KiCads "Getting Started"-guide · Phil's Lab på YouTube (KiCad og PCB-design).

### M12 · Raspberry Pi, lyd og AI

Gren: Linux og AI · Forudsætninger: M5, M10 · Tid: 4 uger

**Læringsmål – du kan:**

- styre din Pi 5 uden skærm via SSH: opdatere, installere pakker og starte tjenester ved boot
- forklare forskellen på en mikrocontroller og en mikrocomputer, og hvornår du bruger hvilken
- optage lyd med en I2S- eller USB-mikrofon og vurdere kvaliteten til møder med flere personer
- transskribere lyd lokalt med Whisper eller via en API og få Claude til at skrive referatet
- tænke privatliv og GDPR ind, når du optager andre mennesker

**Øvelser**

1. Sæt Pi'en op som filserver, og få en tjeneste til at starte automatisk.
2. Optag den samme mødetest med to forskellige mikrofoner, og sammenlign transskriptionerne.
3. Byg kæden optag, transskribér, referat, så resultatet lander i en mappe.

**Milepæl:** En AI-optager-prototype, der optager et møde og leverer et referat. En ESP32 kan godt optage, men transskriptionen skal ske på Pi'en eller i skyen.

**Ressourcer:** Raspberry Pis officielle dokumentation · whisper.cpp på GitHub.

### Mesterstykker

Mesterstykkerne er kursets afsluttende prøver. Hvert er færdigt, når det virker i virkeligheden, ikke kun på skrivebordet.

| Mesterstykke | Kræver | Færdigt, når | Mål |
| --- | --- | --- | --- |
| FeltSans v1 | M2–M5, M7, M10, M11 | Fem bokse bruges i en rigtig time i biologi eller naturgeografi | November 2027 |
| Tank turret v1 | M7–M9 | Én tank kører, sigter og affyrer tændstikker på kommando | September 2027 |
| Tank turret v2 | M10 | To tanks skyder på hinanden og registrerer et fysisk træf, uden at kørsel udløser det | Valgfrit |
| AI-optager | M5, M10, M12 | Optager et lærermøde og leverer et brugbart referat | December 2027 |

**Bonus efter FeltSans:** En FeltSans-sensor monteret på din drone bruger M5, M7 og M10 og kan blive en feltøvelse i naturgeografi.

## Tidsplan 2027

Kurset løber fra januar til december 2027 i fem faser på cirka to måneder. Hver fase slutter med en milepæl, du kan vise frem.

![Tidsplan 2027](billeder/tidsplan-2027.png)

Bliver en fase forsinket, skubber du resten af planen. Spring aldrig en milepæl over for at nå datoen: det er milepælene, der beviser, at du kan det.

## Claude som værkstedsmakker

Claude skriver koden og CAD-scripts. Din opgave er at give præcis kontekst, teste ét trin ad gangen og forstå nok til at opdage, når noget er forkert.

1. **Start med kontekst.** Lad Claude Code læse repoet, især pinout.md, og nævn boardet (fx ESP32-C6 Super Mini), bibliotekerne og hvad der virker lige nu.
2. **Ét trin ad gangen, med en synlig test.** "Få SHT40 til at skrive til Serial. Intet andet." Byg først videre, når testen virker.
3. **Bed om forklaringen.** "Forklar hver linje, som til en kollega, der ikke programmerer." Sådan lærer du at læse koden hen ad vejen.
4. **Giv fejl og målinger ordret.** Kopiér Serial-output, og skriv, hvad multimeteret viser, i stedet for "det virker ikke".
5. **Commit før ændringer.** Så kan du altid gå tilbage til sidste version, der virkede.
6. **Få diagrammet tjekket, før du lodder.** "Tjek pins, spændinger og pull-ups i mit diagram mod databladene."
7. **Lær de ti mest brugte terminalkommandoer.** Fx cd, ls, git status, git commit og pio run. Så ved du, hvad du godkender, når Claude Code beder om lov.
8. **Tjek selv det farlige.** Ved LiPo-batterier, motorer og netspænding sammenligner du altid selv ledningsføringen med databladet, før du sætter strøm på.
