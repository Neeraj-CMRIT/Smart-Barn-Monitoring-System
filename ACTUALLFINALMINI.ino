/*************************************************
   SMART BARN MONITORING SYSTEM
   ESP8266 + DHT11 + MQ135 + Blynk IoT
*************************************************/

#define BLYNK_TEMPLATE_ID "TMPL3P80Q_7lX"
#define BLYNK_TEMPLATE_NAME "Mini Project"
#define BLYNK_AUTH_TOKEN "nlNkWxIjvQ_XBPrcXeUQvXPO0POMPlZK"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

// ---------- WiFi Credentials ----------
char ssid[] = "OnePlus Nord 5 E97E";
char pass[] = "1234567890";

// ---------- Pin Definitions ----------
#define DHTPIN     D4        // GPIO2
#define DHTTYPE    DHT11
#define MQ135_PIN  A0

#define BLUE_LED   D5
#define GREEN_LED  D2
#define RED_LED    D1

// ---------- Blynk Virtual Pins ----------
#define VPIN_TEMP V0
#define VPIN_HUM  V1
#define VPIN_AIR  V2

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// ---------- Status Functions ----------
String airQualityStatus(int air) {
  if (air < 300) return "GOOD";
  else if (air < 450) return "MODERATE";
  else if (air < 700) return "POOR";
  else return "DANGEROUS";
}

String temperatureStatus(float t) {
  if (t >= 18 && t <= 30) return "GOOD";
  else if ((t > 30 && t <= 35) || (t >= 15 && t < 18)) return "MODERATE";
  else return "DANGEROUS";
}

String humidityStatus(float h) {
  if (h >= 40 && h <= 70) return "GOOD";
  else if ((h > 70 && h <= 85) || (h >= 30 && h < 40)) return "MODERATE";
  else return "DANGEROUS";
}

// ---------- Convert Status to Level ----------
int levelFromStatus(String status) {
  if (status == "GOOD") return 0;
  if (status == "MODERATE") return 1;
  return 2; // DANGEROUS
}

// ---------- Read Sensors ----------
void readSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int air = analogRead(MQ135_PIN);

  if (isnan(t) || isnan(h)) {
    Serial.println("❌ DHT11 read failed!");
    return;
  }

  String airStatus  = airQualityStatus(air);
  String tempStatus = temperatureStatus(t);
  String humStatus  = humidityStatus(h);

  int tempLevel = levelFromStatus(tempStatus);
  int humLevel  = levelFromStatus(humStatus);
  int airLevel  = levelFromStatus(airStatus);

  int finalLevel = max(tempLevel, max(humLevel, airLevel));

  // ---------- LED Control ----------
  digitalWrite(BLUE_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  if (finalLevel == 0) {
    digitalWrite(BLUE_LED, HIGH);    // ALL GOOD
  }
  else if (finalLevel == 1) {
    digitalWrite(GREEN_LED, HIGH);   // MODERATE
  }
  else {
    digitalWrite(RED_LED, HIGH);     // DANGEROUS
  }

  // ---------- Serial Monitor ----------
  Serial.println("========= SMART BARN DATA =========");
  Serial.print("Temperature : "); Serial.print(t); Serial.print(" °C → "); Serial.println(tempStatus);
  Serial.print("Humidity    : "); Serial.print(h); Serial.print(" % → "); Serial.println(humStatus);
  Serial.print("Air Quality : "); Serial.print(air); Serial.print(" → "); Serial.println(airStatus);
  Serial.println("==================================");

  // ---------- Blynk ----------
  Blynk.virtualWrite(VPIN_TEMP, t);
  Blynk.virtualWrite(VPIN_HUM, h);
  Blynk.virtualWrite(VPIN_AIR, air);
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  delay(3000);

  dht.begin();

  pinMode(BLUE_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(BLUE_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");

  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();

  timer.setInterval(2000L, readSensors);
}

// ---------- Loop ----------
void loop() {
  Blynk.run();
  timer.run();
}
