#include "ConsoleManager.h"

#include <iostream>
#include <chrono>
#include <thread>
#include <windows.h>

HANDLE hConsole;
double defaultCharsPerSecond = 30.0;

void Pause(bool needText)
{
    if (needText)
        std::cout << "Press Enter to continue...";
    std::cin.get();
    std::cout << std::endl;
}

void PrintSlowly(const std::string& text, bool needPause)
{
    if (defaultCharsPerSecond <= 0)
    {
        std::cout << text;
        if (needPause) Pause(false);
        return;
    }

    auto delay = std::chrono::duration<double>(1.0 / defaultCharsPerSecond);

    for (char c : text)
    {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(delay);
    }

    if (needPause)
        Pause(false);
}

void PrintSlowly(const std::string& text, double charsPerSecond, bool needPause)
{
    if (charsPerSecond <= 0)
    {
        std::cout << text;
        if (needPause) Pause(false);
        return;
    }

    auto delay = std::chrono::duration<double>(1.0 / charsPerSecond);

    for (char c : text)
    {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(delay);
    }

    if (needPause)
        Pause(false);
}

void PrintSlowly(const std::string& text, double charsPerSecond, bool needPause, int color)
{
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);

    if (charsPerSecond <= 0)
    {
        std::cout << text;
        SetConsoleTextAttribute(hConsole, 7);
        if (needPause) Pause(false);
        return;
    }

    auto delay = std::chrono::duration<double>(1.0 / charsPerSecond);

    for (char c : text)
    {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(delay);
    }

    SetConsoleTextAttribute(hConsole, 7);

    if (needPause)
        Pause(false);
}

void ShowName(const std::string& name)
{
    std::cout << "[" << name << "]" << std::endl;
}

void ClearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ChangeDefaultSpeed(double speed)
{
    defaultCharsPerSecond = speed;
}