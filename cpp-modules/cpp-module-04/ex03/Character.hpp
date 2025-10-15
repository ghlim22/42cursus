/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Character.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/17 16:21:16 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:32:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include "ICharacter.hpp"

class AMateria;

class Character : public ICharacter
{
  public:
    /* Constructors */
    Character();
    Character(const Character &src);
    Character(const std::string &name);

    /* Destructors */
    ~Character();

    /* Overloaded operators */
    Character &operator=(const Character &rhs);

    /* Member functions */
    void equip(AMateria *m);
    const std::string &getName() const;
    AMateria *getMateria(int idx);
    void unequip(int idx);
    void use(int idx, ICharacter &target);

  private:
    AMateria *mInventory[4];
    std::string mName;
};

#endif /* CHARACTER_HPP */
