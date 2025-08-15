#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>

// WiFi credentials
const char* ssid = "Suraj";
const char* password = "17092004";

// URLs and keys
const String ml_api_url = "http://............... /predict";  // Your Flask ML server
const String weather_api_url = "....................."; // Whether API

#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_PIN 34
#define RELAY_PIN 5

DHT dht(DHTPIN, DHTTYPE);

float weather_temp = 0;
float weather_humidity = 0;
int rain = 0;  // 0 = no rain, 1 = rain

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(SOIL_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());
}

void loop() {
  if (!fetchWeatherData()) {
    Serial.println("Failed to fetch weather data");
    // Use previous or dummy values if failed
  }

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int soil = analogRead(SOIL_PIN);
  Serial.println(soil);
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.println("Sending data to ML API...");

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(ml_api_url);
    http.addHeader("Content-Type", "application/json");

    String jsonData;
    StaticJsonDocument<256> doc;
    doc["soil"] = soil;
    doc["temp"] = temperature;
    doc["humidity"] = humidity;
    doc["weather_temp"] = weather_temp;
    doc["weather_humidity"] = weather_humidity;
    doc["rain"] = rain;
    serializeJson(doc, jsonData);

    int httpResponseCode = http.POST(jsonData);

    if (httpResponseCode == 200) {
      String response = http.getString();
      StaticJsonDocument<64> resDoc;
      deserializeJson(resDoc, response);
      int duration = resDoc["duration"];
      Serial.println("Irrigation duration: " + String(duration) + " seconds");

      digitalWrite(RELAY_PIN, HIGH);
      delay(duration * 1000);
      digitalWrite(RELAY_PIN, LOW);
    } else {
      Serial.println("POST failed, code: " + String(httpResponseCode));
    }

    http.end();
  }

  delay(300000); // 5 minutes
}

bool fetchWeatherData() {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  http.begin(weather_api_url);
  int httpResponseCode = http.GET();

  if (httpResponseCode == 200) {
    String payload = http.getString();

    StaticJsonDocument<512> jsonDoc;
    DeserializationError error = deserializeJson(jsonDoc, payload);

    if (error) {
      Serial.print("deserializeJson() failed: ");
      Serial.println(error.c_str());
      http.end();
      return false;
    }

    weather_temp = jsonDoc["main"]["temp"];
    weather_humidity = jsonDoc["main"]["humidity"];

    // Check for rain field presence
    if (jsonDoc.containsKey("rain")) {
      // Rain volume in last 1 hour
      rain = jsonDoc["rain"].containsKey("1h") ? 1 : 0;
    } else {
      rain = 0;
    }

    http.end();
    return true;
  } else {
    Serial.println("Weather API request failed, code: " + String(httpResponseCode));
    http.end();
    return false;
  }
}
