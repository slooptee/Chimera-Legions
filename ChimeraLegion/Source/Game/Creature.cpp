#include "Creature.h"
#include <iostream>
#include <algorithm>

Creature::Creature(const std::string& name, int health, int attackPower)
    : name(name), health(health), maxHealth(health), attackPower(attackPower) {
    std::cout << name << " has been created." << std::endl;
}

void Creature::takeDamage(int amount) {
    health = std::max(0, health - amount);
    std::cout << name << " takes " << amount << " damage, " << health << " HP remaining." << std::endl;
    if (!isAlive()) {
        std::cout << name << " has been defeated." << std::endl;
    }
}

bool Creature::isAlive() const {
    return health > 0;
}

const std::string& Creature::getName() const {
    return name;
}

int Creature::getHealth() const {
    return health;
}

int Creature::getAttackPower() const {
    return attackPower;
}

void Creature::update() {
    // Base creature has no specific update logic
}
