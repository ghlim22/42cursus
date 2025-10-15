/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 19:55:19 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 09:57:43 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Dog.hpp"

Dog::Dog(void)
: Animal("Dog"), brain(NULL)
{
    std::cout << "Dog default constructor called" << std::endl;    
    brain = new Brain();
}

Dog::Dog(const Dog &rhs)
: Animal(rhs), brain(NULL)
{
    std::cout << "Dog copy constructor called" << std::endl;
    brain = new Brain(*rhs.brain);
}

Dog::~Dog(void)
{
    std::cout << "Dog destructor called" << std::endl;
    delete brain;
}

Dog &Dog::operator=(const Dog &rhs)
{
    std::cout << "Dog assignment operator called" << std::endl;    
    if (this == &rhs)
        return (*this);
    this->type = rhs.type;
    delete this->brain;
    this->brain = NULL;
    this->brain = new Brain(*rhs.brain);
    return (*this);
}

void Dog::makeSound(void) const
{
    std::cout << this->type << ": Bark!!!!!" << std::endl;
}
