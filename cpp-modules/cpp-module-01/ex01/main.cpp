#include "Zombie.hpp"

int main(void)
{
    const int num = 24;
    Zombie *zombies = zombieHorde(num, "Jack");
    for (int i = 0; i < num; ++i)
        zombies[i].announce();
    delete[] zombies;
    return 0;
}
