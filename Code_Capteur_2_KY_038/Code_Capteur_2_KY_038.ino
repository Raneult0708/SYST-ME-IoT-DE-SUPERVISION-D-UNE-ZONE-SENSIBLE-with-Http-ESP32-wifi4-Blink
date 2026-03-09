#define BLYNK_TEMPLATE_ID   "TMPL2oqDm646Y"
#define BLYNK_TEMPLATE_NAME "Zonr Sensible"
#define BLYNK_AUTH_TOKEN    "UK58nwex5UN1VoXbCS-DTH5MS_JUH9rf"


#include <WiFi.h>
#include <HTTPClient.h>


const char* ssid     = "TECNO CAMON 30";
const char* password = "Thelord00229";
const char* BLYNK_HOST  = "https://blynk.cloud";
const char* BLYNK_TOKEN = BLYNK_AUTH_TOKEN;


#define SON_PIN    34
#define SEUIL_SON  2500   // Valeur ADC (0-4095) : a calibrer


void envoyerBlynk(int niveau, int suspect) {
  if (WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  String url = String(BLYNK_HOST)
             + "/external/api/update?token="
             + BLYNK_TOKEN
             + "&v3=" + String(niveau)
             + "&v4=" + String(suspect);
  Serial.println(">>> HTTP GET : " + url);
  http.begin(url);
  int code = http.GET();
  Serial.printf("<<< HTTP %d | Son: %d | Suspect: %d\n",
                code, niveau, suspect);
  http.end();
}


void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConnecte");
}


void loop() {
  int niveau  = analogRead(SON_PIN);
  int suspect = (niveau > SEUIL_SON) ? 1 : 0;
  Serial.printf("Son: %d | Suspect: %d\n", niveau, suspect);
  envoyerBlynk(niveau, suspect);
  delay(500);
}
