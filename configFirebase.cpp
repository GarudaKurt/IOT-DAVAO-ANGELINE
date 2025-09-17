#include "configFirebase.h"

#include <Arduino.h>
#include <WiFi.h>
#include <FirebaseESP32.h>

// Provide the token generation process info.
#include <addons/TokenHelper.h>

// Provide the RTDB payload printing info and other helper functions.
#include <addons/RTDBHelper.h>

#define WIFI_SSID "WIFI_AP"
#define WIFI_PASSWORD "WIFI_PASSWORD"

#define API_KEY "API_KEY"

#define DATABASE_URL "URL"

#define USER_EMAIL "USER_EMAIL"
#define USER_PASSWORD "USER_PASSWORD"

FirebaseData fbdo;

FirebaseAuth auth;
FirebaseConfig config;

bool taskCompleted = false;

unsigned long sendDataPrevMillis = 0;
static int count = 0;

ConfigFirebase::ConfigFirebase(){};
ConfigFirebase::~ConfigFirebase(){};

void ConfigFirebase::initFirebase() {
   WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  Serial.printf("Firebase Client v%s\n\n", FIREBASE_CLIENT_VERSION);

  config.api_key = API_KEY;

  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  config.database_url = DATABASE_URL;

  config.token_status_callback = tokenStatusCallback; // see addons/TokenHelper.h

  Firebase.reconnectNetwork(true);

  fbdo.setBSSLBufferSize(4096 /* Rx buffer size in bytes from 512 - 16384 */, 1024 /* Tx buffer size in bytes from 512 - 16384 */);

  Firebase.begin(&config, &auth);
}

void ConfigFirebase::sendDataFirebase(const char * message = NULL) {
  if (Firebase.ready() && (millis() - sendDataPrevMillis > 15000 || sendDataPrevMillis == 0))
  {
    sendDataPrevMillis = millis();
    if(message == NULL)
      return;

    if(message == "FALL")
      Serial.printf("Set Fall... %s\n", Firebase.setString(fbdo, F("/monitoring/falldetection"), message) ? "ok" : fbdo.errorReason().c_str());
    else if(message == "FOOD")
      Serial.printf("Set Food... %s\n", Firebase.setString(fbdo, F("/monitoring/food"), message) ? "ok" : fbdo.errorReason().c_str());
    else if(message == "HELP")
      Serial.printf("Set Help... %s\n", Firebase.setString(fbdo, F("/monitoring/help"), message) ? "ok" : fbdo.errorReason().c_str());
    else if(message == "MEDS")
      Serial.printf("Set Meds... %s\n", Firebase.setString(fbdo, F("/monitoring/meds"), message) ? "ok" : fbdo.errorReason().c_str());
    count = count +1;
    Serial.printf("Set count... %s\n", Firebase.setInt(fbdo, F("/monitoring/counts"), cnt) ? "ok" : fbdo.errorReason().c_str());
  }
}