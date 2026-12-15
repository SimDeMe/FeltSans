// FeltSans temperaturboard med wifi-side
// ESP32-C6 Super Mini + 3 × DS18B20 (1-Wire på GPIO 20, 5 kΩ pull-up til 3V3).
//
// Brættet laver sit EGET wifi-net (access point) og er selv en lille webserver.
// Forbind telefonen til nettet, og åbn:
//   http://192.168.4.1/              siden med tal og graf
//   http://192.168.4.1/data          seneste måling som JSON
//   http://192.168.4.1/historik      sidste time som JSON
// Telefonen åbner som regel siden af sig selv (som ved wifi på hoteller).
//
// Nettets navn og kode står i secrets.h (kopi af secrets.h.example, ikke i git).
// Koden skal være mindst 8 tegn. Nettet er kun 2,4 GHz og har ikke internet.
// Biblioteker: OneWire, DallasTemperature (WiFi, WebServer og DNSServer følger med ESP32-pakken).
// Board: esp32:esp32:esp32c6 med CDCOnBoot=cdc.
//
// Siden er åben for alle på samme netværk, men kan kun læse, ikke ændre noget.

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "secrets.h"

const uint8_t PIN_1WIRE = 20;
const uint8_t N = 3;                          // antal prober
const unsigned long INTERVAL_MS = 10000;      // tid mellem målinger
const uint16_t HIST = 360;                    // 360 × 10 s = 1 time
const int16_t MANGLER = INT16_MIN;

OneWire oneWire(PIN_1WIRE);
DallasTemperature prober(&oneWire);
WebServer server(80);
DNSServer dns;
const IPAddress AP_IP(192, 168, 4, 1);

int16_t hist[HIST][N];                        // hundrededele grader
uint16_t histAntal = 0, histNext = 0;
int16_t seneste[N];
unsigned long senesteMs = 0;
bool harMaaling = false;

enum Tilstand { VENT, KONVERTER } tilstand = VENT;
unsigned long tilstandMs = 0;

