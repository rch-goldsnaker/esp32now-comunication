#include <WiFi.h>
#include <esp_now.h>

#define BUTTON_PIN 12
uint8_t receptorAddress[] = {0x00,0x4B,0x12,0x22,0x4C,0x9C}; 
// 00:4B:12:22:4C:9C

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) return;

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receptorAddress, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    uint8_t msg = 1;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
    Serial.println("Mensaje enviado");
    delay(200);
  }
}