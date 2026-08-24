#include <WiFi.h>
#include <PubSubClient.h>

// تنظیمات وای‌فای شبیه‌ساز
const char* ssid = "Wokwi-GUEST"; 
const char* password = "";

// تنظیمات بروکر عمومی
const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_topic = "greenhouse/mohsen/zone2"; 

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  delay(1000); // تاخیر برای لود شدن پورت سریال شبیه‌ساز
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  client.setServer(mqtt_server, 1883);
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("Velxio_Mohsen_Zone2")) { 
      Serial.println("Connected to HiveMQ (Zone 2)!");
    } else {
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  
  float temp = random(0, 100); 
  float hum = random(40, 80);  

  String payload = "{\"temperature\": " + String(temp) + ", \"humidity\": " + String(hum) + "}";
  
  Serial.print("Zone 2 Sending: ");
  Serial.println(payload);
  
  client.publish(mqtt_topic, payload.c_str());
  
  delay(5000); 
}