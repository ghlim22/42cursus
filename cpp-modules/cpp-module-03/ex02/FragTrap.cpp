/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FragTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 19:32:17 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 19:59:14 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "FragTrap.hpp"

#define INITIAL_HP (100)
#define INITIAL_EP (100)
#define INITIAL_AD (30)

/* public */

/* Constructors */

FragTrap::FragTrap(const std::string &name)
: ClapTrap(name, INITIAL_HP, INITIAL_EP, INITIAL_AD)
{
    std::cout << "FragTrap Name Constructor called" << std::endl;
}

FragTrap::FragTrap(const FragTrap &rhs)
: ClapTrap()
{
    std::cout << "FragTrap Copy Constructor called" << std::endl;
    *this = rhs;
}

/* Destructor */

FragTrap::~FragTrap(void)
{
    std::cout << "FragTrap Destructor called" << std::endl;
}

/* Overloaded operator */

FragTrap &FragTrap::operator=(const FragTrap &rhs)
{
    std::cout << "FragTrap Copy assignment operator called" << std::endl;
    this->mName = rhs.mName;
    this->mHitPoints = rhs.mHitPoints;
    this->mEnergyPoints = rhs.mEnergyPoints;
    this->mAttackDamage = rhs.mAttackDamage;
    this->mInitialHP = rhs.mInitialHP;
    this->mInitialEP = rhs.mInitialEP;
    this->mInitialAD = rhs.mInitialAD;
    return (*this);
}

void FragTrap::highFivesGuys(void) const
{
    std::cout << "FragTrap " << mName << ": hello!!!!! give me high fives!!!!" << std::endl;
}

/* private */

/* Constructor */

FragTrap::FragTrap(void)
: ClapTrap("Default", INITIAL_HP, INITIAL_EP, INITIAL_AD)
{
    std::cout << "FragTrap Default Constructor called" << std::endl;
}
