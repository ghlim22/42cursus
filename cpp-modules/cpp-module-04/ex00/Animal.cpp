/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 17:22:52 by gylim             #+#    #+#             */
/*   Updated: 2023/11/18 21:15:58 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Animal.hpp"

/* Public */

Animal::Animal(void)
: type("Animal")
{
    std::cout << "Animal default constructor called" << std::endl;
}

Animal::Animal(const Animal &rhs)
: type(rhs.type)
{
    std::cout << "Animal copy constructor called" << std::endl;
}

Animal::~Animal(void)
{
    std::cout << "Animal destructor called" << std::endl;
}

Animal &Animal::operator=(const Animal &rhs)
{
    std::cout << "Animal assignment operator called" << std::endl;
    if (this == &rhs)
        return (*this);
    this->type = rhs.type;
    return (*this);
}

void Animal::makeSound(void) const
{ 
    std::cout << this->type << ": Animal Sound!!!!!" << std::endl;
}

const std::string &Animal::getType(void) const
{
    return (this->type);
}

/* Protected */

Animal::Animal(const std::string &type)
: type(type)
{
    std::cout << "Animal type specified constructor called" << std::endl;
}
