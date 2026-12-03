// Demo 1: read the DHT11, show it on the LCD and send it to a TCP server.
#include <DHT.h>
#include <WiFi.h>

#include "config.h"
#include "features.h"
#include "hardware.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#include "secrets.example.h"
#endif

static DHT dht(DHT_PIN, DHT11);

static const char *sendReading(float t, float h) {
  if (WiFi.status() != WL_CONNECTED) return "no WiFi";
  WiFiClient client;
  if (!client.connect(TCP_SERVER_IP, TCP_SERVER_PORT, 1000)) return "no srv";
  client.printf("T=%.1f,H=%.1f\n", t, h);
  client.stop();
  return "sent";
}

void featureDhtTcp() {
  lcdTitle("DHT + TCP");
  dht.begin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);  // connects in the background

  while (!waitOrBack(2000)) {  // the DHT11 needs at least 1 s between reads
    const float t = dht.readTemperature();
    const float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) {
      lcd.setCursor(0, 1);
      lcd.print("Sensor error    ");
      continue;
    }
    lcd.setCursor(0, 1);
    lcd.printf("T%.1f H%.1f     ", t, h);

    const char *status = sendReading(t, h);
    lcd.setCursor(0, 0);
    lcd.printf("DHT+TCP %-8s", status);
  }

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}
