#include "SquadCreature.h"
#include <iostream>

SquadCreature::SquadCreature(const std::string& name, int health, int attackPower)
    : Creature(name, health, attackPower) {}

void SquadCreature::follow(const Creature& leader) {
    std::cout << getName() << " is following " << leader.getName() << "." << std::endl;
}

void SquadCreature::assist(Creature& target) {
    std::cout << getName() << " (Squad) assists the attack on " << target.getName() << "!" << std::endl;
    target.takeDamage(getAttackPower());
}

void SquadCreature::update() {
    // In a real implementation, AI decision-making logic would go here.
    // For example: if leader is attacking, assist. If leader moves, follow.
}
