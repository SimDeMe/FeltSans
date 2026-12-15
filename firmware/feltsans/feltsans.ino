// FeltSans – dataopsamling med graf, start/stop og CSV-eksport
// ESP32-C6 Super Mini + SHT40 + BMP280 + 0,96" OLED + vejecelle med HX711
// Alle I2C-moduler deler samme to ledninger: SDA = ben 6, SCL = ben 7
// Biblioteker: Adafruit SSD1306, Adafruit GFX Library, Adafruit SHT4x,
//              Adafruit BMP280 Library (plus Adafruit BusIO / Unified Sensor)
//
// Brug: Forbind telefonen til Wi-Fi "FeltSans" (kode feltsans123)
//       og åbn 192.168.4.1 i browseren.
//
// HX711 (vejecelle): DT -> ben 18, SCK -> ben 19, VCC -> 3V3, GND -> GND
//         Tara og kalibrering sker på websiden og gemmes i ESP32'ens flash.
//         Hvert sekund skrives en linje (D;ms;temp;fugt;tryk;vaegt;kal) på USB, som tools/log_serial.py på Pi'en gemmer.
//         HX711 læses direkte i koden, så der skal ikke installeres et bibliotek.
//
// BMP280: VCC -> 3V3, GND -> GND, SCL -> 7, SDA -> 6,
//         CSB -> 3V3 (vælger I2C), SDO -> GND (adresse 0x76)

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Adafruit_SHT4x.h"
#include <Adafruit_BMP280.h>
#include <Preferences.h>

const char* WIFI_NAVN = "FeltSans";
const char* WIFI_KODE = "feltsans123";   // mindst 8 tegn
const int HX_DT = 18;                    // HX711 data
const int HX_SCK = 19;                   // HX711 takt
const int HX_VINDUE = 10;                // gennemsnit over 10 aflæsninger (ca. 1 s)
const int MAKS_PUNKTER = 3000;           // 3000 målinger = 100 min ved 2 s interval

Adafruit_SSD1306 display(128, 64, &Wire, -1);
Adafruit_SHT4x sht4;
Adafruit_BMP280 bmp(&Wire);
bool harBmp = false;
WebServer server(80);

// Seneste måling
float tempNu = 0, fugtNu = 0, trykNu = 0;   // °C, %, hPa
float vaegtNu = 0;                          // gram (eller rå enheder, hvis ikke kalibreret)

// Vægt (HX711)
Preferences prefs;
portMUX_TYPE hxMux = portMUX_INITIALIZER_UNLOCKED;
long hxOffset = 0;            // rå værdi uden last (tara)
float hxFaktor = 1.0;         // rå enheder pr. gram
bool hxKalibreret = false;
long hxVindue[HX_VINDUE];
int hxAntal = 0, hxPos = 0;
double hxGns = 0;             // gennemsnit af rå værdier (kun gyldigt når hxAntal > 0)
bool hxFejl = false;          // true hvis HX711 ikke svarer
unsigned long hxSidste = 0;
unsigned long sidsteVisning = 0;

// Opsamling (gemmes i ESP32'ens RAM – forsvinder hvis strømmen går)
bool logger = false;
unsigned long logStart = 0;
unsigned long sidsteLog = 0;
unsigned long intervalMs = 2000;
int antal = 0;
uint32_t tidLog[MAKS_PUNKTER];   // millisekunder siden start
float tempLog[MAKS_PUNKTER];
float fugtLog[MAKS_PUNKTER];
float trykLog[MAKS_PUNKTER];
float vaegtLog[MAKS_PUNKTER];
String startTekst = "";

