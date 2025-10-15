/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 15:11:38 by gylim             #+#    #+#             */
/*   Updated: 2023/11/11 16:09:58 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Fixed.hpp"

int main(void)
{
    Fixed a;
    Fixed const b(Fixed(5.05f) * Fixed(2));
    Fixed const c(184.32f);
    Fixed const d(10.0f);
    Fixed e(1342);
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
    std::cout << Fixed::min(b, f) << std::endl;
    std::cout << Fixed::max(e, f) << std::endl;
    std::cout << Fixed::max(b, f) << std::endl;
    print_bit_representation(e.getRawBits());
    Fixed x = e;
    std::cout << (e++) << std::endl;
    std::cout << (x < e) << std::endl;
    print_bit_representation(e.getRawBits());
    std::cout << e << std::endl;

    return (0);
}
