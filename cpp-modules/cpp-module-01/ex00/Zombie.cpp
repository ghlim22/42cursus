#include <iostream>
#include "Zombie.hpp"

/* Public */
Zombie::Zombie(const std::string &name)
: name(name)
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

/* Private */
Zombie::Zombie(void)
{
}

const std::string &Zombie::GetName(void) const
{
    return this->name;
}
