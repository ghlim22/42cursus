/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/14 18:12:55 by gylim             #+#    #+#             */
/*   Updated: 2024/02/14 18:34:05 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <cstdlib>
#include <iostream>
int main(int argc, char *argv[])
{
    if (argc != 2) {
        std::cout << "usage: ./converter <value>" << std::endl;
        return EXIT_SUCCESS;
    }
    ScalarConverter::convert(argv[1]);
    return EXIT_SUCCESS;
}