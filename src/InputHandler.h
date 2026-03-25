#pragma once
#include <Arduino.h>

// ─── エンコーダ ──────────────────────────────────────
void    encoderInit();
int16_t encoderGetAndReset();  // 取得と同時にリセット

// ─── ボタン ──────────────────────────────────────────
void buttonsInit();
void buttonsUpdate();   // loop() 毎に呼ぶ

bool btn1Pressed();      // 押して離した瞬間
bool btn2Pressed();      // 押して離した瞬間
bool btn2LongPressed();  // 長押し検出
