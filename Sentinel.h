#pragma once

#include "NpcClass.h"
#include <string>

class Sentinel : public Npc
{
protected:
    unsigned short defenseBonus{ 2 };

public:
    Sentinel();
    Sentinel(std::string name, int health, float damage);
    ~Sentinel();

    int CalculateDamage() override;
    void TakeDamage(int damage) override;
    void GetInfo() override;
    void Create() override;

    void UpgradePassive() override;
}; #pragma once
