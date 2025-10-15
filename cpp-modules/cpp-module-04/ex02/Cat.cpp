/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cat.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 20:14:00 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 09:19:13 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Cat.hpp"

/* Public */

Cat::Cat(void)
: Animal("Cat"), brain(NULL)
{
    std::cout << "Cat default constructor called" << std::endl;
    brain = new Brain();
}

Cat::Cat(const Cat &rhs)
: Animal(rhs), brain(NULL)
{
    std::cout << "Cat copy constructor called" << std::endl;
    brain = new Brain(*rhs.brain);
}

Cat::~Cat(void)
{
    std::cout << "Cat destructor called" << std::endl;
    delete brain;
}

Cat &Cat::operator=(const Cat &rhs)
{
    std::cout << "Cat assignment operator called" << std::endl;
    if (this == &rhs)
        return (*this);
    this->type = rhs.type;
    delete this->brain;
    this->brain = NULL;
    this->brain = new Brain(*rhs.brain);
    return (*this);
}

void Cat::makeSound(void) const
{
    std::cout << this->type << ": Meow!!!!!" << std::endl;
}

Brain *Cat::getBrain(void)
{
    return (this->brain);
}

const Brain &Cat::getBrain(void) const
{
    return (*this->brain);
}
