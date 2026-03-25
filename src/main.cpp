/*
 * CableCutter - 自動ケーブル切断・剥き機
 *
 * ハードウェア構成:
 *   - Arduino Uno互換ボード
 *   - ステッピングモータ × 2 (A4988ドライバ)
 *       A: ケーブル送り  STEP=D4, DIR=D5, EN=D6
 *       B: 刃物上下      STEP=D7, DIR=D8, EN=D9
 *   - リミットスイッチ   D10  (刃物ホーム/上端検出, INPUT_PULLUP)
 *   - ボタン1 (決定)     D11  (INPUT_PULLUP)
 *   - ボタン2 (開始/停止)D12  (INPUT_PULLUP)
 *   - エンコーダ         A=D2(INT0), B=D3(INT1)
 *   - LCD ST7032i (I2C)  SDA=A4, SCL=A5  アドレス 0x3E
 *
 * 必要ライブラリ:
 *   - AccelStepper  (paulstoffregen/AccelStepper)
 *   - ST7032        (tomozh/ST7032)
 *   - Wire          (built-in)
 *
 * 操作方法:
 *   エンコーダで値変更 → Button1で次の設定へ (循環)
 *   設定項目: 剥き高さ → 長さ → 剥き量 → 本数 → (先頭へ)
 *   Button2 で動作開始 / 動作中はButton2で一時停止・再開
 */

#include <Arduino.h>
#include "StateMachine.h"

static StateMachine sm;

void setup() {
  sm.begin();
}

void loop() {
  sm.update();
}
