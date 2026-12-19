#include <DHT11.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>

const char* ssid = "your wifi name";
const char* password = "your wifi password";


const char* serverUrl = "http://your laptop ipv4 address/temperature";


DHT11 dht11(D5);
int reading;
void setup() {
  // put your setup code here, to run once:
  // pinMode(D5, INPUT);
  Serial.begin(9600);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

void loop() {
  // put your main code here, to run repeatedly:
  int temperature = 0;
  int humidity = 0;
  int result = dht11.readTemperatureHumidity(temperature, humidity);
  
  if(result == 0){
    Serial.print("\nTemp: ");
    Serial.print(temperature);
    Serial.print(" C\tHumidity: ");
    Serial.print(humidity);
    Serial.print(" %");
  }
  else{
    Serial.print("Error!!");
  }

  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    // ESP8266 requires passing the WiFiClient object first
    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/json");

    // Build JSON payload
    JsonDocument doc;
    doc["device_id"] = "esp8266_01";
    doc["temperature"] = temperature;
    doc["humidity"] = humidity;

    String requestBody;
    serializeJson(doc, requestBody);

    // Send POST request
    int httpResponseCode = http.POST(requestBody);

    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
      Serial.println("Response: " + http.getString());
    } else {
      Serial.print("\nError code: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  }

  delay(10000);
}
