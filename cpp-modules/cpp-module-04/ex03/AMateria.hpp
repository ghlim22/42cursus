/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AMateria.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/16 17:36:45 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:53:49 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef A_MATERIA_HPP
#define A_MATERIA_HPP

#include <string>

#include "ICharacter.hpp"

class AMateria
{
  public:
  /* Constructors */
  AMateria(const std::string &type);

  /* Destructors */
  virtual ~AMateria(void);

  /* Member functions */
  const std::string &getType() const;
  virtual AMateria *clone() const = 0;
  virtual void use(ICharacter &target);

  protected:
  /* Constructors */
  AMateria();
  AMateria(const AMateria &src);

  /* Overloaded operators */
  AMateria &operator=(const AMateria &rhs);

  protected:
  std::string mType;
};

#endif /* A_MATERIA_HPP */
