/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 18:24:32 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 19:50:01 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "ScavTrap.hpp"

#define INITIAL_HP (100)
#define INITIAL_EP (50)
#define INITIAL_AD (20)
#define INITIAL_GK_MODE (false)

/* public */

/* Constructor */

ScavTrap::ScavTrap(const std::string &name)
    : ClapTrap(name, INITIAL_HP, INITIAL_EP, INITIAL_AD),
      mbIsGateKeeperMode(INITIAL_GK_MODE)
{
    std::cout << "ScavTrap Name Constructor called" << std::endl;
}

ScavTrap::ScavTrap(const ScavTrap &rhs)
    : ClapTrap()
{
    std::cout << "ScavTrap Copy Constructor called" << std::endl;
    *this = rhs;
}

/* Destructor */

ScavTrap::~ScavTrap()
{
    std::cout << "ScavTrap Destructor Called" << std::endl;
}

/* Overloaded operator */

ScavTrap &ScavTrap::operator=(const ScavTrap &rhs)
{
    std::cout << "ScavTrap Copy assignment operator called" << std::endl;
    this->mName = rhs.mName;
    this->mHitPoints = rhs.mHitPoints;
    this->mEnergyPoints = rhs.mEnergyPoints;
    this->mAttackDamage = rhs.mAttackDamage;
    this->mInitialHP = rhs.mInitialHP;
    this->mInitialEP = rhs.mInitialEP;
    this->mInitialAD = rhs.mInitialAD;
    this->mbIsGateKeeperMode = rhs.mbIsGateKeeperMode;
    return (*this);
}

/* private */

void ScavTrap::attack(const std::string &target)
{
    std::cout << "-----------------------------------" << std::endl;
    if (this->mHitPoints == 0 || this->mEnergyPoints == 0)
    {
        std::cout << "ScavTrap "
                  << this->mName
                  << " is not able to attack."
                  << std::endl;
        this->printStatus();
        return;
    }
    --this->mEnergyPoints;
    std::cout << "ScavTrap "
              << this->mName
              << " attacks "
              << target
              << ", causing "
              << this->mAttackDamage
              << " points of damage!"
              << std::endl;
    this->printStatus();
    std::cout << "-----------------------------------" << std::endl;
}

void ScavTrap::guardGate(void)
{
    std::cout << "-----------------------------------" << std::endl;
    if (mbIsGateKeeperMode)
    {
        std::cout << "ScavTrap " << mName << " is already in gate keeper mode" << std::endl;
        std::cout << "-----------------------------------" << std::endl;
        return;
    }
    mbIsGateKeeperMode = true;
    std::cout << "ScavTrap " << mName << " is now in gate keeper mode" << std::endl;
    std::cout << "-----------------------------------" << std::endl;
}

/* private */

/* Constructor */

ScavTrap::ScavTrap(void)
    : ClapTrap("Default", INITIAL_HP, INITIAL_EP, INITIAL_AD),
      mbIsGateKeeperMode(false)
{
    std::cout << "ScavTrap Default Constructor called" << std::endl;
}
