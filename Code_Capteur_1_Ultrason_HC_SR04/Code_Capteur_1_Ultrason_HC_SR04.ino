#define BLYNK_TEMPLATE_ID   "TMPL2oqDm646Y"
#define BLYNK_TEMPLATE_NAME "Zonr sensible"
#define BLYNK_AUTH_TOKEN    "yvr8Nms93o5okSwb-iGCIhbWc7uA-Wmh"


#include <WiFi.h>
#include <HTTPClient.h>


const char* ssid     = "TECNO CAMON 30";
const char* password = "Thelord00229";
const char* BLYNK_HOST = "https://blynk.cloud";
const char* BLYNK_TOKEN = BLYNK_AUTH_TOKEN;


#define TRIG_PIN 5
#define ECHO_PIN 18
#define SEUIL_CM 80   // Distance en cm : en dessous = présence


long lireDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long d = pulseIn(ECHO_PIN, HIGH, 30000);
  return (d == 0) ? 999 : d * 0.034 / 2;
}


void envoyerBlynk(long distance, int presence) {
  if (WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  String url = String(BLYNK_HOST)
             + "/external/api/update?token="
             + BLYNK_TOKEN
             + "&v1=" + String(distance)
             + "&v2=" + String(presence);
  Serial.println(">>> HTTP GET : " + url);
  http.begin(url);
  int code = http.GET();
  Serial.printf("<<< HTTP %d\n", code);
  http.end();
}


void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConnecte : " + WiFi.localIP().toString());
}


void loop() {
  long dist = lireDistance();
  int presence = (dist < SEUIL_CM) ? 1 : 0;
  Serial.printf("Dist: %ld cm | Presence: %d\n", dist, presence);
  envoyerBlynk(dist, presence);
  delay(1000);
}
