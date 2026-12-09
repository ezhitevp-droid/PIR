
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// WiFi credentials for Wokwi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Telegram bot details
const char* botToken = "9049789051:AAFU0VjHR-Tk82rVcaXH8T9pT38ijpPPLFQ";
const char* chatID = "76443256814";

// Pin connections
#define PIR_PIN 13
#define BUZZER_PIN 25

int previousMotionState = LOW;

void connectWiFi() {
  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void sendTelegramNotification() {

  if (WiFi.status() == WL_CONNECTED) {

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = "https://api.telegram.org/bot";
    url += botToken;
    url += "/sendMessage?chat_id=";
    url += chatID;
    url += "&text=ALERT! Motion detected by ESP32 PIR sensor!";

    https.begin(client, url);

    int httpCode = https.GET();

    if (httpCode > 0) {
      Serial.println("Telegram notification sent!");
      Serial.println(https.getString());
    } else {
      Serial.println("Notification failed!");
      Serial.println(https.errorToString(httpCode));
    }

    https.end();

  } else {
    Serial.println("WiFi disconnected!");
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  connectWiFi();

  Serial.println("PIR Motion Detection System Ready!");
}

void loop() {

  int motionState = digitalRead(PIR_PIN);

  if (motionState == HIGH && previousMotionState == LOW) {

    Serial.println("Motion Detected!");

    // Activate buzzer
    tone(BUZZER_PIN, 2000);

    // Send mobile notification
    sendTelegramNotification();

  }

  if (motionState == LOW) {

    noTone(BUZZER_PIN);

    if (previousMotionState == HIGH) {
      Serial.println("Motion Stopped!");
    }
  }

  previousMotionState = motionState;

  delay(100);
}
