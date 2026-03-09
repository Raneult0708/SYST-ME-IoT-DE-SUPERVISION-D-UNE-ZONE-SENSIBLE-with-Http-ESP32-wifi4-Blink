#define BLYNK_TEMPLATE_ID   "TMPL2oqDm646Y"
#define BLYNK_TEMPLATE_NAME "Zonr Sensible"
#define BLYNK_AUTH_TOKEN    "Kj78dOTK9lHIukEWKbQdq0YxcIP_HLyX"


#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32Servo.h>
#include <LiquidCrystal_I2C.h>


const char* ssid     = "TECNO CAMON 30";
const char* password = "Thelord00229";
const char* BLYNK_HOST  = "https://blynk.cloud";
const char* BLYNK_TOKEN = BLYNK_AUTH_TOKEN;


#define LED_VERTE  25
#define LED_ROUGE  26
#define BUZZER_PIN 27
#define SERVO_PIN  13


Servo monServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
int dernierEtat = -1;


int lireCommandeBlynk() {
  if (WiFi.status() != WL_CONNECTED) return -1;
  HTTPClient http;
  String url = String(BLYNK_HOST)
             + "/external/api/get?token="
             + BLYNK_TOKEN + "&v5";
  Serial.println(">>> HTTP GET : " + url);
  http.begin(url);
  int httpCode = http.GET();
  if (httpCode != 200) { http.end(); return -1; }
  String rep = http.getString();
  Serial.println("<<< " + rep);
  http.end();
  rep.replace("[",""); rep.replace("]","");
  rep.replace("\"",""); rep.trim();
  return rep.toInt();
}


void etatNormal() {
  monServo.write(0);
  digitalWrite(LED_VERTE, LOW);
  digitalWrite(LED_ROUGE, LOW);
  noTone(BUZZER_PIN);
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Zone normale    ");
  lcd.setCursor(0,1); lcd.print("Surveillance ON ");
}


void accesAutorise() {
  monServo.write(90);
  digitalWrite(LED_VERTE, HIGH);
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("ACCES AUTORISE  ");
  lcd.setCursor(0,1); lcd.print("Bienvenue !     ");
  delay(3000);
  monServo.write(0);
  digitalWrite(LED_VERTE, LOW);
  dernierEtat = 0;
}


void declencherAlerter() {
  monServo.write(0);
  digitalWrite(LED_ROUGE, HIGH);
  tone(BUZZER_PIN, 1000);
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("!! ALERTE !!    ");
  lcd.setCursor(0,1); lcd.print("ACCES REFUSE    ");
  delay(5000);
  noTone(BUZZER_PIN);
  digitalWrite(LED_ROUGE, LOW);
  etatNormal();
  dernierEtat = 0;
}


void setup() {
  Serial.begin(115200);
  pinMode(LED_VERTE, OUTPUT);
  pinMode(LED_ROUGE, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  monServo.attach(SERVO_PIN);
  lcd.init(); lcd.backlight();
  lcd.print("Demarrage...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConnecte");
  etatNormal();
}


void loop() {
  int commande = lireCommandeBlynk();
  if (commande != -1 && commande != dernierEtat) {
    dernierEtat = commande;
    if      (commande == 0) etatNormal();
    else if (commande == 1) accesAutorise();
    else if (commande == 2) declencherAlerter();
  }
  delay(1000);
}
