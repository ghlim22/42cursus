#pragma once
#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

#include <string>

class Zombie
{
public:
    Zombie(void);
    ~Zombie(void);
    void announce(void);
    void SetName(const std::string &name);

private:
    const std::string &GetName(void);

private:
    std::string name;
};

Zombie *zombieHorde(int N, std::string name);

#endif /* ZOMBIE_HPP */
