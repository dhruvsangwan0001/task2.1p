#include <DHT.h>
#include <WiFiNINA.h>
#include "ThingSpeak.h"

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

char ssid[] = "Dhruv";
char pass[] = "dhruvsangwan";
WiFiClient client;

unsigned long channelID = 3025933;
const char *writeAPIKey = "PTYGN6VRDBNJDZJY";

void setup() {
  Serial.begin(9600);
  dht.begin();

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("WiFi Connected!");
  ThingSpeak.begin(client);
}

void loop() {
  delay(2000);

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print("°C | Humidity: ");
  Serial.print(hum);
  Serial.println("%");

  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);
  ThingSpeak.writeFields(channelID, writeAPIKey);
  if (temp > 30) {
  } else {
  }

  delay(15000); 
}
