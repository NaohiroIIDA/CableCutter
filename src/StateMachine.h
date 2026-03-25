#pragma once
#include <Arduino.h>

enum class State : uint8_t {
  // ─ 設定 ────────────────────────────────────────────
  SET_STRIP_DEPTH = 0,  // 剥き高さ
  SET_LENGTH,           // ケーブル長
  SET_STRIP_AMOUNT,     // 両端剥き量
  SET_COUNT,            // 本数

  // ─ 準備 ────────────────────────────────────────────
  HOMING,

  // ─ サイクル ─────────────────────────────────────────
  CYC_CUT_DOWN,       // 1a. 切断: 刃物下げ
  CYC_CUT_UP,         // 1b. 切断: 刃物上げ
  CYC_FEED_FRONT,     // 2.  前端剥き量送り
  CYC_STRIP_F_DOWN,   // 3a. 前端: 刃物下げ
  CYC_STRIP_F_UP,     // 3b. 前端: 刃物上げ
  CYC_FEED_LEN,       // 4.  ケーブル長送り
  CYC_STRIP_R_DOWN,   // 5a. 後端: 刃物下げ
  CYC_STRIP_R_UP,     // 5b. 後端: 刃物上げ
  CYC_FEED_NEXT,      // 6.  次切断位置送り

  // ─ その他 ────────────────────────────────────────
  PAUSED,
  DONE,
  ERR
};

class StateMachine {
public:
  StateMachine();
  void begin();
  void update();

private:
  State   _state;
  State   _pausedState;   // 一時停止前の状態
  bool    _dirty;         // 表示更新フラグ (表示専用)

  // ─ 設定値 ─────────────────────────────────────────
  float   _stripDepth;    // mm: 剥き高さ (刃物降下量)
  float   _length;        // mm: ケーブル長
  float   _stripAmount;   // mm: 両端剥き量
  int     _count;         // 本: 本数

  // ─ 動作管理 ───────────────────────────────────────
  int     _remaining;     // 残本数

  // setState: 状態遷移 + モータ指令発行 + 表示フラグ設定
  void setState(State s);

  void handleSettings(int16_t enc);
  void handleCycle();
  void updateDisplay();

  void applyEncoder(int16_t delta);
  void formatCurrentValue(char* buf) const;
  const char* settingLabel() const;
  uint8_t cycleStep() const;
};
