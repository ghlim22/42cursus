#include <iostream>
#include "Zombie.hpp"

/* Public */

Zombie::Zombie(void)
{
}

Zombie::~Zombie(void)
{
    std::cout << this->GetName()
              << ": "
              << "Destroyed!"
              << std::endl;
}

void Zombie::announce(void)
{
    std::cout << this->GetName()
              << ": "
              << "BraiiiiiiinnnzzzZ..."
              << std::endl;
}

void Zombie::SetName(const std::string &name)
{
    this->name = name;
}

/* Private */

const std::string &Zombie::GetName(void)
{
    return this->name;
}
