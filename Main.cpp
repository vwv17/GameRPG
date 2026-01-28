#include <iostream>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <string>
#include <ctime>
#include <memory>

#include <windows.h>

#include "Sentinel.h"
#include "Rogue.h"
#include "Shadowblade.h"
#include "NpcClass.h"
#include "PlayerClass.h"
#include "Enemy.h"
#include "ConsoleManager.h"

using namespace std;

enum ColorConsole {
    Black = 0,
    DarkBlue = 1,
    Green = 2,
    Blue = 3,
    Red = 4,
    Purple = 5,
    Yellow = 6,
    White = 7,
    Gray = 8
};

enum class CharacterType
{
    SENTINEL,
    ROGUE,
    SHADOWBLADE
};

unsigned short TestChoise(unsigned short maxChoise, string text)
{
    unsigned short choise;
    cin >> choise;
    while (choise < 1 || choise > maxChoise)
    {
        cout << text << endl;
        cin >> choise;
    }
    return choise;
}

unsigned short TestChoise(unsigned short maxChoise)
{
    unsigned short choise;
    cin >> choise;
    while (choise < 1 || choise > maxChoise)
    {
        cout << "Такого выбора не существует!" << endl;
        cin >> choise;
    }
    return choise;
}

unique_ptr<Npc> CreateCharacter(CharacterType type)
{
    switch (type)
    {
    case CharacterType::SENTINEL:
        return make_unique<Sentinel>();
    case CharacterType::ROGUE:
        return make_unique<Rogue>();
    case CharacterType::SHADOWBLADE:
        return make_unique<Shadowblade>();
    default:
        throw invalid_argument("Unknown character type");
    }
}

int GetRandom(int min, int max)
{
    return min + rand() % (max - min + 1);
}

int AttackEnemy(Player* player, Enemy* enemy)
{
    int damage = player->GetCharacter()->CalculateDamage();

    enemy->TakeDamage(damage);
    PrintSlowly("Вы нанесли ", false);
    PrintSlowly(to_string(damage), 4, false, Yellow);
    PrintSlowly(" урона.\n", false);

    enemy->GetInfo();
    Pause(false);

    return damage;
}

int EnemyAttack(Player* player, Enemy* enemy)
{
    int damage = enemy->GetDamage();

    PrintSlowly("Враг атакует! Оставшееся здоровье: ", false);
    player->GetCharacter()->TakeDamage(damage);
    PrintSlowly(to_string(player->GetCharacter()->GetHealth()), 2, false, Red);

    Pause(false);
    return damage;
}

void Fight(bool attackFirst, Player* player, Enemy* enemy)
{
    if (attackFirst)
    {
        PrintSlowly("\nВы атакуете первым.\n", false);
    }
    else
    {
        PrintSlowly(enemy->GetName() + " атакует первым.\n", true);
    }

    while (enemy->GetHealth() > 0 && player->GetCharacter()->GetHealth() > 0)
    {
        if (attackFirst)
        {
            AttackEnemy(player, enemy);
            if (enemy->GetHealth() > 0)
                EnemyAttack(player, enemy);
        }
        else
        {
            EnemyAttack(player, enemy);
            if (player->GetCharacter()->GetHealth() > 0)
                AttackEnemy(player, enemy);
        }
    }

    if (enemy->GetHealth() <= 0)
    {
        PrintSlowly("Вы одолели врага!\n\n", false);
    }
    else
    {
        ClearScreen();
        PrintSlowly("ВЫ ПОГИБЛИ!", 3, false, Red);
        exit(0);
    }
}

int main()
{
    setlocale(LC_ALL, "Rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand(static_cast<unsigned>(time(nullptr)));

    Player* player = new Player();

    ShowName("Настройка");
    PrintSlowly("Выберите скорость текста:\n\t1 - Медленная\n\t2 - Оптимальная\n\t3 - Быстрая\n\t4 - Моментальная\n", false);

    switch (TestChoise(4))
    {
    case 1: ChangeDefaultSpeed(30); break;
    case 2: ChangeDefaultSpeed(60); break;
    case 3: ChangeDefaultSpeed(90); break;
    case 4: ChangeDefaultSpeed(0); break;
    }

    ClearScreen();

    PrintSlow