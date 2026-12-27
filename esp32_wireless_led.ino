#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>

const int LED_PIN = 2;
const int DHT_PIN = 15;

WiFiClient net;
PubSubClient mqtt(net);
DHTesp dht;
unsigned long lastSend = 0;

void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg;
  for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  digitalWrite(LED_PIN, msg == "ON");
  Serial.println("LED command: " + msg);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) delay(200);
  Serial.println("Wi-Fi connected");
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setCallback(onMessage);
}

void loop() {
  if (!mqtt.connected()) {
    String id = "hrithvik-" + String(random(100000));
    if (mqtt.connect(id.c_str())) {
      mqtt.subscribe("hrithvik26/p4/led");
      Serial.println("MQTT connected");
    } else {
      delay(2000);
      return;
    }
  }
  mqtt.loop();

  if (millis() - lastSend > 3000) {
    lastSend = millis();
    TempAndHumidity d = dht.getTempAndHumidity();
    mqtt.publish("hrithvik26/p4/temp", String(d.temperature, 1).c_str());
    mqtt.publish("hrithvik26/p4/hum", String(d.humidity, 1).c_str());
    Serial.println("Temp: " + String(d.temperature, 1) + " C  Humidity: " + String(d.humidity, 1) + " %");
  }
}
