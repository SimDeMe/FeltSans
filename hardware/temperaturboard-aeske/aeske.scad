// Æske til temperaturboardet: ESP32-C6 Super Mini + 3 × DS18B20 (temperaturføler)
// Alle mål i mm. Ret tallene øverst, hvis dine dele måler noget andet.
//
// Vælg del:  "bund", "laag", "print" (begge klar til print) eller "samlet"
del = "print";

/* --- Brættet (mål efter med skydelære) --- */
bret_l      = 26.2;   // længde, USB-C-enden til antenneenden (målt med skydelære)
bret_b      = 18;     // bredde
bret_t      = 1.2;    // tykkelse af printpladen
usb_b       = 9.0;    // USB-C-stikkets bredde
usb_h       = 3.2;    // USB-C-stikkets højde over printpladen
usb_frem    = 1.2;    // hvor langt stikket rager ud over kanten

/* --- Ledningerne --- */
kabel_d     = 4.0;    // tykkelsen på probernes kabel
kabel_y     = [-9, 0, 9];

/* --- Æsken --- */
inder_l     = 64;
inder_b     = 30;
inder_h     = 13;
vaeg        = 2;
gulv        = 2;
laag_t      = 2;
radius      = 3;
slup        = 0.2;    // luft mellem låg og bund
loeft       = 3;      // plads under brættet til loddetin

/* --- Afledte mål --- */
bret_top    = loeft + bret_t;
usb_z       = bret_top + usb_h / 2;
slids_b     = kabel_d - 0.2;          // lille klem om kablet
slids_z     = 5;                      // bunden af kabelslidsen
tunge_z     = slids_z + kabel_d - 0.4;

$fn = 48;

module rundet(x0, x1, y0, y1, z0, z1, r) {
    translate([0, 0, z0]) linear_extrude(z1 - z0)
        translate([x0 + r, y0 + r]) offset(r) square([x1 - x0 - 2*r, y1 - y0 - 2*r]);
}

module blok(x0, x1, y0, y1, z0, z1) {
    translate([x0, y0, z0]) cube([x1 - x0, y1 - y0, z1 - z0]);
}

// Kliklås: samme placering i låg (bule) og bund (fordybning)
module klik(r, l) {
    for (s = [-1, 1], x = [16, 48])
        translate([x, s * (inder_b/2 - slup - 0.25), inder_h - 1.8])
            rotate([0, 90, 0]) cylinder(r = r, h = l, center = true);
}

module bund() {
    difference() {
        rundet(-vaeg, inder_l + vaeg, -inder_b/2 - vaeg, inder_b/2 + vaeg,
               -gulv, inder_h, radius);
        blok(0, inder_l, -inder_b/2, inder_b/2, 0, inder_h + 1);

        // USB-C: hul til stikket + forsænkning til kablets plastikhus
        blok(-vaeg - 1, 1, -(usb_b + 0.6)/2, (usb_b + 0.6)/2,
             usb_z - (usb_h + 0.6)/2, usb_z + (usb_h + 0.6)/2);
        blok(-vaeg - 1, -vaeg + 1.2, -6.5, 6.5, usb_z - 3.75, usb_z + 3.75);

        // Tre kabelslidser
        for (y = kabel_y) {
            translate([inder_l - 1, y, slids_z + slids_b/2])
                rotate([0, 90, 0]) cylinder(d = slids_b, h = vaeg + 2);
            blok(inder_l - 1, inder_l + vaeg + 1, y - slids_b/2, y + slids_b/2,
                 slids_z + slids_b/2, inder_h + 1);
        }

        klik(0.75, 7);

        // Neglehak til at åbne låget
        blok(28, 40, inder_b/2 + vaeg - 1, inder_b/2 + vaeg + 1, inder_h - 1.2, inder_h + 1);
    }

    // Hylde under midten af brættet (går fri af loddebenene langs siderne)
    blok(3, bret_l - 3, -5, 5, 0, loeft);

