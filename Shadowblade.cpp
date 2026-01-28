#include "Shadowblade.h"
#include <iostream>
#include <ctime>
#include "ConsoleManager.h"

using namespace std;

Shadowblade::Shadowblade()
{
    name = "Shadowblade";

    maxHealth = 25;
    health = 25;
    damage = 10;

    evasionChance = 10;   // уклонение
    criticalChance = 5;  // от Rogue

    srand(static_cast<unsigned>(time(0)));
}

void Shadowblade::TakeDamage(int damage)
{
    int roll = 1 + rand() % 100;

    if (roll <= evasionChance)
    {
        printSlowly("Shadowblade evaded the attack!\n", false);
        return;
    }

    // используем защитную механику Sentinel
    Sentinel::TakeDamage(damage);
}

int Shadowblade::CalculateDamage()
{
    int roll = 1 + rand() % 100;

    if (roll <= criticalChance)
    {
        printSlowly("Critical shadow strike!\n", false);
        return Sentinel::CalculateDamage() * 2;
    }

    return Sentinel::CalculateDamage();
}

void Shadowblade::UpgradePassive()
{
    evasionChance += 5;
    criticalChance += 3;
    defenseBonus += 2; // аккуратный бонус от Sentinel
}

void Shadowblade::GetInfo()
{
    Sentinel::GetInfo();
    cout << "Evasion chance (%): " << evasionChance << endl;
    cout << "Critical chance (%): " << criticalChance << endl;
}

void Shadowblade::Create()
{
    cout << "You have chosen Shadowblade\n";
    cout << "Enter character name: ";
    cin >> name;
    cout << endl;
    GetInfo();
    cout << endl;
}