cmake_minimum_required(VERSION 3.10)
project(ChimeraLegion)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(ChimeraLegion
    Source/main.cpp
    Source/Game/Creature.cpp
    Source/Game/CommanderCreature.cpp
    Source/Game/SquadCreature.cpp
    Source/Game/EnemyAIController.cpp
)
