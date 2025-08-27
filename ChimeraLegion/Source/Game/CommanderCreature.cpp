#include "CommanderCreature.h"
#include <iostream>

CommanderCreature::CommanderCreature(const std::string& name, int health, int attackPower)
    : Creature(name, health, attackPower) {}

void CommanderCreature::move(float x, float y, float z) {
    std::cout << getName() << " is moving to position (" << x << ", " << y << ", " << z << ")." << std::endl;
}

void CommanderCreature::primaryAttack(Creature& target) {
    std::cout << getName() << " (Commander) attacks " << target.getName() << "!" << std::endl;
    target.takeDamage(getAttackPower());
}
