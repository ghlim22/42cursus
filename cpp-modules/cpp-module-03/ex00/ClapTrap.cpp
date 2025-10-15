/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/12 15:32:32 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 20:05:26 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "ClapTrap.hpp"

/* public */

/* Constructors */

ClapTrap::ClapTrap(const std::string name)
    : mName(name),
      mHitPoints(mINITIAL_HIT_POINTS),
      mEnergyPoints(mINITIAL_ENERGY_POINTS),
      mAttackDamage(mINITIAL_ATTACK_DAMAGE)
{
    std::cout << "ClapTrap Name constructor called" << std::endl;
}

ClapTrap::ClapTrap(const ClapTrap &rhs)
    : mName(rhs.mName),
      mHitPoints(rhs.mHitPoints),
      mEnergyPoints(rhs.mEnergyPoints),
      mAttackDamage(rhs.mAttackDamage)
{
    std::cout << "ClapTrap Copy constructor called" << std::endl;
}

/* Destructor */

ClapTrap::~ClapTrap(void)
{
    std::cout << "ClapTrap Destructor called" << std::endl;
}

/* Overloaded operators */

ClapTrap &ClapTrap::operator=(const ClapTrap &rhs)
{
    std::cout << "ClapTrap Copy assignment operator called" << std::endl;
    this->mName = rhs.mName;
    this->mHitPoints = rhs.mHitPoints;
    this->mEnergyPoints = rhs.mEnergyPoints;
    this->mAttackDamage = rhs.mAttackDamage;
    return (*this);
}

/* Getters */

const std::string &ClapTrap::GetName(void)
{
    return (this->mName);
}

unsigned int ClapTrap::GetAttackDamage(void) const
{
    return (this->mAttackDamage);
}

/* Functions */

void ClapTrap::attack(const std::string &target)
{
    std::cout << "-----------------------------------" << std::endl;
    if (this->mHitPoints == 0 || this->mEnergyPoints == 0)
    {
        std::cout << "ClapTrap "
                  << this->mName
                  << " is not able to attack."
                  << std::endl;
        this->printStatus();
        return;
    }
    --this->mEnergyPoints;
    std::cout << "ClapTrap "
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

void ClapTrap::takeDamage(unsigned int amount)
{
    std::cout << "-----------------------------------" << std::endl;
    if (this->mHitPoints == 0)
    {
        std::cout << "ClapTrap "
                  << this->mName
                  << " is already dead."
                  << std::endl;
        this->printStatus();
        return;
    }
    if (this->mHitPoints < amount)
        this->mHitPoints = 0;
    else
        this->mHitPoints -= amount;
    std::cout << "ClapTrap "
              << this->mName
              << " was lost "
              << amount
              << " hit points"
              << std::endl;
    this->printStatus();
    std::cout << "-----------------------------------" << std::endl;
}

void ClapTrap::beRepaired(unsigned int amount)
{
    std::cout << "-----------------------------------" << std::endl;
    if (this->mEnergyPoints == 0 || this->mHitPoints == 0 || (long)this->mHitPoints + (long)amount > mINITIAL_HIT_POINTS)
    {
        std::cout << "ClapTrap "
                  << this->mName
                  << " is not able to repair itself."
                  << std::endl;
        this->printStatus();
        return;
    }
    --this->mEnergyPoints;
    this->mHitPoints += amount;
    std::cout << "ClapTrap "
              << this->mName
              << " repaired itself, got "
              << amount
              << " hit points back!"
              << std::endl;
    this->printStatus();
    std::cout << "-----------------------------------" << std::endl;
}

/* private */

/* Constuctors */

ClapTrap::ClapTrap(void)
    : mName(""),
      mHitPoints(mINITIAL_HIT_POINTS),
      mEnergyPoints(mINITIAL_ENERGY_POINTS),
      mAttackDamage(mINITIAL_ATTACK_DAMAGE)
{
    std::cout << "ClapTrap Default constructor called" << std::endl;
}

/* Functions */

void ClapTrap::printStatus(void) const
{
    std::cout << "ClapTrap "
              << this->mName
              << " Hit points: "
              << this->mHitPoints
              << " Energy points: "
              << this->mEnergyPoints
              << std::endl;
}
