/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cure.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/17 15:39:56 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:32:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef CURE_HPP
#define CURE_HPP

#include "AMateria.hpp"

class ICharacter;

class Cure : public AMateria
{
  public:
    /* Constructors */
    Cure();
    Cure(const Cure &src);

    /* Destructor */
    ~Cure();

    /* Overloaded operators */
    Cure &operator=(const Cure &rhs);

    /* Member functions */
    AMateria *clone() const;
    void use(ICharacter &target);
};

#endif /* CURE_HPP */
