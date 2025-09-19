#include <esp_now.h>
#include <WiFi.h>

// Struct nhận dữ liệu
typedef struct struct_message {
  char a[32];
  int b;
  float c;
  bool d;
} struct_message;

struct_message myData;

// Callback khi nhận dữ liệu
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);
  Serial.print("Char: "); Serial.println(myData.a);
  Serial.print("Int: "); Serial.println(myData.b);
  Serial.print("Float: "); Serial.println(myData.c);
  Serial.print("Bool: "); Serial.println(myData.d);
  Serial.println("-----------------------");
}

void setup() {
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {}