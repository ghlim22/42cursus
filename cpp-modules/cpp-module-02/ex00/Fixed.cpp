/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:51 by gylim             #+#    #+#             */
/*   Updated: 2023/11/11 17:56:36 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Fixed.hpp"

Fixed::Fixed()
    : mValue(0)
{
    std::cout << "Default constructor called"
              << std::endl;
}

Fixed::Fixed(Fixed const &rhs)
{
    std::cout << "Copy constructor called"
              << std::endl;
    *this = rhs;
}

Fixed::~Fixed()
{
    std::cout << "Destructor called"
              << std::endl;
}

Fixed &Fixed::operator=(Fixed const &rhs)
{
    std::cout << "Copy assignment operator called"
              << std::endl;
    this->mValue = rhs.getRawBits();
    return *this;
}

int Fixed::getRawBits(void) const
{
    std::cout << "getRawBits member function called"
              << std::endl;
    return this->mValue;
}

void Fixed::setRawBits(int const raw)
{
    std::cout << "setRawBits member function called"
              << std::endl;
    this->mValue = raw;
}
