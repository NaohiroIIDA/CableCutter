#include "Display.h"
#include "Config.h"
#include <ST7032.h>

static ST7032 lcd;

static void printFixed8(const char* s) {
  int len = (int)strlen(s);
  if (len > 8) len = 8;
  for (int i = 0; i < len; i++) lcd.write(s[i]);
  for (int i = len; i < 8; i++) lcd.write(' ');
}

void displayInit() {
  lcd.begin(8, 2);
  lcd.setContrast(LCD_CONTRAST);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("CABLE   ");
  lcd.setCursor(0, 1);
  lcd.print("CUTTER  ");
  delay(1200);
  lcd.clear();
}

void displaySetting(const char* label, const char* value) {
  lcd.setCursor(0, 0);
  printFixed8(label);
  lcd.setCursor(0, 1);
  printFixed8(value);
}

static const char* stepName(uint8_t step) {
  switch (step) {
    case 1: return "CUT     ";
    case 2: return "FD.FRT  ";
    case 3: return "ST.FRT  ";
    case 4: return "FD.LEN  ";
    case 5: return "ST.RER  ";
    case 6: return "FD.RER  ";
    default: return "        ";
  }
}

void displayRunning(int remaining, int total, uint8_t step) {
  char buf[9];
  snprintf(buf, 9, "%03d/%03d ", remaining, total);
  lcd.setCursor(0, 0);
  lcd.print(buf);
  lcd.setCursor(0, 1);
  lcd.print(stepName(step));
}

void displayPaused() {
  lcd.setCursor(0, 0);
  lcd.print("PAUSED  ");
  lcd.setCursor(0, 1);
  lcd.print("[2]CONT ");
}

void displayHoming() {
  lcd.setCursor(0, 0);
  lcd.print("HOMING  ");
  lcd.setCursor(0, 1);
  lcd.print("  ...   ");
}

void displayDone(int total) {
  char buf[9];
  lcd.setCursor(0, 0);
  lcd.print("DONE!   ");
  lcd.setCursor(0, 1);
  snprintf(buf, 9, "N=%03d   ", total);
  lcd.print(buf);
}

void displayError(const char* msg) {
  lcd.setCursor(0, 0);
  lcd.print("ERROR!  ");
  lcd.setCursor(0, 1);
  printFixed8(msg);
}
