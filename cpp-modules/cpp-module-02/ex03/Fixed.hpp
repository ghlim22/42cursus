/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:44 by gylim             #+#    #+#             */
/*   Updated: 2023/11/11 16:05:18 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef FIXED_HPP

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
    Fixed &operator=(Fixed const &rhs);
    bool operator>(Fixed const &rhs) const;
    bool operator<(Fixed const &rhs) const;
    bool operator>=(Fixed const &rhs) const;
    bool operator<=(Fixed const &rhs) const;
    bool operator==(Fixed const &rhs) const;
    bool operator!=(Fixed const &rhs) const;
    Fixed operator+(Fixed const &rhs) const;
    Fixed operator-(Fixed const &rhs) const;
    Fixed operator*(Fixed const &rhs) const;
    Fixed operator/(Fixed const &rhs) const;
    Fixed &operator++();
    const Fixed operator++(int);
    Fixed &operator--();
    const Fixed operator--(int);
    static Fixed &min(Fixed &x, Fixed &y);
    static Fixed const &min(Fixed const &x, Fixed const &y);
    static Fixed &max(Fixed &x, Fixed &y);
    static Fixed const &max(Fixed const &x, Fixed const &y);
    int getRawBits(void) const;
    void setRawBits(int const raw);
    float toFloat(void) const;
    int toInt(void) const;

private:
    int mValue;
    static const int mFRACTIONAL_BITS = 8;
};

std::ostream &operator<<(std::ostream &o, Fixed const &rhs);
void print_bit_representation(int num);
void print_bit_representation(float num);

#endif /* FIXED_HPP */
