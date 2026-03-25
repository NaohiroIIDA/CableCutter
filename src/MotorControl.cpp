#include "MotorControl.h"
#include "Config.h"
#include <AccelStepper.h>

static AccelStepper _feed (AccelStepper::DRIVER, FEED_STEP_PIN,  FEED_DIR_PIN);
static AccelStepper _blade(AccelStepper::DRIVER, BLADE_STEP_PIN, BLADE_DIR_PIN);

static bool _homingMode = false;

void motorsInit() {
  pinMode(FEED_EN_PIN,  OUTPUT);
  pinMode(BLADE_EN_PIN, OUTPUT);
  motorsEnable(false);

  _feed.setMaxSpeed(FEED_MAX_SPEED);
  _feed.setAcceleration(FEED_ACCEL);

  _blade.setMaxSpeed(BLADE_MAX_SPEED);
  _blade.setAcceleration(BLADE_ACCEL);

  pinMode(LIMIT_SW_PIN, INPUT_PULLUP);
}

void motorsUpdate() {
  _feed.run();
  if (_homingMode) {
    _blade.runSpeed();
  } else {
    _blade.run();
  }
}

void motorsEnable(bool en) {
  // A4988: ENABLE は LOW でアクティブ
  uint8_t level = en ? LOW : HIGH;
  digitalWrite(FEED_EN_PIN,  level);
  digitalWrite(BLADE_EN_PIN, level);
}

// ─── 送りモータ ───────────────────────────────────────
void feedMove(float mm) {
  long steps = (long)(mm * FEED_STEPS_PER_MM);
  _feed.move(steps);
}

bool feedIsDone() {
  return _feed.distanceToGo() == 0;
}

void feedStop() {
  _feed.stop();
}

// ─── 刃物モータ ───────────────────────────────────────
void bladeStartHoming() {
  _homingMode = true;
  _blade.setSpeed(-HOMING_SPEED);  // 上方向 (負方向) へ定速
}

bool bladeCheckHoming() {
  if (digitalRead(LIMIT_SW_PIN) == LOW) {
    _blade.setSpeed(0.0f);
    _blade.runSpeed();              // 即時停止
    _blade.setCurrentPosition(0);
    _homingMode = false;
    return true;
  }
  return false;
}

void bladeMoveToDepth(float mm) {
  long steps = (long)(mm * BLADE_STEPS_PER_MM);
  _blade.moveTo(steps);   // 絶対位置 (0=ホーム、正=下)
}

void bladeMoveHome() {
  _blade.moveTo(0);
}

bool bladeIsDone() {
  return _blade.distanceToGo() == 0;
}

void bladeStop() {
  _blade.stop();
}
