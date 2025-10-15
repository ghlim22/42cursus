/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/12 15:32:41 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 19:53:59 by gylim            ###   ########.fr       */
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
protected:
    /* Constructor */
    ClapTrap(void);
    ClapTrap(const std::string &name, unsigned int hit, unsigned int energy, unsigned int damage);

    /* Functions */
    void printStatus(void) const; 
protected:
    std::string mName;
    unsigned int mHitPoints;
    unsigned int mEnergyPoints;
    unsigned int mAttackDamage;
	unsigned int mInitialHP;
    unsigned int mInitialEP;
    unsigned int mInitialAD;
};

#endif /* CLAP_TRAP_HPP */
