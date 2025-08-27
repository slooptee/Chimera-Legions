#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>

// Defines the types of actions a player can issue.
enum class CommandType {
    INVALID,
    ATTACK,
    MOVE,
    QUIT
};

// Represents a command issued by the player.
// This struct holds all possible parameters for different commands.
struct Command {
    CommandType type = CommandType::INVALID;
    int targetIndex = -1; // Used for ATTACK

    // Used for MOVE
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

#endif // COMMAND_H
