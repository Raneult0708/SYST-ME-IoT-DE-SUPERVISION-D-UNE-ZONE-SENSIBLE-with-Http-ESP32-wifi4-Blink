#define BLYNK_TEMPLATE_ID   "TMPL2G1Gm253n"
#define BLYNK_TEMPLATE_NAME "Zone Sensible"
#define BLYNK_AUTH_TOKEN    "galJlf0KHle910_jOFM1DLRcS2Y4oQQ9"

#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>  // ← AJOUTER CET INCLUDE en haut du fichier
#include <ESP32Servo.h>
#include <LiquidCrystal_I2C.h>

const char* ssid = "TECNO CAMON 30";
const char* pass = "Thelord00229";
const char* HOST = "https://blynk.cloud";

// Token du Capteur pour lire V2
const char* TOKEN_CAPTEUR = "GEUGWF_YNAyJedYrsVAmJvVlkkIqH50l";

#define LED_VERTE  25
#define LED_ROUGE  26
#define BUZZER_PIN 27
#define SERVO_PIN  13

Servo monServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
int dernierEtat = -1;

// --- Lit un pin sur Blynk ---
// --- Lit un pin sur Blynk ---
int lirePin(const char* token, String pin) {
  if (WiFi.status() != WL_CONNECTED) return -1;
  
  WiFiClientSecure client;
  client.setInsecure(); // pas de vérification certificat SSL
  
  HTTPClient http;
  String url = "https://blynk.cloud/external/api/get?token="
             + String(token) + "&" + pin;
  
  Serial.println(">>> " + url);
  http.begin(client, url);
  int code = http.GET();
  String body = http.getString();
  Serial.println("<<< HTTP " + String(code) + " | " + body);
  http.end();
  
  if (code != 200) return -1;
  body.replace("[", ""); body.replace("]", "");
  body.replace("\"", ""); body.trim();
  return body.toInt();
}

// --- Signale l'état à Blynk ---
void signalerEtat(int etat) {
  if (WiFi.status() != WL_CONNECTED) return;
  
  WiFiClientSecure client;
  client.setInsecure();
  
  HTTPClient http;
  String url = "https://blynk.cloud/external/api/update?token="
             + String(BLYNK_AUTH_TOKEN)
             + "&v5=" + String(etat);
  
  http.begin(client, url);
  int code = http.GET();
  Serial.println("Signalement etat " + String(etat) + " → HTTP " + String(code));
  http.end();
}

// --- Actions physiques ---
void etatNormal() {
  monServo.write(0);
  digitalWrite(LED_VERTE, LOW);
  digitalWrite(LED_ROUGE, LOW);
  noTone(BUZZER_PIN);
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Zone normale    ");
  lcd.setCursor(0, 1); lcd.print("Surveillance ON ");
  signalerEtat(0);
}

void accesAutorise() {
  monServo.write(90);
  digitalWrite(LED_VERTE, HIGH);
  digitalWrite(LED_ROUGE, LOW);
  noTone(BUZZER_PIN);
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("ACCES AUTORISE  ");
  lcd.setCursor(0, 1); lcd.print("Bienvenue !     ");
  signalerEtat(1);
  delay(3000);
  monServo.write(0);
  digitalWrite(LED_VERTE, LOW);
  dernierEtat = 0;
}

void declencherAlerte() {
  monServo.write(0);
  digitalWrite(LED_ROUGE, HIGH);
  digitalWrite(LED_VERTE, LOW);
  tone(BUZZER_PIN, 1000);
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("!! ALERTE !!    ");
  lcd.setCursor(0, 1); lcd.print("ACCES REFUSE    ");
  signalerEtat(2);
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

  lcd.init();
  lcd.backlight();
  lcd.print("Demarrage...");

  WiFi.begin(ssid, pass);
  Serial.print("Connexion WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConnecte !");

  etatNormal();
}
void loop() {
  // Lire 3 fois pour ne pas rater un pic
  int p1 = lirePin(TOKEN_CAPTEUR, "v2");
  delay(200);
  int p2 = lirePin(TOKEN_CAPTEUR, "v2");
  delay(200);
  int p3 = lirePin(TOKEN_CAPTEUR, "v2");

  // Prendre la valeur max (si une seule lecture vaut 1, c'est 1)
  int presence = max(p1, max(p2, p3));
  Serial.printf("Lectures: %d %d %d → Presence = %d\n", p1, p2, p3, presence);

  int nouvelEtat = (presence == 1) ? 1 : 0;

  if (nouvelEtat != dernierEtat) {
    dernierEtat = nouvelEtat;
    if (nouvelEtat == 1) accesAutorise();
    else                 etatNormal();
  }

  delay(500);
}