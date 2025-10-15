/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cure.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/17 15:48:28 by gylim             #+#    #+#             */
/*   Updated: 2023/12/20 15:29:27 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Cure.hpp"

#include <iostream>

/*** PUBLIC ***/

Cure::Cure()
    : AMateria("cure")
{
}

Cure::Cure(const Cure &src)
    : AMateria(src)
{
}

Cure::~Cure()
{
}

Cure &Cure::operator=(const Cure &rhs)
{
    if (this == &rhs)
    {
        return *this;
    }
    AMateria::operator=(rhs);
    return *this;
}

AMateria *Cure::clone() const
{
    return new Cure(*this);
}

void Cure::use(ICharacter &target)
{
    std::cout << "* heals " << target.getName() << "\'s wounds *" << std::endl;
}
