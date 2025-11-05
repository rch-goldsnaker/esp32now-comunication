#include <WiFi.h>
#include <esp_now.h>

#define LED_PIN 12          // LED externo
#define LED_INTERNO 2       // LED interno del ESP32 (normalmente GPIO2)

bool encenderLed = false;

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(LED_INTERNO, OUTPUT);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error iniciando ESP-NOW");
    return;
  }

  // Callback cuando se recibe un mensaje
  esp_now_register_recv_cb([](const esp_now_recv_info_t *info, const uint8_t *data, int len) {
    if (len == 1 && data[0] == 1) {
      encenderLed = true;
    }
  });
}

void loop() {
  if (encenderLed) {
    // Encender ambos LEDs
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(LED_INTERNO, HIGH);

    delay(3000);

    // Apagar ambos LEDs
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_INTERNO, LOW);

    encenderLed = false;
    Serial.println("Mensaje recibido - LEDs encendidos");
  }
}