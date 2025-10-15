/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/12 19:49:23 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 20:00:09 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "ClapTrap.hpp"
#include "FragTrap.hpp"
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

    FragTrap e("Acon");
    FragTrap f("Peter");

    e.highFivesGuys();
    e.attack(f.GetName());
    f.takeDamage(e.GetAttackDamage());
    f.beRepaired(5);

    FragTrap g = e;
    FragTrap h("John");
    h = f;
    h.highFivesGuys();
    h.attack(g.GetName());
    g.takeDamage(h.GetAttackDamage());
    g.beRepaired(15);

    return (0);
}