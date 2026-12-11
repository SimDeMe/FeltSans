// Vejestation til plantevægten: én potte på én vejecelle (YZC-133, 10 kg).
// Plantevægten består af to ens stationer (potte med plante + kontrolpotte).
// Alle mål i mm. Ret tallene øverst, hvis delene måler noget andet.
//
// Opbygning, nedefra og op:
//   bund (gulv + klods under cellens faste ende)
//   -> vejecellen (fast ende M5 på klodsen, fri ende M4 hænger frit)
//   -> platformen (plade med en klods under, der er skruet i cellens frie ende)
// Cellen bøjer kun, fordi dens frie ende hænger i luften: der er 6 mm luft under den
// og 6 mm luft over den. Stop på bunden forhindrer, at den bøjes for langt.
//
// Vælg del:  "bund", "platform" (vendt til print) eller "samlet" (alt sat sammen, med vejecelle).
// Bund og platform er hver 150 x 150 mm og printes én ad gangen.
del = "samlet";

use <../vejemodul/vejemodul.scad>

/* --- Pladerne --- */
plade       = 150;    // bund og platform er kvadratiske
bund_t      = 8;      // gulvets tykkelse (rummer skruehovederne i bunden)
plat_t      = 8;      // platformens tykkelse (tyk, så den ikke bøjer under potten)

/* --- Vejecellen (fra ../vejemodul) --- */
celle_l     = 80;
celle_b     = 13;
celle_h     = 13;
hul_a       = 5;      // fra cellens ende til første hul
hul_b       = 20;     // fra cellens ende til andet hul
// Cellens frie ende (M4) ligger under platformens midte. Den faste ende (M5) er mod x = plade.
celle_x0    = plade / 2 - (hul_a + hul_b) / 2;   // x for cellens frie ende
celle_y     = plade / 2;                         // midterlinjen (y)

/* --- Klodser --- */
luft        = 6;      // luft under og over cellen (til at den kan bøje)
klods_l     = 27;     // klodsens længde fra cellens ende (dækker begge huller)
klods_b     = 20;     // klodsens bredde

/* --- Skruer (cylinderskruer, DIN 912) --- */
m5_gennem   = 5.5;    // hul til M5 (fast ende, skruen sidder nedefra)
m5_hoved_d  = 9.2;    // fordybning til M5-hoved (hovedet er 8,5 mm bredt og 5 mm højt)
m5_hoved_h  = 5.3;
m4_gennem   = 4.5;    // hul til M4 (fri ende, skruen sidder oppefra)
m4_hoved_d  = 7.8;    // fordybning til M4-hoved (7 mm bredt, 4 mm højt)
m4_hoved_h  = 4.3;
// Skruelængder (kun til information, tjekket i README): M5 x 20 og M4 x 20.

/* --- Stop mod overbelastning --- */
stop_hjoerne = 1.5;   // luft mellem platformens underside og hjørnestopperne
stop_celle   = 1.0;   // luft mellem cellens underside og stoppet under dens frie ende
stop_d       = 8;     // hjørnestoppernes diameter
stop_ind     = 12;    // hjørnestoppernes afstand fra kanten

/* --- Kabel --- */
strip_b     = 3.4;    // slidser til kabelstrip (højst 2,5 mm bred strip)
strip_t     = 1.8;

/* --- Afledte højder --- */
z_klods     = bund_t + luft;           // oversiden af bundens klods (= cellens underside)
z_celle_top = z_klods + celle_h;
z_plat_u    = z_celle_top + luft;      // platformens underside
z_plat_o    = z_plat_u + plat_t;       // platformens overside (højeste punkt)
celle_x1    = celle_x0 + celle_l;      // cellens faste ende

$fn = 48;

module blok(x0, x1, y0, y1, z0, z1) {
    translate([x0, y0, z0]) cube([x1 - x0, y1 - y0, z1 - z0]);
}

module bund() {
    difference() {
        union() {
            // gulvet
            blok(0, plade, 0, plade, 0, bund_t);
            // klods under cellens faste ende
            blok(celle_x1 - klods_l, celle_x1, celle_y - klods_b/2, celle_y + klods_b/2,
                 bund_t - 0.01, z_klods);
            // stop under cellens frie ende
            translate([celle_x0 + (hul_a + hul_b)/2, celle_y, bund_t - 0.01])
                cylinder(d = 10, h = (z_klods - stop_celle) - bund_t + 0.01);
            // hjørnestop
            for (x = [stop_ind, plade - stop_ind], y = [stop_ind, plade - stop_ind])
                translate([x, y, bund_t - 0.01])
                    cylinder(d = stop_d, h = (z_plat_u - stop_hjoerne) - bund_t + 0.01);
        }
        // M5-huller gennem bund og klods, med hovedet sænket i undersiden
        for (h = [hul_a, hul_b])
            translate([celle_x1 - h, celle_y, 0]) {
                translate([0, 0, -1]) cylinder(d = m5_gennem, h = z_klods + 2);
                translate([0, 0, -1]) cylinder(d = m5_hoved_d, h = m5_hoved_h + 1);
            }
        // to slidser til kabelstrip, så cellens ledninger kan bindes fast
        for (s = [-1, 1])
            translate([celle_x1 + (plade - celle_x1) / 2, celle_y + s * 9, -1])
                translate([-strip_t/2, -strip_b/2, 0]) cube([strip_t, strip_b, bund_t + 2]);
    }
}

module platform() {
    difference() {
        union() {
            // pladen
            blok(0, plade, 0, plade, z_plat_u, z_plat_o);
            // klods under pladen, der skrues i cellens frie ende
            blok(celle_x0, celle_x0 + klods_l, celle_y - klods_b/2, celle_y + klods_b/2,
                 z_celle_top, z_plat_u + 0.01);
        }
        // M4-huller gennem klods og plade, med hovedet sænket i oversiden
        for (h = [hul_a, hul_b])
            translate([celle_x0 + h, celle_y, z_celle_top - 1]) {
                cylinder(d = m4_gennem, h = (z_plat_o - z_celle_top) + 2);
                translate([0, 0, (z_plat_o - z_celle_top) + 1 - m4_hoved_h])
                    cylinder(d = m4_hoved_d, h = m4_hoved_h + 1);
            }
    }
}

module celle_samlet() {
    translate([celle_x0, celle_y - celle_b/2, z_klods]) vejemodul();
}

// platformen vendt om til print: pladen mod printpladen, så der ikke skal bruges støtte
module platform_print() {
    translate([0, plade, z_plat_o]) rotate([180, 0, 0]) platform();
}

if (del == "bund") bund();
else if (del == "platform") platform_print();
else if (del == "samlet") {
    color("lightgray") bund();
    color("gold") celle_samlet();
    color("seagreen") platform();
}
else echo("Ukendt del. Vælg \"bund\", \"platform\" eller \"samlet\".");
