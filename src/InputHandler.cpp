#include "InputHandler.h"
#include "Config.h"

// ─── エンコーダ (割り込み) ────────────────────────────
static volatile int16_t _encCount = 0;

// CHANGE割り込み: Aの変化時にBで方向判定 (クリック毎に1カウント)
static void encISR() {
  if (digitalRead(ENC_A_PIN) == digitalRead(ENC_B_PIN)) {
    _encCount++;
  } else {
    _encCount--;
  }
}

void encoderInit() {
  pinMode(ENC_A_PIN, INPUT_PULLUP);
  pinMode(ENC_B_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_A_PIN), encISR, CHANGE);
}

int16_t encoderGetAndReset() {
  noInterrupts();
  int16_t val = _encCount;
  _encCount = 0;
  interrupts();
  return val;
}

// ─── ボタン ──────────────────────────────────────────
struct ButtonState {
  uint8_t  pin;
  bool     lastRaw;
  bool     pressed;
  bool     longPressed;
  uint32_t downTime;
  bool     longFired;
};

static ButtonState _btn1, _btn2;

static void btnInit(ButtonState& b, uint8_t pin) {
  b.pin         = pin;
  b.lastRaw     = HIGH;
  b.pressed     = false;
  b.longPressed = false;
  b.downTime    = 0;
  b.longFired   = false;
  pinMode(pin, INPUT_PULLUP);
}

static void btnUpdate(ButtonState& b) {
  b.pressed     = false;
  b.longPressed = false;

  bool raw = digitalRead(b.pin);
  uint32_t now = millis();

  if (b.lastRaw == HIGH && raw == LOW) {
    b.downTime  = now;
    b.longFired = false;
  } else if (b.lastRaw == LOW && raw == HIGH) {
    if (!b.longFired && (now - b.downTime) >= DEBOUNCE_MS) {
      b.pressed = true;
    }
  } else if (raw == LOW && !b.longFired) {
    if (now - b.downTime >= LONG_PRESS_MS) {
      b.longPressed = true;
      b.longFired   = true;
    }
  }

  b.lastRaw = raw;
}

void buttonsInit() {
  btnInit(_btn1, BTN1_PIN);
  btnInit(_btn2, BTN2_PIN);
}

void buttonsUpdate() {
  btnUpdate(_btn1);
  btnUpdate(_btn2);
}

bool btn1Pressed()     { return _btn1.pressed; }
bool btn2Pressed()     { return _btn2.pressed; }
bool btn2LongPressed() { return _btn2.longPressed; }
