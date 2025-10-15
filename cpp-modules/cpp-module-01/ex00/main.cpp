#include <iostream>
#include "Zombie.hpp"

int main(void)
{
    Zombie *zombie00 = newZombie("Jason");

    randomChump("Jack");

    zombie00->announce();
    delete zombie00;

    return 0;
}