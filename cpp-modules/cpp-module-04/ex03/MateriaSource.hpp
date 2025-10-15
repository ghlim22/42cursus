/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MateriaSource.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/19 15:31:53 by gylim             #+#    #+#             */
/*   Updated: 2023/12/19 20:32:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MATERIA_SOURCE_HPP
#define MATERIA_SOURCE_HPP

#include "IMateriaSource.hpp"

class MateriaSource : public IMateriaSource
{
 public:
  /* Constructors */
  MateriaSource();
  MateriaSource(const MateriaSource &src);

  /* Destructor */
  ~MateriaSource();

  /* Overloaded operators */
  MateriaSource &operator=(const MateriaSource &rhs);

  /* Member functions */
  void learnMateria(AMateria *m);
  AMateria *createMateria(const std::string &type);

 private:
  AMateria *mSourceInventory[4];
};

#endif /* MATERIA_SOURCE_HPP */
