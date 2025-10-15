/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HumanA.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/06 17:34:29 by gylim             #+#    #+#             */
/*   Updated: 2023/10/06 18:21:16 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "HumanA.hpp"

/* Public */

HumanA::HumanA(std::string const &name, class Weapon const &weapon)
    : name(name),
      Weapon(weapon)
{
}

HumanA::~HumanA(void)
{
}

void HumanA::attack(void) const
{
    std::cout << this->name
              << " attacks with their "
              << this->Weapon.getType()
              << std::endl;
}
