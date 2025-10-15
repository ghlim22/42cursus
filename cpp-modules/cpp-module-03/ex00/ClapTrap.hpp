/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/12 15:32:41 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 20:05:10 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef CLAP_TRAP_HPP
#define CLAP_TRAP_HPP

#include <string>

class ClapTrap
{
public:
    /* Constructors */
    ClapTrap(const std::string name);
    ClapTrap(const ClapTrap &rhs);

    /* Destructor */
    ~ClapTrap(void);

    /* Overloaded operators */
    ClapTrap &operator=(const ClapTrap &rhs);
    
    /* Getters */
    const std::string &GetName(void);
    unsigned int GetAttackDamage(void) const;

    /* Functions */
    void attack(const std::string & target);
    void takeDamage(unsigned int amount);
    void beRepaired(unsigned int amount);
private:
    ClapTrap(void);
    void printStatus(void) const;
    // unsigned int getEnergyPoints(void) const;
    // bool setHitPoints(unsigned int points);
    // bool setEnergyPoints(unsigned int points);
    // bool setAttackDamage(unsigned int damage);
private:
    std::string mName;
    unsigned int mHitPoints;
    unsigned int mEnergyPoints;
    unsigned int mAttackDamage;
	static const int mINITIAL_HIT_POINTS = 10;
    static const int mINITIAL_ENERGY_POINTS = 10;
    static const int mINITIAL_ATTACK_DAMAGE = 0;
};

#endif /* CLAP_TRAP_HPP */
