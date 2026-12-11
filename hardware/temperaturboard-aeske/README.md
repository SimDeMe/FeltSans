# Æske til temperaturboardet

Æske til ESP32-C6 Super Mini (lille mikrocontrollerbræt) med 3 × DS18B20
(vandtæt temperaturføler). Udvendigt mål: 68 × 34 × 17 mm. Til indendørs brug.

| Fil | Indhold |
|---|---|
| `bund.stl` | bunden (STL er det filformat, slicerprogrammet læser) |
| `laag.stl` | låget, allerede vendt rigtigt til print |
| `aeske.scad` | tegningen til OpenSCAD (gratis program til 3D-modeller styret af tal) |

> **Brættets længde (26,2 mm) og bredde (18,3 mm) er målt med skydelære** efter
> første print. Bredden i tegningen er stadig 18 mm, og den passede.
> Printpladens tykkelse, USB-C-stikkets mål, knappernes placering og kablets
> tykkelse er skøn. Mål efter, før du printer.

## Tjek før print

| Mål med skydelære | Antaget | Tal i `aeske.scad` |
|---|---|---|
| Bræt, længde × bredde | 26,2 × 18 mm (målt: 26,2 × 18,3) | `bret_l`, `bret_b` |
| Printpladens tykkelse | 1,2 mm | `bret_t` |
| USB-C-stikket ud over kanten | 1,2 mm | `usb_frem` (kun til visning) |
| Probekablets tykkelse | 4,0 mm | `kabel_d` |

Rager USB-C-stikket mere end ca. 2 mm ud over kanten, skal hullet i endevæggen
ændres. Ret tallene, tryk F6 (beregn) og F7 (gem STL). Vælg `del = "bund"` og
derefter `del = "laag"`.

## Print

* PLA (almindeligt printplast), 0,2 mm lag, 3 vægge, 15 % fyld.
* Ingen støttemateriale.

## Samling

Brættet skal være **uden stiftlister** (de påloddede metalben). Ledningerne
loddes direkte i hullerne.

| Fra proberne (typiske farver) | Til brættet |
|---|---|
| Rød (strøm), alle tre samlet | `3V3` |
| Sort (stel), alle tre samlet | `GND` |
| Gul (data), alle tre samlet | `20` |

* De to 10 kΩ-modstande sættes parallelt (side om side) mellem `3V3` og `20`.
* `3V3`, `GND` og `20` sidder i samme side af brættet.
* Saml de tre ledninger i hver farve med en kort stump til brættet, og isolér
  samlingen med krympeflex (slange, der krymper ved varme). Der er plads til
  samlingerne midt i æsken.

Rækkefølge:

1. Læg kablerne i de tre slidser, og lod forbindelserne.
2. Spænd evt. hvert kabel fast til den lille bro med en smal kabelstrip
   (højst 3 mm). Det forhindrer, at et træk i proben river loddningen løs.
3. Vip brættets USB-C-stik ind i hullet, og læg brættet ned på hylden.
4. Klik låget på. Tallene 1–3 på låget viser, hvilken probe der er hvilken.

De to små huller over brættet giver adgang til knapperne BOOT og RST med en
papirclips. Det tredje hul er et kighul til lysdioden.
