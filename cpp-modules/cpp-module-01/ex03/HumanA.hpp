/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HumanA.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/06 17:23:23 by gylim             #+#    #+#             */
/*   Updated: 2023/10/06 18:11:20 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef HUMAN_A_HPP
#define HUMAN_A_HPP

#include <string>
#include "Weapon.hpp"

class HumanA
{
public:
    HumanA(std::string const &name, Weapon const &weapon);
    ~HumanA(void);
    void attack(void) const;
private:
    HumanA(void);
private:
    std::string name;
    class Weapon const &Weapon;
};

#endif /* HUMAN_A_HPP */
