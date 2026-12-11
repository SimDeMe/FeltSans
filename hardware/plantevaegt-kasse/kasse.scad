// Elektronikkasse til plantevægten: ESP32-C6 Super Mini + 2 × HX711 + OLED-skærm
// Alle mål i mm. Ret tallene øverst, hvis dine dele måler noget andet.
// Moduler, der ikke er målt endnu, er markeret "standardmål".
//
// Vælg del:  "bund", "laag", "print" (begge ved siden af hinanden) eller "samlet"
del = "print";

/* --- ESP32-C6 Super Mini (målt) --- */
esp_l       = 26.2;   // længde uden USB-C-stikket
esp_b       = 18.3;   // bredde
esp_t       = 1.2;    // tykkelse af printpladen (skøn)
usb_b       = 9.0;    // USB-C-stikkets bredde (skøn)
usb_h       = 3.2;    // USB-C-stikkets højde over printpladen (skøn)
usb_frem    = 1.2;    // hvor langt stikket rager ud over kanten (skøn)

/* --- HX711 (vægtforstærker), 2 stk. (standardmål) --- */
hx_l        = 34;
hx_b        = 21;
hx_t        = 1.6;

/* --- OLED 0,96" (standardmål) --- */
oled_b      = 27.3;   // modulets bredde (langs skærmens lange led)
oled_d      = 27.8;   // modulets dybde (tværs)
oled_tyk    = 3.9;    // modulets tykkelse med glas (3,7) og lidt luft
oled_x0     = 9;      // modulets venstre kant, regnet fra USB-væggen
vindue_b    = 25;     // synligt felt i låget
vindue_h    = 13;
vindue_dy   = -1;     // forskydning af vinduet væk fra benene (mm)

/* --- Kabler --- */
kabel_d     = 4.0;    // vejecellens ledninger i bundt, jordfugtsensorens kabel
kabel_y     = [-18, -6, 6, 18];   // fire slidser: vejecelle A, vejecelle B, jord 1, jord 2

/* --- Æsken --- */
inder_l     = 96;
inder_b     = 51;
inder_h     = 18;
vaeg        = 2;
gulv        = 2;
laag_t      = 2;
radius      = 3;
slup        = 0.2;    // luft mellem låg og bund
pad_h       = 3;      // plads under brættene til loddetin
hx_x0       = 33;     // HX711'ernes venstre kant
hx_y        = [-12.5, 12.5];
klik_x      = [20, 76];

/* --- Afledte mål --- */
esp_top     = pad_h + esp_t;
usb_z       = esp_top + usb_h / 2;
slids_b     = kabel_d - 0.2;
slids_z     = 5;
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
    for (s = [-1, 1], x = klik_x)
        translate([x, s * (inder_b/2 - slup - 0.25), inder_h - 1.8])
            rotate([0, 90, 0]) cylinder(r = r, h = l, center = true);
}

// Hylde og hjørnestyr til et bræt. x0 = brættets ende, yc = midten, l/b = mål
// mod_væg = true: brættets ende ligger mod væggen, så der ikke skal være styr der.
module holder(x0, yc, l, b, t, mod_vaeg = false) {
    blok(x0 + 3, x0 + l - 3, yc - 5, yc + 5, 0, pad_h);
    hoejde = pad_h + t + 0.8;
    for (sy = [-1, 1], ende = [0, 1]) {
        // styr langs langsiden
        blok(ende == 0 ? x0 : x0 + l - 3, ende == 0 ? x0 + 3 : x0 + l,
             yc + (sy > 0 ? b/2 + 0.25 : -b/2 - 1.45),
             yc + (sy > 0 ? b/2 + 1.45 : -b/2 - 0.25), 0, hoejde);
    }
    // styr bag brættet
    for (sy = [-1, 1])
        blok(x0 + l + 0.5, x0 + l + 2.0, yc + sy * 6 - 1.5, yc + sy * 6 + 1.5, 0, hoejde);
    if (!mod_vaeg)
        for (sy = [-1, 1])
            blok(x0 - 2.0, x0 - 0.5, yc + sy * 6 - 1.5, yc + sy * 6 + 1.5, 0, hoejde);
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