// ---------------- Websiden ----------------
const char SIDE[] = R"rawliteral(
<!DOCTYPE html><html lang="da"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>FeltSans</title>
<style>
body{font-family:-apple-system,system-ui,sans-serif;margin:0;padding:12px;background:#f4f5f7;color:#222}
h1{font-size:1.3em;margin:4px 0 10px}
.kort{background:#fff;border-radius:12px;padding:12px;margin-bottom:12px;box-shadow:0 1px 3px rgba(0,0,0,.08)}
.nu{display:flex;gap:12px}
.nu>div{flex:1;text-align:center}
.v{font-size:1.7em;font-weight:700}
.l{font-size:.85em;color:#666;margin-bottom:4px}
.knapper{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
button,select,a.knap{font-size:1em;padding:10px 14px;border-radius:8px;border:1px solid #ccc;background:#fff}
#start{background:#1a7f37;color:#fff;border:0}
#stop{background:#c62828;color:#fff;border:0}
a.knap{background:#1f5fbf;color:#fff;border:0;text-decoration:none}
button:disabled,select:disabled{opacity:.4}
#status{margin-top:10px;font-size:.9em;color:#444}
canvas{width:100%;height:200px;display:block}
</style></head><body>
<h1>FeltSans dataopsamling</h1>

<div class="kort nu">
  <div><div class="l">Temperatur</div><div class="v"><span id="t">–</span> °C</div></div>
  <div><div class="l">Luftfugtighed</div><div class="v"><span id="h">–</span> %</div></div>
  <div><div class="l">Lufttryk</div><div class="v"><span id="p">–</span> hPa</div></div>
</div>

<div class="kort">
  <div class="l">Vægt</div><div class="v"><span id="w">–</span> g</div>
  <div id="kalstatus" style="font-size:.85em;color:#666;margin:4px 0 8px"></div>
  <div class="knapper">
    <button id="tara">Nulstil (tara)</button>
    <input id="gram" type="number" min="1" step="any" placeholder="lod i gram" style="font-size:1em;padding:10px;width:8em;border-radius:8px;border:1px solid #ccc">
    <button id="kal">Kalibrér</button>
  </div>
  <div style="font-size:.8em;color:#666;margin-top:6px">1) Fjern alt fra vægten og tryk Nulstil. 2) Læg et kendt lod på, skriv dets vægt, og tryk Kalibrér.</div>
</div>

<div class="kort">
  <div class="knapper">
    <label>Interval
      <select id="iv">
        <option value="1">1 s</option>
        <option value="2" selected>2 s</option>
        <option value="5">5 s</option>
        <option value="10">10 s</option>
        <option value="30">30 s</option>
        <option value="60">1 min</option>
      </select>
    </label>
    <button id="start">Start</button>
    <button id="stop">Stop</button>
    <a class="knap" href="/csv" download="feltsans.csv">Eksportér CSV</a>
  </div>
  <div id="status">Forbinder…</div>
</div>

<div class="kort"><div class="l">Temperatur (°C)</div><canvas id="gt"></canvas></div>
<div class="kort"><div class="l">Luftfugtighed (%)</div><canvas id="gh"></canvas></div>
<div class="kort"><div class="l">Lufttryk (hPa)</div><canvas id="gp"></canvas></div>
<div class="kort"><div class="l">Vægt (g)</div><canvas id="gw"></canvas></div>

<script>
const $ = id => document.getElementById(id);
let pts = [];   // [tid_s, temp, fugt, tryk, vægt]

function fmtTid(s){
  s = Math.round(s);
  if (s < 60) return s + ' s';
  const m = Math.floor(s / 60), r = s % 60;
  if (m < 60) return m + ':' + String(r).padStart(2, '0');
  return Math.floor(m / 60) + 't' + String(m % 60).padStart(2, '0');
}

function tegn(cv, xs, ys, farve){
  const dpr = window.devicePixelRatio || 1;
  const w = cv.clientWidth, h = cv.clientHeight;
  cv.width = w * dpr; cv.height = h * dpr;
  const c = cv.getContext('2d');
  c.scale(dpr, dpr);
  c.clearRect(0, 0, w, h);
  const ml = 44, mr = 12, mt = 10, mb = 24;
  const pw = w - ml - mr, ph = h - mt - mb;
  c.font = '11px sans-serif'; c.fillStyle = '#666'; c.strokeStyle = '#e3e3e3'; c.lineWidth = 1;
  if (ys.length === 0) {
    c.textAlign = 'center'; c.fillText('Ingen data endnu – tryk Start', w / 2, h / 2);
    return;
  }
  let ymin = Math.min(...ys), ymax = Math.max(...ys);
  if (ymax - ymin < 1) { const m = (ymax + ymin) / 2; ymin = m - 0.5; ymax = m + 0.5; }
  const pad = (ymax - ymin) * 0.1; ymin -= pad; ymax += pad;
  const xmax = Math.max(xs[xs.length - 1], 1);
  const X = x => ml + x / xmax * pw;
  const Y = y => mt + (ymax - y) / (ymax - ymin) * ph;

  c.textAlign = 'right'; c.textBaseline = 'middle';
  for (let i = 0; i <= 4; i++) {
    const v = ymin + (ymax - ymin) * i / 4, y = Y(v);
    c.beginPath(); c.moveTo(ml, y); c.lineTo(ml + pw, y); c.stroke();
    c.fillText(v.toFixed(1), ml - 5, y);
  }
  c.textAlign = 'center'; c.textBaseline = 'top';
  for (let i = 0; i <= 4; i++) {
    const v = xmax * i / 4;
    c.fillText(fmtTid(v), X(v), mt + ph + 6);
  }
  c.strokeStyle = farve; c.lineWidth = 2; c.lineJoin = 'round';
  c.beginPath();
  xs.forEach((x, i) => i ? c.lineTo(X(x), Y(ys[i])) : c.moveTo(X(x), Y(ys[i])));
  c.stroke();
  if (xs.length === 1) { c.fillStyle = farve; c.beginPath(); c.arc(X(xs[0]), Y(ys[0]), 3, 0, 7); c.fill(); }
}

function tegnAlle(){
  const xs = pts.map(p => p[0]);
  tegn($('gt'), xs, pts.map(p => p[1]), '#d9480f');
  tegn($('gh'), xs, pts.map(p => p[2]), '#1f5fbf');
  tegn($('gp'), xs, pts.map(p => p[3]), '#2f9e44');
  tegn($('gw'), xs, pts.map(p => p[4]), '#7048e8');
}

async function hentData(){
  while (true) {
    const d = await (await fetch('/data?fra=' + pts.length)).json();
    if (d.p.length === 0) break;
    pts = pts.concat(d.p);
    if (d.p.length < 500) break;
  }
  tegnAlle();
}

async function opdater(){
  try {
    const d = await (await fetch('/nu')).json();
    $('t').textContent = d.t.toFixed(1);
    $('h').textContent = d.h.toFixed(1);
    $('p').textContent = d.tryk.toFixed(1);
    $('w').textContent = d.hxfejl ? '–' : d.vaegt.toFixed(d.kal ? 1 : 0);
    $('kalstatus').textContent = d.hxfejl ? 'HX711 svarer ikke – tjek ledningerne (ben 18 og 19)'
      : d.kal ? 'Kalibreret' : 'Ikke kalibreret – tallet er rå enheder, ikke gram';
    if (d.antal < pts.length) { pts = []; tegnAlle(); }
    if (d.antal > pts.length) await hentData();
    const varighed = pts.length ? fmtTid(pts[pts.length - 1][0]) : '0 s';
    $('status').textContent = (d.logger ? '● Opsamler' : 'Stoppet') + ' · ' + d.antal +
      ' målinger · ' + varighed + (d.fuld ? ' · hukommelsen er fuld' : '');
    $('start').disabled = d.logger;
    $('stop').disabled = !d.logger;
    $('iv').disabled = d.logger;
    if (d.logger) $('iv').value = String(d.interval);
  } catch (e) {
    $('status').textContent = 'Ingen forbindelse til FeltSans…';
  }
  setTimeout(opdater, 1000);
}

$('start').onclick = async () => {
  if (pts.length && !confirm('Start en ny opsamling? De nuværende data slettes, så eksportér dem først.')) return;
  const tekst = new Date().toLocaleString('da-DK');
  await fetch('/start?interval=' + $('iv').value + '&start=' + encodeURIComponent(tekst));
  pts = []; tegnAlle();
};
$('stop').onclick = () => fetch('/stop');
$('tara').onclick = async () => {
  const r = await fetch('/tara'); $('kalstatus').textContent = r.ok ? 'Nulstillet' : 'Tara mislykkedes – prøv igen';
};
$('kal').onclick = async () => {
  const g = parseFloat($('gram').value);
  if (!(g > 0)) { $('kalstatus').textContent = 'Skriv først lodets vægt i gram'; return; }
  const r = await fetch('/kal?gram=' + g);
  $('kalstatus').textContent = r.ok ? 'Kalibreret' : 'Kalibrering mislykkedes – nulstil først, og læg loddet på';
};
window.addEventListener('resize', tegnAlle);

tegnAlle();
opdater();
</script>
</body></html>
)rawliteral";

// ---------------- Hjælpefunktioner ----------------
// ---------------- HX711 ----------------
// Læser én 24-bit værdi (kanal A, forstærkning 128). Returnerer false, hvis chippen ikke er klar.
// Pulserne må ikke afbrydes: er SCK høj i over 60 µs, går HX711 i dvale.
bool hxLaes(long &ud) {
  if (digitalRead(HX_DT) == HIGH) return false;
  uint32_t v = 0;
  portENTER_CRITICAL(&hxMux);
  for (int i = 0; i < 24; i++) {
    digitalWrite(HX_SCK, HIGH);
    delayMicroseconds(1);
    v = (v << 1) | (digitalRead(HX_DT) ? 1 : 0);
    digitalWrite(HX_SCK, LOW);
    delayMicroseconds(1);
  }
  digitalWrite(HX_SCK, HIGH);   // 25. puls vælger kanal A, forstærkning 128
  delayMicroseconds(1);
  digitalWrite(HX_SCK, LOW);
  portEXIT_CRITICAL(&hxMux);
  if (v & 0x800000) v |= 0xFF000000;   // fortegn
  ud = (long)(int32_t)v;
  return true;
}

// Kaldes ofte fra loop(): tager en aflæsning, når HX711 er klar, og opdaterer gennemsnittet
void hxOpdater() {
  long r;
  if (hxLaes(r)) {
    hxSidste = millis();
    hxFejl = false;
    hxVindue[hxPos] = r;
    hxPos = (hxPos + 1) % HX_VINDUE;
    if (hxAntal < HX_VINDUE) hxAntal++;
    double sum = 0;
    for (int i = 0; i < hxAntal; i++) sum += hxVindue[i];
    hxGns = sum / hxAntal;
    vaegtNu = (hxGns - hxOffset) / hxFaktor;
  } else if (millis() - hxSidste > 2000) {
    hxFejl = true;   // ingen aflæsning i 2 s: HX711 svarer ikke
  }
}

void maal() {
  sensors_event_t rf, temp;
  sht4.getEvent(&rf, &temp);
  tempNu = temp.temperature;
  fugtNu = rf.relative_humidity;
  if (harBmp) trykNu = bmp.readPressure() / 100.0;   // Pa -> hPa
}

// Dansk decimalkomma til CSV, så Excel læser tallene rigtigt
String komma(float v, int decimaler) {
  String s = String(v, decimaler);
  s.replace('.', ',');
  return s;
}

void opdaterSkaerm() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 0);
  if (hxFejl) display.print("Vaegt ?");
  else { display.print(vaegtNu, hxKalibreret ? 1 : 0); display.print(hxKalibreret ? " g" : " raa"); }
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.print(tempNu, 1); display.print(" C  ");
  display.print(fugtNu, 1); display.print(" %");
  display.setCursor(0, 31);
  display.print(trykNu, 1); display.print(" hPa");
  display.setCursor(0, 46);
  if (logger) { display.print("Logger: "); display.print(antal); }
  else        { display.print("Klar  (gemt: "); display.print(antal); display.print(")"); }
  display.setCursor(0, 56);
  display.print(WiFi.softAPIP());
  display.display();
}

// ---------------- Webserverens adresser ----------------
void visSide() {
  server.send(200, "text/html; charset=utf-8", SIDE);
}

void visNu() {
  String j = "{\"t\":";
  j += String(tempNu, 2);
  j += ",\"h\":";        j += String(fugtNu, 2);
  j += ",\"tryk\":";     j += String(trykNu, 1);
  j += ",\"vaegt\":";    j += String(vaegtNu, 2);
  j += ",\"kal\":";      j += hxKalibreret ? "true" : "false";
  j += ",\"hxfejl\":";   j += hxFejl ? "true" : "false";
  j += ",\"logger\":";   j += logger ? "true" : "false";
  j += ",\"interval\":"; j += String(intervalMs / 1000);
  j += ",\"antal\":";    j += String(antal);
  j += ",\"fuld\":";     j += (antal >= MAKS_PUNKTER) ? "true" : "false";
  j += "}";
  server.send(200, "application/json", j);
}

void visStart() {
  int iv = server.hasArg("interval") ? server.arg("interval").toInt() : 2;
  if (iv < 1) iv = 1;
  intervalMs = iv * 1000UL;
  startTekst = server.arg("start");
  antal = 0;
  logStart = millis();
  sidsteLog = logStart - intervalMs;   // første måling tages med det samme
  logger = true;
  server.send(200, "text/plain", "ok");
}

// Tara: gem den nuværende rå værdi som nulpunkt (vægten skal være tom)
void visTara() {
  if (hxFejl || hxAntal < HX_VINDUE) { server.send(503, "text/plain", "HX711 ikke klar"); return; }
  hxOffset = (long)hxGns;
  prefs.putLong("offset", hxOffset);
  server.send(200, "text/plain", "ok");
}

// Kalibrering: læg et lod på, og angiv dets vægt i gram (?gram=500)
void visKal() {
  float gram = server.arg("gram").toFloat();
  double diff = hxGns - hxOffset;
  if (hxFejl || hxAntal < HX_VINDUE || gram <= 0 || fabs(diff) < 100) {
    server.send(400, "text/plain", "kan ikke kalibrere");
    return;
  }
  hxFaktor = diff / gram;   // kan være negativ, hvis cellen er koblet omvendt
  hxKalibreret = true;
  prefs.putFloat("faktor", hxFaktor);
  server.send(200, "text/plain", "ok");
}

void visStop() {
  logger = false;
  server.send(200, "text/plain", "ok");
}

// Sender målinger fra nummer "fra" og frem (højst 500 ad gangen)
void visData() {
  int fra = server.arg("fra").toInt();
  if (fra < 0) fra = 0;
  int til = min(antal, fra + 500);
  String j;
  j.reserve(18000);
  j = "{\"p\":[";
  for (int i = fra; i < til; i++) {
    if (i > fra) j += ',';
    j += '[';
    j += String(tidLog[i] / 1000.0, 1); j += ',';
    j += String(tempLog[i], 2);         j += ',';
    j += String(fugtLog[i], 2);         j += ',';
    j += String(trykLog[i], 2);         j += ',';
    j += String(vaegtLog[i], 2);
    j += ']';
  }
  j += "]}";
  server.send(200, "application/json", j);
}

// CSV-fil med semikolon og decimalkomma (åbner pænt i dansk Excel)
void visCsv() {
  server.sendHeader("Content-Disposition", "attachment; filename=\"feltsans.csv\"");
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/csv; charset=utf-8", "");
  String blok = "Start;";
  blok += startTekst;
  blok += "\nTid (s);Temperatur (C);Luftfugtighed (%);Lufttryk (hPa);Vaegt (g)\n";
  for (int i = 0; i < antal; i++) {
    blok += komma(tidLog[i] / 1000.0, 1); blok += ';';
    blok += komma(tempLog[i], 2);         blok += ';';
    blok += komma(fugtLog[i], 2);         blok += ';';
    blok += komma(trykLog[i], 2);         blok += ';';
    blok += komma(vaegtLog[i], 2);        blok += '\n';
    if (blok.length() > 1000) { server.sendContent(blok); blok = ""; }
  }
  if (blok.length()) server.sendContent(blok);
  server.sendContent("");   // afslutter overførslen
}

// ---------------- Setup og loop ----------------
void setup() {
  Serial.begin(115200);
  Wire.begin(6, 7);   // SDA = 6, SCL = 7

  pinMode(HX_DT, INPUT_PULLUP);   // HX711 trækker selv linjen; pull-up gør, at en løs ledning ikke giver støj
  pinMode(HX_SCK, OUTPUT);
  digitalWrite(HX_SCK, LOW);   // SCK lav = HX711 er vågen
  prefs.begin("vaegt", false);
  hxOffset = prefs.getLong("offset", 0);
  hxFaktor = prefs.getFloat("faktor", 1.0);
  hxKalibreret = prefs.isKey("faktor") && hxFaktor != 0;
  if (hxFaktor == 0) hxFaktor = 1.0;
  hxSidste = millis();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED ikke fundet");
    while (1) delay(10);
  }
  if (!sht4.begin()) {
    Serial.println("SHT40 ikke fundet");
    while (1) delay(10);
  }
  sht4.setPrecision(SHT4X_HIGH_PRECISION);

  // BMP280 stopper ikke programmet, hvis den mangler: lufttrykket står så på 0
  harBmp = bmp.begin(0x76) || bmp.begin(0x77);
  if (harBmp) {
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,    // temperatur
                    Adafruit_BMP280::SAMPLING_X16,   // tryk
                    Adafruit_BMP280::FILTER_X4,
                    Adafruit_BMP280::STANDBY_MS_500);
  } else {
    Serial.println("BMP280 ikke fundet");
  }
  display.setTextColor(SSD1306_WHITE);

  WiFi.softAP(WIFI_NAVN, WIFI_KODE);

  server.on("/", visSide);
  server.on("/nu", visNu);
  server.on("/start", visStart);
  server.on("/stop", visStop);
  server.on("/tara", visTara);
  server.on("/kal", visKal);
  server.on("/data", visData);
  server.on("/csv", visCsv);
  server.begin();

  maal();
  opdaterSkaerm();
  Serial.print("Klar paa ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();
  hxOpdater();
  unsigned long nu = millis();

  // Gem en måling, når intervallet er gået
  if (logger && nu - sidsteLog >= intervalMs) {
    sidsteLog += intervalMs;
    maal();
    if (antal < MAKS_PUNKTER) {
      tidLog[antal] = nu - logStart;
      tempLog[antal] = tempNu;
      fugtLog[antal] = fugtNu;
      trykLog[antal] = trykNu;
      vaegtLog[antal] = vaegtNu;
      antal++;
    }
    if (antal >= MAKS_PUNKTER) logger = false;   // hukommelsen er fuld
    opdaterSkaerm();
  }

  // Opdatér skærmen hvert sekund
  if (nu - sidsteVisning >= 1000) {
    sidsteVisning = nu;
    maal();
    opdaterSkaerm();
    // Én linje i sekundet på USB, så Pi'en kan logge: D;ms;temp;fugt;tryk;vaegt;kalibreret
    Serial.print("D;"); Serial.print(nu);
    Serial.print(';'); Serial.print(tempNu, 2);
    Serial.print(';'); Serial.print(fugtNu, 2);
    Serial.print(';'); Serial.print(trykNu, 2);
    Serial.print(';'); if (hxFejl) Serial.print("nan"); else Serial.print(vaegtNu, 2);
    Serial.print(';'); Serial.println(hxKalibreret ? 1 : 0);
  }
}
