#pragma once
#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

#include <string>

class Zombie
{
public:
    Zombie(const std::string &name);
    ~Zombie(void);
    void announce(void);

private:
    Zombie(void);
    const std::string &GetName(void) const;

private:
    std::string name;
};

Zombie *newZombie(std::string name);
void randomChump(std::string name);

#endif /* ZOMBIE_HPP */
