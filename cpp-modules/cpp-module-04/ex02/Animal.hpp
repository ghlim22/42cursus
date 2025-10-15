/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 17:19:13 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 16:26:51 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#include <string>

class Animal
{
public:
    Animal(void);
    Animal(const Animal &rhs);
    virtual ~Animal(void);
    Animal &operator=(const Animal &rhs);
    virtual void makeSound(void) const = 0;
    const std::string &getType(void) const;
protected:
    Animal(const std::string &type);
    std::string type;
};

#endif /* ANIMAL_HPP */
