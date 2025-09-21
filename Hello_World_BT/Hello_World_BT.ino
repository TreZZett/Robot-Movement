#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32BT");
  Serial.println("Bluetooth started");
}

void loop() {
  if (SerialBT.hasClient()) {
    Serial.println("Client connected!");
    if (SerialBT.available()) {
      char c = SerialBT.read();
      Serial.print("Received: ");
      Serial.println(c);
    }
  } else {
    Serial.println("Waiting for connection...");
  }

  delay(1000);
}
