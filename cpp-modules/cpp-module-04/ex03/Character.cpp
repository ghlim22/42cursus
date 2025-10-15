/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Character.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/17 16:08:32 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:46:43 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Character.hpp"

#include "AMateria.hpp"

/*** PUBLIC ***/

Character::Character()
    : mName("Default")
{
    for (int i = 0; i < 4; ++i)
    {
        mInventory[i] = NULL;
    }
}

Character::Character(const Character &src)
    : mName(src.mName)
{
    for (int i = 0; i < 4; ++i)
    {
        if (src.mInventory[i] != NULL)
        {
            mInventory[i] = src.mInventory[i]->clone();
        }
        else
        {
            mInventory[i] = NULL;
        }
    }
}

Character::Character(const std::string &name)
    : mName(name)
{
    for (int i = 0; i < 4; ++i)
    {
        mInventory[i] = NULL;
    }
}

Character::~Character()
{
    // delete materias.
    for (int i = 0; i < 4; ++i)
    {
        if (mInventory[i] != NULL)
            delete mInventory[i];
    }
}

Character &Character::operator=(const Character &rhs)
{
    if (this == &rhs)
    {
        return *this;
    }
    for (int i = 0; i < 4; ++i)
    {
        if (mInventory[i] != NULL)
        {
            delete mInventory[i];
            mInventory[i] = NULL;
        }
        if (rhs.mInventory[i] != NULL)
            mInventory[i] = rhs.mInventory[i]->clone();
    }
    mName = rhs.mName;
    return *this;
}

void Character::equip(AMateria *m)
{
    for (int i = 0; i < 4; ++i)
    {
        if (mInventory[i] == NULL)
        {
            mInventory[i] = m->clone();
            break;
        }
    }
}

AMateria *Character::getMateria(int idx)
{
    if (idx < 0 || idx > 3)
    {
        return NULL;
    }
    return mInventory[idx];
}

const std::string &Character::getName() const
{
    return mName;
}

void Character::unequip(int idx)
{
    if (idx < 0 || idx > 3)
    {
        return;
    }
    mInventory[idx] = NULL;
}

void Character::use(int idx, ICharacter &target)
{
    if (idx < 0 || idx > 3)
    {
        return;
    }
    if (mInventory[idx] == NULL)
    {
        return;
    }
    mInventory[idx]->use(target);
}
