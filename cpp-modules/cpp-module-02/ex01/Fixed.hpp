/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:44 by gylim             #+#    #+#             */
/*   Updated: 2023/12/20 19:54:29 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef FIXED_HPP
#define FIXED_HPP

#include <stdint.h>
#include <iostream>

class Fixed 
{
public:
    Fixed(void);
	Fixed(Fixed const &rhs);
    Fixed(int const value);
    Fixed(float const value);
    ~Fixed(void);
	Fixed	&operator=(Fixed const &rhs);
	int		getRawBits(void) const;
	void	setRawBits(int const raw);
    float   toFloat(void) const;
    int     toInt(void) const;
private:
    int			        mValue;
    static const int	mFRACTIONAL_BITS = 8;
};

std::ostream &operator<<(std::ostream &o, Fixed const &rhs);

#endif /* FIXED_HPP */
