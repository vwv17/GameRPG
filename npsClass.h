#pragma once

#include <string>

class Npc
{
protected:
    std::string name{ "Unknown" };

    int maxHealth{ 100 };
    int currentHealth{ 100 };

    int baseDamage{ 10 };
    unsigned short level{ 1 };

public:
    // --- Getters ---
    const std::string& GetName() const
    {
        return name;
    }

    int GetHealth() const
    {
        return currentHealth;
    }

    int GetMaxHealth() const
    {
        return maxHealth;
    }

    unsigned short GetLevel() const
    {
        return level;
    }

    virtual int CalculateDamage() const
    {
        return baseDamage + level * 2;
    }

    virtual void TakeDamage(int amount)
    {
        currentHealth -= amount;
        if (currentHealth < 0)
            currentHealth = 0;
    }

    virtual void Heal(int amount)
    {
        currentHealth += amount;
        if (currentHealth > maxHealth)
            currentHealth = maxHealth;
    }

    void LevelUp()
    {
        level++;
        OnLevelUp();
    }

    virtual std::string GetInfo() const
    {
        return
            "Name: " + name +
            "\nLevel: " + std::to_string(level) +
            "\nHealth: " + std::to_string(currentHealth) + "/" + std::to_string(maxHealth) +
            "\nDamage: " + std::to_string(CalculateDamage());
    }

protected:
    virtual void OnLevelUp()
    {
        maxHealth += 10;
        currentHealth = maxHealth;
        baseDamage += 2;
    }

public:
    virtual ~Npc() = default;
}; #pragma once
