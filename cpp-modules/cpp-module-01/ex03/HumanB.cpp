/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HumanB.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/06 17:46:40 by gylim             #+#    #+#             */
/*   Updated: 2023/10/06 18:16:01 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "HumanB.hpp"

/* Public */

HumanB::HumanB(std::string const &name)
    : name(name),
      Weapon(NULL)
{
}

HumanB::~HumanB(void)
{
}

void HumanB::attack(void) const
{
    if (this->Weapon == NULL)
    {
        std::cout << this->name
                  << " is unarmed."
                  << std::endl;
        return;
    }

    std::cout << this->name
              << " attacks with their "
              << this->Weapon->getType()
              << std::endl;
}

void HumanB::setWeapon(class Weapon &weapon)
{
    this->Weapon = &weapon;
}

/* Private */
