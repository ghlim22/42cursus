/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:38 by gylim             #+#    #+#             */
/*   Updated: 2023/11/12 14:18:04 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Fixed.hpp"

void print_bit_representation(int num);
void print_bit_representation(float num);

int main(void)
{
    Fixed       a;
    Fixed const b(10);
    Fixed const c(42.42f);
    Fixed const d(b);


    a = Fixed(1234.4321f);

    std::cout << "a is " << a << std::endl;
    std::cout << "b is " << b << std::endl;
    std::cout << "c is " << c << std::endl;
    std::cout << "d is " << d << std::endl;

    std::cout << "a is " << a.toInt() << " as integer" << std::endl;
    std::cout << "b is " << b.toInt() << " as integer" << std::endl;
    std::cout << "c is " << c.toInt() << " as integer" << std::endl;
    std::cout << "d is " << d.toInt() << " as integer" << std::endl;

    Fixed const e(-43929.942423f);
    std::cout << "e is " << e << std::endl;
    std::cout << "e is " << e.toInt() << " as integer" << std::endl;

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
