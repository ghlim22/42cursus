/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:51 by gylim             #+#    #+#             */
/*   Updated: 2023/12/20 19:56:34 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cmath>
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

Fixed::Fixed(int const value)
	: mValue(value << mFRACTIONAL_BITS)
{
	std::cout << "Int constructor called"
			  << std::endl;
}

Fixed::Fixed(float const value)
:	mValue((int)roundf(value * (1 << mFRACTIONAL_BITS)))
{
	std::cout << "Float constructor called"
			  << std::endl;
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
	if (this == &rhs)
		return (*this);
	this->mValue = rhs.mValue;
	return (*this);
}

int Fixed::getRawBits(void) const
{
	std::cout << "getRawBits member function called"
			  << std::endl;
	return (mValue);
}

void Fixed::setRawBits(int const raw)
{
	std::cout << "setRawBits member function called"
			  << std::endl;
	this->mValue = raw;
}

/*
float Fixed::toFloat(void) const
{
	bool const	is_negative = ((mValue >> 31) & 1) ? true : false;
	double		ret = 0.0;
	double		tmp_sum = 0.0;
	double		tmp = 0.5;
	int			num = mValue;

	if (is_negative)
	{
		num = -num;
	}
	ret += (num >> mFRACTIONAL_BITS);
	for (int i = 0; i < mFRACTIONAL_BITS; ++i)
	{
		if ((num >> (mFRACTIONAL_BITS - 1 - i)) & 1)
		{
			tmp_sum += tmp;
		}
		tmp *= 0.5;
	}
	ret += tmp_sum;
	return ((float)(is_negative ? -ret : ret));
}
*/

float Fixed::toFloat() const
{
	return (float)mValue / 256;
}

int Fixed::toInt(void) const
{
	return ((int)this->toFloat());
}

std::ostream &operator<<(std::ostream &o, Fixed const &rhs)
{
	o << rhs.toFloat();
	return (o);
}
