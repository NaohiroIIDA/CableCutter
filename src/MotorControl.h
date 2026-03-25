#pragma once
#include <Arduino.h>

void motorsInit();
void motorsUpdate();         // loop() 毎に必ず呼ぶ
void motorsEnable(bool en);  // A4988 ENABLE (LOW=有効)

// ─── 送りモータ ───────────────────────────────────────
void feedMove(float mm);     // 相対移動
bool feedIsDone();
void feedStop();

// ─── 刃物モータ ───────────────────────────────────────
void bladeStartHoming();          // ホーミング開始
bool bladeCheckHoming();          // 完了したら true (loop()毎に呼ぶ)

void bladeMoveToDepth(float mm);  // ホームから絶対位置へ下降
void bladeMoveHome();              // ホーム位置へ復帰
bool bladeIsDone();
void bladeStop();