        // Fire kabelslidser i den modsatte endevæg
        for (y = kabel_y) {
            translate([inder_l - 1, y, slids_z + slids_b/2])
                rotate([0, 90, 0]) cylinder(d = slids_b, h = vaeg + 2);
            blok(inder_l - 1, inder_l + vaeg + 1, y - slids_b/2, y + slids_b/2,
                 slids_z + slids_b/2, inder_h + 1);
        }

        klik(0.75, 7);

        // Neglehak til at åbne låget
        blok(40, 56, inder_b/2 + vaeg - 1, inder_b/2 + vaeg + 1, inder_h - 1.2, inder_h + 1);
    }

    // ESP32 ved USB-væggen, i midten
    holder(0, 0, esp_l, esp_b, esp_t, true);
    // To HX711
    for (y = hx_y) holder(hx_x0, y, hx_l, hx_b, hx_t);

    // Trækaflastning: en lille bro under hvert kabel til en kabelstrip
    for (y = kabel_y)
        difference() {
            blok(inder_l - 10, inder_l - 4, y - 2.25, y + 2.25, 0, slids_z);
            blok(inder_l - 8.6, inder_l - 5.4, y - 3, y + 3, 1.4, 3.4);
        }
}

module laag() {
    oy = 0;   // skærmens midte i y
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
            // Klods, der holder ESP32 nede (trykker på USB-stikket)
            blok(slup, 5.5, -3, 3, esp_top + usb_h + 0.1, inder_h);
            // Ramme til OLED-skærmen: den sidder i en lomme på undersiden af låget
            difference() {
                blok(oled_x0 - 1.2, oled_x0 + oled_b + 1.2, oy - oled_d/2 - 1.2,
                     oy + oled_d/2 + 1.2, inder_h - oled_tyk, inder_h + 0.01);
                blok(oled_x0 - 0.2, oled_x0 + oled_b + 0.2, oy - oled_d/2 - 0.2,
                     oy + oled_d/2 + 0.2, inder_h - oled_tyk - 1, inder_h + 0.02);
            }
            // Tunger, der klemmer kablerne fast
            for (y = kabel_y)
                blok(inder_l - slup, inder_l + vaeg, y - (slids_b - 0.3)/2, y + (slids_b - 0.3)/2,
                     tunge_z, inder_h);
        }
        // Hak i rammen, hvor skærmens ben (4 stk.) sidder: bagsiden (+y)
        blok(oled_x0 + oled_b/2 - 7, oled_x0 + oled_b/2 + 7, oy + oled_d/2 - 1,
             oy + oled_d/2 + 2, inder_h - oled_tyk - 1, inder_h - 0.5);
        // Vindue til skærmen
        translate([oled_x0 + oled_b/2, oy + vindue_dy, inder_h - 1])
            translate([-vindue_b/2, -vindue_h/2, 0]) cube([vindue_b, vindue_h, laag_t + 2]);
        // Mærker ved kabelslidserne: A og B (vejeceller), 1 og 2 (jordfugt)
        mrk = ["A", "B", "1", "2"];
        for (i = [0 : 3])
            translate([inder_l - 5, kabel_y[i], inder_h + laag_t - 0.6]) linear_extrude(1)
                text(mrk[i], size = 5, halign = "center", valign = "center",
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
    color("purple") blok(0, esp_l, -esp_b/2, esp_b/2, pad_h, esp_top);
    color("silver") blok(-usb_frem, 6, -usb_b/2, usb_b/2, esp_top, esp_top + usb_h);
    color("seagreen") for (y = hx_y) blok(hx_x0, hx_x0 + hx_l, y - hx_b/2, y + hx_b/2, pad_h, pad_h + hx_t);
    color("black") blok(oled_x0, oled_x0 + oled_b, -oled_d/2, oled_d/2, inder_h - oled_tyk + 0.2, inder_h);
    %laag();
}
