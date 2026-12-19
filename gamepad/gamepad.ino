#include <Arduino.h>
#include <BleGamepad.h>

// ============================================================
// PIN AYARLARI (Her butonun diger bacagini GND'ye bagla)
// ============================================================

// Sagdaki aksiyon tuslari
const int PIN_X     = 4;  // X (Carpi)    -> BUTTON_1
const int PIN_O     = 5;  // O (Yuvarlak) -> BUTTON_2
const int PIN_UCGEN = 6;  // Ucgen        -> BUTTON_3
const int PIN_KARE  = 7;  // Kare         -> BUTTON_4

// Soldaki D-Pad (Yon tuslari)
const int PIN_DOWN  = 8;  // Sol alt  (Asagi)
const int PIN_RIGHT = 9;  // Sol sag  (Sag)
const int PIN_UP    = 10; // Sol ust  (Yukari)
const int PIN_LEFT  = 11; // Sol sol  (Sol)

// ============================================================

BleGamepad bleGamepad("ESP32-S3 Gamepad", "DIY", 100);

const int BTN_PINS[4]    = {PIN_X, PIN_O, PIN_UCGEN, PIN_KARE};
const uint8_t BTN_IDS[4] = {BUTTON_1, BUTTON_2, BUTTON_3, BUTTON_4};
bool lastBtn[4]          = {false, false, false, false};

const int DPAD_PINS[4]   = {PIN_UP, PIN_DOWN, PIN_LEFT, PIN_RIGHT};
signed char lastHat      = HAT_CENTERED;

signed char getHatDirection(bool up, bool down, bool left, bool right) {
  if (up && down)     { up = false; down = false; }
  if (left && right)  { left = false; right = false; }

  if (up && right)    return HAT_UP_RIGHT;
  if (up && left)     return HAT_UP_LEFT;
  if (down && right)  return HAT_DOWN_RIGHT;
  if (down && left)   return HAT_DOWN_LEFT;
  if (up)             return HAT_UP;
  if (right)          return HAT_RIGHT;
  if (down)           return HAT_DOWN;
  if (left)           return HAT_LEFT;
  return HAT_CENTERED;
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {
    pinMode(BTN_PINS[i], INPUT_PULLUP);
    pinMode(DPAD_PINS[i], INPUT_PULLUP);
  }

  BleGamepadConfiguration bleGamepadConfig;
  bleGamepadConfig.setAutoReport(false);
  bleGamepadConfig.setControllerType(CONTROLLER_TYPE_GAMEPAD);
  bleGamepadConfig.setButtonCount(4);
  bleGamepadConfig.setHatSwitchCount(1);
  bleGamepadConfig.setWhichAxes(false, false, false, false, false, false, false, false);

  bleGamepad.begin(&bleGamepadConfig);
  Serial.println("ESP32-S3 BLE Gamepad hazir!");
}

void loop() {
  if (!bleGamepad.isConnected()) {
    for (int i = 0; i < 4; i++) {
      lastBtn[i] = false;
    }
    lastHat = HAT_CENTERED;
    delay(50);
    return;
  }

  bool changed = false;

  // X, O, Ucgen, Kare oku
  for (int i = 0; i < 4; i++) {
    bool pressed = (digitalRead(BTN_PINS[i]) == LOW);
    if (pressed != lastBtn[i]) {
      if (pressed) {
        bleGamepad.press(BTN_IDS[i]);
      } else {
        bleGamepad.release(BTN_IDS[i]);
      }
      lastBtn[i] = pressed;
      changed = true;
    }
  }

  // D-Pad oku
  bool up    = (digitalRead(PIN_UP) == LOW);
  bool down  = (digitalRead(PIN_DOWN) == LOW);
  bool left  = (digitalRead(PIN_LEFT) == LOW);
  bool right = (digitalRead(PIN_RIGHT) == LOW);

  signed char currentHat = getHatDirection(up, down, left, right);
  if (currentHat != lastHat) {
    bleGamepad.setHat1(currentHat);
    lastHat = currentHat;
    changed = true;
  }

  if (changed) {
    bleGamepad.sendReport();
  }

  delay(10);
}
