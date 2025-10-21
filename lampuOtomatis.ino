#include "credential.h"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#define LED1 D4   // GPIO2
#define LED2 D5   // GPIO14
#define LED3 D6   // GPIO12
#define SW1 D1    // GPIO5
#define SW2 D2    // GPIO4
#define SW3 D3    // GPIO0
bool lamp1 = LOW;
bool lamp2 = LOW;
bool lamp3 = LOW;
BlynkTimer timer;
BLYNK_WRITE(V1) {
  lamp1 = param.asInt();
  digitalWrite(LED1, lamp1);
}

BLYNK_WRITE(V2) {
  lamp2 = param.asInt();
  digitalWrite(LED2, lamp2);
}

BLYNK_WRITE(V3) {
  lamp3 = param.asInt();
  digitalWrite(LED3, lamp3);
}
void setup() {
  Serial.begin(9600);

  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);
  digitalWrite(LED1, lamp1);
  digitalWrite(LED2, lamp2);
  digitalWrite(LED3, lamp3);

  Serial.println("Smart Lamp IoT siap digunakan!");
}

void loop() {
  Blynk.run();
  timer.run();

  // Saklar 1
  if (digitalRead(SW1) == LOW) {
    lamp1 = !lamp1;
    digitalWrite(LED1, lamp1);
    Blynk.virtualWrite(V1, lamp1);
    delay(300);
  }

  // Saklar 2
  if (digitalRead(SW2) == LOW) {
    lamp2 = !lamp2;
    digitalWrite(LED2, lamp2);
    Blynk.virtualWrite(V2, lamp2);
    delay(300);
  }

  // Saklar 3
  if (digitalRead(SW3) == LOW) {
    lamp3 = !lamp3;
    digitalWrite(LED3, lamp3);
    Blynk.virtualWrite(V3, lamp3);
    delay(300);
  }
}
