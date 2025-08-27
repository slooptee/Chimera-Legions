#ifndef COMMANDER_CREATURE_H
#define COMMANDER_CREATURE_H

#include "Creature.h"

class CommanderCreature : public Creature {
public:
    CommanderCreature(const std::string& name, int health, int attackPower);

    // Simulates moving the creature in the game world
    void move(float x, float y, float z);

    // Simulates performing a primary attack on a target
    void primaryAttack(Creature& target);
};

#endif // COMMANDER_CREATURE_H
