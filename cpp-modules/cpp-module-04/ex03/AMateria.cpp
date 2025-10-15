/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AMateria.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/16 17:51:44 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:32:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AMateria.hpp"

#include <iostream>

/*** PUBLIC ***/

AMateria::AMateria(const std::string &type)
    : mType(type)
{
}

AMateria::~AMateria()
{
}

const std::string &AMateria::getType() const
{
    return mType;
}

void AMateria::use(ICharacter &target)
{
    (void)target;
    std::cout << "* default use *" << std::endl;
}

/*** PROTECTED ***/

AMateria::AMateria()
    : mType("Default")
{
}

AMateria::AMateria(const AMateria &src)
    : mType(src.mType)
{
}

AMateria &AMateria::operator=(const AMateria &rhs)
{
    if (this == &rhs)
        return *this;
    // mType = rhs.mType;
    //  Does it make sense?
    return *this;
}
