#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <sstream>

#include "Game/CommanderCreature.h"
#include "Game/SquadCreature.h"
#include "Game/EnemyAIController.h"
#include "Game/Command.h"

void printSeparator(char sep = '-', int count = 40) {
    std::cout << std::string(count, sep) << std::endl;
}

void printBattleStatus(const std::vector<std::unique_ptr<Creature>>& playerTeam, const std::vector<std::unique_ptr<Creature>>& enemyTeam) {
    printSeparator();
    std::cout << "--- BATTLE STATUS ---" << std::endl;
    std::cout << "Player's Team:" << std::endl;
    for (const auto& creature : playerTeam) {
        std::cout << "  - " << creature->getName() << " | HP: " << creature->getHealth() << (creature->isAlive() ? "" : " (DEFEATED)") << std::endl;
    }
    std::cout << "\nEnemy Team:" << std::endl;
    for (const auto& creature : enemyTeam) {
        std::cout << "  - " << creature->getName() << " | HP: " << creature->getHealth() << (creature->isAlive() ? "" : " (DEFEATED)") << std::endl;
    }
    printSeparator();
}

bool isTeamAlive(const std::vector<std::unique_ptr<Creature>>& team) {
    for (const auto& creature : team) {
        if (creature->isAlive()) {
            return true;
        }
    }
    return false;
}

Command parseCommand(const std::string& input) {
    std::stringstream ss(input);
    std::string commandStr;
    ss >> commandStr;

    Command cmd;
    if (commandStr == "attack") {
        cmd.type = CommandType::ATTACK;
        ss >> cmd.targetIndex;
    } else if (commandStr == "move") {
        cmd.type = CommandType::MOVE;
        ss >> cmd.x >> cmd.y >> cmd.z;
    } else if (commandStr == "quit") {
        cmd.type = CommandType::QUIT;
    } else {
        cmd.type = CommandType::INVALID;
    }
    return cmd;
}

int main() {
    // --- SETUP ---
    std::vector<std::unique_ptr<Creature>> playerTeam;
    playerTeam.push_back(std::make_unique<CommanderCreature>("Warlord", 150, 25));
    playerTeam.push_back(std::make_unique<SquadCreature>("Wolfkin", 100, 15));

    std::vector<std::unique_ptr<Creature>> enemyTeam;
    enemyTeam.push_back(std::make_unique<Creature>("Goblin Grunt", 80, 10));
    enemyTeam.push_back(std::make_unique<Creature>("Goblin Archer", 60, 12));

    std::vector<EnemyAIController> enemyControllers;
    for (const auto& enemy : enemyTeam) {
        enemyControllers.emplace_back(enemy.get());
    }

    std::vector<std::string> simulated_inputs = {"move 50 25 0", "attack 0", "attack 1", "attack 1"};
    int input_idx = 0;

    std::cout << "A battle begins! (Automated Simulation with Command System)" << std::endl;

    // --- MAIN BATTLE LOOP ---
    int turn = 1;
    while (isTeamAlive(playerTeam) && isTeamAlive(enemyTeam)) {
        printBattleStatus(playerTeam, enemyTeam);
        std::cout << "--- TURN " << turn << " ---" << std::endl;

        // --- PLAYER'S TURN (AUTOMATED) ---
        if (input_idx >= simulated_inputs.size()) {
            std::cout << "Player is out of commands. Ending simulation." << std::endl;
            break;
        }

        const std::string& input_str = simulated_inputs[input_idx++];
        Command cmd = parseCommand(input_str);

        std::cout << ">>> Player's Turn. Executing command: '" << input_str << "'" << std::endl;

        CommanderCreature* playerCommander = static_cast<CommanderCreature*>(playerTeam[0].get());
        SquadCreature* playerSquad = static_cast<SquadCreature*>(playerTeam[1].get());

        switch(cmd.type) {
            case CommandType::ATTACK:
                if (cmd.targetIndex >= 0 && cmd.targetIndex < enemyTeam.size() && enemyTeam[cmd.targetIndex]->isAlive()) {
                    playerCommander->primaryAttack(*enemyTeam[cmd.targetIndex]);
                    if(playerSquad->isAlive()) playerSquad->assist(*enemyTeam[cmd.targetIndex]);
                } else {
                     std::cout << "Invalid target for attack command. Skipping turn." << std::endl;
                }
                break;
            case CommandType::MOVE:
                playerCommander->move(cmd.x, cmd.y, cmd.z);
                break;
            case CommandType::QUIT:
                 std::cout << "Quitting simulation." << std::endl;
                 return 0;
            case CommandType::INVALID:
            default:
                std::cout << "Invalid command. Skipping turn." << std::endl;
                break;
        }

        if (!isTeamAlive(enemyTeam)) break;

        // --- ENEMY'S TURN ---
        std::cout << "\n>>> Enemy Turn." << std::endl;
        std::vector<Creature*> playerTargets;
        for(const auto& p : playerTeam) playerTargets.push_back(p.get());

        for (auto& controller : enemyControllers) {
            controller.executeTurn(playerTargets);
        }
        turn++;
    }

    // --- BATTLE END ---
    printBattleStatus(playerTeam, enemyTeam);
    printSeparator('=');
    if (isTeamAlive(playerTeam)) {
        std::cout << "Victory! The enemy team has been defeated." << std::endl;
    } else {
        std::cout << "Defeat! Your team has fallen." << std::endl;
    }
    printSeparator('=');

    return 0;
}
