#include "Rogue.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "ConsoleManager.h"

using namespace std;

Rogue::Rogue()
{
    name = "Разбойник";
    maxHealth = 20;
    health = 20;
    damage = 15;
    criticalChance = 10; // 1 - 100 (%)
    srand(static_cast<unsigned>(time(0)));
}

Rogue::Rogue(string name, int health, float damage)
{
    cout << "Создание персонажа Разбойник" << endl;
    this->name = name;
    this->health = health;
    this->damage = damage;
}

void Rogue::TakeDamage(int damage)
{
    Npc::TakeDamage(damage);
}

int Rogue::CalculateDamage()
{
    int randomValue = 1 + rand() % 100;

    if (randomValue <= criticalChance)
    {
        printSlowly("Критический удар!\n", false);
        return damage * 2;
    }

    return damage;
}

void Rogue::UpgradePassive()
{
    criticalChance += 5;
}

void Rogue::GetInfo()
{
    Npc::GetInfo();
    cout << "Шанс критического удара (%) - " << criticalChance << endl;
}

void Rogue::Create()
{
    cout << "Вы выбрали класс Разбойник" << endl;
    cout << "Введите имя персонажа:\t";
    cin >> name;
    cout << endl;
    GetInfo();
    cout << endl;
}

Rogue Rogue::operator + (const Rogue& rogue) const
{
    return Rogue(
        this->name,
        this->health + rogue.health,
        this->damage + rogue.damage
    );
}

Rogue::~Rogue()
{
    cout << name << " погиб как настоящий разбойник" << endl;
}