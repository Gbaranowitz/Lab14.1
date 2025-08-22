#include <WiFi.h>
#include <HTTPClient.h>
#include <M5Core2.h>
#include <Arduino_JSON.h>

const char* ssid = "Scytale";
const char* password = "Chaumurky26";

String openWeatherMapApiKey = "54433d17bb7705f4dae0a85155af1f5d";

// Store both city names in an array
String cities[] = {"Tempe", "Torrington"};  
int activeIndex = 0;  

String countryCode = "US";

unsigned long lastTime = 0;
unsigned long timerDelay = 10000;
String jsonBuffer;

void setup() {
  Serial.begin(115200);
  M5.begin();
  M5.Lcd.setTextSize(2);

  WiFi.begin(ssid, password);
  Serial.println("Connecting...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to WiFi with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println("Timer set to 10 seconds before first reading...");
}

String httpGETRequest(const char* serverName) {
  WiFiClient client;
  HTTPClient http;

  http.begin(client, serverName);
  int httpResponseCode = http.GET();

  String payload = "{}";

  if (httpResponseCode > 0) {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  } else {
    Serial.print("Error Code: ");
    Serial.println(httpResponseCode);
  }
  http.end();
  return payload;
}

void loop() {
  M5.update();  

  // Switch between cities with buttons
  if (M5.BtnA.wasReleased()) {
    activeIndex = 0; // Tempe
    M5.Lcd.clear(BLACK);
    M5.Lcd.setCursor(0,0);
    M5.Lcd.print("Switched to Active City");
  } 
  else if (M5.BtnC.wasReleased()) {
    activeIndex = 1; // Torrington
    M5.Lcd.clear(BLACK);
    M5.Lcd.setCursor(0,0);
    M5.Lcd.print("Switched to Hometown");
  } 
  else if (M5.BtnB.wasReleased()) {
    M5.Lcd.clear(BLACK);  
    M5.Lcd.setCursor(0, 0);
    M5.Lcd.print("Screen Cleared");
  }

  // Timer for fetching weather
  if ((millis() - lastTime) > timerDelay) {
    if (WiFi.status() == WL_CONNECTED) {
      String serverPath = "http://api.openweathermap.org/data/2.5/weather?q=" 
                          + cities[activeIndex] + "," + countryCode 
                          + "&APPID=" + openWeatherMapApiKey;

      jsonBuffer = httpGETRequest(serverPath.c_str());
      Serial.println(jsonBuffer);
      JSONVar myObject = JSON.parse(jsonBuffer);

      if (JSON.typeof(myObject) == "undefined") {
        Serial.println("Parsing input failed!");
        return;
      }

      Serial.println("Weather Data for: " + cities[activeIndex]);
      Serial.print("Temperature: ");
      Serial.println(myObject["main"]["temp"]);
      Serial.print("Pressure: ");
      Serial.println(myObject["main"]["pressure"]);
      Serial.print("Humidity: ");
      Serial.println(myObject["main"]["humidity"]);
      Serial.print("Wind Speed: ");
      Serial.println(myObject["wind"]["speed"]);

      // Display on LCD
      M5.Lcd.clear(BLACK);
      M5.Lcd.setCursor(0,0);
      M5.Lcd.print("City: ");
      M5.Lcd.println(cities[activeIndex]);

      M5.Lcd.setCursor(0,20);
      M5.Lcd.print("Temp: ");
      M5.Lcd.println(myObject["main"]["temp"]);

      M5.Lcd.setCursor(0,40);
      M5.Lcd.print("Pressure: ");
      M5.Lcd.println(myObject["main"]["pressure"]);

      M5.Lcd.setCursor(0,60);
      M5.Lcd.print("Humidity: ");
      M5.Lcd.println(myObject["main"]["humidity"]);

      M5.Lcd.setCursor(0,80);
      M5.Lcd.print("Wind: ");
      M5.Lcd.println(myObject["wind"]["speed"]);
    } 
    else {
      Serial.println("WiFi Disconnected");
    }
    lastTime = millis();
  }
}
