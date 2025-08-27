#ifndef ENEMY_AI_CONTROLLER_H
#define ENEMY_AI_CONTROLLER_H

#include "Creature.h"
#include <vector>

class EnemyAIController {
public:
    EnemyAIController(Creature* controlledCreature);

    // Executes the AI's turn.
    // The AI will select a target from the provided list of potential targets.
    void executeTurn(std::vector<Creature*>& potentialTargets);

private:
    Creature* controlledCreature;
};

#endif // ENEMY_AI_CONTROLLER_H
