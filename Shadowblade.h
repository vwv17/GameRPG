#pragma once
#include "NpcClass.h"
#include "Sentinel.h"
#include "Rogue.h"
#include <string>

class Shadowblade : public Sentinel, public Rogue
{
protected:
    unsigned short evasionChance; // шанс уклонения (%)

public:
    Shadowblade();

    void TakeDamage(int damage) override;
    int CalculateDamage() override;
    void GetInfo() override;
    void Create() override;
    void UpgradePassive() override;
}; #pragma once
