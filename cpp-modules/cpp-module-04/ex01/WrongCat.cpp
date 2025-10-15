/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   WrongCat.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 21:11:03 by gylim             #+#    #+#             */
/*   Updated: 2023/11/18 21:20:58 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "WrongCat.hpp"

WrongCat::WrongCat(void)
: WrongAnimal("WrongCat")
{
    std::cout << "WrongCat default constructor called" << std::endl;   
}

WrongCat::WrongCat(const WrongCat &rhs)
: WrongAnimal(rhs)
{
    std::cout << "WrongCat copy constructor called" << std::endl;   
}

WrongCat::~WrongCat(void)
{
    std::cout << "WrongCat destructor called" << std::endl;   
}

WrongCat &WrongCat::operator=(const WrongCat &rhs)
{
    std::cout << "WrongCat assignment operator called" << std::endl;   
    if (this == &rhs)
        return (*this);
    this->type = rhs.type;
    return (*this);
}

void WrongCat::makeSound(void) const
{
    std::cout << this->type << ": Wrong Meow!!!!!" << std::endl;
}
