#pragma once

#include <string>

void Pause(bool needText);
void PrintSlowly(const std::string& text, bool needPause = false);
void PrintSlowly(const std::string& text, double charsPerSecond, bool needPause = false);
void PrintSlowly(const std::string& text, double charsPerSecond, bool needPause, int color);

void ShowName(const std::string& name);
void ClearScreen();
void ChangeDefaultSpeed(double speed);
