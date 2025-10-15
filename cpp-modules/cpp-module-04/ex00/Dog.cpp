/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 19:55:19 by gylim             #+#    #+#             */
/*   Updated: 2023/11/18 20:42:23 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Dog.hpp"

Dog::Dog(void)
: Animal("Dog")
{
    std::cout << "Dog default constructor called" << std::endl;    
}

Dog::Dog(const Dog &rhs)
: Animal(rhs)
{
    std::cout << "Dog copy constructor called" << std::endl;    
}

Dog::~Dog(void)
{
    std::cout << "Dog destructor called" << std::endl;    
}

Dog &Dog::operator=(const Dog &rhs)
{
    std::cout << "Dog assignment operator called" << std::endl;    
    if (this == &rhs)
        return (*this);
    this->type = rhs.type;
    return (*this);
}

void Dog::makeSound(void) const
{
    std::cout << this->type << ": Bark!!!!!" << std::endl;
}
