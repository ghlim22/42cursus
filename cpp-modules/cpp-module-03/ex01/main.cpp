/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/12 19:49:23 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 19:21:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "ClapTrap.hpp"
#include "ScavTrap.hpp"

int main(void)
{
    ScavTrap a("Jackson");
    ScavTrap b("Nick");

    a.attack(b.GetName());
    b.takeDamage(a.GetAttackDamage());
    b.beRepaired(10);

    ScavTrap c(a);
    ScavTrap d("Mudrick");

    d = b;
    d.attack(c.GetName());
    c.takeDamage(d.GetAttackDamage());
    c.guardGate();
    c.guardGate();

    return (0);
}