const char SIDE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="da"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Temperaturboard</title>
<style>
body{font-family:system-ui,sans-serif;margin:0;padding:16px;background:#f4f6f8;color:#111}
h1{font-size:20px;margin:0 0 12px}
.k{display:flex;gap:10px}
.kort{flex:1;background:#fff;border-radius:12px;padding:12px;border-top:6px solid var(--c);box-shadow:0 1px 3px #0002}
.kort small{color:#555}.kort b{display:block;font-size:30px;margin-top:4px}
canvas{width:100%;height:240px;background:#fff;border-radius:12px;margin-top:12px;box-shadow:0 1px 3px #0002}
#s{color:#555;font-size:13px;margin-top:8px}
</style></head><body>
<h1>Temperaturboard</h1>
<div class="k">
<div class="kort" style="--c:#d62828"><small>Probe 1</small><b id="t0">–</b></div>
<div class="kort" style="--c:#1d4ed8"><small>Probe 2</small><b id="t1">–</b></div>
<div class="kort" style="--c:#15803d"><small>Probe 3</small><b id="t2">–</b></div>
</div>
<canvas id="c"></canvas>
<div id="s">Henter…</div>
<script>
const F=['#d62828','#1d4ed8','#15803d'];
const fmt=v=>v==null?'–':v.toFixed(2).replace('.',',')+' °C';
async function nu(){
  try{
    const d=await (await fetch('/data')).json();
    d.nu.forEach((v,i)=>document.getElementById('t'+i).textContent=fmt(v));
    document.getElementById('s').textContent=
      'Målt for '+d.alder_s+' s siden · '+d.klienter+' forbundet · tændt i '+Math.round(d.op_s/60)+' min';
  }catch(e){document.getElementById('s').textContent='Ingen forbindelse til brættet';}
}
async function graf(){
  try{
    const h=await (await fetch('/historik')).json();
    const c=document.getElementById('c'),r=devicePixelRatio||1;
    const W=c.width=c.clientWidth*r,H=c.height=c.clientHeight*r,x=c.getContext('2d');
    x.scale(r,r);const w=W/r,hh=H/r,L=44,B=24,T=10;
    const alle=h.v.flat().filter(v=>v!=null);
    if(!alle.length)return;
    let lo=Math.min(...alle),hi=Math.max(...alle);
    if(hi-lo<1){const m=(hi+lo)/2;lo=m-0.5;hi=m+0.5}
    const n=h.v[0].length,X=i=>L+(w-L-8)*i/Math.max(n-1,1),Y=v=>T+(hh-T-B)*(1-(v-lo)/(hi-lo));
    x.font='11px system-ui';x.fillStyle='#555';x.strokeStyle='#e5e7eb';
    for(let k=0;k<=4;k++){const v=lo+(hi-lo)*k/4,y=Y(v);
      x.beginPath();x.moveTo(L,y);x.lineTo(w-8,y);x.stroke();
      x.fillText(v.toFixed(1).replace('.',','),4,y+4);}
    const min=n*h.interval_s/60;
    x.fillText('for '+Math.round(min)+' min siden',L,hh-6);x.fillText('nu',w-26,hh-6);
    h.v.forEach((s,j)=>{x.strokeStyle=F[j];x.lineWidth=2;x.beginPath();let on=false;
      s.forEach((v,i)=>{if(v==null){on=false;return}
        on?x.lineTo(X(i),Y(v)):x.moveTo(X(i),Y(v));on=true});x.stroke()});
  }catch(e){}
}
nu();graf();setInterval(nu,5000);setInterval(graf,30000);
</script></body></html>)HTML";

void skrivTal(String &s, int16_t v) {
  if (v == MANGLER) { s += "null"; return; }
  s += String(v / 100.0f, 2);
}

void sendData() {
  String s = "{\"nu\":[";
  for (uint8_t i = 0; i < N; i++) {
    if (i) s += ',';
    skrivTal(s, harMaaling ? seneste[i] : MANGLER);
  }
  s += "],\"alder_s\":";
  s += harMaaling ? (millis() - senesteMs) / 1000 : 0;
  s += ",\"op_s\":";
  s += millis() / 1000;
  s += ",\"klienter\":";
  s += WiFi.softAPgetStationNum();
  s += '}';
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", s);
}

void sendHistorik() {
  String s = "{\"interval_s\":";
  s += INTERVAL_MS / 1000;
  s += ",\"v\":[";
  for (uint8_t j = 0; j < N; j++) {
    if (j) s += ',';
    s += '[';
    for (uint16_t k = 0; k < histAntal; k++) {
      uint16_t idx = (histNext + HIST - histAntal + k) % HIST;
      if (k) s += ',';
      skrivTal(s, hist[idx][j]);
    }
    s += ']';
  }
  s += "]}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", s);
}

void laes() {
  for (uint8_t i = 0; i < N; i++) {
    float t = prober.getTempCByIndex(i);
    bool ok = (t != DEVICE_DISCONNECTED_C && t != 85.0);
    seneste[i] = ok ? (int16_t)lroundf(t * 100) : MANGLER;
    hist[histNext][i] = seneste[i];
  }
  histNext = (histNext + 1) % HIST;
  if (histAntal < HIST) histAntal++;
  senesteMs = millis();
  harMaaling = true;
  for (uint8_t i = 0; i < N; i++) {
    if (i) Serial.print(',');
    if (seneste[i] != MANGLER) Serial.print(seneste[i] / 100.0f, 2);
  }
  Serial.println();
}

void startAP() {
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(AP_IP, AP_IP, IPAddress(255, 255, 255, 0));
  bool ok = WiFi.softAP(WIFI_SSID, WIFI_PASS);
  delay(500);
  dns.start(53, "*", AP_IP);   // alle navne peger på brættet, så telefonen åbner siden selv
  if (ok) {
    Serial.print("# Wifi-net \"");
    Serial.print(WIFI_SSID);
    Serial.println("\" er tændt. Forbind og åbn http://192.168.4.1/");
  } else {
    Serial.println("# Kunne ikke starte wifi. Koden skal være mindst 8 tegn.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  prober.begin();
  prober.setResolution(12);
  prober.setWaitForConversion(false);   // så webserveren ikke hænger under målingen
  Serial.print("# Fundet ");
  Serial.print(prober.getDeviceCount());
  Serial.println(" probe(r) på ben 20");
  Serial.println("temp_1_C,temp_2_C,temp_3_C");

  startAP();

  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", SIDE); });
  server.on("/data", sendData);
  server.on("/historik", sendHistorik);
  server.onNotFound([]() {     // fx telefonens "er der internet?"-tjek
    server.sendHeader("Location", "http://192.168.4.1/");
    server.send(302, "text/plain", "");
  });
  server.begin();
  tilstandMs = millis() - INTERVAL_MS;  // mål med det samme
}

void loop() {
  dns.processNextRequest();
  server.handleClient();

  unsigned long nu = millis();
  if (tilstand == VENT && nu - tilstandMs >= INTERVAL_MS) {
    prober.requestTemperatures();
    tilstandMs = nu;
    tilstand = KONVERTER;
  } else if (tilstand == KONVERTER && nu - tilstandMs >= 800) {
    laes();
    tilstandMs = nu;
    tilstand = VENT;
  }
  delay(2);
}
