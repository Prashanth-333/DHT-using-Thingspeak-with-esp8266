#include <ESP8266WiFi.h>
#include <DHT.h>
#include <ThingSpeak.h>

#define DHTPIN D4        // GPIO2 (D4 on NodeMCU)
#define DHTTYPE DHT11    // Change to DHT22 if using that

const char* ssid = "aaaa";
const char* password = "123456789";

WiFiClient client;

unsigned long myChannelNumber = 2902437;
const char* myWriteAPIKey = "FT4W3JZ7XTDNLRBF";

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  ThingSpeak.begin(client);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Celsius

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.print("°C  | Humidity: ");
  Serial.print(h);
  Serial.println("%");

  // Write to ThingSpeak
  ThingSpeak.setField(1, t);
  ThingSpeak.setField(2, h);

  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

  if (x == 200) {
    Serial.println("Data pushed successfully");
  } else {
    Serial.print("Push error: ");
    Serial.println(x);
  }

  delay(15000); // ThingSpeak allows updates every 15 seconds
}
