/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Ice.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/16 19:25:07 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:32:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef ICE_HPP
#define ICE_HPP

#include "AMateria.hpp"

class ICharacter;

class Ice : public AMateria
{
  public:
    /* Constructors */
    Ice();
    Ice(const Ice &src);

    /* Destructor */
    ~Ice();

    /* Overloaded operators */
    Ice &operator=(const Ice &rhs);

    /* Member functions */
    AMateria *clone() const;
    void use(ICharacter &target);

  private:
};

#endif /* ICE_HPP */
