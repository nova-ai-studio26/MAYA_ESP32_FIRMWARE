#include <Arduino.h>

// MAYA ESP32-WROOM-32 firmware V1
// Default test output GPIO2. Verify your exact board pinout before use.
// Never connect mains voltage directly to ESP32 GPIO.
#ifndef MAYA_OUTPUT_PIN
#define MAYA_OUTPUT_PIN 2
#endif

static String rx;
static bool outputOn = false;

static void replyState(const char *eventName) {
  Serial.print("MAYA:OK ");
  Serial.print(eventName);
  Serial.print(" GPIO=");
  Serial.print(MAYA_OUTPUT_PIN);
  Serial.print(" STATE=");
  Serial.println(outputOn ? "ON" : "OFF");
}

static void handleCommand(String cmd) {
  cmd.trim();
  cmd.toUpperCase();
  if (cmd.length() == 0) return;

  if (cmd == "PING") {
    Serial.println("MAYA:READY ESP32_CONTROLLER_V1");
  } else if (cmd == "GET_STATUS") {
    replyState("STATUS");
  } else if (cmd == "LED_ON") {
    outputOn = true;
    digitalWrite(MAYA_OUTPUT_PIN, HIGH);
    replyState("LED_ON");
  } else if (cmd == "LED_OFF") {
    outputOn = false;
    digitalWrite(MAYA_OUTPUT_PIN, LOW);
    replyState("LED_OFF");
  } else {
    Serial.print("MAYA:ERR UNKNOWN_COMMAND ");
    Serial.println(cmd);
  }
}

void setup() {
  pinMode(MAYA_OUTPUT_PIN, OUTPUT);
  digitalWrite(MAYA_OUTPUT_PIN, LOW);
  Serial.begin(115200);
  delay(300);
  Serial.println("MAYA:READY ESP32_CONTROLLER_V1");
}

void loop() {
  while (Serial.available() > 0) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\n' || c == '\r') {
      if (rx.length()) handleCommand(rx);
      rx = "";
    } else if (rx.length() < 96) {
      rx += c;
    } else {
      rx = "";
      Serial.println("MAYA:ERR LINE_TOO_LONG");
    }
  }
}
