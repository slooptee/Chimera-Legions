#include "EnemyAIController.h"
#include <iostream>

EnemyAIController::EnemyAIController(Creature* controlledCreature)
    : controlledCreature(controlledCreature) {
    if (controlledCreature) {
        std::cout << "AI Controller assigned to " << controlledCreature->getName() << "." << std::endl;
    }
}

void EnemyAIController::executeTurn(std::vector<Creature*>& potentialTargets) {
    if (!controlledCreature || !controlledCreature->isAlive()) {
        return; // Controller is inactive if its creature is null or defeated.
    }

    Creature* target = nullptr;
    // Find the first valid, living target in the list.
    for (auto* potentialTarget : potentialTargets) {
        if (potentialTarget && potentialTarget->isAlive()) {
            target = potentialTarget;
            break; // Found a target, lock it in.
        }
    }

    if (target) {
        std::cout << ">>> " << controlledCreature->getName() << "'s turn (AI):" << std::endl;
        std::cout << controlledCreature->getName() << " attacks " << target->getName() << "!" << std::endl;
        target->takeDamage(controlledCreature->getAttackPower());
    } else {
        // This case would be rare in a simple 1v1 or 2v1, but good practice.
        std::cout << controlledCreature->getName() << " has no targets to attack." << std::endl;
    }
}
