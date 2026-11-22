# Beholdning — det, vi har

Oversigt over udstyr, der er købt eller allerede findes. Hvad der mangler at
blive købt, står i [`indkob.md`](indkob.md).

Modelnavne har en forklaring i parentes, hver gang de nævnes.

## Købt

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
| USB-lader | Strøm til ESP32-brættene (mikrocontrollerbræt) i fase 1. Ikke nok til Pi 5, som kræver 5 V 5 A |

## Mangler stadig

* **Ardustore-ordren til fase 1** (plantevægt og temperaturboard), ca. 738 kr
  ex moms for elektronikken. Se [`indkob.md`](indkob.md).
* **Byggemarked:** loddetin og bolte, ca. 105 kr ex moms.

## Budget

| Post | Ex moms |
|---|---|
| Raspberry Pi-gateway (købt) | 1.028 kr |
| Fase 1 hos Ardustore og byggemarked, med fragt (ikke købt) | ca. 875 kr |
| **I alt** | **ca. 1.905 kr** (loft: 2.000 kr) |
