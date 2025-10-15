/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Ice.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/17 15:19:03 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:32:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Ice.hpp"

#include <iostream>

/*** PUBLIC ***/

Ice::Ice(void)
    : AMateria("ice")
{
}

Ice::Ice(const Ice &rhs)
    : AMateria(rhs)
{
}

Ice::~Ice(void)
{
}

Ice &Ice::operator=(const Ice &rhs)
{
    if (this == &rhs)
    {
        return *this;
    }
    AMateria::operator=(rhs);
    return *this;
}

AMateria *Ice::clone(void) const
{
    return new Ice(*this);
}

void Ice::use(ICharacter &target)
{
    std::cout << "* shoots an ice bolt at " << target.getName() << " *" << std::endl;
}
