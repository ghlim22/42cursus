/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HumanB.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/06 17:42:31 by gylim             #+#    #+#             */
/*   Updated: 2023/10/06 18:20:05 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef HUMAN_B_HPP
#define HUMAN_B_HPP

#include <string>
#include "Weapon.hpp"

class HumanB
{
public:
    HumanB(std::string const &name);
    ~HumanB(void);
    void attack(void) const;
    void setWeapon(class Weapon &weapon);

private:
    HumanB(void);

private:
    std::string name;
    class Weapon const *Weapon;
};

#endif /* HUMAN_B_HPP */
