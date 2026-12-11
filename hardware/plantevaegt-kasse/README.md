# Elektronikkasse til plantevægten

Kasse til ESP32-C6 Super Mini, 2 × HX711 (vægtforstærker) og OLED-skærmen.
Udvendigt mål: 100 × 55 × 22 mm. Til indendørs brug.

| Fil | Indhold |
|---|---|
| `bund.stl` | bunden (STL er det filformat, slicerprogrammet læser) |
| `laag.stl` | låget, allerede vendt rigtigt til print |
| `kasse.scad` | tegningen til OpenSCAD (gratis program til 3D-modeller styret af tal) |

> **Ikke prøveprintet endnu.** Kun ESP32'ens længde og bredde (26,2 × 18,3 mm) er målt.
> HX711 og OLED bruger standardmål, og SHT40 og BMP280 er slet ikke med.

## Hvad der er målt, og hvad der er skønnet

| Del | Mål i tegningen | Status | Tal i `kasse.scad` |
|---|---|---|---|
| ESP32-C6 Super Mini | 26,2 × 18,3 mm | målt | `esp_l`, `esp_b` |
| USB-C-stik og printplade | 9 × 3,2 mm, 1,2 mm tyk | skøn (virkede i temperaturæsken) | `usb_b`, `usb_h`, `esp_t` |
| HX711 (2 stk.) | 34 × 21 × 1,6 mm | standardmål | `hx_l`, `hx_b`, `hx_t` |
| OLED 0,96" | 27,3 × 27,8 mm, 3,9 mm tyk | standardmål | `oled_b`, `oled_d`, `oled_tyk` |
| Vindue i låget | 25 × 13 mm | skøn | `vindue_b`, `vindue_h`, `vindue_dy` |
| Kabler | 4 mm | skøn | `kabel_d` |

Mål HX711 og OLED med skydelære, før du printer, og ret tallene. Tryk F6 (beregn) og
F7 (gem STL) i OpenSCAD. Vælg `del = "bund"` og derefter `del = "laag"`.

## Indretning

* ESP32 sidder ved USB-væggen, så USB-C-kablet går ud gennem hullet i endevæggen
  (samme løsning som i temperaturæsken).
* De to HX711 ligger ved siden af hinanden midt i kassen.
* OLED-skærmen sidder i en ramme på undersiden af låget og ses gennem vinduet.
  Rammen har et hak mod bagsiden til skærmens fire ben. Fastgør skærmen med en
  klat varmlim i rammen. Den falder ellers ud, når låget vender nedad.
* Fire kabelslidser i den modsatte endevæg, mærket **A** og **B** (vejeceller) og
  **1** og **2** (jordfugtsensorer). Hvert kabel kan bindes fast til den lille bro
  med en smal kabelstrip (højst 3 mm), og låget klemmer kablet fast.
* Der er 3 mm plads under brættene til loddetin, og lidt luft til ledninger over dem.

## Ikke med i kassen

SHT40 (luft) og BMP280 (tryk) er ikke med. SHT40 bliver varmet op af elektronikken i
en lukket kasse og måler for høj temperatur. De skal sidde i et lille, ventileret
hus uden for kassen, med et 4-leder-kabel (3V3, GND, SDA, SCL) tilbage til brættet.
Det huset kan tegnes, når du har målt de to moduler.

## Print

* PLA (almindeligt printplast), 0,2 mm lag, 3 vægge, 15 % fyld.
* Ingen støttemateriale.

## Samling

1. Sæt ESP32 i USB-enden. Vip USB-stikket ind i hullet og læg brættet ned på hylden.
2. Læg de to HX711 på hylderne mellem styrene. Lod ledningerne på, før de lægges i.
3. Før kablerne ind gennem slidserne, og bind dem fast til broerne.
4. Fastgør skærmen i låget med varmlim. Skærmens ben skal pege mod bagsiden (hakket).
5. Klik låget på. Klodsen i låget holder ESP32 nede.
