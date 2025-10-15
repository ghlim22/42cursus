/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:38 by gylim             #+#    #+#             */
/*   Updated: 2023/11/12 14:18:23 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Fixed.hpp"

void print_bit_representation(int num);
void print_bit_representation(float num);

int main(void)
{
    Fixed a;
    Fixed const b(Fixed(5.05f) * Fixed(2));
    Fixed const c(184.32f);
    Fixed const d(10.0f);
    Fixed e(1341);
    Fixed f(1342.0f);

    std::cout << a << std::endl;
    std::cout << ++a << std::endl;
    std::cout << a << std::endl;
    std::cout << a++ << std::endl;
    std::cout << a << std::endl;

    std::cout << b << std::endl;

    std::cout << Fixed::max(a, b) << std::endl;
    
    std::cout << c * d << std::endl;
    std::cout << c / d << std::endl;
    std::cout << d / c << std::endl;
    
    std::cout << Fixed::min(e, f) << std::endl;
    std::cout << Fixed::max(e, f) << std::endl;

    Fixed g(1493.2f);
    Fixed h(g);

    print_bit_representation(g.getRawBits());
    std::cout << (g == h) << std::endl;
    std::cout << (g != h) << std::endl;
    std::cout << (g > h) << std::endl;
    std::cout << (g < h) << std::endl;
    std::cout << (g >= h) << std::endl;
    std::cout << (g <= h) << std::endl;
    ++g;
    print_bit_representation(g.getRawBits());
    std::cout << (g == h) << std::endl;
    std::cout << (g != h) << std::endl;
    std::cout << (g > h) << std::endl;
    std::cout << (g < h) << std::endl;
    std::cout << (g >= h) << std::endl;
    std::cout << (g <= h) << std::endl;

    return (0);
}

void print_bit_representation(int num)
{
	int const size = 32;

	for (int i = 0; i < size; ++i)
	{
		if ((num >> (size - 1 - i)) & 1)
			std::cout << "1";
		else
			std::cout << "0";
		if ((i + 1) % 4 == 0)
			std::cout << " ";
	}
	std::cout << std::endl;
}

void print_bit_representation(float num)
{
	union
	{
		uint32_t u;
		float f;
	} uf;
	int const size = 32;

	uf.f = num;
	for (int i = 0; i < size; ++i)
	{
		if ((uf.u >> (size - 1 - i)) & 1)
			std::cout << "1";
		else
			std::cout << "0";
		if ((i + 1) % 4 == 0)
			std::cout << " ";
	}
	std::cout << std::endl;
}

