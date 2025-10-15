/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Weapon.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/06 17:13:10 by gylim             #+#    #+#             */
/*   Updated: 2023/10/06 18:02:46 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef WEAPON_HPP
#define WEAPON_HPP

#include <string>

class Weapon
{
public:
	Weapon(std::string const &type);
	~Weapon(void);
	std::string const &getType(void) const;
	void setType(std::string const &type);
private:
	Weapon(void);
private:
	std::string type;
};

#endif /*WEAPON_HPP*/
