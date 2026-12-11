# Vejestation til plantevægten

Én potte på én vejecelle (YZC-133, 10 kg). Plantevægten har **to ens stationer**:
potten med planten og kontrolpotten. Printes to gange.

Mål: 150 × 150 mm i grundplan, ca. 41 mm høj. Platformen bærer en potte på op til
ca. 12–13 cm (med underskål).

| Fil | Indhold |
|---|---|
| `bund.stl` | bunden: gulv, klods til cellens faste ende, overbelastningsstop |
| `platform.stl` | platformen, allerede vendt rigtigt til print (pladen mod printpladen) |
| `plantevaegt.scad` | tegningen til OpenSCAD. Vælg `del = "samlet"` for at se alt sat sammen med cellen |

> **Ikke prøveprintet endnu.** Hullernes placering følger vejecellen i
> [`../vejemodul`](../vejemodul/), som er målt fra en håndtegning. Mål cellen efter,
> før du printer.

## Sådan virker den

```
        platform (plade + klods under)
   ┌──────────────────────────────────┐   ← 6 mm luft over cellen
   │     ┌─┐                          │
   │ ┌───┴─┴──────────────────┐       │
   │ │  vejecelle (80 mm)     │       │
   │ └───┬────────────────┬───┘       │
   │ hænger frit      │ klods │       │   ← 6 mm luft under cellens frie ende
 ──┴─────┴──────────────┴───────┴─────┴──
   bund (gulv + klods + stop)
```

* Cellens **faste ende (M5, den med ledningerne)** er skruet fast på en klods i bunden.
* Cellens **frie ende (M4)** hænger i luften, og platformen er skruet fast på den.
* Cellen ligger under platformens midte, så potten står over den frie ende.
* **Luften** over og under cellen (6 mm) lader den bøje. Selve bøjningen er under
  1 mm, så den kan ikke mærkes.

**Overbelastningsstop** (så en tung hånd eller et væltet lod ikke bøjer cellen):
* en lille søjle under cellens frie ende, 1 mm under cellen
* fire hjørnesøjler, 1,5 mm under platformen (hindrer også, at platformen vipper, hvis
  potten står skævt)

Rører platformen et stop under normal vejning, er vægten for ujævn eller stoppet for
højt. Skru ikke ekstra skruer i stoppene.

## Skruer (byggemarked)

Cylinderskruer med unbrakohoved (DIN 912), rustfri eller forzinket.

| Skrue | Antal pr. station | Hvor |
|---|---|---|
| **M5 × 20** | 2 | cellens faste ende, sættes **nedefra** gennem bunden |
| **M4 × 20** | 2 | cellens frie ende, sættes **oppefra** gennem platformen |

I alt til to stationer: 4 × M5 × 20 og 4 × M4 × 20. Hovederne sidder sænket, så
bunden står fladt og platformen er plan. Skruerne er målt, så de ikke rager ud af
cellen: M5-skruen ender ca. 2 mm under cellens overside, M4-skruen ca. 3 mm over dens
underside. **Længere skruer vil ramme gulvet eller platformen** og ødelægge
vejningen.

## Print

* PETG eller PLA, 0,2 mm lag, 4 vægge, 40 % fyld (platformen skal ikke bøje).
* Ingen støttemateriale. Platformen printes med pladen nedad, bunden som den er.
* Hullerne er 5,5 mm (M5) og 4,5 mm (M4). Strammer skruerne, så ret `m5_gennem`
  og `m4_gennem` i `plantevaegt.scad`.

## Samling

1. Skru cellens **M5-ende** fast på klodsen i bunden med 2 × M5 × 20 nedefra.
   Ledningerne peger mod den nærmeste kant, væk fra platformen.
2. Skru platformen fast på **M4-enden** med 2 × M4 × 20 oppefra. Hovederne ligger
   nede i fordybningerne.
3. Bind cellens ledninger fast i de to små slidser i bunden med en smal kabelstrip
   (højst 2,5 mm). Det forhindrer, at et træk i ledningen forstyrrer vejningen.
4. Tjek, at der er luft hele vejen rundt om platformen, og at den ikke rører
   cellens faste ende.
5. Sæt en underskål på platformen, så vand ikke løber ned på cellen og
   ledningerne.

Skriver vægten negative tal, når der kommer vægt på, så vend fortegnet i
kalibreringsfaktoren i firmwaren. Cellen skal ikke vendes.

## Det er skønnet

* **Hvilken ende er fast:** M5-enden med ledningerne er fastlagt efter, hvad der
  er normalt for YZC-133, og efter fotoet. Sidder ledningerne i den anden ende,
  byt om på de to ender i tegningen (`celle_x0`).
* **Platformens størrelse** (150 × 150 mm) er et gæt på potten. Skal den være
  større, ret `plade`. Så rykker stoppene og cellen automatisk med.
* **Stivheden:** platformen er 8 mm tyk og kun båret af cellens ene ende. Vejer
  potten mere end ca. 3 kg, så tjek, at den ikke bøjer.
