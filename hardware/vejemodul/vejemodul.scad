// Vejemodul: 10 kg bjælke-loadcelle (vejecelle), 80 x 13 x 13 mm
// Alle mål i mm. Mål fra håndtegning; ret tallene, hvis skydelæren siger andet.
//
// Placering: x = bjælkens længde (x = 0 er M4-enden, x = 80 er M5-enden),
//            y = bredde, z = tykkelse. Hullerne går lodret (z) gennem bjælken.

/* --- Bjælken --- */
laengde     = 80;
bredde      = 13;
tykkelse    = 13;

/* --- Huller --- */
// Afstand fra enden til hullets centrum: første og andet hul
hul_x       = [5, 20];
// Diameter på hullet før gevind (kerne). Gevindet er M4 i den ene ende, M5 i den anden.
m4_hul      = 3.3;
m5_hul      = 4.2;

/* --- Udskæringen midt på bjælken (så den kan bøje) --- */
// Skøn fra skitsen: aflang åbning gennem bredden (y-retningen)
skaer_l     = 15;     // længde langs bjælken
skaer_h     = 6;      // højde (z)
skaer_x     = laengde / 2;

$fn = 48;

module udskaering() {
    // aflang åbning med runde ender, gennem hele bredden
    translate([skaer_x, bredde / 2, tykkelse / 2])
        rotate([90, 0, 0])
            linear_extrude(bredde + 2, center = true)
                hull() {
                    translate([-(skaer_l - skaer_h) / 2, 0]) circle(d = skaer_h);
                    translate([ (skaer_l - skaer_h) / 2, 0]) circle(d = skaer_h);
                }
}

module vejemodul() {
    difference() {
        cube([laengde, bredde, tykkelse]);
        // M4-enden
        for (x = hul_x)
            translate([x, bredde / 2, -1]) cylinder(d = m4_hul, h = tykkelse + 2);
        // M5-enden (målt fra den modsatte ende)
        for (x = hul_x)
            translate([laengde - x, bredde / 2, -1]) cylinder(d = m5_hul, h = tykkelse + 2);
        udskaering();
    }
}

vejemodul();
