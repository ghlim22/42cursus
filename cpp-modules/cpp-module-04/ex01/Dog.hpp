/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 18:57:31 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 09:19:13 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef DOG_HPP
#define DOG_HPP

#include "Animal.hpp"
#include "Brain.hpp"

class Dog : public Animal
{
public:
    Dog(void);
    Dog(const Dog &rhs);
    ~Dog(void);
    Dog &operator=(const Dog &rhs);
    virtual void makeSound(void) const;
private:
    Brain *brain;
};

#endif /* DOG_HPP */