    // Sidestyr i brættets fire hjørner
    for (s = [-1, 1], x = [[0, 3], [bret_l - 4, bret_l]])
        blok(x[0], x[1],
             s > 0 ? bret_b/2 + 0.25 : -bret_b/2 - 1.45,
             s > 0 ? bret_b/2 + 1.45 : -bret_b/2 - 0.25,
             0, bret_top + 0.8);

    // Stop bag brættet, så det ikke skubbes ind, når USB sættes i
    for (y = [-6, 6])
        blok(bret_l + 0.5, bret_l + 2.0, y - 1.5, y + 1.5, 0, bret_top + 1);

    // Trækaflastning: en lille bro under hvert kabel til en kabelstrip
    for (y = kabel_y)
        difference() {
            blok(inder_l - 10, inder_l - 4, y - 2.25, y + 2.25, 0, slids_z);
            blok(inder_l - 8.6, inder_l - 5.4, y - 3, y + 3, 1.4, 3.4);
        }
}

module laag() {
    difference() {
        union() {
            rundet(-vaeg, inder_l + vaeg, -inder_b/2 - vaeg, inder_b/2 + vaeg,
                   inder_h, inder_h + laag_t, radius);
            // Kant, der går ned i bunden
            difference() {
                blok(slup, inder_l - slup, -inder_b/2 + slup, inder_b/2 - slup,
                     inder_h - 3, inder_h);
                blok(slup + 1.2, inder_l - slup - 1.2,
                     -inder_b/2 + slup + 1.2, inder_b/2 - slup - 1.2,
                     inder_h - 4, inder_h + 1);
            }
            klik(0.6, 6);
            // Klods, der holder brættet nede (trykker på USB-stikket)
            blok(slup, 5.5, -3, 3, bret_top + usb_h + 0.1, inder_h);
            // Tunger, der klemmer kablerne fast
            for (y = kabel_y)
                blok(inder_l - slup, inder_l + vaeg,
                     y - (slids_b - 0.3)/2, y + (slids_b - 0.3)/2,
                     tunge_z, inder_h);
        }
        // Huller til BOOT- og RST-knapperne (brug en papirclips)
        for (y = [-4.8, 4.8])
            translate([8.8, y, 0]) cylinder(d = 2.5, h = 40);
        // Kighul til RGB-lysdioden
        translate([14.9, -5.6, 0]) cylinder(d = 3, h = 40);
        // Tekst
        translate([36, 0, inder_h + laag_t - 0.6]) linear_extrude(1)
            text("TEMP", size = 6.5, halign = "center", valign = "center",
                 font = "Arial:style=Bold");
        for (i = [0 : 2])
            translate([inder_l - 5, kabel_y[i], inder_h + laag_t - 0.6])
                linear_extrude(1)
                    text(str(i + 1), size = 5, halign = "center", valign = "center",
                         font = "Arial:style=Bold");
    }
}

// Låget vendt med oversiden mod printpladen
module laag_print() {
    translate([0, 0, inder_h + laag_t]) rotate([180, 0, 0]) laag();
}

if (del == "bund") translate([0, 0, gulv]) bund();
if (del == "laag") laag_print();
if (del == "print") {
    translate([0, 0, gulv]) bund();
    translate([0, inder_b + 12, 0]) laag_print();
}
if (del == "samlet") {
    bund();
    // brættet vist som attrap
    color("purple") blok(0, bret_l, -bret_b/2, bret_b/2, loeft, bret_top);
    color("silver") blok(-usb_frem, 6, -usb_b/2, usb_b/2, bret_top, bret_top + usb_h);
    color("dimgray") for (y = kabel_y)
        translate([inder_l - 14, y, slids_z + kabel_d/2])
            rotate([0, 90, 0]) cylinder(d = kabel_d, h = 24);
    %laag();
}
