/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MateriaSource.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/19 15:39:13 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:39:56 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MateriaSource.hpp"

#include "AMateria.hpp"
#include "IMateriaSource.hpp"

MateriaSource::MateriaSource()
{
    for (int i = 0; i < 4; ++i)
    {
        mSourceInventory[i] = NULL;
    }
}

MateriaSource::MateriaSource(const MateriaSource &src)
{
    for (int i = 0; i < 4; ++i)
    {
        mSourceInventory[i] = NULL;
        if (src.mSourceInventory[i] != NULL)
        {
            mSourceInventory[i] = src.mSourceInventory[i]->clone();
        }
    }
}

MateriaSource::~MateriaSource()
{
    for (int i = 0; i < 4; ++i)
    {
        if (mSourceInventory[i] != NULL)
        {
            delete mSourceInventory[i];
        }
    }
}

MateriaSource &MateriaSource::operator=(const MateriaSource &rhs)
{
    if (this == &rhs)
    {
        return *this;
    }
    for (size_t i = 0; i < 4; ++i)
    {
        if (mSourceInventory[i] != NULL)
        {
            delete mSourceInventory[i];
            mSourceInventory[i] = NULL;
        }
        if (rhs.mSourceInventory[i] != NULL)
        {
            mSourceInventory[i] = rhs.mSourceInventory[i]->clone();
        }
    }
    return *this;
}

void MateriaSource::learnMateria(AMateria *m)
{
    if (m == NULL)
        return;
    for (size_t i = 0; i < 4; ++i)
    {
        if (mSourceInventory[i] == NULL)
        {
            mSourceInventory[i] = m->clone();
            break;
        }
    }
}

AMateria *MateriaSource::createMateria(const std::string &type)
{
    for (size_t i = 0; i < 4; ++i)
    {
        if (mSourceInventory[i])
        {
            if (mSourceInventory[i]->getType() == type)
            {
                return mSourceInventory[i]->clone();
            }
        }
    }
    return NULL;
}
