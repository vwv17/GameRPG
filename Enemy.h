#pragma once
#include "NpcClass.h"
#include <string>

class Enemy : public Npc
{
public:
    Enemy(const std::string& name);
    Enemy(const std::string& name, int health);
    Enemy(const std::string& name, int health, int damage);

    void TakeDamage(int damage) override;
    void GetInfo() override;

    ~Enemy() override = default;
}; #pragma once
#include "NpcClass.h"
#include <string>

class Enemy : public Npc
{
public:
    Enemy(const std::string& name);
    Enemy(const std::string& name, int health);
    Enemy(const std::string& name, int health, int damage);

    void TakeDamage(int damage) override;
    void GetInfo() override;

    ~Enemy() override = default;
}; #pragma once
