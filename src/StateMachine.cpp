#include "StateMachine.h"
#include "Config.h"
#include "InputHandler.h"
#include "Display.h"
#include "MotorControl.h"

static float clampf(float v, float lo, float hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}
static int clampi(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

// ─── コンストラクタ ──────────────────────────────────
StateMachine::StateMachine()
  : _state(State::HOMING), _pausedState(State::HOMING), _dirty(true),
    _stripDepth(DEF_STRIP_DEPTH), _length(DEF_LENGTH),
    _stripAmount(DEF_STRIP_AMOUNT), _count(DEF_COUNT),
    _remaining(0) {}

void StateMachine::begin() {
  motorsInit();
  encoderInit();
  buttonsInit();
  displayInit();
  motorsEnable(true);
  setState(State::HOMING);  // ホーミング開始 + 表示更新
}

// ─── setState: 遷移 + モータ指令 + 表示フラグ ────────
//
// 設計方針: モータ指令はここで一度だけ発行する。
// _dirty はディスプレイ更新専用。
// これにより handleCycle() での _dirty ガードは不要になる。
void StateMachine::setState(State s) {
  _state = s;
  _dirty = true;

  // 状態エントリ時のモータ指令
  switch (s) {
    case State::HOMING:
      bladeStartHoming();
      break;
    case State::CYC_CUT_DOWN:
      bladeMoveToDepth(CUT_DEPTH_MM);
      break;
    case State::CYC_CUT_UP:
    case State::CYC_STRIP_F_UP:
    case State::CYC_STRIP_R_UP:
      bladeMoveHome();
      break;
    case State::CYC_FEED_FRONT:
    case State::CYC_FEED_NEXT:
      feedMove(_stripAmount);
      break;
    case State::CYC_STRIP_F_DOWN:
    case State::CYC_STRIP_R_DOWN:
      bladeMoveToDepth(_stripDepth);
      break;
    case State::CYC_FEED_LEN:
      feedMove(_length);
      break;
    default:
      break;
  }
}

// ─── メインループ ────────────────────────────────────
void StateMachine::update() {
  buttonsUpdate();
  int16_t enc = encoderGetAndReset();
  motorsUpdate();

  // 設定状態
  if (_state >= State::SET_STRIP_DEPTH && _state <= State::SET_COUNT) {
    handleSettings(enc);
    return;
  }

  // ホーミング
  if (_state == State::HOMING) {
    if (_dirty) { displayHoming(); _dirty = false; }
    if (bladeCheckHoming()) {
      setState(State::SET_STRIP_DEPTH);
    }
    return;
  }

  // サイクル・一時停止・完了・エラー
  handleCycle();
}

// ─── 設定ハンドラ ────────────────────────────────────
void StateMachine::handleSettings(int16_t enc) {
  if (enc != 0) {
    applyEncoder(enc);
    _dirty = true;
  }

  if (_dirty) {
    char valBuf[9];
    formatCurrentValue(valBuf);
    displaySetting(settingLabel(), valBuf);
    _dirty = false;
  }

  // Button1: 次の設定へ (循環)
  if (btn1Pressed()) {
    switch (_state) {
      case State::SET_STRIP_DEPTH:  setState(State::SET_LENGTH);       break;
      case State::SET_LENGTH:       setState(State::SET_STRIP_AMOUNT); break;
      case State::SET_STRIP_AMOUNT: setState(State::SET_COUNT);        break;
      case State::SET_COUNT:        setState(State::SET_STRIP_DEPTH);  break;
      default: break;
    }
    return;
  }

  // Button2: サイクル開始 (ホーミング → 動作へ)
  if (btn2Pressed() || btn2LongPressed()) {
    _remaining = _count;
    setState(State::HOMING);
  }
}

// ─── サイクルハンドラ ────────────────────────────────
void StateMachine::handleCycle() {
  // 表示更新 (状態遷移直後のみ)
  if (_dirty) {
    updateDisplay();
    _dirty = false;
  }

  // Button2: 一時停止 (PAUSED/DONE/ERR 以外)
  if (_state != State::PAUSED && _state != State::DONE && _state != State::ERR) {
    if (btn2Pressed()) {
      _pausedState = _state;
      feedStop();
      bladeStop();
      setState(State::PAUSED);
      return;
    }
  }

  switch (_state) {

    case State::PAUSED:
      // Button2 で再開: 中断したステップをモータ指令ごと再実行
      if (btn2Pressed()) {
        setState(_pausedState);  // setState 内でモータ指令が再発行される
      }
      break;

    case State::CYC_CUT_DOWN:
      if (bladeIsDone()) setState(State::CYC_CUT_UP);
      break;

    case State::CYC_CUT_UP:
      if (bladeIsDone()) setState(State::CYC_FEED_FRONT);
      break;

    case State::CYC_FEED_FRONT:
      if (feedIsDone()) setState(State::CYC_STRIP_F_DOWN);
      break;

    case State::CYC_STRIP_F_DOWN:
      if (bladeIsDone()) setState(State::CYC_STRIP_F_UP);
      break;

    case State::CYC_STRIP_F_UP:
      if (bladeIsDone()) setState(State::CYC_FEED_LEN);
      break;

    case State::CYC_FEED_LEN:
      if (feedIsDone()) setState(State::CYC_STRIP_R_DOWN);
      break;

    case State::CYC_STRIP_R_DOWN:
      if (bladeIsDone()) setState(State::CYC_STRIP_R_UP);
      break;

    case State::CYC_STRIP_R_UP:
      if (bladeIsDone()) setState(State::CYC_FEED_NEXT);
      break;

    case State::CYC_FEED_NEXT:
      if (feedIsDone()) {
        _remaining--;
        if (_remaining <= 0) {
          setState(State::DONE);
        } else {
          setState(State::CYC_CUT_DOWN);  // 次のサイクルへ
        }
      }
      break;

    case State::DONE:
      if (btn1Pressed() || btn2Pressed()) {
        setState(State::SET_STRIP_DEPTH);
      }
      break;

    case State::ERR:
      // ハードウェアリセット待ち
      break;

    default: break;
  }
}

// ─── 表示更新 ────────────────────────────────────────
void StateMachine::updateDisplay() {
  switch (_state) {
    case State::PAUSED:  displayPaused();                               break;
    case State::DONE:    displayDone(_count);                           break;
    case State::ERR:     displayError("ERR     ");                      break;
    default:             displayRunning(_remaining, _count, cycleStep()); break;
  }
}

// ─── エンコーダ適用 ──────────────────────────────────
void StateMachine::applyEncoder(int16_t delta) {
  switch (_state) {
    case State::SET_STRIP_DEPTH:
      _stripDepth = clampf(_stripDepth + delta * STEP_STRIP_DEPTH,
                           MIN_STRIP_DEPTH, MAX_STRIP_DEPTH);
      break;
    case State::SET_LENGTH:
      _length = clampf(_length + delta * STEP_LENGTH, MIN_LENGTH, MAX_LENGTH);
      break;
    case State::SET_STRIP_AMOUNT:
      _stripAmount = clampf(_stripAmount + delta * STEP_STRIP_AMOUNT,
                            MIN_STRIP_AMOUNT, MAX_STRIP_AMOUNT);
      break;
    case State::SET_COUNT:
      _count = clampi(_count + (int)delta, MIN_COUNT, MAX_COUNT);
      break;
    default: break;
  }
}

// ─── 設定値フォーマット (LCD 下段 8文字) ─────────────
void StateMachine::formatCurrentValue(char* buf) const {
  switch (_state) {
    case State::SET_STRIP_DEPTH:
    case State::SET_STRIP_AMOUNT: {
      float v = (_state == State::SET_STRIP_DEPTH) ? _stripDepth : _stripAmount;
      snprintf(buf, 9, "%4.1fmm  ", (double)v);
      break;
    }
    case State::SET_LENGTH:
      snprintf(buf, 9, "%4.0fmm  ", (double)_length);
      break;
    case State::SET_COUNT:
      snprintf(buf, 9, "   %03d  ", _count);
      break;
    default:
      snprintf(buf, 9, "        ");
      break;
  }
}

// ─── 設定ラベル (LCD 上段 8文字) ─────────────────────
const char* StateMachine::settingLabel() const {
  switch (_state) {
    case State::SET_STRIP_DEPTH:   return "STRIP H ";
    case State::SET_LENGTH:        return "LENGTH  ";
    case State::SET_STRIP_AMOUNT:  return "STRIP A ";
    case State::SET_COUNT:         return "COUNT   ";
    default:                       return "        ";
  }
}

// ─── 表示用ステップ番号 (1-6) ────────────────────────
uint8_t StateMachine::cycleStep() const {
  switch (_state) {
    case State::CYC_CUT_DOWN:
    case State::CYC_CUT_UP:       return 1;
    case State::CYC_FEED_FRONT:   return 2;
    case State::CYC_STRIP_F_DOWN:
    case State::CYC_STRIP_F_UP:   return 3;
    case State::CYC_FEED_LEN:     return 4;
    case State::CYC_STRIP_R_DOWN:
    case State::CYC_STRIP_R_UP:   return 5;
    case State::CYC_FEED_NEXT:    return 6;
    default:                      return 0;
  }
}
