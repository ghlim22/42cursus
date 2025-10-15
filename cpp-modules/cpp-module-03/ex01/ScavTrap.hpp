/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 18:16:47 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 18:50:25 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCAV_TRAP_HPP
#define SCAV_TRAP_HPP

#include <string>
#include "ClapTrap.hpp"

class ScavTrap : public ClapTrap
{
public:
    /* Constructor */
    ScavTrap(const std::string &name);
    ScavTrap(const ScavTrap &rhs);

    /* Destructor */
    ~ScavTrap(void);

    /* Overloaded operator */
    ScavTrap &operator=(const ScavTrap &rhs);

    /* Functions */
    void attack(const std::string & target);
    void guardGate(void);
private:
    ScavTrap(void);
private:
    bool mbIsGateKeeperMode;
};

#endif /* SCAV_TRAP _HPP */
