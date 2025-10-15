/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/12 19:49:23 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 18:57:36 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "ClapTrap.hpp"

int main(void)
{
    ClapTrap a("Alex");
    ClapTrap b("John");

    a.attack(b.GetName());
    b.takeDamage(a.GetAttackDamage());
    b.takeDamage(2);
    a.beRepaired(1);
    b.beRepaired(2);

    ClapTrap c = a;
    c.beRepaired(1);
    ClapTrap d("Jason");
    d = b;
    d.attack("Michael");

    return (0);
}