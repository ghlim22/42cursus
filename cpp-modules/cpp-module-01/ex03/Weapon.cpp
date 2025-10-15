/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Weapon.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/06 17:27:49 by gylim             #+#    #+#             */
/*   Updated: 2023/10/06 18:08:10 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Weapon.hpp"

/* Public */

Weapon::Weapon(std::string const &type)
: type(type)
{
}

Weapon::~Weapon(void)
{
}

std::string const &Weapon::getType(void) const
{
    return this->type;
}

void Weapon::setType(std::string const &type)
{
    this->type = type;
}

/* Private */

Weapon::Weapon(void)
{   
}