#include "Enemy.h"
#include <iostream>

using namespace std;

Enemy::Enemy(const std::string& name)
{
    this->name = name;
    maxHealth = 10;
    health = 10;
    damage = 5;
}

Enemy::Enemy(const std::string& name, int health)
    : Enemy(name)
{
    this->health = health;
    this->maxHealth = health;
}

Enemy::Enemy(const std::string& name, int health, int damage)
    : Enemy(name, health)
{
    this->damage = damage;
}

void Enemy::TakeDamage(int damage)
{
    Npc::TakeDamage(damage);
}

void Enemy::GetInfo()
{
    cout << endl;
    cout << "Enemy: " << name << endl;
    cout << "Health: " << health << "/" << maxHealth << endl;
    cout << "Damage: " << damage << endl;
}