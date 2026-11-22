# Kom i gang med Raspberry Pi 5

En guide til de første timer med Pi'en (lille Linux-computer, der samler og
gemmer data): opsætning, de første sensorer direkte på Pi'en og vejen hen mod
gatewayen (Pi'en som samlepunkt for data) fra [`plan.md`](plan.md).

Modelnavne og faguttryk har en forklaring i parentes, hver gang de nævnes.

Udstyret står i [`beholdning.md`](beholdning.md).

## 1. Opsætning uden skærm

Det, der skal bruges: Pi 5, et 64 GB microSD-kort (hukommelseskort), den
officielle 27 W-strømforsyning (5 V 5 A) og en Mac på samme wifi.

1. Installér **Raspberry Pi Imager** (gratis program) på Mac'en.
2. Vælg *Raspberry Pi 5*, *Raspberry Pi OS (64-bit)* (styresystemet) og
   SD-kortet.
3. Gå til *Indstillinger* (tandhjulet eller "Rediger indstillinger") før du
   skriver kortet:
   * værtsnavn: `feltsans` (navnet, Pi'en har på netværket)
   * brugernavn og en adgangskode, I selv vælger
   * wifi-navn og -adgangskode
   * slå **SSH** (fjernstyring via terminalen) til
   * tidszone `Europe/Copenhagen`
4. Skriv kortet, sæt det i Pi'en og tilslut strøm. Vent 1–2 minutter.
5. Log ind fra Mac'ens terminal:

```bash
ssh brugernavn@feltsans.local
```

6. Opdatér systemet:

```bash
sudo apt update && sudo apt full-upgrade -y
```

**Skolens wifi:** kræver nettet login med brugernavn (WPA2-Enterprise), virker
indstillingen i Imager ikke. Brug så mobilens hotspot den første gang, og se
afsnittet om wifi i [`plan.md`](plan.md).

**Micro-HDMI-kablet** (til skærm) er kun til fejlfinding, fx hvis Pi'en ikke
dukker op på netværket.

## 2. Slå I²C og 1-Wire til

* **I²C** (to-tråds bus, hvor flere sensorer deler de samme to ben) bruges af
  SHT40, BMP280 og OLED-skærmen.
* **1-Wire** (én-tråds bus) bruges af DS18B20-proberne.

```bash
sudo raspi-config nonint do_i2c 0
sudo raspi-config nonint do_onewire 0
sudo apt install -y i2c-tools python3-venv
sudo reboot
```

(`0` betyder "slå til" i `raspi-config`.)

## 3. GPIO-benene

Pi'en har 40 GPIO-ben (generelle ind- og udgangsben). Låget på det officielle
kabinet skal af, før man kan komme til dem. Ben 1 sidder i hjørnet ved
SD-kortet og er markeret med en firkantet loddeø.

| Ben | Navn | Bruges til |
|---|---|---|
| 1 | 3,3 V | Strøm til sensorerne |
| 3 | GPIO 2 / SDA | I²C-data |
| 5 | GPIO 3 / SCL | I²C-takt |
| 6 | GND | Stel (minus) |
| 7 | GPIO 4 | 1-Wire-data (DS18B20) |
| 9 | GND | Stel |
| 11 | GPIO 17 | LED (første forsøg) |

Tre regler:

* **Kun 3,3 V på benene.** 5 V på et GPIO-ben kan ødelægge Pi'en. Ben 2 og 4
  giver 5 V. Brug dem kun til strøm, aldrig til signaler.
* **Højst ca. 16 mA pr. ben.** Det er nok til en LED, men ikke til en motor,
  pumpe eller et relæ (elektrisk kontakt) uden et modul imellem.
* **Ingen analoge indgange.** Pi'en kan kun læse tændt eller slukket. Den
  kapacitive jordfugtsensor skal derfor sidde på en ESP32 eller en ADS1115
  (analog-til-digital-omformer).

Sluk Pi'en (`sudo shutdown now`), før du flytter ledninger.

## 4. Et Python-miljø til projektet

Raspberry Pi OS tillader ikke, at man installerer Python-pakker direkte i
systemet. Lav derfor et virtuelt miljø (en separat mappe med projektets
pakker):

```bash
mkdir -p ~/feltsans && cd ~/feltsans
python3 -m venv --system-site-packages venv
source venv/bin/activate
pip install adafruit-blinka adafruit-circuitpython-sht4x adafruit-circuitpython-bmp280 luma.oled
```

* `--system-site-packages` giver adgang til `gpiozero` (Python-bibliotek til
  GPIO), som allerede er installeret.
* `adafruit-blinka` (oversætter Adafruits sensorbiblioteker til Pi'en) er
  nødvendig for SHT40- og BMP280-bibliotekerne.
* Det gamle bibliotek `RPi.GPIO` virker **ikke** på Pi 5, fordi benene styres
  af en ny chip (RP1). Brug `gpiozero`.

Kør `source ~/feltsans/venv/bin/activate` hver gang, du logger ind.

## 5. Første forsøg: blinkende LED

LED'ens lange ben → 330 Ω-modstand → ben 11. LED'ens korte ben → ben 9 (GND).

```python
# blink.py
from gpiozero import LED
from time import sleep

led = LED(17)
while True:
    led.toggle()
    sleep(0.5)
```

```bash
python blink.py
```

Stop med Ctrl+C.

## 6. SHT40 og BMP280 på I²C

Begge moduler forbindes ens og kan sidde på de samme ben samtidig (brug
breadboardet):

| Modul | Pi-ben |
|---|---|
| VCC / VIN | 1 (3,3 V) |
| GND | 6 |
| SDA | 3 |
| SCL | 5 |

Se, om Pi'en kan finde dem:

```bash
i2cdetect -y 1
```

Forventede adresser: `44` (SHT40), `76` eller `77` (BMP280) og senere `3c`
(OLED-skærmen). Står der ingenting, er SDA og SCL typisk byttet om.

```python
# luft.py
import time
import board
import adafruit_sht4x
import adafruit_bmp280

i2c = board.I2C()
sht = adafruit_sht4x.SHT4x(i2c)
try:
    bmp = adafruit_bmp280.Adafruit_BMP280_I2C(i2c, address=0x76)
except ValueError:
    bmp = adafruit_bmp280.Adafruit_BMP280_I2C(i2c, address=0x77)

while True:
    temp, fugt = sht.measurements
    print(f"{temp:5.1f} °C  {fugt:4.0f} %RH  {bmp.pressure:7.1f} hPa")
    time.sleep(2)
```

Prøv at ånde på SHT40: luftfugtigheden skal stige med det samme.

## 7. OLED-skærmen

Den sættes på de samme fire ben som SHT40 og BMP280. Skriv på modulet
kan stå "3,3–5 V". Giv den alligevel 3,3 V (ben 1).

```python
# skaerm.py
import time
import board
import adafruit_sht4x
from luma.core.interface.serial import i2c as luma_i2c
from luma.oled.device import ssd1306
from luma.core.render import canvas

sht = adafruit_sht4x.SHT4x(board.I2C())
oled = ssd1306(luma_i2c(port=1, address=0x3C))

while True:
    temp, fugt = sht.measurements
    with canvas(oled) as draw:
        draw.text((0, 0), "FeltSans", fill="white")
        draw.text((0, 20), f"{temp:.1f} C", fill="white")
        draw.text((0, 40), f"{fugt:.0f} %RH", fill="white")
    time.sleep(2)
```

Er skærmen sort, men `i2cdetect` viser `3c`, så er skærmen måske en SH1106
(en anden skærmchip). Prøv `from luma.oled.device import sh1106` og
`sh1106(...)` i stedet.

## 8. DS18B20-proberne på 1-Wire

| Probeledning | Pi-ben |
|---|---|
| Rød (VDD) | 1 (3,3 V) |
| Sort (GND) | 9 |
| Gul (data) | 7 (GPIO 4) |

Sæt de to 10 kΩ-modstande **parallelt** (giver 5 kΩ) mellem den gule og den
røde ledning. Det er pull-up-modstanden (holder signalet "højt", når ingen
sender). Alle tre prober kan sidde på de samme tre ben.

```bash
ls /sys/bus/w1/devices/
```

Hver probe dukker op som en mappe, der starter med `28-`.

```python
# prober.py
import glob
import time

while True:
    for sti in sorted(glob.glob("/sys/bus/w1/devices/28-*")):
        with open(f"{sti}/temperature") as f:
            print(f"{sti[-6:]}: {int(f.read()) / 1000:6.2f} °C")
    print()
    time.sleep(2)
```

Skriv de sidste cifre i hver probes navn på et stykke tape på kablet, så I ved,
hvilken probe der sidder i hvilken dybde.

## 9. Gem målingerne

Et første skridt mod en rigtig logger: skriv en linje pr. måling i en
CSV-fil (tekstfil med kommaer, som kan åbnes i Excel).

```python
# log.py
import csv
import time
from datetime import datetime, timezone
import board
import adafruit_sht4x

sht = adafruit_sht4x.SHT4x(board.I2C())

with open("luft.csv", "a", newline="") as f:
    skriv = csv.writer(f)
    while True:
        temp, fugt = sht.measurements
        skriv.writerow([datetime.now(timezone.utc).isoformat(), round(temp, 2), round(fugt, 1)])
        f.flush()
        time.sleep(60)
```

Tiden gemmes i UTC (verdenstid uden sommertid), som besluttet i
[`plan.md`](plan.md). Hent filen til Mac'en med:

```bash
scp brugernavn@feltsans.local:feltsans/luft.csv .
```

Skal scriptet køre videre, når du logger ud, så start det med
`nohup python log.py &`. Senere laves det til en systemd-tjeneste (program,
som Linux starter automatisk ved opstart).

## 10. Aktuatorer

Aktuatorer er ting, der bevæger sig eller tænder og slukker.

| Aktuator | Hvordan |
|---|---|
| LED | Direkte med 330 Ω-modstand (afsnit 5) |
| Servo (lille motor, der drejer til en bestemt vinkel) | Signal fra et GPIO-ben, strøm fra en separat 5 V-kilde, fælles GND. `gpiozero.AngularServo` |
| Relæmodul (elektrisk kontakt, fx til growlampe) | Køb et modul, der kan styres med 3,3 V. `gpiozero.OutputDevice` |
| DC-motor eller vandpumpe | Gennem en motordriver (fx DRV8833, lille motorstyringsmodul), aldrig direkte fra et ben |

Det er ikke købt endnu. Det er idéer til senere, fx automatisk vanding af
kontrolplanten.

## 11. Programmér ESP32-brættene fra Pi'en

Arbejdsgangen er:

1. **Skriv og test koden på Mac'en**, med brættet i Mac'ens USB-port. Det er
   hurtigst, og editoren er bedst der.
2. **Læg koden i git** (FeltSans-repoet), fx i `firmware/plantevaegt/`.
3. **Opdatér brættene på Pi'en** via SSH: hent den nye kode og læg den over på
   de brætter, der sidder i Pi'ens USB-porte.

Så kan firmwaren (programmet på brættet) rettes hjemmefra, uden at flytte
noget i forsøget.

### Installér arduino-cli

arduino-cli er Arduino fra kommandolinjen, uden grafisk editor.

```bash
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | BINDIR=~/.local/bin sh
arduino-cli config init
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
```

Den sidste kommando henter Espressifs (firmaet bag ESP32) værktøjer og tager
nogle minutter. Log ud og ind igen, hvis `arduino-cli` ikke findes bagefter.

Giv din bruger lov til at bruge USB-portene, og log ud og ind igen:

```bash
sudo usermod -aG dialout $USER
```

Bibliotekerne, som firmwaren bruger, installeres én gang:

```bash
arduino-cli lib install "HX711" "Adafruit SHT4x Library" "Adafruit BMP280 Library" "OneWire" "DallasTemperature" "Adafruit SSD1306"
```

Tjek altid listen mod `#include`-linjerne i firmwaren. Det er dem, der
afgør, hvad der skal bruges.

### Find brættet

ESP32-C6 Super Mini (mikrocontrollerbræt) har indbygget USB og skal ikke
bruge en driver:

```bash
arduino-cli board list
ls /dev/serial/by-id/
```

Brug stien under `/dev/serial/by-id/` frem for `/dev/ttyACM0`. Med flere
brætter i Pi'en kan `ttyACM0` og `ttyACM1` bytte plads ved genstart, men
`by-id`-navnet følger brættet. Skriv på brættet (tape), hvilket navn det har.

### Kompilér og upload

Brættypen hedder `esp32:esp32:esp32c6`. Tilføjelsen `CDCOnBoot=cdc` gør, at
`Serial.print` kommer ud gennem USB-stikket:

```bash
arduino-cli compile --upload \
  --fqbn esp32:esp32:esp32c6:CDCOnBoot=cdc \
  --port /dev/serial/by-id/usb-Espressif_USB_JTAG_serial_debug_unit_XX:XX:XX:XX:XX:XX-if00 \
  ~/FeltSans/firmware/plantevaegt
```

(`--fqbn` er brættets fulde typenavn, og `XX` erstattes med brættets eget
navn.) Den første kompilering (oversættelse af koden til maskinkode) tager
nogle minutter på Pi'en. Senere går det hurtigere, fordi det meste gemmes.

Se, hvad brættet skriver:

```bash
arduino-cli monitor -p /dev/serial/by-id/usb-Espressif_…-if00 -c baudrate=115200
```

Stop med Ctrl+C.

### Repoet på Pi'en

Hent repoet én gang:

```bash
cd ~ && git clone <repoets adresse> FeltSans
```

Er repoet privat på GitHub, kræver det et login på Pi'en. Det enkleste er
`gh auth login` (GitHubs kommandolinjeprogram, installeres med
`sudo apt install gh`).

### Én kommando: `opdater-braet.sh`

Gem scriptet som `~/opdater-braet.sh` og gør det kørbart med
`chmod +x ~/opdater-braet.sh`:

```bash
#!/usr/bin/env bash
# Henter den nyeste kode og lægger den over på ét bræt.
# Brug: ./opdater-braet.sh plantevaegt /dev/serial/by-id/usb-Espressif_…-if00
set -euo pipefail

SKITSE="$1"   # mappenavn under firmware/
PORT="$2"     # brættets by-id-sti

cd ~/FeltSans
git pull --ff-only
arduino-cli compile --upload \
  --fqbn esp32:esp32:esp32c6:CDCOnBoot=cdc \
  --port "$PORT" \
  "firmware/$SKITSE"
echo "Færdig: $SKITSE er lagt på $PORT ($(git rev-parse --short HEAD))"
```

Den sidste linje viser, hvilken version (commit) der nu ligger på brættet.

**Vigtigt, når gatewayen kører:** Kun ét program ad gangen kan bruge en
USB-port. Læser et gateway-script (program, der samler data) fra brættet,
skal det stoppes før upload og startes igen bagefter. Når scriptet bliver en
systemd-tjeneste (program, som Linux starter automatisk), kan
`opdater-braet.sh` udvides med `sudo systemctl stop …` og `start …`.

### Hvis upload fejler

Nogle gange kan brættet ikke skifte til upload-tilstand af sig selv. Så skal
man stå ved det: hold **BOOT**-knappen nede, tryk kort på **RST**
(nulstilling), og slip BOOT. Upload derefter igen. Det kan ikke gøres
hjemmefra, så test en upload fra Pi'en, mens du står ved forsøget, før du
regner med fjernopdatering.

Senere kan brætter på wifi også opdateres uden USB med OTA (opdatering over
wifi), fx mini-klimastationen.

## 12. Videre mod gatewayen

Når forsøgene ovenfor virker, er næste skridt trin 8 i [`plan.md`](plan.md):

1. **ESP32 over USB:** sæt et ESP32-C6-bræt (mikrocontrollerbræt) i Pi'en
   og læs dets målinger med `pyserial` (Python-bibliotek til seriel
   kommunikation over USB). Brættet dukker op som `/dev/ttyACM0`.
2. **Mosquitto** (MQTT-broker: postkontor, som brættene sender målinger til
   over wifi).
3. **InfluxDB** (database til målinger over tid) og **Grafana** (program til
   live-grafer i browseren).

Andre ting, der er sjove at prøve undervejs:

* **Node-RED** (visuel programmering med træk-og-slip i browseren): et hurtigt
  dashboard uden meget kode.
* **Pi Camera Module 3** (kameramodul, ca. 200–300 kr, ikke købt): timelapse
  af planten ved siden af vægtkurven.

## Fejlfinding

| Problem | Typisk årsag |
|---|---|
| `ssh: Could not resolve hostname feltsans.local` | Pi'en er ikke på wifi. Prøv hotspot, eller tilslut skærm med micro-HDMI-kablet |
| `i2cdetect` viser ingen adresser | I²C ikke slået til, SDA/SCL byttet om eller manglende GND |
| Ingen `28-`-mapper | 1-Wire ikke slået til, pull-up-modstanden mangler, eller den gule ledning sidder ikke på ben 7 |
| `Failed to connect to ESP32` eller `Permission denied` ved upload | Brugeren er ikke i gruppen `dialout`, et andet program bruger porten, eller brættet skal i upload-tilstand med BOOT og RST |
| `ModuleNotFoundError` | Det virtuelle miljø er ikke aktiveret (`source ~/feltsans/venv/bin/activate`) |
| Lyn-symbol eller advarsel om strøm | Brug den officielle 27 W-strømforsyning. Almindelige USB-ladere er ikke nok |
