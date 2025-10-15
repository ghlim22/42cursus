/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:51 by gylim             #+#    #+#             */
/*   Updated: 2023/11/12 14:18:04 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <climits>
#include <cmath>
#include <iostream>
#include <stdint.h>
#include "Fixed.hpp"

Fixed::Fixed()
	: mValue(0)
{
}

Fixed::Fixed(Fixed const &rhs)
{
	*this = rhs;
}

Fixed::Fixed(int const value)
	: mValue(value << mFRACTIONAL_BITS)
{
}

Fixed::Fixed(float const value)
:	mValue((int)roundf(value * (1 << mFRACTIONAL_BITS)))
{
}

Fixed::~Fixed()
{
}

Fixed &Fixed::operator=(Fixed const &rhs)
{
	if (this == &rhs)
		return (*this);
	this->mValue = rhs.mValue;
	return (*this);
}

int Fixed::getRawBits(void) const
{
	return (mValue);
}

void Fixed::setRawBits(int const raw)
{
	this->mValue = raw;
}

float Fixed::toFloat(void) const
{
	bool const	bIsNegative = ((mValue >> 31) & 1) ? true : false;
	double		ret = 0.0;
	double		tmp_sum = 0.0;
	double		tmp = 0.5;
	int			num = mValue;

	if (bIsNegative)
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
	return ((float)(bIsNegative ? -ret : ret));
}

int Fixed::toInt(void) const
{
	return ((int)this->toFloat());
}

bool Fixed::operator>(Fixed const &rhs) const
{
	return (this->mValue > rhs.mValue);
}

bool Fixed::operator<(Fixed const &rhs) const
{
	return (this->mValue < rhs.mValue);
}

bool Fixed::operator>=(Fixed const &rhs) const
{
	return (this->mValue >= rhs.mValue);
}

bool Fixed::operator<=(Fixed const &rhs) const
{
	return (this->mValue <= rhs.mValue);
}

bool Fixed::operator==(Fixed const &rhs) const
{
	return (this->mValue == rhs.mValue);
}

bool Fixed::operator!=(Fixed const &rhs) const
{
	return (this->mValue != rhs.mValue);
}

Fixed Fixed::operator+(Fixed const &rhs) const
{
	Fixed ret;
	int64_t tmp;

	tmp = (int64_t)this->mValue + (int64_t)rhs.mValue;
	if (tmp > INT32_MAX)
		tmp = INT32_MAX;
	else if (tmp < INT32_MIN)
		tmp = INT32_MIN;
	ret.setRawBits((int32_t)tmp);
	return (ret);
}

Fixed Fixed::operator-(Fixed const &rhs) const
{
	Fixed ret;
	int64_t tmp;

	tmp = (int64_t)this->mValue - (int64_t)rhs.mValue;
	if (tmp > INT32_MAX)
		tmp = INT32_MAX;
	else if (tmp < INT32_MIN)
		tmp = INT32_MIN;
	ret.setRawBits((int32_t)tmp);
	return (ret);
}

Fixed Fixed::operator*(Fixed const &rhs) const
{
	Fixed ret;
	int64_t tmp;

	tmp = (int64_t)this->mValue * (int64_t)rhs.mValue;
	tmp += (1 << (mFRACTIONAL_BITS - 1)); /* rounding */
	tmp >>= mFRACTIONAL_BITS;
	if (tmp > INT32_MAX)
		tmp = INT32_MAX;
	else if (tmp < INT32_MIN)
		tmp = INT32_MIN;
	ret.setRawBits((int32_t)tmp);
	return (ret);
}

Fixed Fixed::operator/(Fixed const &rhs) const
{	
	Fixed ret;
	int64_t tmp = (int64_t)this->mValue << mFRACTIONAL_BITS;

	if ((tmp >= 0 && rhs >= 0) || (tmp < 0 && rhs < 0)) /* rounding */
		tmp += (rhs.mValue >> 1);
	else
		tmp -= (rhs.mValue >> 1);
	ret.setRawBits((int32_t)(tmp / rhs.mValue));
	return (ret);
}

Fixed &Fixed::operator++()
{
	++this->mValue;
	return (*this);
}

const Fixed Fixed::operator++(int)
{
	Fixed ret(*this);
	++this->mValue;
	return (ret);
}

Fixed &Fixed::operator--()
{
	--this->mValue;
	return (*this);
}

const Fixed Fixed::operator--(int)
{
	Fixed ret(*this);
	--this->mValue;
	return (ret);
}

Fixed &Fixed::min(Fixed &x, Fixed &y)
{
	return ((x.getRawBits() <= y.getRawBits()) ? x : y);
}

Fixed const &Fixed::min(Fixed const &x, Fixed const &y)
{
	return ((x.getRawBits() <= y.getRawBits()) ? x : y);
}

Fixed &Fixed::max(Fixed &x, Fixed &y)
{
	return ((x.getRawBits() >= y.getRawBits()) ? x : y);
}

Fixed const &Fixed::max(Fixed const &x, Fixed const &y)
{
	return ((x.getRawBits() >= y.getRawBits()) ? x : y);
}

std::ostream &operator<<(std::ostream &o, Fixed const &rhs)
{
	o << rhs.toFloat();
	return (o);
}
