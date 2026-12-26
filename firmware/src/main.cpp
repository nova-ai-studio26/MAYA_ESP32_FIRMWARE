#include <Arduino.h>
#include <string.h>

#define MAYA_VERSION "2.0.0"
#define DEVICE_COUNT 8
#define LEGACY_LED_PIN 2

static const uint8_t devicePins[DEVICE_COUNT] = {
  16, 17, 18, 19, 21, 22, 23, 25
};

static bool deviceStates[DEVICE_COUNT] = {false};
static bool legacyLedState = false;
static String rx;

void sendError(const char* message) {
  Serial.print("MAYA:ERR ");
  Serial.println(message);
}

void sendReady() {
  Serial.print("MAYA:READY ESP32_CONTROLLER_V");
  Serial.println(MAYA_VERSION);
}

void sendStatus() {
  Serial.println("MAYA:STATUS_BEGIN");

  for (int i = 0; i < DEVICE_COUNT; i++) {
    Serial.print("MAYA:DEVICE ID=");
    Serial.print(i + 1);
    Serial.print(" PIN=");
    Serial.print(devicePins[i]);
    Serial.print(" STATE=");
    Serial.println(deviceStates[i] ? "ON" : "OFF");
  }

  Serial.print("MAYA:LED GPIO=");
  Serial.print(LEGACY_LED_PIN);
  Serial.print(" STATE=");
  Serial.println(legacyLedState ? "ON" : "OFF");

  Serial.println("MAYA:STATUS_END");
}

void handleCommand(String cmd) {
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "PING") {
    sendReady();
    return;
  }

  if (cmd == "GET_STATUS") {
    sendStatus();
    return;
  }

  if (cmd == "LED_ON" || cmd == "LED_OFF") {
    legacyLedState = (cmd == "LED_ON");
    digitalWrite(LEGACY_LED_PIN, legacyLedState ? HIGH : LOW);
    Serial.print("MAYA:OK ");
    Serial.print(cmd);
    Serial.println(" STATE_UPDATED");
    return;
  }

  if (cmd.startsWith("DEVICE_SET ")) {
    int id = 0;
    char state[8] = {0};

    if (sscanf(cmd.c_str(), "DEVICE_SET %d %7s", &id, state) != 2) {
      sendError("INVALID_DEVICE_SET_FORMAT");
      return;
    }

    if (id < 1 || id > DEVICE_COUNT) {
      sendError("INVALID_DEVICE_ID");
      return;
    }

    if (strcmp(state, "ON") != 0 && strcmp(state, "OFF") != 0) {
      sendError("INVALID_DEVICE_STATE");
      return;
    }

    bool on = (strcmp(state, "ON") == 0);
    int index = id - 1;

    deviceStates[index] = on;
    digitalWrite(devicePins[index], on ? HIGH : LOW);

    Serial.print("MAYA:OK DEVICE_SET ID=");
    Serial.print(id);
    Serial.print(" STATE=");
    Serial.println(on ? "ON" : "OFF");
    return;
  }

  sendError("UNKNOWN_COMMAND");
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < DEVICE_COUNT; i++) {
    pinMode(devicePins[i], OUTPUT);
    digitalWrite(devicePins[i], LOW);
  }

  pinMode(LEGACY_LED_PIN, OUTPUT);
  digitalWrite(LEGACY_LED_PIN, LOW);

  delay(300);
  sendReady();
}

void loop() {
  while (Serial.available() > 0) {
    char c = static_cast<char>(Serial.read());

    if (c == '\n' || c == '\r') {
      if (rx.length() > 0) {
        handleCommand(rx);
        rx = "";
      }
    } else if (rx.length() < 96) {
      rx += c;
    } else {
      rx = "";
      sendError("COMMAND_TOO_LONG");
    }
  }
}
