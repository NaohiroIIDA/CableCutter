#pragma once
#include <Arduino.h>

void displayInit();
void displaySetting(const char* label, const char* value);
void displayRunning(int remaining, int total, uint8_t step);
void displayPaused();
void displayHoming();
void displayDone(int total);
void displayError(const char* msg);
