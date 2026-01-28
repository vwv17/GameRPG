#pragma once

#include <memory>
#include "NpcClass.h"

class Player
{
private:
    std::unique_ptr<Npc> currentCharacter{ nullptr };

public:
    // Назначить персонажа игроку
    void SetCharacter(std::unique_ptr<Npc> character)
    {
        currentCharacter = std::move(character);
        currentCharacter->Create();
    }

    // Пересоздать текущего персонажа
    void RecreateCharacter()
    {
        if (currentCharacter != nullptr)
            currentCharacter->Create();
    }

    // Получить доступ к персонажу
    Npc* GetCharacter() const
    {
        return currentCharacter.get();
    }
};