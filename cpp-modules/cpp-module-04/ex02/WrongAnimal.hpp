/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   WrongAnimal.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 21:02:12 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 08:04:53 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef WRONG_ANIMAL_HPP
#define WRONG_ANIMAL_HPP

#include <string>

class WrongAnimal
{
public:
    WrongAnimal(void);
    WrongAnimal(const WrongAnimal &rhs);
    virtual ~WrongAnimal(void);
    // ~WrongAnimal(void);
    WrongAnimal &operator=(const WrongAnimal &rhs);
    void makeSound(void) const;
    const std::string &getType(void) const;
protected:
    WrongAnimal(const std::string &type);
    std::string type;
};

#endif /* WRONG_ANIMAL_HPP */
