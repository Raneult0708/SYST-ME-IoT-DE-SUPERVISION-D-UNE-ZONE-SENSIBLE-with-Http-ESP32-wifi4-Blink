#define BLYNK_TEMPLATE_ID   "TMPL2G1Gm253n"
#define BLYNK_TEMPLATE_NAME "Zone Sensible"
#define BLYNK_AUTH_TOKEN    "GEUGWF_YNAyJedYrsVAmJvVlkkIqH50l"

#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "TECNO CAMON 30";
const char* pass = "Thelord00229";
const char* HOST = "https://blynk.cloud";

#define TRIG_PIN 5
#define ECHO_PIN 18
#define SEUIL_CM 25

long lireDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long d = pulseIn(ECHO_PIN, HIGH, 30000);
  return (d == 0) ? 999 : d * 0.034 / 2;
}

void envoyerBlynk(long dist, int presence) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi perdu !");
    return;
  }
  HTTPClient http;
  String url = String(HOST)
             + "/external/api/update?token="
             + BLYNK_AUTH_TOKEN
             + "&v1=" + String(dist)
             + "&v2=" + String(presence);

  Serial.println(">>> " + url);
  http.begin(url);
  int code = http.GET();
  Serial.println("<<< HTTP " + String(code));
  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  WiFi.begin(ssid, pass);
  Serial.print("Connexion WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnecte ! IP : " + WiFi.localIP().toString());
}

