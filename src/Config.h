#pragma once
#include <Arduino.h>

// ─── ピン配置 ────────────────────────────────────────
static constexpr uint8_t ENC_A_PIN       = 2;   // INT0
static constexpr uint8_t ENC_B_PIN       = 3;   // INT1
static constexpr uint8_t FEED_STEP_PIN   = 4;
static constexpr uint8_t FEED_DIR_PIN    = 5;
static constexpr uint8_t FEED_EN_PIN     = 6;
static constexpr uint8_t BLADE_STEP_PIN  = 7;
static constexpr uint8_t BLADE_DIR_PIN   = 8;
static constexpr uint8_t BLADE_EN_PIN    = 9;
static constexpr uint8_t LIMIT_SW_PIN    = 10;
static constexpr uint8_t BTN1_PIN        = 11;  // 決定
static constexpr uint8_t BTN2_PIN        = 12;  // 開始/停止

// ─── I2C LCD ─────────────────────────────────────────
static constexpr uint8_t LCD_I2C_ADDR   = 0x3E;
static constexpr uint8_t LCD_CONTRAST   = 35;   // 0-63

// ─── モータパラメータ (調整用) ────────────────────────
static constexpr float FEED_STEPS_PER_MM  = 40.0f;  // ★要調整
static constexpr float BLADE_STEPS_PER_MM = 40.0f;  // ★要調整
static constexpr float FEED_MAX_SPEED     = 2000.0f;
static constexpr float FEED_ACCEL         = 1000.0f;
static constexpr float BLADE_MAX_SPEED    = 1000.0f;
static constexpr float BLADE_ACCEL        = 500.0f;
static constexpr float HOMING_SPEED       = 300.0f;
static constexpr float CUT_DEPTH_MM       = 20.0f;  // 切断時の刃物移動量 ★要調整

// ─── 設定デフォルト値 ─────────────────────────────────
static constexpr float DEF_STRIP_DEPTH   = 5.0f;
static constexpr float DEF_LENGTH        = 100.0f;
static constexpr float DEF_STRIP_AMOUNT  = 10.0f;
static constexpr int   DEF_COUNT         = 10;

// ─── 設定範囲・増分 ───────────────────────────────────
static constexpr float MIN_STRIP_DEPTH   = 0.5f;
static constexpr float MAX_STRIP_DEPTH   = 15.0f;
static constexpr float STEP_STRIP_DEPTH  = 0.5f;

static constexpr float MIN_LENGTH        = 10.0f;
static constexpr float MAX_LENGTH        = 9999.0f;
static constexpr float STEP_LENGTH       = 1.0f;

static constexpr float MIN_STRIP_AMOUNT  = 1.0f;
static constexpr float MAX_STRIP_AMOUNT  = 50.0f;
static constexpr float STEP_STRIP_AMOUNT = 0.5f;

static constexpr int   MIN_COUNT         = 1;
static constexpr int   MAX_COUNT         = 999;

// ─── ボタン ──────────────────────────────────────────
static constexpr uint16_t DEBOUNCE_MS   = 20;
static constexpr uint16_t LONG_PRESS_MS = 800;
