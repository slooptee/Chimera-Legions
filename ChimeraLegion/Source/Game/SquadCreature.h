#ifndef SQUAD_CREATURE_H
#define SQUAD_CREATURE_H

#include "Creature.h"

class SquadCreature : public Creature {
public:
    SquadCreature(const std::string& name, int health, int attackPower);

    // Simulates following a leader creature
    void follow(const Creature& leader);

    // Simulates assisting in an attack
    void assist(Creature& target);

    // Overridden update method for AI behavior
    void update() override;
};

#endif // SQUAD_CREATURE_H
