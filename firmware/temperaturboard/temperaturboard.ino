// FeltSans temperaturboard
// ESP32-C6 Super Mini + 3 × DS18B20 på 1-Wire (data på GPIO 20,
// 2 × 10 kΩ parallelt = 5 kΩ pull-up mellem 3V3 og GPIO 20).
//
// Biblioteker: OneWire, DallasTemperature
// Board: esp32:esp32:esp32c6 med CDCOnBoot=cdc (så Serial kommer ud i USB-stikket)
//
// Skriver én CSV-linje hver 5. sekund på USB-serien (115200 baud):
//   temp_1_C,temp_2_C,temp_3_C
// Tiden sættes af Pi'en (gemmes i UTC), så brættet har intet ur.
// Mangler en probe, står der tomt i dens kolonne.

#include <OneWire.h>
#include <DallasTemperature.h>

const uint8_t PIN_1WIRE = 20;
const uint8_t ANTAL_PROBER = 3;
const unsigned long INTERVAL_MS = 5000;

OneWire oneWire(PIN_1WIRE);
DallasTemperature prober(&oneWire);

void skrivAdresse(const DeviceAddress a) {
  for (uint8_t i = 0; i < 8; i++) {
    if (a[i] < 16) Serial.print('0');
    Serial.print(a[i], HEX);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);  // giv USB-serien tid til at komme op

  prober.begin();
  prober.setResolution(12);  // 0,0625 °C, ca. 750 ms pr. måling

  uint8_t fundet = prober.getDeviceCount();
  Serial.print("# Fundet ");
  Serial.print(fundet);
  Serial.println(" probe(r) på ben 20");
  for (uint8_t i = 0; i < fundet; i++) {
    DeviceAddress a;
    if (prober.getAddress(a, i)) {
      Serial.print("# probe ");
      Serial.print(i + 1);
      Serial.print(": ");
      skrivAdresse(a);
      Serial.println();
    }
  }
  if (fundet != ANTAL_PROBER) {
    Serial.println("# ADVARSEL: forventede 3 prober. Tjek ledninger og pull-up.");
  }
  Serial.println("temp_1_C,temp_2_C,temp_3_C");
}

void loop() {
  unsigned long start = millis();
  prober.requestTemperatures();

  for (uint8_t i = 0; i < ANTAL_PROBER; i++) {
    float t = prober.getTempCByIndex(i);
    if (t != DEVICE_DISCONNECTED_C && t != 85.0) {  // 85,0 = ikke målt endnu
      Serial.print(t, 2);
    }
    if (i < ANTAL_PROBER - 1) Serial.print(',');
  }
  Serial.println();

  while (millis() - start < INTERVAL_MS) delay(10);
}
