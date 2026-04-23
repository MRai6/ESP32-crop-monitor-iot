#include <WiFi.h>
#include "ThingSpeak.h"
#include <DHT.h>
#include <TFT_eSPI.h>
#include <Adafruit_NeoPixel.h>
#include <Wire.h>
#include "I2CKeyPad.h"

// ===== WiFi =====
char ssid[] = "lloyd";
char pass[] = "03030707";
WiFiClient client;

// ===== ThingSpeak =====
unsigned long channelID = 3355339;
const char* writeAPI = "ME7L0NELGWPLKKKJ";
unsigned long lastTS = 0;

// ===== Pins =====
#define DHT_PIN 16
#define DHT_TYPE DHT11
#define NEO_PIN 17
#define BUZZER_PIN 25

// ===== Keypad =====
#define KEYPAD_ADDRESS 0x3D
I2CKeyPad keyPad(KEYPAD_ADDRESS);
char keys[] = "147*2580369#ABCDNF";

// ===== Objects =====
DHT dht(DHT_PIN, DHT_TYPE);
TFT_eSPI tft = TFT_eSPI();
Adafruit_NeoPixel led(1, NEO_PIN, NEO_GRB + NEO_KHZ800);

// ===== Variables =====
float temp = 0, hum = 0;
int stressLevel = 0;

// Crop profiles
int cropType = 0;
float tempLimits[] = {35, 38, 32};
float humLimits[]  = {70, 50, 60};
String cropNames[] = {"Rice", "Cotton", "Veg"};

// ============================================================
// SENSOR + LOGIC
// ============================================================

void analyzeEnvironment() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h) && !isnan(t)) {
    hum = h;
    temp = t;
  }

  if (temp > tempLimits[cropType] && hum < humLimits[cropType]) {
    stressLevel = 2;
  }
  else if (temp > tempLimits[cropType] || hum < humLimits[cropType]) {
    stressLevel = 1;
  }
  else {
    stressLevel = 0;
  }
}

// ============================================================
// KEYPAD
// ============================================================

void handleKeypad() {
  uint8_t idx = keyPad.getKey();
  if (idx >= sizeof(keys)) return;

  char key = keys[idx];

  if (key == '1') cropType = 0;
  else if (key == '2') cropType = 1;
  else if (key == '3') cropType = 2;

  else if (key == 'A') {
    tempLimits[cropType] -= 1;
    humLimits[cropType] += 1;
  }
  else if (key == 'B') {
    tempLimits[cropType] += 1;
    humLimits[cropType] -= 1;
  }
}

// ============================================================
// DISPLAY
// ============================================================

void updateDisplay() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);

  tft.setTextColor(TFT_WHITE);
  tft.setCursor(10, 10);
  tft.println("Crop Monitor");

  tft.setCursor(10, 40);
  tft.print("Crop: ");
  tft.println(cropNames[cropType]);

  tft.setCursor(10, 70);
  tft.printf("Temp: %.1f", temp);

  tft.setCursor(10, 100);
  tft.printf("Hum: %.1f", hum);

  tft.setCursor(10, 130);

  if (stressLevel == 0) {
    tft.setTextColor(TFT_GREEN);
    tft.println("SAFE");
  }
  else if (stressLevel == 1) {
    tft.setTextColor(TFT_YELLOW);
    tft.println("WARNING");
  }
  else {
    tft.setTextColor(TFT_RED);
    tft.println("CRITICAL");
  }
}

// ============================================================
// LED + BUZZER
// ============================================================

void updateLEDandBuzzer() {

  if (stressLevel == 0) {
    led.setPixelColor(0, led.Color(0, 255, 0));
    digitalWrite(BUZZER_PIN, LOW);
  }
  else if (stressLevel == 1) {
    led.setPixelColor(0, led.Color(255, 150, 0));
    digitalWrite(BUZZER_PIN, LOW);
  }
  else {
    int r = random(150, 255);
    led.setPixelColor(0, led.Color(r, 0, 0));
    digitalWrite(BUZZER_PIN, HIGH);
  }

  led.show();
}

// ============================================================
// THINGSPEAK
// ============================================================

void sendToThingSpeak() {
  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);
  ThingSpeak.setField(3, stressLevel);
  ThingSpeak.setField(4, cropType);

  int status = ThingSpeak.writeFields(channelID, writeAPI);
  Serial.println(status == 200 ? "TS OK" : "TS FAIL");
}

// ============================================================
// SETUP
// ============================================================

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();
  tft.init();
  tft.setRotation(3);

  led.begin();
  led.setBrightness(100);

  Wire.begin();
  keyPad.begin();

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  ThingSpeak.begin(client);
}

// ============================================================
// LOOP
// ============================================================

void loop() {

  handleKeypad();
  analyzeEnvironment();
  updateDisplay();
  updateLEDandBuzzer();

  if (millis() - lastTS > 15000) {
    lastTS = millis();
    sendToThingSpeak();
  }

  delay(2000);
}