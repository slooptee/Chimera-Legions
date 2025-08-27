#ifndef CREATURE_H
#define CREATURE_H

#include <string>

class Creature {
public:
    Creature(const std::string& name, int health, int attackPower);
    virtual ~Creature() = default;

    void takeDamage(int amount);
    bool isAlive() const;

    const std::string& getName() const;
    int getHealth() const;
    int getAttackPower() const;

    virtual void update(); // For AI or other per-frame logic

protected:
    std::string name;
    int health;
    int maxHealth;
    int attackPower;
};

#endif // CREATURE_H
