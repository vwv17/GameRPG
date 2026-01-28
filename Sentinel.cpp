#include "Sentinel.h"
#include <iostream>

using namespace std;

Sentinel::Sentinel()
{
    name = "Sentinel";
    maxHealth = 40;
    health = 40;
    damage = 8;
    defenseBonus = 10; // процент снижения урона
}

Sentinel::Sentinel(std::string name, int health, float damage)
{
    cout << "Sentinel created\n";
    this->name = name;
    this->health = health;
    this->maxHealth = health;
    this->damage = damage;
}

Sentinel::~Sentinel()
{
    cout << name << " has fallen\n";
}

void Sentinel::TakeDamage(int damage)
{
    int reducedDamage = damage - (damage * defenseBonus / 100);
    if (reducedDamage < 0)
        reducedDamage = 0;

    Npc::TakeDamage(reducedDamage);
}

int Sentinel::CalculateDamage()
{
    return static_cast<int>(damage);
}

void Sentinel::GetInfo()
{
    Npc::GetInfo();
    cout << "Defense bonus (%): " << defenseBonus << endl;
}

void Sentinel::Create()
{
    cout << "You have chosen Sentinel\n";
    cout << "Enter character name: ";
    cin >> name;
    cout << endl;
    GetInfo();
    cout << endl;
}

void Sentinel::UpgradePassive()
{
    defenseBonus += 5;
}