# Vejemodul (3D-model)

10 kg bjælke-loadcelle (vejecelle) til at designe beslag og kasse efter.
Udvendigt mål: 80 × 13 × 13 mm.

| Fil | Indhold |
|---|---|
| `vejemodul.stl` | modellen (STL er det filformat, slicerprogrammet og CAD læser) |
| `vejemodul.scad` | tegningen til OpenSCAD (gratis program til 3D-modeller styret af tal) |

## Mål (fra håndtegning)

* Bjælke: 80 × 13 × 13 mm.
* 2 × M4 i den ene ende og 2 × M5 i den anden. Hullerne går lodret gennem bjælken.
* Hullernes centrum er 5 mm og 20 mm fra enden (15 mm mellem hullerne).
* `x = 0` er M4-enden, `x = 80` er M5-enden (ledningsenden).

## Det er skønnet

* **Hullerne** er tegnet som kernehuller før gevind: 3,3 mm (M4) og 4,2 mm (M5).
  Skal du bruge selve skruens diameter, ret `m4_hul` og `m5_hul`.
* **Udskæringen midt på bjælken** (aflang åbning gennem bredden, 15 × 6 mm) er skønnet
  fra skitsen. Den har ikke noget mål og betyder ikke noget for monteringen.
* Epoxyklatten over strain gaugen og ledningerne er ikke med.
