#pragma once

#include "NpcClass.h"
#include <string>

class Rogue : public virtual Npc
{
protected:
    unsigned short criticalChance{ 15 }; // шанс критического удара (%)

public:
    Rogue();
    Rogue(std::string name, int health, float damage);
    ~Rogue();

    void TakeDamage(int damage) override;
    int CalculateDamage() override;
    void GetInfo() override;
    void Create() override;

    void UpgradePassive() override;

    Rogue operator + (const Rogue& rogue) const;
}; #pragma once
